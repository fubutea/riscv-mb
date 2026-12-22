#ifndef DRIVERS_AXI_GPIO_HPP
#define DRIVERS_AXI_GPIO_HPP

#include <cstdint>

#include <osal/register.hpp>

namespace drivers {

class axi_gpio {
public:
#pragma pack(push, 1)

    struct GPIO_DATA {
        uint32_t data;
    };

    static_assert(sizeof(GPIO_DATA) == sizeof(uint32_t));

    struct GPIO_TRI {
        uint32_t data;
    };

    static_assert(sizeof(GPIO_TRI) == sizeof(uint32_t));

    struct GIER {
        uint32_t reserved : 31;
        //! master enable for the device interrupt output to the system interrupt controller.
        uint32_t global_interrupt_enable : 1;
    };

    static_assert(sizeof(GIER) == sizeof(uint32_t));

    struct IP_IER {
        uint32_t interrupt_enable_ch1 : 1;
        uint32_t interrupt_enable_ch2 : 1;
        uint32_t reserved             : 30;
    };

    static_assert(sizeof(IP_IER) == sizeof(uint32_t));

    struct IP_ISR {
        uint32_t interrupt_status_ch1 : 1;
        uint32_t interrupt_status_ch2 : 1;
        uint32_t reserved             : 30;
    };

    static_assert(sizeof(IP_ISR) == sizeof(uint32_t));

    struct register_map {
        osal::device_register<GPIO_DATA> gpio_data;
        osal::device_register<GPIO_TRI> gpio_tri;
        osal::device_register<GPIO_DATA> gpio2_data;
        osal::device_register<GPIO_TRI> gpio2_tri;
        uint32_t reserved[67];
        osal::device_register<GIER> gier;
        osal::device_register<IP_ISR> ip_sr;
        uint32_t reserved_2;
        osal::device_register<IP_IER> ip_ier;
    };

#pragma pack(pop)

    explicit axi_gpio(uintptr_t base_address);
    ~axi_gpio() = default;

    auto get_map() -> register_map*;
private:
    register_map* map_;
};

}    // namespace drivers

#endif
