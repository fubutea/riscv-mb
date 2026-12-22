#ifndef APP_SYSTEM_HPP
#define APP_SYSTEM_HPP

#include <drivers/axi_gpio.hpp>
#include <drivers/axi_intc.hpp>
#include <drivers/axi_timer.hpp>
#include <drivers/axi_uart16550.hpp>
#include <drivers/uart.hpp>

namespace app {
extern drivers::axi_timer axi_tmr;
extern drivers::axi_intc interrupt_controller;
extern drivers::axi_gpio gpio_drv;
extern drivers::uart_driver sysout_uart;
extern drivers::axi_uart16550 axi_uart;
}    // namespace app
#endif
