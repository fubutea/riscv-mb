#include <drivers/axi_gpio.hpp>
#include <drivers/axi_intc.hpp>
#include <drivers/axi_timer.hpp>
#include <drivers/axi_uart16550.hpp>
#include <drivers/uart.hpp>

extern "C" {
#include <xparameters.h>
}

#include "system.hpp"

namespace app {
drivers::axi_timer axi_tmr {XPAR_AXI_TIMER_0_BASEADDR};

drivers::axi_intc interrupt_controller {XPAR_AXI_INTC_0_BASEADDR};

drivers::axi_gpio gpio_drv {XPAR_XGPIO_0_BASEADDR};

drivers::uart_driver sysout_uart {XPAR_UART1_BASEADDR};

drivers::axi_uart16550 axi_uart {XPAR_AXI_UART16550_0_BASEADDR};
}    // namespace app
