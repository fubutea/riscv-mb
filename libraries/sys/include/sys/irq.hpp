#ifndef SYS_IRQ_HPP
#define SYS_IRQ_HPP

namespace sys {

enum class irq_return {
    IRQ_NONE,      //!< Interrupt was not from this device or was not handled.
    IRQ_HANDLED    //!< Interrupt was handled by this device.
};

using interrupt_service_routine = irq_return (*)(int, void*);

}    // namespace sys

#endif /*SYS_IRQ_HPP*/
