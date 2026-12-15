#include <core/chrono.hpp>

#include <doctest/doctest.h>

TEST_SUITE("duration") {
    TEST_CASE("construction") {
        constexpr core::duration<int> d_default;
        CHECK(d_default.count() == 0);

        constexpr core::seconds s {5};
        constexpr core::seconds s_copy {s};
        CHECK(s.count() == 5);
        CHECK(s_copy.count() == 5);

        core::seconds s_assigned;
        s_assigned = s;
        CHECK(s_assigned.count() == 5);

        CHECK(core::seconds::zero().count() == 0);
        CHECK(core::seconds::min().count() == std::numeric_limits<int64_t>::min());
        CHECK(core::seconds::max().count() == std::numeric_limits<int64_t>::max());

        // Implicit lossless period conversion (seconds -> milliseconds)
        constexpr core::milliseconds ms_from_s {s};
        CHECK(ms_from_s.count() == 5'000);

        // Implicit conversion to floating-point representation
        constexpr core::duration<double, core::milli> fp_ms {core::milliseconds {250}};
        CHECK(fp_ms.count() == doctest::Approx(250.0));

        // Lossy conversions should not be implicitly convertible
        CHECK_FALSE(std::is_convertible_v<core::milliseconds, core::seconds>);
        CHECK_FALSE(std::is_convertible_v<core::duration<double>, core::seconds>);
        CHECK_FALSE(std::is_constructible_v<core::duration<int>, double>);
    }
    TEST_CASE("duration_cast") {
        constexpr core::milliseconds ms {2'750};
        constexpr auto whole_s = core::duration_cast<core::seconds>(ms);
        CHECK(whole_s.count() == 2);

        constexpr core::seconds s {3};
        constexpr auto exact_us = core::duration_cast<core::microseconds>(s);
        CHECK(exact_us.count() == 3'000'000);
    }
    TEST_CASE("arithmetic") {
        // Non-unit numerator and denominator scaling (e.g., 3/2 s -> 1500 ms)
        using three_halves_s = core::duration<int, std::ratio<3, 2>>;
        constexpr three_halves_s d_3_2 {1};
        constexpr auto as_ms = core::duration_cast<core::milliseconds>(d_3_2);
        CHECK(as_ms.count() == 1'500);

        constexpr core::seconds s {2};
        constexpr core::milliseconds ms {500};

        SUBCASE("operator+") {
            constexpr auto sum = s + ms;
            CHECK(std::is_same_v<decltype(sum), const core::milliseconds>);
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
            CHECK((ms % core::milliseconds {300}).count() == 200);
        }

        SUBCASE("conversion") {
            CHECK(core::seconds {1} == core::milliseconds {1'000});
            CHECK(core::milliseconds {900} < core::seconds {1});
            CHECK(core::seconds {2} > core::milliseconds {1'500});
        }

        SUBCASE("operator++") {
            core::milliseconds acc {100};
            ++acc;
            CHECK(acc.count() == 101);
            const auto post = acc++;
            CHECK(post.count() == 101);
            CHECK(acc.count() == 102);
        }

        SUBCASE("operator+=") {
            core::milliseconds acc {100};
            acc += core::milliseconds {48};
            CHECK(acc.count() == 148);
        }
        SUBCASE("operator-=") {
            core::milliseconds acc {100};
            acc -= core::milliseconds {50};
            CHECK(acc.count() == 50);
        }
        SUBCASE("operator*=") {
            core::milliseconds acc {100};
            acc *= 2;
            CHECK(acc.count() == 200);
        }
        SUBCASE("operator/=") {
            core::milliseconds acc {100};
            acc /= 4;
            CHECK(acc.count() == 25);
        }
        SUBCASE("operator%=") {
            core::milliseconds acc {100};
            acc %= 30;
            CHECK(acc.count() == 10);
        }
    }
    TEST_CASE("literals") {
        using namespace core::literals;

        constexpr auto d_ns = 42_ns;
        constexpr auto d_us = 15_us;
        constexpr auto d_ms = 250_ms;
        constexpr auto d_s  = 3_s;

        CHECK(std::is_same_v<decltype(d_ns), const core::nanoseconds>);
        CHECK(std::is_same_v<decltype(d_us), const core::microseconds>);
        CHECK(std::is_same_v<decltype(d_ms), const core::milliseconds>);
        CHECK(std::is_same_v<decltype(d_s), const core::seconds>);

        CHECK(d_ns.count() == 42);
        CHECK(d_us.count() == 15);
        CHECK(d_ms.count() == 250);
        CHECK(d_s.count() == 3);

        constexpr auto fp_ms = 1.5_ms;
        CHECK(std::is_same_v<decltype(fp_ms), const core::duration<long double, core::milli>>);
        CHECK(fp_ms.count() == doctest::Approx(1.5L));
    }
}
