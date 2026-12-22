#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <type_traits>

#include <osal/chrono.hpp>
#include <osal/error.hpp>
#include <osal/mutex.hpp>
#include <osal/types.hpp>

#include <osal/irq.hpp>
#include <osal/stopwatch.hpp>

extern "C" {
#include <FreeRTOS.h>
#include <task.h>
}

#include "drivers/axi_uart16550.hpp"

namespace drivers {

auto axi_uart16550::isr(const int id, void* const user_data) -> osal::irq_return {
    if(user_data == nullptr) {
        return osal::irq_return::IRQ_NONE;
    }
    auto* const drv = reinterpret_cast<axi_uart16550*>(user_data);
    if(id != drv->settings_.int_id) {
        return osal::irq_return::IRQ_NONE;
    }
    return drv->handle_interrupt();
}

axi_uart16550::axi_uart16550(const uintptr_t address) :
    map_(reinterpret_cast<register_map*>(address + REGISTER_MAP_OFFSET)) { }

auto axi_uart16550::get_statistics() const -> const statistics& {
    return stats_;
}

auto axi_uart16550::init(const settings& s) -> bool {
    settings_ = s;
    reset();
    set_baudrate();

    LCR lcr {.wls = static_cast<std::underlying_type_t<word_length>>(word_length::char_8bits),
             .stb = 0,
             .pen = 0,
             .eps = 0,
             .stick_parity = 0,
             .set_break    = 0,
             .dlab         = 0,
             .reserved     = {}};
    map_->lcr.write_bits(lcr);

    // write access for fcr is don't care, no need to toggle bit 7 of LCR
    auto* const alt_map = reinterpret_cast<register_map_alternative*>(map_);
    const FCR fcr {.fifoen          = 1,
                   .rcvr_fifo_rst   = 0,
                   .xmit_fifo_rst   = 0,
                   .dma_mode_select = 0,
                   .reserved        = {},
                   .rcvr_fifo_trigger_lvl =
                       static_cast<std::underlying_type_t<rcvr_fifo_trigger_lvl>>(
                           rcvr_fifo_trigger_lvl::bytes_8),
                   .reserved_2 = {}};
    alt_map->fcr.write_bits(fcr);

    const IER ier {.erbfi = 1, .etbei = 0, .elsi = 0, .edssi = {}, .reserved = {}};
    map_->ier.write_bits(ier);
    return true;
}

auto axi_uart16550::set_loopback(bool enable) -> void {
    MCR mcr  = map_->mcr.read_bits();
    mcr.loop = enable;
    map_->mcr.write_bits(mcr);
}

auto axi_uart16550::write(std::span<const std::byte> data, osal::nanoseconds timeout)
    -> osal::io_operations::io_result {
    osal::io_operations::io_result res {osal::error_code::ok, 0U};

    if(data.empty()) {
        res.status = osal::error_code::inval;
        return res;
    }

    if(timeout == osal::nanoseconds::zero()) /* non_blocking */ {
        osal::lock_guard<osal::mutex> guard(mutex_);
        res                = write_burst(data);
        stats_.bytes_sent += res.bytes_transferred;
        return res;
    }

    // blocking
    tick_type ticks_to_wait {};
    osal::lock_guard<osal::mutex> guard(mutex_);
    osal::stopwatch<osal::system_clock> sw {true};

    task_handle_               = xTaskGetCurrentTaskHandle();
    const size_t bytes_to_send = data.size();
    size_t bytes_sent {};
    while(bytes_sent < bytes_to_send) {
        // clear task's notification field
        ulTaskNotifyTake(pdTRUE, 0);
        const osal::io_operations::io_result burst_res =
            write_burst(std::span<const std::byte> {data.begin() + bytes_sent, data.end()});
        bytes_sent        += burst_res.bytes_transferred;
        stats_.bytes_sent += burst_res.bytes_transferred;
        if(bytes_sent >= bytes_to_send) {
            break;
        }

        if(timeout == osal::nanoseconds::max()) {
            ticks_to_wait = portMAX_DELAY;
        } else {
            osal::nanoseconds available_time = timeout - sw.elapsed();
            if(available_time <= osal::nanoseconds::zero()) {
                res.status = osal::error_code::timed_out;
                break;
            }
            ticks_to_wait = osal::duration_to_ticks(available_time);
        }
        enable_tx_interrupt();
        // block here, until transmitter empty interrupt is received.
        ubase_type notified = ulTaskNotifyTake(pdTRUE, ticks_to_wait);
        disable_tx_interrupt();
        if(notified == 0U) {
            res.status = osal::error_code::timed_out;
            break;
        }
    }

    // make sure tx interrupt is turned off
    disable_tx_interrupt();
    task_handle_ = {};

    res.bytes_transferred = bytes_sent;
    return res;
}

auto axi_uart16550::read(std::span<std::byte> buffer, osal::nanoseconds timeout)
    -> osal::io_operations::io_result {
    osal::io_operations::io_result res = {osal::error_code::ok, 0U};

    if(buffer.empty()) {
        res.status = osal::error_code::inval;
        return res;
    }

    osal::stopwatch<osal::system_clock> sw {true};
    const size_t bytes_to_read    = buffer.size();
    size_t bytes_rcvd             = {};
    osal::nanoseconds time_budget = timeout;
    while(bytes_rcvd < bytes_to_read) {
        if((timeout != osal::nanoseconds::max()) && (timeout != osal::nanoseconds::zero())) {
            if(sw.elapsed() <= timeout) {
                time_budget = timeout - sw.elapsed();
            } else {
                res.status = osal::error_code::timed_out;
                break;
            }
        }

        if(rx_queue_.pop(buffer[bytes_rcvd], time_budget)) {
            ++bytes_rcvd;
        } else {
            res.status = osal::error_code::timed_out;
            break;
        }
    }
    res.bytes_transferred = bytes_rcvd;
    return res;
}

auto axi_uart16550::reset() -> void {
    // disable interrupts
    map_->ier.write(0x0);

    // write access for fcr is don't care, no need to toggle bit 7 of LCR
    auto* alt_map = reinterpret_cast<register_map_alternative*>(map_);
    FCR fcr {.fifoen                = 0,
             .rcvr_fifo_rst         = 1,
             .xmit_fifo_rst         = 1,
             .dma_mode_select       = 0,
             .reserved              = {},
             .rcvr_fifo_trigger_lvl = {},
             .reserved_2            = {}};
    alt_map->fcr.write_bits(fcr);
}

auto axi_uart16550::disable_tx_interrupt() -> void {
    // so ISR doesn't clobber the register, e.g. with RX interrupts
    taskENTER_CRITICAL();
    IER ier   = map_->ier.read_bits();
    ier.etbei = 0;
    map_->ier.write_bits(ier);
    taskEXIT_CRITICAL();
}

auto axi_uart16550::enable_tx_interrupt() -> void {
    // so ISR doesn't clobber the register, e.g. with RX interrupts
    taskENTER_CRITICAL();
    IER ier   = map_->ier.read_bits();
    ier.etbei = 1;
    map_->ier.write_bits(ier);
    taskEXIT_CRITICAL();
}

auto axi_uart16550::handle_interrupt() -> osal::irq_return {
    bool can_yield {};
    // several interrupts might be queued, depending on their priority
    for(;;) {
        const IIR iir = map_->iir.read_bits();
        if(iir.intpend == 1) {
            break;
        }
        const auto type = static_cast<interrupt_type>(iir.intid);

        switch(type) {
        case interrupt_type::received_data_available:
        case interrupt_type::character_timeout: {
            ++stats_.rx_interrupts;
            while(map_->lsr.read_bits().dr != 0) {
                const auto c = std::byte {static_cast<uint8_t>(map_->cbr.read_bits().data)};
                bool task_woken {};
                if(!rx_queue_.push_from_isr(c, &task_woken)) {
                    ++stats_.bytes_dropped;
                } else {
                    ++stats_.bytes_received;
                }
                can_yield = can_yield || task_woken;
            }
            break;
        }
        case interrupt_type::transmitter_holding_empty: {
            ++stats_.tx_interrupts;
            // disable this interrupt to prevent it from constantly firing while TX is empty.
            const UBaseType_t saved_status = taskENTER_CRITICAL_FROM_ISR();
            IER ier                        = map_->ier.read_bits();
            ier.etbei                      = 0;
            map_->ier.write_bits(ier);
            taskEXIT_CRITICAL_FROM_ISR(saved_status);
            BaseType_t task_woken {};
            if(task_handle_ != nullptr) {
                vTaskNotifyGiveFromISR(task_handle_, &task_woken);
            }
            can_yield = can_yield || (task_woken == pdTRUE);
            break;
        }
        case interrupt_type::modem_status:
        case interrupt_type::receiver_line_status:
        default:
            return osal::irq_return::IRQ_HANDLED;
        }
    }
    return can_yield ? osal::irq_return::IRQ_SHOULD_YIELD : osal::irq_return::IRQ_HANDLED;
}

auto axi_uart16550::set_baudrate() -> void {
    auto* alt_map = reinterpret_cast<register_map_alternative*>(map_);
    //
    // write baudrate by enabling bit 7 in LCR
    LCR lcr  = alt_map->lcr.read_bits();
    lcr.dlab = 1U;
    alt_map->lcr.write_bits(lcr);

    const uint32_t div = settings_.uart_ref_clock / (16U * settings_.baudrate);
    alt_map->dll.write((div));
    alt_map->dlm.write(
        (div >> std::numeric_limits<uint8_t>::digits) & std::numeric_limits<uint8_t>::max());

    // turn off alternate register view
    lcr      = alt_map->lcr.read_bits();
    lcr.dlab = 0U;
    alt_map->lcr.write_bits(lcr);
}

auto axi_uart16550::write_burst(std::span<const std::byte> range)
    -> osal::io_operations::io_result {
    size_t bytes_sent = {};

    if(map_->lsr.read_bits().thre == 1) /* fifo empty*/ {
        const size_t max_bytes_to_send = std::min(range.size(), MAX_FIFO_ENTRIES);
        for(size_t i = 0; i < max_bytes_to_send; ++i) {
            map_->cbr.write_bits(CBR {.data = static_cast<char>(range[i]), .reserved = {}});
            ++bytes_sent;
        }
        return osal::io_operations::io_result {.status            = osal::error_code::ok,
                                               .bytes_transferred = bytes_sent};
    }
    return osal::io_operations::io_result {.status            = osal::error_code::timed_out,
                                           .bytes_transferred = 0U};
}

}    // namespace drivers
