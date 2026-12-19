#include <array>
#include <cstdint>

#include <osal/chrono.hpp>

#include <core/log.hpp>
#include <core/stopwatch.hpp>

#include <drivers/axi_gpio.hpp>
#include <drivers/axi_timer.hpp>
#include <drivers/uart.hpp>

extern "C" {
#include <FreeRTOS.h>
#include <FreeRTOSConfig.h>
#include <task.h>
#include <xparameters.h>
}

static constexpr uint32_t STACK_DEPTH = configMINIMAL_STACK_SIZE * 2U;
using stack_space                     = std::array<StackType_t, STACK_DEPTH>;
static constexpr uint32_t TASK_COUNT  = 2U;
static std::array<StaticTask_t, TASK_COUNT> task_storage {};
static std::array<stack_space, TASK_COUNT> stack_storage {};

static std::array<uint32_t, 4U> LED_PERIODS {0x0000'00fa, 0x0001'00fa, 0x0002'00fa, 0x0003'00fa};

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
    osal::system_clock::set_time_source(axi_tmr);
    uart_drv.init(
        drivers::uart_driver::settings {.uart_ref_clock = XPAR_MICROBLAZE_RISCV_TIMEBASE_FREQUENCY,
                                        .baudrate       = drivers::uart_driver::B115200});
    gpio_drv.get_map()->gpio_tri.write(0UL);
    core::sysout.set_io_device(uart_drv);

    core::sysout.log("[MAIN]: Creating tasks.\n");
    TaskHandle_t handle = xTaskCreateStatic(test_func,
                                            "test_func0",
                                            STACK_DEPTH,
                                            &LED_PERIODS[0],
                                            tskIDLE_PRIORITY + 1,
                                            stack_storage[0].data(),
                                            &task_storage[0]);
    if(handle == nullptr) {
        core::sysout.log("Failed to create task 1\n");
    }

    handle = xTaskCreateStatic(test_func,
                               "test_func1",
                               STACK_DEPTH,
                               &LED_PERIODS[1],
                               tskIDLE_PRIORITY + 1,
                               stack_storage[1].data(),
                               &task_storage[1]);
    if(handle == nullptr) {
        core::sysout.log("Failed to create task 1\n");
    }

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
        osal::nanoseconds dur = sw.lap();
        core::sysout.log(
            "[%lld ns / %lld ms]: LED%u: %lld ns\n",
            osal::system_clock::now().time_since_epoch().count(),
            osal::duration_cast<osal::milliseconds>(osal::system_clock::now().time_since_epoch())
                .count(),
            led,
            dur.count());
    }
    vTaskDelete(nullptr);
}
