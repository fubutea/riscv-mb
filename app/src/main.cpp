#include <array>
#include <cstddef>
#include <cstdint>

#include "osal/types.hpp"
#include <osal/chrono.hpp>

#include <core/log.hpp>

#include "drivers/axi_uart16550.hpp"

extern "C" {
#include <FreeRTOS.h>
#include <FreeRTOSConfig.h>
#include <task.h>
#include <xparameters.h>
}
#include "system.hpp"

using namespace osal::literals;

static constexpr uint32_t STACK_DEPTH = configMINIMAL_STACK_SIZE * 2U;
using stack_space                     = std::array<StackType_t, STACK_DEPTH>;
static constexpr uint32_t TASK_COUNT  = 3U;
static std::array<StaticTask_t, TASK_COUNT> task_storage {};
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
    app::sysout_uart.init(
        drivers::uart_driver::settings {.uart_ref_clock = XPAR_MICROBLAZE_RISCV_TIMEBASE_FREQUENCY,
                                        .baudrate       = drivers::uart_driver::B115200});

    app::axi_uart.init(drivers::axi_uart16550::settings {
        .uart_ref_clock = XPAR_MICROBLAZE_RISCV_TIMEBASE_FREQUENCY,
        .baudrate       = drivers::axi_uart16550::baudrates::B115200,
        .int_id         = XPAR_FABRIC_AXI_UART16550_0_INTR});

    app::gpio_drv.get_map()->gpio_tri.write(0UL);
    core::sysout.set_io_device(app::sysout_uart);

    xTaskCreateStatic(test_func,
                      "test_func0",
                      STACK_DEPTH,
                      nullptr,
                      tskIDLE_PRIORITY + 1,
                      stack_storage[0].data(),
                      &task_storage[0]);
    xTaskCreateStatic(uart_tx,
                      "uart_test",
                      STACK_DEPTH,
                      nullptr,
                      tskIDLE_PRIORITY + 2,
                      stack_storage[1].data(),
                      &task_storage[1]);
    xTaskCreateStatic(uart_rx,
                      "uart_test",
                      STACK_DEPTH,
                      nullptr,
                      tskIDLE_PRIORITY + 3,
                      stack_storage[2].data(),
                      &task_storage[2]);

    core::sysout.log("[MAIN]: Task start scheduler.\n");
    vTaskStartScheduler();

    core::sysout.log("You should not be here. Insufficient Heap for FREERTOS.\n");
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
        core::io_operations::io_result res =
            app::axi_uart.read(read_buffer, osal::nanoseconds::max());
        app::sysout_uart.write(read_buffer);
        const drivers::axi_uart16550::statistics stats = app::axi_uart.get_statistics();
        core::sysout.log(
            "B_RD: %u\nSTAT: %u\nTX_INT: %u\nRX_INT: %u\nB_TX: %u\nB_RX: %u\nB_DRP: %u\n",
            res.bytes_transferred,
            static_cast<std::underlying_type_t<decltype(res.status)>>(res.status),
            stats.tx_interrupts,
            stats.rx_interrupts,
            stats.bytes_sent,
            stats.bytes_received,
            stats.bytes_dropped);
    }
    vTaskDelete(nullptr);
}

static void uart_tx(void*) {
    const tick_type delay = osal::duration_to_ticks(1_s);
    app::axi_uart.set_loopback(true);

    core::sysout.log("[Main]: Delay is %u ticks\n", delay);
    std::array<char, 53> range;
    std::iota(range.begin(), range.end(), 'A');
    range.back() = '\n';
    for(;;) {
        app::axi_uart.write(
            std::span<std::byte> {reinterpret_cast<std::byte*>(range.data()), range.size()},
            osal::nanoseconds::max());
        vTaskDelay(delay);
    }

    vTaskDelete(nullptr);
}
