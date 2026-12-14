#ifndef DRIVERS_AXI_TIMER_HPP
#define DRIVERS_AXI_TIMER_HPP

#include <cstdint>

#include <core/irq.hpp>
#include <core/register.hpp>

namespace drivers {

using axi_timer_tick_cb = int32_t (*)();

class axi_timer final {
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

    struct TLR {
        uint32_t TLR : 32;
    };

    struct TCR {
        uint32_t TCR : 32;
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
        core::device_register<uint32_t, TCSR0> tcsr0;    //! Timer 0 control and status register
        core::device_register<uint32_t, TLR> tlr0;       //! Timer 0 load register
        core::device_register<uint32_t, TCR> tcr0;       //! Timer 0 counter register
        uint64_t res_0;                                  //! Reserved
        core::device_register<uint32_t, TCSR1> tcsr1;    //! Timer 1 control and status register
        core::device_register<uint32_t, TLR> tlr1;       //! Timer 1 load register
        core::device_register<uint32_t, TCR> tcr1;       //! Timer 1 counter register
        uint32_t res_1;                                  //! Reserved
    };

#pragma pack(pop)

    struct settings {
        uint32_t load_value_t0;
        int irq_id_t0;
    };

    explicit axi_timer(register_map* const map);

    static auto isr(int, void*) -> core::irq_return;

    auto get_map() -> register_map*;

    auto get_ticks() -> uint64_t;

    auto init(const settings& s) -> void;

    auto register_cb(axi_timer_tick_cb cb) -> void;
private:
    auto acknowledge_interrupt() -> void;

    register_map* const map_    = {};
    axi_timer_tick_cb cb_       = {};
    settings settings_          = {};
    volatile uint32_t overflows = {};
};

}    // namespace drivers

#endif
