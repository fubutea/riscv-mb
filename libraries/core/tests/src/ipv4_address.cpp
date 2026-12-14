#include <array>
#include <cstdint>
#include <string_view>

#include <core/ipv4.hpp>

#include <doctest/doctest.h>

namespace anon {

constexpr bool all_invalid_ipv4_rejected() noexcept {
    constexpr std::array<std::string_view, 12> bad_inputs = {
        "",                   // empty
        "192.168.1",          // too few octets
        "192.168.1.1.1",      // too many octets
        "192.168..1",         // empty octet
        ".192.168.1.1",       // leading dot
        "192.168.1.1.",       // trailing dot
        "256.0.0.1",          // octet greater than 255
        "192.168.1.1234",     // more than 3 digits in octet
        "192.168.-1.1",       // negative sign / non-digit
        "192.168.1.a",        // non-digit character
        "192.168.1.1 ",       // trailing space
        "1234567890123456"    // longer than 15 characters
    };

    for(std::string_view sv: bad_inputs) {
        if(core::try_parse_ipv4_address(sv).is_valid) {
            return false;
        }
    }
    return true;
}

}    // namespace anon

TEST_SUITE("ipv4_address") {
    TEST_CASE("constexpr valid parsing and LSB-first order") {
        using namespace core::literals;

        // With LSB at octets()[0], "192.168.1.42" -> {42, 1, 168, 192}
        constexpr auto lit = "192.168.1.42"_ipv4;
        static_assert(lit.octets() == std::array<uint8_t, 4> {42, 1, 168, 192});

        constexpr auto min_res = core::try_parse_ipv4_address("0.0.0.0");
        /*
        static_assert(min_res.is_valid);
        static_assert(min_res.value.octets() == std::array<uint8_t, 4> {0, 0, 0, 0});
        */
        constexpr auto max_res = core::try_parse_ipv4_address("255.255.255.255");
        /*
        static_assert(max_res.is_valid);
        static_assert(max_res.value.octets() == std::array<uint8_t, 4> {255, 255, 255, 255});
        */
        CHECK(lit.octets() == std::array<uint8_t, 4> {42, 1, 168, 192});
        CHECK(min_res.is_valid);
        CHECK(max_res.is_valid);
    }

    TEST_CASE("constexpr invalid inputs are rejected") {
        static_assert(anon::all_invalid_ipv4_rejected());
        CHECK(anon::all_invalid_ipv4_rejected());
    }

    TEST_CASE("runtime parsing and equality") {
        const auto parsed = core::try_parse_ipv4_address("10.20.30.40");
        CHECK(parsed.is_valid);
        CHECK(parsed.value.octets() == std::array<uint8_t, 4> {40, 30, 20, 10});
        CHECK(parsed.value == core::ipv4_address {{40, 30, 20, 10}});

        const auto invalid = core::try_parse_ipv4_address("999.1.1.1");
        CHECK_FALSE(invalid.is_valid);
    }
}
