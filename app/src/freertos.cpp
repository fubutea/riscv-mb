#include <atomic>
#include <cstdint>
#include <limits>
#include <source_location>

#include "core/chrono.hpp"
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

drivers::axi_timer axi_tmr {
    reinterpret_cast<drivers::axi_timer::register_map*>(XPAR_AXI_TIMER_0_BASEADDR)};

drivers::axi_intc interrupt_controller {
    reinterpret_cast<drivers::axi_intc::register_map*>(XPAR_AXI_INTC_0_BASEADDR)};

static std::atomic<uint32_t> was_systick_int;

int32_t systick_callback(void) {
    was_systick_int = 1;
    return 0;
}

auto terminate() -> void {
    for(;;) { }
}

// Interrupt 0: Timer 0
// Interrupt 1: UART 1
// Interrupt 2: QSPI
// Interrupt 3: ENET 0
// Interrupt 4: ENET 0 WAKE
void vPortSetupTimerInterrupt(void) {
    const drivers::axi_timer::settings s {
        .load_value_t0 = configCPU_CLOCK_HZ / configTICK_RATE_HZ,
        .clock_period  = core::nanoseconds(core::nano::den / configCPU_CLOCK_HZ),
        .irq_id_t0     = 0x0,
    };
    axi_tmr.register_cb(systick_callback);
    axi_tmr.init(s);

    interrupt_controller.get_map()->int_enable.write(std::numeric_limits<uint32_t>::max());
    interrupt_controller.register_isr(0x0, &drivers::axi_timer::isr, &axi_tmr);
    interrupt_controller.master_enable();
    interrupt_controller.hardware_interrupt_enable();
}

struct trap_snapshot {
    uint32_t mcause {};
    uint32_t mepc {};
    uint32_t mstatus {};
};

volatile trap_snapshot last_trap {};

auto capture_trap() noexcept -> trap_snapshot {
    trap_snapshot snap {};
    __asm__ volatile("csrr %0, mcause;\n"
                     "csrr %1, mepc;\n"
                     "csrr %2, mstatus;\n"
                     : "=r"(snap.mcause), "=r"(snap.mepc), "=r"(snap.mstatus)
                     :
                     :);
    last_trap.mcause  = snap.mcause;
    last_trap.mepc    = snap.mepc;
    last_trap.mstatus = snap.mstatus;
    return snap;
}

auto print_snapshot(const trap_snapshot& snap, const std::source_location& s) {
    core::sysout.log("Trap in %s:\n\tMCAUSE: 0x%x\n\tMEPC: 0x%x\n\tMSTATUS: 0x%x\n",
                     s.function_name(),
                     snap.mcause,
                     snap.mepc,
                     snap.mstatus);
}

void vApplicationMallocFailedHook(void) {
    taskDISABLE_INTERRUPTS();
    const trap_snapshot snap = capture_trap();
    print_snapshot(snap, std::source_location::current());
    terminate();
}

void freertos_risc_v_application_exception_handler() {
    taskDISABLE_INTERRUPTS();
    const trap_snapshot snap = capture_trap();
    print_snapshot(snap, std::source_location::current());
    terminate();
}

void freertos_risc_v_application_interrupt_handler() {
    [[maybe_unused]] const core::irq_return irq_handled = interrupt_controller.isr();
    if(was_systick_int.exchange(0) != 0U) {
        if(xTaskIncrementTick()) {
            vTaskSwitchContext();
        }
    }
}

#ifdef __cplusplus
}
#endif
