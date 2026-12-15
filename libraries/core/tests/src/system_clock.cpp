#include <type_traits>

#include <core/chrono.hpp>

#include <doctest/doctest.h>
#include <fakeit.hpp>

TEST_SUITE("system_clock") {
    struct clock_guard {
        ~clock_guard() {
            core::system_clock::reset();
        }
    };

    TEST_CASE("core::system_clock member types and traits") {
        static_assert(std::is_same_v<core::system_clock::duration, core::nanoseconds>);
        static_assert(std::is_same_v<core::system_clock::rep, int64_t>);
        static_assert(std::is_same_v<core::system_clock::period, core::nano>);
        static_assert(std::is_same_v<core::system_clock::time_point,
                                     core::time_point<core::system_clock, core::nanoseconds>>);
        static_assert(!core::system_clock::is_steady);
        CHECK_FALSE(core::system_clock::is_steady);
    }

    TEST_CASE("core::system_clock returns epoch zero when no time_source is set") {
        clock_guard guard;
        core::system_clock::reset();

        const auto t = core::system_clock::now();
        CHECK(t.time_since_epoch().count() == 0);
        CHECK(t.time_since_epoch() == core::nanoseconds::zero());
    }

    TEST_CASE("now() with time_source") {
        using namespace core::literals;
        clock_guard guard;

        fakeit::Mock<core::time_source> time_source_mock;
        core::system_clock::set_time_source(time_source_mock.get());

        fakeit::When(Method(time_source_mock, now))
            .Return(core::nanoseconds(0), core::nanoseconds(2'500), core::nanoseconds(500));

        CHECK(core::system_clock::now().time_since_epoch() == 0_ns);

        CHECK(core::system_clock::now().time_since_epoch() == 2'500_ns);

        CHECK(core::system_clock::now().time_since_epoch() == 500_ns);
    }

    TEST_CASE("now() with reset") {
        using namespace core::literals;
        clock_guard guard;
        fakeit::Mock<core::time_source> time_source_mock;
        core::system_clock::set_time_source(time_source_mock.get());
        fakeit::When(Method(time_source_mock, now)).Return(core::nanoseconds(10'000));

        CHECK(core::system_clock::now().time_since_epoch() == 10'000_ns);

        core::system_clock::reset();
        CHECK(core::system_clock::now().time_since_epoch() == core::nanoseconds::zero());
    }

    TEST_CASE("arithmetic") {
        using namespace core::literals;
        clock_guard guard;

        fakeit::Mock<core::time_source> time_source_mock;
        core::system_clock::set_time_source(time_source_mock.get());
        fakeit::When(Method(time_source_mock, now))
            .Return(core::nanoseconds(0), core::milliseconds(500));

        const auto t1 = core::system_clock::now();
        const auto t2 = core::system_clock::now();

        CHECK(t1 < t2);
        CHECK(t2 > t1);
        CHECK((t2 - t1) == 500_ms);
        CHECK((t1 + 500_ms) == t2);
        CHECK((500_ms + t1) == t2);
    }
}
