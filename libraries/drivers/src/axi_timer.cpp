#include <cstdint>

#include <osal/chrono.hpp>

#include "drivers/axi_timer.hpp"

namespace drivers {
auto axi_timer::isr(const int irq_id, void* ctx) -> core::irq_return {
    if(ctx == nullptr) {
        return core::irq_return::IRQ_NONE;
    }

    auto* driver = reinterpret_cast<axi_timer*>(ctx);

    if(irq_id != driver->settings_.irq_id_t0) {
        return core::irq_return::IRQ_NONE;
    }

    driver->acknowledge_interrupt();

    if(driver->cb_ != nullptr) {
        driver->cb_();
    }

    driver->overflows = driver->overflows + 1;
    return core::irq_return::IRQ_HANDLED;
}

axi_timer::axi_timer(uintptr_t base_address) :
    map_(reinterpret_cast<register_map*>(base_address)) { }

auto axi_timer::get_map() -> register_map* {
    return map_;
}

auto axi_timer::get_map() const -> const register_map* {
    return map_;
}

auto axi_timer::get_ticks() const -> uint64_t {
    uint32_t ovf {};
    uint32_t tcr {};

    do {
        ovf = overflows;
        tcr = get_map()->tcr0.read();
    } while(ovf != overflows);

    const uint64_t load = static_cast<uint64_t>(settings_.load_value_t0);
    const uint64_t elapsed =
        (static_cast<uint64_t>(tcr) <= load) ? (load - static_cast<uint64_t>(tcr)) : 0ULL;

    return (static_cast<uint64_t>(ovf) * load) + elapsed;
}

auto axi_timer::init(const settings& s) -> void {
    settings_ = s;
    map_->tlr0.write(s.load_value_t0);

    TCSR0 t0 {.MDT0  = 0,
              .UDT0  = 0,
              .GENT0 = 0,
              .CAPT0 = 0,
              .ARHT0 = 0,
              .LOAD0 = 1,
              .ENIT0 = 0,
              .ENT0  = 0,
              .T0INT = 0,
              .PWMA0 = 0,
              .ENALL = 0,
              .CASC  = 0,
              .RES {}};
    map_->tcsr0.write_bits(t0);

    t0.LOAD0 = 0;
    t0.ENT0  = 1;
    t0.ENIT0 = 1;
    t0.UDT0  = 1;
    t0.ARHT0 = 1;
    map_->tcsr0.write_bits(t0);
}

auto axi_timer::now() const noexcept -> osal::nanoseconds {
    return settings_.clock_period * static_cast<int64_t>(get_ticks());
}

auto axi_timer::acknowledge_interrupt() -> void {
    if(const TCSR0 t = map_->tcsr0.read_bits(); t.T0INT) {
        // cleared by writing 1, so just write-back current value
        map_->tcsr0.write_bits(t);
    }
}

auto axi_timer::register_cb(axi_timer_tick_cb cb) -> void {
    cb_ = cb;
}

}    // namespace drivers
