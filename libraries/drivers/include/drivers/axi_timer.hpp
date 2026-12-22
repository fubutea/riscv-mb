#ifndef DRIVERS_AXI_TIMER_HPP
#define DRIVERS_AXI_TIMER_HPP

#include <cstdint>

#include <osal/chrono.hpp>
#include <osal/irq.hpp>
#include <osal/register.hpp>

namespace drivers {

using axi_timer_tick_cb = int32_t (*)();

class axi_timer final : public osal::time_source {
public:
    enum class timer { t0, t1 };

#pragma pack(push, 1)

    struct TCSR0 {
        uint32_t MDT0  : 1;
        uint32_t UDT0  : 1;
        uint32_t GENT0 : 1;
        uint32_t CAPT0 : 1;
        uint32_t ARHT0 : 1;
        uint32_t LOAD0 : 1;
        uint32_t ENIT0 : 1;
        uint32_t ENT0  : 1;
        uint32_t T0INT : 1;
        uint32_t PWMA0 : 1;
        uint32_t ENALL : 1;
        uint32_t CASC  : 1;
        uint32_t RES   : 20;
    };

    struct TCSR1 {
        uint32_t MDT1  : 1;
        uint32_t UDT1  : 1;
        uint32_t GENT1 : 1;
        uint32_t CAPT1 : 1;
        uint32_t ARHT1 : 1;
        uint32_t LOAD1 : 1;
        uint32_t ENIT1 : 1;
        uint32_t ENT1  : 1;
        uint32_t T1INT : 1;
        uint32_t PWMA0 : 1;
        uint32_t ENALL : 1;
        uint32_t RES   : 21;
    };

    struct register_map {
        osal::device_register<TCSR0> tcsr0;      //! Timer 0 control and status register
        osal::device_register<uint32_t> tlr0;    //! Timer 0 load register
        osal::device_register<uint32_t> tcr0;    //! Timer 0 counter register
        uint64_t res_0;                          //! Reserved
        osal::device_register<TCSR1> tcsr1;      //! Timer 1 control and status register
        osal::device_register<uint32_t> tlr1;    //! Timer 1 load register
        osal::device_register<uint32_t> tcr1;    //! Timer 1 counter register
        uint32_t res_1;                          //! Reserved
    };

#pragma pack(pop)

    struct settings {
        uint32_t load_value_t0;            //! The value to load the timer with.
        osal::nanoseconds clock_period;    //! The period of one increment of the timer.
        int irq_id_t0;                     // T The timer's interrupt ID.
    };

    explicit axi_timer(uintptr_t base_address);

    ~axi_timer() override = default;

    static auto isr(int, void*) -> osal::irq_return;

    auto get_map() -> register_map*;

    auto get_map() const -> const register_map*;

    auto get_ticks() const -> uint64_t;

    auto init(const settings& s) -> void;

    auto now() const noexcept -> osal::nanoseconds override;

    auto register_cb(axi_timer_tick_cb cb) -> void;
private:
    auto acknowledge_interrupt() -> void;

    register_map* const map_            = {};
    settings settings_                  = {};
    axi_timer_tick_cb cb_               = {};
    mutable volatile uint32_t overflows = {};
};

}    // namespace drivers

#endif
