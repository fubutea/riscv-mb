#ifndef DRIVERS_AXI_INTC_HPP
#define DRIVERS_AXI_INTC_HPP

#include <array>
#include <cstddef>
#include <cstdint>

#include <core/irq.hpp>
#include <core/register.hpp>

namespace drivers {

class axi_intc {
public:
#pragma pack(push, 1)

    struct ISR {
        uint32_t int_00 : 1;
        uint32_t int_01 : 1;
        uint32_t int_02 : 1;
        uint32_t int_03 : 1;
        uint32_t int_04 : 1;
        uint32_t int_05 : 1;
        uint32_t int_06 : 1;
        uint32_t int_07 : 1;
        uint32_t int_08 : 1;
        uint32_t int_09 : 1;
        uint32_t int_10 : 1;
        uint32_t int_11 : 1;
        uint32_t int_12 : 1;
        uint32_t int_13 : 1;
        uint32_t int_14 : 1;
        uint32_t int_15 : 1;
        uint32_t int_16 : 1;
        uint32_t int_17 : 1;
        uint32_t int_18 : 1;
        uint32_t int_19 : 1;
        uint32_t int_20 : 1;
        uint32_t int_21 : 1;
        uint32_t int_22 : 1;
        uint32_t int_23 : 1;
        uint32_t int_24 : 1;
        uint32_t int_25 : 1;
        uint32_t int_26 : 1;
        uint32_t int_27 : 1;
        uint32_t int_28 : 1;
        uint32_t int_29 : 1;
        uint32_t int_30 : 1;
        uint32_t int_31 : 1;
    };

    struct IPR {
        uint32_t int_00 : 1;
        uint32_t int_01 : 1;
        uint32_t int_02 : 1;
        uint32_t int_03 : 1;
        uint32_t int_04 : 1;
        uint32_t int_05 : 1;
        uint32_t int_06 : 1;
        uint32_t int_07 : 1;
        uint32_t int_08 : 1;
        uint32_t int_09 : 1;
        uint32_t int_10 : 1;
        uint32_t int_11 : 1;
        uint32_t int_12 : 1;
        uint32_t int_13 : 1;
        uint32_t int_14 : 1;
        uint32_t int_15 : 1;
        uint32_t int_16 : 1;
        uint32_t int_17 : 1;
        uint32_t int_18 : 1;
        uint32_t int_19 : 1;
        uint32_t int_20 : 1;
        uint32_t int_21 : 1;
        uint32_t int_22 : 1;
        uint32_t int_23 : 1;
        uint32_t int_24 : 1;
        uint32_t int_25 : 1;
        uint32_t int_26 : 1;
        uint32_t int_27 : 1;
        uint32_t int_28 : 1;
        uint32_t int_29 : 1;
        uint32_t int_30 : 1;
        uint32_t int_31 : 1;
    };

    struct IER {
        uint32_t int_00 : 1;
        uint32_t int_01 : 1;
        uint32_t int_02 : 1;
        uint32_t int_03 : 1;
        uint32_t int_04 : 1;
        uint32_t int_05 : 1;
        uint32_t int_06 : 1;
        uint32_t int_07 : 1;
        uint32_t int_08 : 1;
        uint32_t int_09 : 1;
        uint32_t int_10 : 1;
        uint32_t int_11 : 1;
        uint32_t int_12 : 1;
        uint32_t int_13 : 1;
        uint32_t int_14 : 1;
        uint32_t int_15 : 1;
        uint32_t int_16 : 1;
        uint32_t int_17 : 1;
        uint32_t int_18 : 1;
        uint32_t int_19 : 1;
        uint32_t int_20 : 1;
        uint32_t int_21 : 1;
        uint32_t int_22 : 1;
        uint32_t int_23 : 1;
        uint32_t int_24 : 1;
        uint32_t int_25 : 1;
        uint32_t int_26 : 1;
        uint32_t int_27 : 1;
        uint32_t int_28 : 1;
        uint32_t int_29 : 1;
        uint32_t int_30 : 1;
        uint32_t int_31 : 1;
    };

    struct IAR {
        uint32_t int_00 : 1;
        uint32_t int_01 : 1;
        uint32_t int_02 : 1;
        uint32_t int_03 : 1;
        uint32_t int_04 : 1;
        uint32_t int_05 : 1;
        uint32_t int_06 : 1;
        uint32_t int_07 : 1;
        uint32_t int_08 : 1;
        uint32_t int_09 : 1;
        uint32_t int_10 : 1;
        uint32_t int_11 : 1;
        uint32_t int_12 : 1;
        uint32_t int_13 : 1;
        uint32_t int_14 : 1;
        uint32_t int_15 : 1;
        uint32_t int_16 : 1;
        uint32_t int_17 : 1;
        uint32_t int_18 : 1;
        uint32_t int_19 : 1;
        uint32_t int_20 : 1;
        uint32_t int_21 : 1;
        uint32_t int_22 : 1;
        uint32_t int_23 : 1;
        uint32_t int_24 : 1;
        uint32_t int_25 : 1;
        uint32_t int_26 : 1;
        uint32_t int_27 : 1;
        uint32_t int_28 : 1;
        uint32_t int_29 : 1;
        uint32_t int_30 : 1;
        uint32_t int_31 : 1;
    };

    struct SIE {
        uint32_t int_00 : 1;
        uint32_t int_01 : 1;
        uint32_t int_02 : 1;
        uint32_t int_03 : 1;
        uint32_t int_04 : 1;
        uint32_t int_05 : 1;
        uint32_t int_06 : 1;
        uint32_t int_07 : 1;
        uint32_t int_08 : 1;
        uint32_t int_09 : 1;
        uint32_t int_10 : 1;
        uint32_t int_11 : 1;
        uint32_t int_12 : 1;
        uint32_t int_13 : 1;
        uint32_t int_14 : 1;
        uint32_t int_15 : 1;
        uint32_t int_16 : 1;
        uint32_t int_17 : 1;
        uint32_t int_18 : 1;
        uint32_t int_19 : 1;
        uint32_t int_20 : 1;
        uint32_t int_21 : 1;
        uint32_t int_22 : 1;
        uint32_t int_23 : 1;
        uint32_t int_24 : 1;
        uint32_t int_25 : 1;
        uint32_t int_26 : 1;
        uint32_t int_27 : 1;
        uint32_t int_28 : 1;
        uint32_t int_29 : 1;
        uint32_t int_30 : 1;
        uint32_t int_31 : 1;
    };

    struct CIE {
        uint32_t int_00 : 1;
        uint32_t int_01 : 1;
        uint32_t int_02 : 1;
        uint32_t int_03 : 1;
        uint32_t int_04 : 1;
        uint32_t int_05 : 1;
        uint32_t int_06 : 1;
        uint32_t int_07 : 1;
        uint32_t int_08 : 1;
        uint32_t int_09 : 1;
        uint32_t int_10 : 1;
        uint32_t int_11 : 1;
        uint32_t int_12 : 1;
        uint32_t int_13 : 1;
        uint32_t int_14 : 1;
        uint32_t int_15 : 1;
        uint32_t int_16 : 1;
        uint32_t int_17 : 1;
        uint32_t int_18 : 1;
        uint32_t int_19 : 1;
        uint32_t int_20 : 1;
        uint32_t int_21 : 1;
        uint32_t int_22 : 1;
        uint32_t int_23 : 1;
        uint32_t int_24 : 1;
        uint32_t int_25 : 1;
        uint32_t int_26 : 1;
        uint32_t int_27 : 1;
        uint32_t int_28 : 1;
        uint32_t int_29 : 1;
        uint32_t int_30 : 1;
        uint32_t int_31 : 1;
    };

    struct IVR {
        uint32_t RES : 32;
    };

    struct MER {
        uint32_t ME  : 1;
        uint32_t HIE : 1;
        uint32_t RES : 30;
    };

    struct IMR {
        uint32_t int_00 : 1;
        uint32_t int_01 : 1;
        uint32_t int_02 : 1;
        uint32_t int_03 : 1;
        uint32_t int_04 : 1;
        uint32_t int_05 : 1;
        uint32_t int_06 : 1;
        uint32_t int_07 : 1;
        uint32_t int_08 : 1;
        uint32_t int_09 : 1;
        uint32_t int_10 : 1;
        uint32_t int_11 : 1;
        uint32_t int_12 : 1;
        uint32_t int_13 : 1;
        uint32_t int_14 : 1;
        uint32_t int_15 : 1;
        uint32_t int_16 : 1;
        uint32_t int_17 : 1;
        uint32_t int_18 : 1;
        uint32_t int_19 : 1;
        uint32_t int_20 : 1;
        uint32_t int_21 : 1;
        uint32_t int_22 : 1;
        uint32_t int_23 : 1;
        uint32_t int_24 : 1;
        uint32_t int_25 : 1;
        uint32_t int_26 : 1;
        uint32_t int_27 : 1;
        uint32_t int_28 : 1;
        uint32_t int_29 : 1;
        uint32_t int_30 : 1;
        uint32_t int_31 : 1;
    };

    struct ILR {
        uint32_t RES : 32;
    };

    struct register_map {
        core::device_register<uint32_t, ISR> int_status;
        core::device_register<uint32_t, IPR> int_pending;
        core::device_register<uint32_t, IER> int_enable;
        core::device_register<uint32_t, IAR> int_acknowledge;
        core::device_register<uint32_t, SIE> set_int_enables;
        core::device_register<uint32_t, CIE> clear_int_enables;
        core::device_register<uint32_t, IVR> int_vector;
        core::device_register<uint32_t, MER> master_enable;
        core::device_register<uint32_t, IMR> int_mode;
        core::device_register<uint32_t, ILR> int_level;
    };

#pragma pack(pop)

    explicit axi_intc(register_map* const map);

    auto get_map() -> register_map*;

    auto master_enable() -> int;
    auto hardware_interrupt_enable() -> int;

    auto register_isr(size_t irq_id, core::interrupt_service_routine isr_func, void* ctx) -> int;

    auto isr() -> core::irq_return;
private:
    struct isr_pair {
        size_t irq_id;
        core::interrupt_service_routine isr;
        void* ctx;
    };

    static constexpr size_t max_interrupt_ids_ = 32U;

    auto acknowledge_interrupt(size_t irq_id) -> int;

    auto enable_interrupt(size_t irq_id) -> int;

    register_map* const map_                               = nullptr;
    size_t irq_handler_count                               = {};
    std::array<isr_pair, max_interrupt_ids_> irq_handlers_ = {};
};
}    // namespace drivers

#endif
