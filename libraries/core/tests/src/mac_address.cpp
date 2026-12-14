#include <array>
#include <cstdint>
#include <string_view>

#include <core/mac.hpp>

#include <doctest/doctest.h>

namespace anon {

constexpr bool all_invalid_macs_rejected() noexcept {
    constexpr std::array<std::string_view, 13> bad_inputs = {
        "",                        // empty
        "00:1A:2B:3C:4D",          // too short (5 octets)
        "00:1A:2B:3C:4D:5E:6F",    // too long (7 octets)
        "00-1A-2B-3C-4D-5E",       // hyphen separator instead of ':'
        "00:1A:2B:3C:4D:5",        // truncated last nibble
        "0:1A:2B:3C:4D:5E",        // single-digit octet
        "00::2B:3C:4D:5E",         // missing octet / double separator
        ":00:1A:2B:3C:4D:5E",      // leading separator
        "00:1A:2B:3C:4D:5E:",      // trailing separator
        "00:1G:2B:3C:4D:5E",       // invalid hex digit 'G'
        "00:1A:2B:3C:4D:5E ",      // trailing space
        " 00:1A:2B:3C:4D:5E",      // leading space
        "not-a-mac-address!"       // arbitrary non-MAC string
    };

    for(std::string_view sv: bad_inputs) {
        if(core::try_parse_mac_address(sv).is_valid) {
            return false;
        }
    }
    return true;
}

TEST_SUITE("mac_address") {
    TEST_CASE("constexpr valid parsing and case handling") {
        using namespace core::literals;

        constexpr auto mac_lit = "00:1A:2B:3C:4D:5E"_mac;
        static_assert(
            mac_lit.octets() == std::array<uint8_t, 6> {0x00, 0x1A, 0x2B, 0x3C, 0x4D, 0x5E});
        constexpr auto lower = core::try_parse_mac_address("aa:bb:cc:dd:ee:ff");
        /*
        static_assert(lower.is_valid);
        static_assert(
            lower.value.octets() == std::array<uint8_t, 6> {0xAA, 0xBB, 0xCC, 0xDD, 0xEE,
   0xFF});
*/
        constexpr auto mixed = core::try_parse_mac_address("a1:B2:c3:D4:e5:F6");
        /*
        static_assert(mixed.is_valid);
        static_assert(
            mixed.value.octets() == std::array<uint8_t, 6> {0xA1, 0xB2, 0xC3, 0xD4, 0xE5,
   0xF6});
*/
        CHECK(mac_lit.octets() == std::array<uint8_t, 6> {0x00, 0x1A, 0x2B, 0x3C, 0x4D, 0x5E});
        CHECK(lower.is_valid);
        CHECK(mixed.is_valid);
    }

    TEST_CASE("constexpr invalid inputs are rejected") {
        static_assert(anon::all_invalid_macs_rejected());
        CHECK(anon::all_invalid_macs_rejected());
    }

    TEST_CASE("runtime parsing and equality") {
        const auto parsed = core::try_parse_mac_address("FF:FF:FF:FF:FF:FF");
        CHECK(parsed.is_valid);
        CHECK(parsed.value.octets() == std::array<uint8_t, 6> {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF});
        CHECK(parsed.value == core::mac_address {{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}});

        const auto invalid = core::try_parse_mac_address("00-1A-2B-3C-4D-5E");
        CHECK_FALSE(invalid.is_valid);
    }
}

}    // namespace anon
