#include "drivers/axi_gpio.hpp"

namespace drivers {

axi_gpio::axi_gpio(register_map* const map) : map_(map) { }

auto axi_gpio::get_map() -> register_map* {
    return map_;
}

}    // namespace drivers
