#include "drivers/cadence_gem.hpp"

namespace drivers {

cadence_gem::cadence_gem(register_map* map) : _map(map) { }

auto cadence_gem::get_map() -> register_map {
    return map_;
}
}    // namespace drivers
