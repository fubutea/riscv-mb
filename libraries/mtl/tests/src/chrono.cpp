#include <ratio>

#include "mtl/private/chrono/is_clock.hpp"
#include <mtl/chrono.hpp>

#include <doctest/doctest.h>

TEST_SUITE_BEGIN("chrono");

static_assert(mtl::chrono::is_ratio_v<std::ratio<1, 2>>);
static_assert(!mtl::chrono::is_ratio_v<int>);

TEST_CASE("Test") { }

TEST_SUITE_END();
