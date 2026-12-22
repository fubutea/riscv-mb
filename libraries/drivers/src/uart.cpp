#include <cstddef>
#include <cstdint>
#include <limits>

#include <osal/error.hpp>

#include "drivers/uart.hpp"

namespace drivers {

uart_driver::uart_driver(uintptr_t base_address) :
    map_(reinterpret_cast<register_map*>(base_address)) { }

auto uart_driver::find_clock_div_settings(const uint32_t ref_clock, const uint32_t baudrate)
    -> clock_divisor_settings {
    clock_divisor_settings clk_div_settings {};
    int32_t smallest_error = std::numeric_limits<int32_t>::max();

    for(size_t bdiv = 5; bdiv < 255; ++bdiv) {
        const uint32_t current_clock_div = ref_clock / (baudrate * (bdiv + 1));
        const uint32_t computed_baudrate = (ref_clock / (current_clock_div * (bdiv + 1)));

        int32_t local_error;
        if(computed_baudrate > baudrate)
            local_error = computed_baudrate - baudrate;
        else
            local_error = baudrate - computed_baudrate;

        if(local_error < smallest_error) {
            smallest_error             = local_error;
            clk_div_settings.clock_div = static_cast<uint16_t>(current_clock_div);
            clk_div_settings.baud_div  = static_cast<uint8_t>(bdiv);
        }
    }
    return clk_div_settings;
}

auto uart_driver::get_map() -> register_map* {
    return map_;
}

auto uart_driver::init(const settings& s) -> void {
    // Disable Tx and Rx paths
    XUARTPS_CR cr {.RX_RST   = 0,
                   .TX_RST   = 0,
                   .RX_EN    = 0,
                   .RX_DIS   = 1,
                   .TX_EN    = 0,
                   .TX_DIS   = 1,
                   .TORST    = 0,
                   .STARTBRK = 0,
                   .STOPBRK  = 0,
                   .RES      = 0};

    map_->control.write_bits(cr);

    const clock_divisor_settings clock_settings =
        find_clock_div_settings(s.uart_ref_clock, static_cast<uint32_t>(s.baudrate));

    map_->baudrate_generator.write_bits(XUARTPS_BAUDGEN {.CD = clock_settings.clock_div, .RES = 0});
    map_->baudrate_divider.write_bits(
        XUARTPS_BAUDRATE_DIV {.BDIV = clock_settings.baud_div, .RES = 0});

    // Reset TX and RX paths
    cr        = {};
    cr.RX_RST = 1;
    cr.TX_RST = 1;
    map_->control.write_bits(cr);

    // Enable controller
    cr       = {};
    cr.TX_EN = 1;
    cr.RX_EN = 1;
    map_->control.write_bits(cr);

    const XUARTPS_MR mr {
        .CLKSEL = 0, .CHRL = 0b00, .PAR = 0b100, .NBSTOP = 0b00, .CHMODE = 0b00, .RES = 0};
    map_->mode.write_bits(mr);

    // Write trigger level
    const XUARTPS_RXWM rxwm {.RTRIG = 0, .RES = 0};
    map_->receiver_fifo_trigger_level.write_bits(rxwm);

    map_->receiver_timeout.write_bits(XUARTPS_RXTOUT {.RTO = 0, .RES = 0});

    const XUARTPS_IDR idr {.RXOVR   = 1,
                           .RXEMPTY = 1,
                           .RXFULL  = 1,
                           .TXEMPTY = 1,
                           .TXFULL  = 1,
                           .OVER    = 1,
                           .FRAMING = 1,
                           .PARITY  = 1,
                           .TOUT    = 1,
                           .DMS     = 1,
                           .TTRIG   = 1,
                           .TNFUL   = 1,
                           .TOVR    = 1,
                           .RES     = {}};
    map_->interrupt_disable.write_bits(idr);
}

auto uart_driver::write(std::span<const std::byte> data, [[maybe_unused]] osal::nanoseconds timeout)
    -> core::io_operations::io_result {
    for(const std::byte b: data) {
        while(1) {
            const XUARTPS_SR channel_status = map_->channel_status.read_bits();
            if(channel_status.TXEMPTY)
                break;
        }

        map_->transmit_and_receive_fifo.write_bits(
            XUARTPS_FIFO {.FIFO = static_cast<unsigned char>(b), .RES = 0});
    }
    return core::io_operations::io_result {.status            = osal::error_code::ok,
                                           .bytes_transferred = data.size()};
}

auto uart_driver::read(std::span<std::byte> buffer, [[maybe_unused]] osal::nanoseconds timeout)
    -> core::io_operations::io_result {
    for(auto it = buffer.begin(); it != buffer.end(); ++it) {
        const XUARTPS_SR channel_status = map_->channel_status.read_bits();
        if(!channel_status.RXEMPTY) {
            XUARTPS_FIFO fifo = map_->transmit_and_receive_fifo.read_bits();
            *it               = std::byte {static_cast<char>(fifo.FIFO)};
        }
    }
    return core::io_operations::io_result {.status            = osal::error_code::ok,
                                           .bytes_transferred = buffer.size()};
}
}    // namespace drivers
