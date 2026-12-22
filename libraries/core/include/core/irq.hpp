#ifndef CORE_IRQ_HPP
#define CORE_IRQ_HPP

#include <cstdint>

namespace core {

enum class irq_return : uint32_t {
    IRQ_NONE,           //!< Interrupt was not from this device or was not handled.
    IRQ_HANDLED,        //!< Interrupt was handled by this device.
    IRQ_SHOULD_YIELD    //!< The interrupt was handled and the scheduler should be called again.
};

using interrupt_service_routine = irq_return (*)(int, void*);

}    // namespace core

#endif
