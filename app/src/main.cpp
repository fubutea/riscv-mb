#include <array>
#include <cstddef>
#include <cstdint>
#include <tuple>

#include <osal/chrono.hpp>
#include <osal/log.hpp>
#include <osal/types.hpp>

#include <drivers/axi_uart16550.hpp>

extern "C" {
#include <FreeRTOS.h>
#include <FreeRTOSConfig.h>
#include <task.h>
#include <xparameters.h>
}
#include "system.hpp"

using namespace osal::literals;

//! Stack depth in u32 words.
static constexpr uint32_t STACK_DEPTH = configMINIMAL_STACK_SIZE * 2U;
//! Alias for a stack array in words.
using stack_space = std::array<StackType_t, STACK_DEPTH>;
//! The number of tasks in the application.
static constexpr uint32_t TASK_COUNT = 3U;
//! The storage for the tasks, i.e. TCBs.
static std::array<StaticTask_t, TASK_COUNT> task_storage {};
//! The stackspace for the tasks.
static std::array<stack_space, TASK_COUNT> stack_storage {};

#ifdef __cplusplus
extern "C" {
#endif

static void uart_rx(void*);
static void uart_tx(void*);
static void test_func(void*);

#ifdef __cplusplus
}
#endif

auto main() -> void {
    osal::system_clock::set_time_source(app::axi_tmr);
    osal::sysout.set_io_device(app::sysout_uart);
    app::sysout_uart.init(
        drivers::uart_driver::settings {.uart_ref_clock = XPAR_MICROBLAZE_RISCV_TIMEBASE_FREQUENCY,
                                        .baudrate       = drivers::uart_driver::B115200});

    app::axi_uart.init(drivers::axi_uart16550::settings {
        .uart_ref_clock = XPAR_MICROBLAZE_RISCV_TIMEBASE_FREQUENCY,
        .baudrate       = drivers::axi_uart16550::baudrates::B115200,
        .int_id         = XPAR_FABRIC_AXI_UART16550_0_INTR});

    app::gpio_drv.get_map()->gpio_tri.write(0UL);
    LOG_INFO("Registering tasks\n");
    xTaskCreateStatic(test_func,
                      "f1",
                      STACK_DEPTH,
                      nullptr,
                      tskIDLE_PRIORITY + 1,
                      stack_storage[0].data(),
                      &task_storage[0]);
    xTaskCreateStatic(uart_tx,
                      "f2",
                      STACK_DEPTH,
                      nullptr,
                      tskIDLE_PRIORITY + 2,
                      stack_storage[1].data(),
                      &task_storage[1]);
    xTaskCreateStatic(uart_rx,
                      "f3",
                      STACK_DEPTH,
                      nullptr,
                      tskIDLE_PRIORITY + 3,
                      stack_storage[2].data(),
                      &task_storage[2]);

    LOG_INFO("Scheduler start\n");
    vTaskStartScheduler();
}

static void test_func(void*) {
    const TickType_t delay = osal::duration_to_ticks(500_ms);
    for(;;) {
        for(uint8_t led = 0; led < 4; ++led) {
            const uint32_t led_mask  = 1 << led;
            uint32_t reg             = app::gpio_drv.get_map()->gpio_data.read();
            uint32_t led_bit         = (reg & led_mask) >> led;
            reg                     &= ~led_mask;
            reg                     |= ((~led_bit) & 0x1) << led;

            app::gpio_drv.get_map()->gpio_data.write(reg);
        }
        vTaskDelay(delay);
    }
    vTaskDelete(nullptr);
}

static void uart_rx(void*) {
    for(;;) {
        std::array<std::byte, 53> read_buffer {};
        std::ignore = app::axi_uart.read(read_buffer, osal::nanoseconds::max());
    }
    vTaskDelete(nullptr);
}

static void uart_tx(void*) {
    const tick_type delay = osal::duration_to_ticks(1_s);
    app::axi_uart.set_loopback(true);

    std::array<char, 53> range;
    std::iota(range.begin(), range.end(), 'A');
    range.back() = '\n';
    for(;;) {
        LOG_INFO("Sending msg\n");
        app::axi_uart.write(
            std::span<std::byte> {reinterpret_cast<std::byte*>(range.data()), range.size()},
            osal::nanoseconds::max());
        vTaskDelay(delay);
    }

    vTaskDelete(nullptr);
}
