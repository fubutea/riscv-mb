#include <algorithm>
#include <cstdint>
#include <limits>

#include <core/irq.hpp>

#include "drivers/axi_intc.hpp"

namespace drivers {
axi_intc::axi_intc(uintptr_t base_address) : map_(reinterpret_cast<register_map*>(base_address)) {
    // set all to max value so no accidental duplicate is found for default init with zero
    for(auto& p: irq_handlers_) {
        p.irq_id = std::numeric_limits<uint32_t>::max();
    }
}

auto axi_intc::get_map() -> register_map* {
    return map_;
}

auto axi_intc::master_enable() -> int {
    // clear all interrupts
    map_->int_acknowledge.write(std::numeric_limits<uint32_t>::max());

    const MER mer {.ME = 1, .HIE = 0, .RES = {}};
    map_->master_enable.write_bits(mer);
    return 0;
}

auto axi_intc::hardware_interrupt_enable() -> int {
    // clear all interrupts
    map_->int_acknowledge.write(std::numeric_limits<uint32_t>::max());

    const MER mer {.ME = 1, .HIE = 1, .RES = {}};
    map_->master_enable.write_bits(mer);
    return 0;
}

auto axi_intc::register_isr(size_t irq_id, core::interrupt_service_routine isr_func, void* ctx)
    -> int {
    if(isr_func == nullptr) {
        return -1;
    }
    if(irq_handler_count >= max_interrupt_ids_) {
        return -1;
    }

    auto it = std::ranges::find_if(irq_handlers_,
                                   [irq_id](const isr_pair p) { return p.irq_id == irq_id; });

    if(it != irq_handlers_.end()) {
        // don't allow duplicates.
        return -1;
    }

    irq_handlers_[irq_handler_count] = isr_pair {.irq_id = irq_id, .isr = isr_func, .ctx = ctx};
    ++irq_handler_count;
    return 0;
}

auto axi_intc::isr() -> core::irq_return {
    auto irq_status       = core::irq_return::IRQ_NONE;
    const uint32_t status = get_map()->int_status.read();
    for(size_t i = 0; i < max_interrupt_ids_ && (irq_status != core::irq_return::IRQ_HANDLED);
        ++i) {
        if(status & (1 << i)) {
            auto it = std::ranges::find_if(irq_handlers_,
                                           [i](const isr_pair p) { return p.irq_id == i; });
            if(it != irq_handlers_.end()) {
                irq_status = it->isr(it->irq_id, it->ctx);
            }
            acknowledge_interrupt(i);
        }
    }
    return irq_status;
}

auto axi_intc::acknowledge_interrupt(const size_t irq_id) -> int {
    if(irq_id > max_interrupt_ids_)
        return -1;

    uint32_t ints  = map_->int_status.read();
    ints          |= (1 << irq_id);
    map_->int_acknowledge.write(ints);
    return 0;
}

auto axi_intc::enable_interrupt(const size_t irq_id) -> int {
    if(irq_id >= max_interrupt_ids_) {
        return -1;
    }

    uint32_t ints  = map_->int_enable.read();
    ints          |= (1 << irq_id);
    map_->int_enable.write(ints);
    return 0;
}

}    // namespace drivers
