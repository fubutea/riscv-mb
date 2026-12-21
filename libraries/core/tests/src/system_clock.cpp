#include <type_traits>

#include <osal/chrono.hpp>

#include <doctest/doctest.h>
#include <fakeit.hpp>

TEST_SUITE("system_clock") {
    struct clock_guard {
        ~clock_guard() {
            osal::system_clock::reset();
        }
    };

    TEST_CASE("osal::system_clock member types and traits") {
        static_assert(std::is_same_v<osal::system_clock::duration, osal::nanoseconds>);
        static_assert(std::is_same_v<osal::system_clock::rep, int64_t>);
        static_assert(std::is_same_v<osal::system_clock::period, osal::nano>);
        static_assert(std::is_same_v<osal::system_clock::time_point,
                                     osal::time_point<osal::system_clock, osal::nanoseconds>>);
        static_assert(osal::system_clock::is_steady);
        CHECK(osal::system_clock::is_steady);
    }

    TEST_CASE("osal::system_clock returns epoch zero when no time_source is set") {
        clock_guard guard;
        osal::system_clock::reset();

        const auto t = osal::system_clock::now();
        CHECK(t.time_since_epoch().count() == 0);
        CHECK(t.time_since_epoch() == osal::nanoseconds::zero());
    }

    TEST_CASE("now() with time_source") {
        using namespace osal::literals;
        clock_guard guard;

        fakeit::Mock<osal::time_source> time_source_mock;
        osal::system_clock::set_time_source(time_source_mock.get());

        fakeit::When(Method(time_source_mock, now))
            .Return(osal::nanoseconds(0), osal::nanoseconds(2'500), osal::nanoseconds(500));

        CHECK(osal::system_clock::now().time_since_epoch() == 0_ns);

        CHECK(osal::system_clock::now().time_since_epoch() == 2'500_ns);

        CHECK(osal::system_clock::now().time_since_epoch() == 500_ns);
    }

    TEST_CASE("now() with reset") {
        using namespace osal::literals;
        clock_guard guard;
        fakeit::Mock<osal::time_source> time_source_mock;
        osal::system_clock::set_time_source(time_source_mock.get());
        fakeit::When(Method(time_source_mock, now)).Return(osal::nanoseconds(10'000));

        CHECK(osal::system_clock::now().time_since_epoch() == 10'000_ns);

        osal::system_clock::reset();
        CHECK(osal::system_clock::now().time_since_epoch() == osal::nanoseconds::zero());
    }

    TEST_CASE("arithmetic") {
        using namespace osal::literals;
        clock_guard guard;

        fakeit::Mock<osal::time_source> time_source_mock;
        osal::system_clock::set_time_source(time_source_mock.get());
        fakeit::When(Method(time_source_mock, now))
            .Return(osal::nanoseconds(0), osal::milliseconds(500));

        const auto t1 = osal::system_clock::now();
        const auto t2 = osal::system_clock::now();

        CHECK(t1 < t2);
        CHECK(t2 > t1);
        CHECK((t2 - t1) == 500_ms);
        CHECK((t1 + 500_ms) == t2);
        CHECK((500_ms + t1) == t2);
    }
}
