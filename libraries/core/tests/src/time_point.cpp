#include <osal/chrono.hpp>

#include <doctest/doctest.h>

TEST_SUITE_BEGIN("time_point") {
    struct DummyClock {
        using duration = osal::milliseconds;
        using rep      = typename duration::rep;
        using period   = typename duration::period;
    };

    using tp_ms = osal::time_point<DummyClock, osal::milliseconds>;
    using tp_s  = osal::time_point<DummyClock, osal::seconds>;
    TEST_CASE("time_point arithmetic, comparisons, and cast") {

        constexpr tp_ms t0;
        CHECK(t0.time_since_epoch().count() == 0);
        CHECK(tp_ms::min().time_since_epoch() == osal::milliseconds::min());
        CHECK(tp_ms::max().time_since_epoch() == osal::milliseconds::max());

        constexpr tp_s t_sec {osal::seconds {4}};
        constexpr tp_ms t_milli {t_sec};

        SUBCASE("conversion") {
            CHECK(t_milli.time_since_epoch().count() == 4'000);
        }

        SUBCASE("arithmetic") {
            constexpr auto later   = t_sec + osal::milliseconds {500};
            constexpr auto earlier = osal::milliseconds {250} + t_sec;
            SUBCASE("operator+") {
                CHECK(std::is_same_v<decltype(later),
                                     const osal::time_point<DummyClock, osal::milliseconds>>);
                CHECK(later.time_since_epoch().count() == 4'500);
                CHECK(earlier.time_since_epoch().count() == 4'250);
            }

            SUBCASE("operator-") {
                constexpr auto delta = later - t_sec;
                CHECK(std::is_same_v<decltype(delta), const osal::milliseconds>);
                CHECK(delta.count() == 500);
            }

            SUBCASE("operator<=>") {
                CHECK(t_sec == tp_ms {osal::milliseconds {4'000}});
                CHECK(t_sec < later);
                CHECK(later > t_sec);
            }

            SUBCASE("time_point_cast") {
                constexpr auto cast_back = osal::time_point_cast<osal::seconds>(later);
                CHECK(cast_back.time_since_epoch().count() == 4);
            }

            SUBCASE("operator+=") {
                tp_ms mut {osal::milliseconds {1'000}};
                mut += osal::milliseconds {250};
                CHECK(mut.time_since_epoch().count() == 1'250);
            }
            SUBCASE("operator-=") {
                tp_ms mut {osal::milliseconds {1'000}};
                mut -= osal::milliseconds {500};
                CHECK(mut.time_since_epoch().count() == 500);
            }
        }
    }
}
