#include <cstdint>

#include "drivers/axi_gpio.hpp"

namespace drivers {

axi_gpio::axi_gpio(uintptr_t base_address) : map_(reinterpret_cast<register_map*>(base_address)) { }

auto axi_gpio::get_map() -> register_map* {
    return map_;
}

}    // namespace drivers
