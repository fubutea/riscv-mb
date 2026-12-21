#include <osal/chrono.hpp>

#include <doctest/doctest.h>

TEST_SUITE("duration") {
    TEST_CASE("construction") {
        constexpr osal::duration<int> d_default;
        CHECK(d_default.count() == 0);

        constexpr osal::seconds s {5};
        constexpr osal::seconds s_copy {s};
        CHECK(s.count() == 5);
        CHECK(s_copy.count() == 5);

        osal::seconds s_assigned;
        s_assigned = s;
        CHECK(s_assigned.count() == 5);

        CHECK(osal::seconds::zero().count() == 0);
        CHECK(osal::seconds::min().count() == std::numeric_limits<int64_t>::min());
        CHECK(osal::seconds::max().count() == std::numeric_limits<int64_t>::max());

        // Implicit lossless period conversion (seconds -> milliseconds)
        constexpr osal::milliseconds ms_from_s {s};
        CHECK(ms_from_s.count() == 5'000);

        // Implicit conversion to floating-point representation
        constexpr osal::duration<double, osal::milli> fp_ms {osal::milliseconds {250}};
        CHECK(fp_ms.count() == doctest::Approx(250.0));

        // Lossy conversions should not be implicitly convertible
        CHECK_FALSE(std::is_convertible_v<osal::milliseconds, osal::seconds>);
        CHECK_FALSE(std::is_convertible_v<osal::duration<double>, osal::seconds>);
        CHECK_FALSE(std::is_constructible_v<osal::duration<int>, double>);
    }
    TEST_CASE("duration_cast") {
        constexpr osal::milliseconds ms {2'750};
        constexpr auto whole_s = osal::duration_cast<osal::seconds>(ms);
        CHECK(whole_s.count() == 2);

        constexpr osal::seconds s {3};
        constexpr auto exact_us = osal::duration_cast<osal::microseconds>(s);
        CHECK(exact_us.count() == 3'000'000);
    }
    TEST_CASE("arithmetic") {
        // Non-unit numerator and denominator scaling (e.g., 3/2 s -> 1500 ms)
        using three_halves_s = osal::duration<int, std::ratio<3, 2>>;
        constexpr three_halves_s d_3_2 {1};
        constexpr auto as_ms = osal::duration_cast<osal::milliseconds>(d_3_2);
        CHECK(as_ms.count() == 1'500);

        constexpr osal::seconds s {2};
        constexpr osal::milliseconds ms {500};

        SUBCASE("operator+") {
            constexpr auto sum = s + ms;
            CHECK(std::is_same_v<decltype(sum), const osal::milliseconds>);
            CHECK(sum.count() == 2'500);
        }
        SUBCASE("operator-") {
            constexpr auto diff = s - ms;
            CHECK(diff.count() == 1'500);

            constexpr auto neg = -s;
            CHECK(neg.count() == -2);
        }
        SUBCASE("operator*") {
            CHECK((s * 3).count() == 6);
            CHECK((3 * s).count() == 6);
        }
        SUBCASE("operator/") {
            CHECK((ms / 2).count() == 250);
            CHECK((s / ms) == 4);
        }
        SUBCASE("operator%") {
            CHECK((ms % osal::milliseconds {300}).count() == 200);
        }

        SUBCASE("conversion") {
            CHECK(osal::seconds {1} == osal::milliseconds {1'000});
            CHECK(osal::milliseconds {900} < osal::seconds {1});
            CHECK(osal::seconds {2} > osal::milliseconds {1'500});
        }

        SUBCASE("operator++") {
            osal::milliseconds acc {100};
            ++acc;
            CHECK(acc.count() == 101);
            const auto post = acc++;
            CHECK(post.count() == 101);
            CHECK(acc.count() == 102);
        }

        SUBCASE("operator+=") {
            osal::milliseconds acc {100};
            acc += osal::milliseconds {48};
            CHECK(acc.count() == 148);
        }
        SUBCASE("operator-=") {
            osal::milliseconds acc {100};
            acc -= osal::milliseconds {50};
            CHECK(acc.count() == 50);
        }
        SUBCASE("operator*=") {
            osal::milliseconds acc {100};
            acc *= 2;
            CHECK(acc.count() == 200);
        }
        SUBCASE("operator/=") {
            osal::milliseconds acc {100};
            acc /= 4;
            CHECK(acc.count() == 25);
        }
        SUBCASE("operator%=") {
            osal::milliseconds acc {100};
            acc %= 30;
            CHECK(acc.count() == 10);
        }
    }
    TEST_CASE("literals") {
        using namespace osal::literals;

        constexpr auto d_ns = 42_ns;
        constexpr auto d_us = 15_us;
        constexpr auto d_ms = 250_ms;
        constexpr auto d_s  = 3_s;

        CHECK(std::is_same_v<decltype(d_ns), const osal::nanoseconds>);
        CHECK(std::is_same_v<decltype(d_us), const osal::microseconds>);
        CHECK(std::is_same_v<decltype(d_ms), const osal::milliseconds>);
        CHECK(std::is_same_v<decltype(d_s), const osal::seconds>);

        CHECK(d_ns.count() == 42);
        CHECK(d_us.count() == 15);
        CHECK(d_ms.count() == 250);
        CHECK(d_s.count() == 3);

        constexpr auto fp_ms = 1.5_ms;
        CHECK(std::is_same_v<decltype(fp_ms), const osal::duration<long double, osal::milli>>);
        CHECK(fp_ms.count() == doctest::Approx(1.5L));
    }
}
