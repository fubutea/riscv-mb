#ifndef OSAL_IRQ_HPP
#define OSAL_IRQ_HPP

#include <cstdint>

namespace osal {

/*! \brief Provides the IRQ handling status for interrupt service routines.
 */
enum class irq_return : uint32_t {
    IRQ_NONE,           //!< Interrupt was not from this device or was not handled.
    IRQ_HANDLED,        //!< Interrupt was handled by this device.
    IRQ_SHOULD_YIELD    //!< The interrupt was handled and the scheduler should be called again.
};

//! Type alias for interrupt service routines.
using interrupt_service_routine = irq_return (*)(int, void*);

}    // namespace osal

#endif
