#ifndef DRIVERS_AXI_UART16550_HPP
#define DRIVERS_AXI_UART16550_HPP

#include <cstdint>

#include <osal/io_operations.hpp>
#include <osal/irq.hpp>
#include <osal/mutex.hpp>
#include <osal/queue.hpp>
#include <osal/register.hpp>

#include <sys/types.h>

namespace drivers {

class axi_uart16550 : public osal::io_operations {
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

    struct statistics {
        size_t tx_interrupts;
        size_t rx_interrupts;
        size_t bytes_sent;
        size_t bytes_received;
        size_t bytes_dropped;
    };

#pragma pack(push, 1)

    /*! \brief Character buffer register.
     *
     *  Representation for the receiver / transmit buffer register.
     */
    struct CBR {
        //! Holds the last received character or the character that is to be transmitted next.
        uint32_t data     : 8;
        uint32_t reserved : 24;
    };

    /*! \brief Transmitter holding register.
     *
     *  The register contains the character to be transmitted next.
     */
    struct THR {
        uint32_t thr      : 8;    //!< Holds the character to be transmitted next.
        uint32_t reserved : 24;
    };

    /*! \brief Interrupt enable register.
     *
     *  Controls which interrupts to enable.
     */
    struct IER {
        uint32_t erbfi    : 1;    //!< Received data available.
        uint32_t etbei    : 1;    //!< Transmitter holding empty.
        uint32_t elsi     : 1;    //!< Receiver line status.
        uint32_t edssi    : 1;    //!< Modem status.
        uint32_t reserved : 28;
    };

    /*! \brief Describes the interrupt types of the IP-core.
     */
    enum class interrupt_type {
        modem_status              = 0b000,
        transmitter_holding_empty = 0b001,
        received_data_available   = 0b010,
        receiver_line_status      = 0b011,
        character_timeout         = 0b110,
    };

    /*! \brief Interrupt identification register.
     *
     *  Contains the priority interrupt identification.
     */
    struct IIR {
        uint32_t intpend    : 1;    //!< '0' if interrupt is pending.
        uint32_t intid      : 3;    //!< See \ref INTID.
        uint32_t reserved   : 2;    //!< Always '00'
        uint32_t fifoen     : 2;    //!< Always zero if not in fifo mode.
        uint32_t reserved_1 : 24;
    };

    /*! \brief Lists the available word lengths.
     */
    enum class word_length {
        char_5bits = 0b00,    //!< 5 bits/character.
        char_6bits = 0b01,    //!< 6 bits/character.
        char_7bits = 0b10,    //!< 7 bits/character.
        char_8bits = 0b11,    //!< 8 bits/character.
    };

    /*! \brief Lists the levels in the fifo at which an interrupt can be triggered.
     */
    enum class rcvr_fifo_trigger_lvl {
        bytes_1  = 0b00,    //!< Trigger for every byte.
        bytes_4  = 0b01,    //!< Trigger at 4-bytes.
        bytes_8  = 0b10,    //!< Trigger at 8 bytes.
        bytes_16 = 0b11     //!< Trigger at 16 bytes.
    };

    struct FCR {
        uint32_t fifoen                : 1;    //!< Fifo enable.
        uint32_t rcvr_fifo_rst         : 1;    //!< Receiver fifo reset.
        uint32_t xmit_fifo_rst         : 1;    //!< Transmitter fifo reset.
        uint32_t dma_mode_select       : 1;    //!< DMA mode select. '0' Mode 0, '1' Mode 1.
        uint32_t reserved              : 2;
        uint32_t rcvr_fifo_trigger_lvl : 2;    //!< Trigger level for receiver fifo.
        uint32_t reserved_2            : 24;
    };

    struct LCR {
        uint32_t wls          : 2;    //!< Word length select.
        uint32_t stb          : 1;    //!< Number of stop bits.
        uint32_t pen          : 1;    //!< Parity enable.
        uint32_t eps          : 1;    //!< Even parity select.
        uint32_t stick_parity : 1;    //!< Stick parity(?).
        uint32_t set_break    : 1;    //!< Sets SOUT to '0' and causes break condition.
        uint32_t dlab         : 1;    //!< Divisor latch access bit.
        uint32_t reserved     : 24;
    };

    struct MCR {
        uint32_t dtr      : 1;    //!< Data terminal ready.
        uint32_t rts      : 1;    //!< Request to send.
        uint32_t out1     : 1;    //!< user output 1.
        uint32_t out2     : 1;    //!< user output 2.
        uint32_t loop     : 1;    //!< loopback
        uint32_t reserved : 27;
    };

    struct LSR {
        uint32_t dr            : 1;    //!< Data ready.
        uint32_t oe            : 1;    //!< Overrun error.
        uint32_t pe            : 1;    //!< Parity error.
        uint32_t fe            : 1;    //!< Framing error.
        uint32_t bi            : 1;    //!< Break interrupt.
        uint32_t thre          : 1;    //!< Transmitter holding register empty.
        uint32_t temt          : 1;    //!< Transmitter empty.
        uint32_t rcvr_fifo_err : 1;    //!< Error in receiver fifo.
        uint32_t reserved      : 24;
    };

    struct MSR {
        uint32_t dcts     : 1;    //!< Delta clear to send.
        uint32_t ddsr     : 1;    //!< Delta data set ready.
        uint32_t teri     : 1;    //!< Trailing edge ring indicator.
        uint32_t ddcd     : 1;    //!< Delta data carrier detect.
        uint32_t cts      : 1;    //!< Clear to send.
        uint32_t dsr      : 1;    //!< Data set ready.
        uint32_t ri       : 1;    //!< Ring indicator.
        uint32_t dcd      : 1;    //!< Data carrier detect.
        uint32_t reserved : 24;
    };

    /*! \brief Scratch register.
     *
     *  The scratch register can be used to hold user data.
     */
    struct SCR {
        uint32_t scratch  : 8;    //!< Holds data temporarily.
        uint32_t reserved : 24;
    };

    /*! \brief Divisor latch register.
     */
    struct DLL {
        uint32_t dll      : 8;    // Divisor latch.
        uint32_t reserved : 24;
    };

#pragma pack(pop)

    /*! \brief Shows the memory mapped register structure of the IP Core.
     */
    struct register_map {
        osal::device_register<CBR> cbr;    //!< Buffer register for sending / receiving.
        osal::device_register<IER> ier;    //!< Interrupt enable register.
        osal::device_register<IIR> iir;    //!< Interrupt identification register.
        osal::device_register<LCR> lcr;    //!< Line control register.
        osal::device_register<MCR> mcr;    //!< Modem control register.
        osal::device_register<LSR> lsr;    //!< Line status register.
        osal::device_register<MSR> msr;    //!< Modem status register.
        osal::device_register<SCR> scr;    //!< Scratch register.
    };

    /*! \brief Shows the alternativ memory mapped register structure of the IP Core.
     *
     *  This register map is valid if Bit 7 of the line control register is enable.
     */
    struct register_map_alternative {
        osal::device_register<DLL> dll;    //!< Divisor latch register (LSB).
        osal::device_register<DLL> dlm;    //!< Divisor latch register (MSB).
        osal::device_register<FCR> fcr;    //!< Interrupt identification register.
        osal::device_register<LCR> lcr;    //!< Line control register.
        osal::device_register<MCR> mcr;    //!< Modem control register.
        osal::device_register<LSR> lsr;    //!< Line status register.
        osal::device_register<MSR> msr;    //!< Modem status register.
        osal::device_register<SCR> scr;    //!< Scratch register.
    };

    static_assert(sizeof(register_map) == sizeof(register_map_alternative),
                  "Register maps must be of equal size");

    /*! \brief The settings with which to initialize the driver.
     */
    struct settings {
        uint32_t uart_ref_clock;    //!< AXI clock frequency to derive UART clock from.
        baudrates baudrate;         //!< Target baudrate to use.
        int int_id;                 //!< The assigned interrupt ID.
    };

    /*! \brief The interrupt service routine.
     *
     *  \param[in]  id          The interrupt ID.
     *  \param[in]  user_data   Optional pointer to user data.
     *  \return                 Returns the interrupt handling status.
     */
    static auto isr(int id, void*) -> osal::irq_return;

    /*! \brief Constructs the object.
     *
     *  \param[in]  address The memory address of the ip-core's register.
     */
    explicit axi_uart16550(uintptr_t address);

    ~axi_uart16550() override = default;

    auto get_statistics() const -> const statistics&;

    /*! \brief Initializes the IP-core with the given settings.
     *
     *  \param[in]  s   The settings to use.
     *
     *  \ņote   The IP core will be reset before applying the settings.
     */
    auto init(const settings& s) -> bool;

    auto write(std::span<const std::byte> data,
               osal::nanoseconds timeout = osal::nanoseconds::zero())
        -> osal::io_operations::io_result override;

    auto read(std::span<std::byte> buffer, osal::nanoseconds timeout = osal::nanoseconds::zero())
        -> osal::io_operations::io_result override;

    auto set_loopback(bool enable) -> void;
private:
    //!< Offset that must be added onto the base address of the memory mapped registers.
    static constexpr size_t REGISTER_MAP_OFFSET = 0x1000;
    //!< Max Numbers of entries in FIFO.
    static constexpr size_t MAX_FIFO_ENTRIES = 16;

    auto disable_tx_interrupt() -> void;

    auto enable_tx_interrupt() -> void;

    /*! \brief Handles the given interrupt type.
     *
     *  \param[in]  type    The interrupt type to handle.
     */
    auto handle_interrupt() -> osal::irq_return;

    /*! \brief Resets the IP-core.
     */
    auto reset() -> void;

    /*! \brief Sets the baudrate according to the stored settings.
     */
    auto set_baudrate() -> void;

    auto write_burst(std::span<const std::byte> range) -> osal::io_operations::io_result;

    register_map* map_;    //!< Pointer to the memory mapped registers.
    settings settings_ {};
    osal::mutex mutex_ {};
    osal::queue<std::byte, MAX_FIFO_ENTRIES * 2U> rx_queue_ {};
    statistics stats_;
    TaskHandle_t task_handle_ {};
};
}    // namespace drivers
#endif
