#ifndef DRIVERS_ZYNQ7000_UART_HPP
#define DRIVERS_ZYNQ7000_UART_HPP

#include <cstddef>
#include <cstdint>
#include <span>

#include <osal/io_operations.hpp>
#include <osal/register.hpp>

namespace drivers {

class uart_driver final : public osal::io_operations {
public:
    enum baudrates : uint32_t {
        B600    = 600,
        B9600   = 9'600,
        B28800  = 28'800,
        B115200 = 115'200,
        B230400 = 230'400,
        B460800 = 460'800,
        B921600 = 921'600
    };

    struct settings {
        uint32_t uart_ref_clock;
        baudrates baudrate;
    };

    struct XUARTPS_CR {
        uint32_t RX_RST   : 1;
        uint32_t TX_RST   : 1;
        uint32_t RX_EN    : 1;
        uint32_t RX_DIS   : 1;
        uint32_t TX_EN    : 1;
        uint32_t TX_DIS   : 1;
        uint32_t TORST    : 1;
        uint32_t STARTBRK : 1;
        uint32_t STOPBRK  : 1;
        uint32_t RES      : 23;
    };

    struct XUARTPS_MR {
        uint32_t CLKSEL : 1;
        uint32_t CHRL   : 2;
        uint32_t PAR    : 3;
        uint32_t NBSTOP : 2;
        uint32_t CHMODE : 2;
        uint32_t RES    : 22;
    };

    struct XUARTPS_IER {
        uint32_t RXOVR   : 1;
        uint32_t RXEMPTY : 1;
        uint32_t RXFULL  : 1;
        uint32_t TXEMPTY : 1;
        uint32_t TXFULL  : 1;
        uint32_t OVER    : 1;
        uint32_t FRAMING : 1;
        uint32_t PARITY  : 1;
        uint32_t TOUT    : 1;
        uint32_t DMS     : 1;
        uint32_t TTRIG   : 1;
        uint32_t TNFUL   : 1;
        uint32_t TOVR    : 1;
        uint32_t RES     : 18;
    };

    struct XUARTPS_IDR {
        uint32_t RXOVR   : 1;
        uint32_t RXEMPTY : 1;
        uint32_t RXFULL  : 1;
        uint32_t TXEMPTY : 1;
        uint32_t TXFULL  : 1;
        uint32_t OVER    : 1;
        uint32_t FRAMING : 1;
        uint32_t PARITY  : 1;
        uint32_t TOUT    : 1;
        uint32_t DMS     : 1;
        uint32_t TTRIG   : 1;
        uint32_t TNFUL   : 1;
        uint32_t TOVR    : 1;
        uint32_t RES     : 18;
    };

    struct XUARTPS_IMR {
        uint32_t RXOVR   : 1;
        uint32_t RXEMPTY : 1;
        uint32_t RXFULL  : 1;
        uint32_t TXEMPTY : 1;
        uint32_t TXFULL  : 1;
        uint32_t OVER    : 1;
        uint32_t FRAMING : 1;
        uint32_t PARITY  : 1;
        uint32_t TOUT    : 1;
        uint32_t DMS     : 1;
        uint32_t TTRIG   : 1;
        uint32_t TNFUL   : 1;
        uint32_t TOVR    : 1;
        uint32_t RES     : 18;
    };

    struct XUARTPS_ISR {
        uint32_t RXOVR   : 1;
        uint32_t RXEMPTY : 1;
        uint32_t RXFULL  : 1;
        uint32_t TXEMPTY : 1;
        uint32_t TXFULL  : 1;
        uint32_t OVER    : 1;
        uint32_t FRAMING : 1;
        uint32_t PARITY  : 1;
        uint32_t TOUT    : 1;
        uint32_t DMS     : 1;
        uint32_t TTRIG   : 1;
        uint32_t TNFUL   : 1;
        uint32_t TOVR    : 1;
        uint32_t RES     : 18;
    };

    struct XUARTPS_BAUDGEN {
        uint32_t CD  : 16;
        uint32_t RES : 16;
    };

    struct XUARTPS_RXTOUT {
        uint32_t RTO : 8;
        uint32_t RES : 24;
    };

    struct XUARTPS_RXWM {
        uint32_t RTRIG : 6;
        uint32_t RES   : 26;
    };

    struct XUARTPS_MODEMCR {
        uint32_t DTR   : 1;
        uint32_t RTS   : 1;
        uint32_t RES_0 : 3;
        uint32_t FCM   : 1;
        uint32_t RES_1 : 26;
    };

    struct XUARTPS_MODEMSR {
        uint32_t CTSX : 1;
        uint32_t DSRX : 1;
        uint32_t RIX  : 1;
        uint32_t DCDX : 1;
        uint32_t CTS  : 1;
        uint32_t DSR  : 1;
        uint32_t RI   : 1;
        uint32_t DCD  : 1;
        uint32_t FCMS : 1;
        uint32_t RES  : 23;
    };

    struct XUARTPS_SR {
        uint32_t RXOVR   : 1;
        uint32_t RXEMPTY : 1;
        uint32_t RXFULL  : 1;
        uint32_t TXEMPTY : 1;
        uint32_t TXFULL  : 1;
        uint32_t RES_0   : 5;
        uint32_t RACTIVE : 1;
        uint32_t TACTIVE : 1;
        uint32_t FLOWDEL : 1;
        uint32_t TTRIG   : 1;
        uint32_t TNFUL   : 1;
        uint32_t RES_1   : 17;
    };

    struct XUARTPS_FIFO {
        uint32_t FIFO : 8;
        uint32_t RES  : 24;
    };

    struct XUARTPS_BAUDRATE_DIV {
        uint32_t BDIV : 8;
        uint32_t RES  : 24;
    };

    struct XUARTPS_FLOW_DELAY {
        uint32_t FDEL : 6;
        uint32_t RES  : 26;
    };

    struct XUARTPS_FIFO_TRIGGER_LVL {
        uint32_t TTRIG : 6;
        uint32_t RES   : 26;
    };

    struct register_map {
        osal::device_register<XUARTPS_CR> control;
        osal::device_register<XUARTPS_MR> mode;
        osal::device_register<XUARTPS_IER> interrupt_enable;
        osal::device_register<XUARTPS_IDR> interrupt_disable;
        osal::device_register<XUARTPS_IMR> interrupt_mask;
        osal::device_register<XUARTPS_ISR> channel_interrupt_status;
        osal::device_register<XUARTPS_BAUDGEN> baudrate_generator;
        osal::device_register<XUARTPS_RXTOUT> receiver_timeout;
        osal::device_register<XUARTPS_RXWM> receiver_fifo_trigger_level;
        osal::device_register<XUARTPS_MODEMCR> modem_control;
        osal::device_register<XUARTPS_MODEMSR> modem_status;
        osal::device_register<XUARTPS_SR> channel_status;
        osal::device_register<XUARTPS_FIFO> transmit_and_receive_fifo;
        osal::device_register<XUARTPS_BAUDRATE_DIV> baudrate_divider;
        osal::device_register<XUARTPS_FLOW_DELAY> flow_control_delay;
        osal::device_register<XUARTPS_FIFO_TRIGGER_LVL> transmitter_fifo_trigger_level;
    };

    struct clock_divisor_settings {
        uint16_t clock_div;
        uint8_t baud_div;
    };

    explicit uart_driver(uintptr_t base_address);

    ~uart_driver() override = default;

    static auto find_clock_div_settings(uint32_t ref_clock, uint32_t baudrate)
        -> clock_divisor_settings;

    auto get_map() -> register_map*;

    auto init(const settings& s) -> void;

    auto write(std::span<const std::byte> data,
               osal::nanoseconds timeout = osal::nanoseconds::zero())
        -> osal::io_operations::io_result override;

    auto read(std::span<std::byte> buffer, osal::nanoseconds timeout = osal::nanoseconds::zero())
        -> osal::io_operations::io_result override;
private:
    register_map* const map_;
};

}    // namespace drivers

#endif /* DRIVERS_ZYNQ7000_UART_HPP */
