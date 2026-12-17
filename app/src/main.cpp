#include <array>
#include <cstdint>

#include <core/chrono.hpp>
#include <core/log.hpp>
#include <core/stopwatch.hpp>

#include <drivers/axi_gpio.hpp>
#include <drivers/axi_timer.hpp>
#include <drivers/uart.hpp>

#ifdef __cplusplus
extern "C" {
#endif
#include <FreeRTOS.h>
#include <task.h>
#include <xparameters.h>

#ifdef __cplusplus
}
#endif

extern drivers::axi_timer axi_tmr;

drivers::axi_gpio gpio_drv {
    reinterpret_cast<drivers::axi_gpio::register_map*>(XPAR_XGPIO_0_BASEADDR)};
drivers::uart_driver uart_drv {
    reinterpret_cast<drivers::uart_driver::register_map*>(XPAR_UART1_BASEADDR)};

#ifdef __cplusplus
extern "C" {
#endif

static void test_func(void*);

#ifdef __cplusplus
}
#endif

auto main() -> void {
    core::system_clock::set_time_source(axi_tmr);
    uart_drv.init(
        drivers::uart_driver::settings {.uart_ref_clock = XPAR_MICROBLAZE_RISCV_TIMEBASE_FREQUENCY,
                                        .baudrate       = drivers::uart_driver::B115200});
    gpio_drv.get_map()->gpio_tri.write(0UL);
    core::sysout.set_io_device(uart_drv);

    std::array<uint32_t, 4U> led_periods {0x0000'00fa, 0x0001'00fa, 0x0002'00fa, 0x0003'00fa};

    core::sysout.log("[MAIN]: Create task test_func_1.\n");
    xTaskCreate(test_func,
                "test_func_1",
                configMINIMAL_STACK_SIZE * 2U,
                &led_periods[0],
                tskIDLE_PRIORITY + 1,
                NULL);

    core::sysout.log("[MAIN]: Create task test_func_2.\n");
    xTaskCreate(test_func,
                "test_func_2",
                configMINIMAL_STACK_SIZE * 2U,
                &led_periods[1],
                tskIDLE_PRIORITY + 1,
                NULL);

    core::sysout.log("[MAIN]: Create task test_func_3.\n");
    xTaskCreate(test_func,
                "test_func_3",
                configMINIMAL_STACK_SIZE * 2U,
                &led_periods[2],
                tskIDLE_PRIORITY + 1,
                NULL);

    core::sysout.log("[MAIN]: Create task test_func_4.\n");
    xTaskCreate(test_func,
                "test_func_4",
                configMINIMAL_STACK_SIZE * 2U,
                &led_periods[3],
                tskIDLE_PRIORITY + 1,
                NULL);

    core::sysout.log("[MAIN]: Task start scheduler.\n");
    vTaskStartScheduler();

    core::sysout.log("You should not be here. Insufficient Heap for FREERTOS.\n");
}

static void test_func(void* data) {
    const uint32_t led      = ((*reinterpret_cast<uint32_t*>(data)) & 0xFFFF'0000) >> 16;
    const uint32_t period   = ((*reinterpret_cast<uint32_t*>(data)) & 0xFFFF);
    const uint32_t led_mask = 1 << led;
    const TickType_t delay  = period / portTICK_PERIOD_MS;

    core::stopwatch sw {};
    for(;;) {
        sw.start();
        uint32_t reg      = gpio_drv.get_map()->gpio_data.read();
        uint32_t led_bit  = (reg & led_mask) >> led;
        reg              &= ~led_mask;
        reg              |= ((~led_bit) & 0x1) << led;

        gpio_drv.get_map()->gpio_data.write(reg);
        vTaskDelay(delay);
        core::nanoseconds dur = sw.lap();
        core::sysout.log(
            "[%lld ns / %lld ms]: LED%u: %lld ns\n",
            core::system_clock::now().time_since_epoch().count(),
            core::duration_cast<core::milliseconds>(core::system_clock::now().time_since_epoch())
                .count(),
            led,
            dur.count());
    }
    vTaskDelete(nullptr);
}
