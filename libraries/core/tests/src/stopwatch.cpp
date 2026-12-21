#include <osal/chrono.hpp>

#include <core/stopwatch.hpp>

#include <doctest/doctest.h>
#include <fakeit.hpp>

using namespace osal::literals;

TEST_SUITE("stopwatch") {
    struct clock_guard {
        ~clock_guard() {
            osal::system_clock::reset();
        }
    };

    TEST_CASE("constructor") {
        clock_guard guard;

        fakeit::Mock<osal::time_source> time_source_mock;
        osal::system_clock::set_time_source(time_source_mock.get());
        fakeit::When(Method(time_source_mock, now)).AlwaysReturn(osal::nanoseconds(0));

        SUBCASE("default") {
            core::stopwatch sw {};
            CHECK(!sw.is_running());
        }
        SUBCASE("immediate start") {
            core::stopwatch sw {true};
            CHECK(sw.is_running());
            core::stopwatch sw1 {false};
            CHECK(!sw1.is_running());
        }
    }

    TEST_CASE("start/stop") {
        clock_guard guard;

        fakeit::Mock<osal::time_source> time_source_mock;
        osal::system_clock::set_time_source(time_source_mock.get());
        fakeit::When(Method(time_source_mock, now)).AlwaysReturn(osal::nanoseconds(0));

        core::stopwatch<osal::system_clock> sw;
        CHECK(!sw.is_running());
        sw.stop();
        CHECK(!sw.is_running());
        sw.start();
        CHECK(sw.is_running());
        sw.stop();
        CHECK(!sw.is_running());
    }
    TEST_CASE("reset") {
        clock_guard guard;

        fakeit::Mock<osal::time_source> time_source_mock;
        osal::system_clock::set_time_source(time_source_mock.get());
        fakeit::When(Method(time_source_mock, now)).AlwaysReturn(osal::nanoseconds(2'500));

        core::stopwatch<osal::system_clock> sw {true};
        SUBCASE("norestart") {
            sw.reset();
            CHECK(!sw.is_running());
            CHECK(sw.elapsed() == osal::system_clock::duration::zero());
        }
        SUBCASE("restart") {
            sw.reset(true);
            CHECK(sw.is_running());
            CHECK(sw.elapsed() == osal::system_clock::duration::zero());
        }
    }

    TEST_CASE("lap") {
        clock_guard guard;

        fakeit::Mock<osal::time_source> time_source_mock;
        osal::system_clock::set_time_source(time_source_mock.get());
        fakeit::When(Method(time_source_mock, now))
            .Return(osal::nanoseconds(0),
                    osal::nanoseconds(2'500),
                    osal::nanoseconds(7'500),
                    osal::nanoseconds(8'500),
                    osal::nanoseconds(9'500));

        core::stopwatch<osal::system_clock> sw {true};

        CHECK(sw.lap() == osal::nanoseconds(2'500));
        CHECK(sw.lap() == osal::nanoseconds(1'000));
    }
}
