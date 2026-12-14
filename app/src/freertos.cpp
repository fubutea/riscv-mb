#include <atomic>
#include <cstdint>
#include <limits>

#include <core/irq.hpp>
#include <core/log.hpp>

#include <drivers/axi_intc.hpp>
#include <drivers/axi_timer.hpp>

#ifdef __cplusplus
extern "C" {
#endif
#include <FreeRTOS.h>
#include <task.h>
#include <xparameters.h>

std::atomic<uint32_t> was_systick_int;

drivers::axi_timer axi_tmr {
    reinterpret_cast<drivers::axi_timer::register_map*>(XPAR_AXI_TIMER_0_BASEADDR)};

drivers::axi_intc interrupt_controller {
    reinterpret_cast<drivers::axi_intc::register_map*>(XPAR_AXI_INTC_0_BASEADDR)};

void vApplicationMallocFailedHook(void) {
    taskDISABLE_INTERRUPTS();
    uint32_t mie     = {};
    uint32_t mepc    = {};
    uint32_t mstatus = {};
    __asm__ volatile("csrr %0, mcause;\n"
                     "csrr %1, mepc;\n"
                     "csrr %2, mstatus;\n"
                     : "=r"(mie), "=r"(mepc), "=r"(mstatus)
                     : /* input operands*/
                     : /*clobbered register*/
    );
    core::sysout.log(
        "HOOK: Malloc failed. \n\tMIE: 0x%x\n\tMEPC: 0x%x\n\tMSTATUS: 0x%x\n", mie, mepc, mstatus);
}

int32_t systick_callback(void) {
    was_systick_int = 1;
    return 0;
}

// Interrupt 0: Timer 0
// Interrupt 1: UART 1
// Interrupt 2: QSPI
// Interrupt 3: ENET 0
// Interrupt 4: ENET 0 WAKE
void vPortSetupTimerInterrupt(void) {
    const drivers::axi_timer::settings s {.load_value_t0 = 50'000, .irq_id_t0 = 0x0};
    axi_tmr.register_cb(systick_callback);
    axi_tmr.init(s);

    interrupt_controller.get_map()->int_enable.write(std::numeric_limits<uint32_t>::max());
    interrupt_controller.register_isr(0x0, &drivers::axi_timer::isr, &axi_tmr);
    interrupt_controller.master_enable();
    interrupt_controller.hardware_interrupt_enable();
}

void freertos_risc_v_application_exception_handler() {
    uint32_t mie     = {};
    uint32_t mepc    = {};
    uint32_t mstatus = {};
    __asm__ volatile("csrr %0, mcause;\n"
                     "csrr %1, mepc;\n"
                     "csrr %2, mstatus;\n"
                     : "=r"(mie), "=r"(mepc), "=r"(mstatus)
                     : /* input operands*/
                     : /*clobbered register*/
    );
    core::sysout.log(
        "EXCEPTION:\n\tMIE: 0x%x\n\tMEPC: 0x%x\n\tMSTATUS: 0x%x\n", mie, mepc, mstatus);
}

void freertos_risc_v_application_interrupt_handler() {
    uint32_t mie     = {};
    uint32_t mepc    = {};
    uint32_t mstatus = {};
    __asm__ volatile("csrr %0, mcause;\n"
                     "csrr %1, mepc;\n"
                     "csrr %2, mstatus;\n"
                     : "=r"(mie), "=r"(mepc), "=r"(mstatus)
                     : /* input operands*/
                     : /*clobbered register*/
    );
    [[maybe_unused]] const core::irq_return irq_handled = interrupt_controller.isr();
    if(was_systick_int) {
        if(xTaskIncrementTick()) {
            was_systick_int = 0;
            vTaskSwitchContext();
        }
    }
}

#ifdef __cplusplus
}
#endif
