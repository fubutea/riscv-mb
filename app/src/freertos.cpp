#include <atomic>
#include <cstdint>
#include <limits>
#include <projdefs.h>
#include <source_location>

#include <osal/chrono.hpp>
#include <osal/irq.hpp>
#include <osal/log.hpp>

#include <drivers/axi_intc.hpp>
#include <drivers/axi_timer.hpp>
#include <drivers/axi_uart16550.hpp>

extern "C" {
#include <FreeRTOS.h>
#include <task.h>
#include <xparameters.h>
}

#include "system.hpp"

static std::atomic<uint32_t> was_systick_int;

int32_t systick_callback(void) {
    was_systick_int = 1;
    return 0;
}

auto terminate() -> void {
    for(;;) { }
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

auto print_snapshot(
    [[maybe_unused]] const trap_snapshot& snap,
    [[maybe_unused]] const std::source_location& s = std::source_location::current()) -> void {
    LOG_INFO("Trap in %s:\n\tMCAUSE: 0x%x\n\tMEPC: 0x%x\n\tMSTATUS: 0x%x\n",
             s.function_name(),
             snap.mcause,
             snap.mepc,
             snap.mstatus);
}

extern "C" {
void vPortSetupTimerInterrupt(void) {
    const drivers::axi_timer::settings s {
        .load_value_t0 = configCPU_CLOCK_HZ / configTICK_RATE_HZ,
        .clock_period  = osal::nanoseconds(osal::nano::den / configCPU_CLOCK_HZ),
        .irq_id_t0     = 0x0,
    };
    app::axi_tmr.register_cb(systick_callback);
    app::axi_tmr.init(s);

    app::interrupt_controller.get_map()->int_enable.write(std::numeric_limits<uint32_t>::max());
    app::interrupt_controller.register_isr(
        XPAR_FABRIC_AXI_TIMER_0_INTR, &drivers::axi_timer::isr, &app::axi_tmr);
    app::interrupt_controller.register_isr(
        XPAR_FABRIC_AXI_UART16550_0_INTR, &drivers::axi_uart16550::isr, &app::axi_uart);
    app::interrupt_controller.master_enable();
    app::interrupt_controller.hardware_interrupt_enable();
}

void vApplicationGetIdleTaskMemory(StaticTask_t** idle_task_tcb_buffer,
                                   StackType_t** idle_task_stack_buffer,
                                   StackType_t* idle_stask_stack_size) {
    static StaticTask_t idle_task_tcb;
    static StackType_t idle_task_stack[configMINIMAL_STACK_SIZE];
    *idle_task_tcb_buffer   = &idle_task_tcb;
    *idle_task_stack_buffer = idle_task_stack;
    *idle_stask_stack_size  = configMINIMAL_STACK_SIZE;
}

void vApplicationStackOverflowHook(TaskHandle_t task, char* task_name) {
    LOG_INFO("%p Stack-overflow %s\n", task, task_name);
    print_snapshot(capture_trap());
    terminate();
}

void freertos_risc_v_application_exception_handler() {
    taskDISABLE_INTERRUPTS();
    const trap_snapshot snap = capture_trap();
    print_snapshot(snap, std::source_location::current());
    terminate();
}

void freertos_risc_v_application_interrupt_handler() {
    const osal::irq_return irq_handled = app::interrupt_controller.isr();
    if(irq_handled == osal::irq_return::IRQ_SHOULD_YIELD) {
        portYIELD_FROM_ISR(pdTRUE);
    } else if(was_systick_int.exchange(0) != 0U) {
        if(xTaskIncrementTick()) {
            vTaskSwitchContext();
        }
    }
}
}
