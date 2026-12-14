#ifndef CORE_MAC_HPP
#define CORE_MAC_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace core {

namespace detail {
/*! \brief Intentionally non-constexpr to fail compilation, instead
 * of using compile time exceptions.
 */
inline auto invalid_mac_input() -> void { }

struct byte_parse_result {
    uint8_t value = {};
    bool is_valid = false;
};

/*! \brief Converts a char in hex-format to its decimal value.
 *
 * \param[in]   ch  The char in hex-format to convert to a decimal value.
 * \return          The converted char.
 */
constexpr auto try_parse_hex_digit(char ch) -> byte_parse_result {
    if(ch >= '0' && ch <= '9') {
        return byte_parse_result {static_cast<uint8_t>(ch - '0'), true};
    }
    if(ch >= 'a' && ch <= 'f') {
        return byte_parse_result {static_cast<uint8_t>(10 + (ch - 'a')), true};
    }
    if(ch >= 'A' && ch <= 'F') {
        return byte_parse_result {static_cast<uint8_t>(10 + (ch - 'A')), true};
    }
    return {};
}

/*! \brief Parses two nibbles in hex-format into a single byte.
 *  \param[in]  nibble_hi   The upper 4-bit
 *  \param[in]  nibble_lo   The lower 4-bit
 */
constexpr auto try_parse_byte(char nibble_hi, char nibble_lo) -> byte_parse_result {
    byte_parse_result hi = try_parse_hex_digit(nibble_hi);
    byte_parse_result lo = try_parse_hex_digit(nibble_lo);

    if((!hi.is_valid) || (!lo.is_valid)) {
        return {};
    }
    return byte_parse_result {static_cast<uint8_t>((hi.value << 4U) | lo.value), true};
}

}    // namespace detail

class mac_address {
public:
    //! The character that is used to separate the octets.
    static constexpr char SEPARATOR_CHAR = ':';
    //! The number of chars a MAC address has (excluding the 0 termination);
    static constexpr uint8_t MAX_CHAR_LENGTH = 17U;
    //! The number of octets in a MAC address.
    static constexpr uint16_t OCTET_COUNT = 6U;

    constexpr mac_address() = default;

    constexpr mac_address(std::array<uint8_t, OCTET_COUNT> octets) : octets_(octets) { }

    constexpr auto operator==(const mac_address&) const -> bool = default;

    constexpr auto octets() const noexcept -> const std::array<uint8_t, OCTET_COUNT>& {
        return octets_;
    }
private:
    //! The bytes / octets making up the address. The lowest byte holds
    //! the left-most value, e.g. "00:1A:2B:3C:4D:5E"_mac ==
    //! system::mac_address{{0x00, 0x1A, 0x2B, 0x3C, 0x4D, 0x5E}}
    std::array<uint8_t, OCTET_COUNT> octets_ {};
};

struct mac_parse_result {
    mac_address value {};
    bool is_valid {false};
};

/*! \brief Parses a range of characters into a MAC-address.
 *
 *  \param[in]  range   The range to parse.
 *  \return             The parse result.
 */
constexpr auto try_parse_mac_address(std::span<const char> range) -> mac_parse_result {
    const auto null_pos = std::find(range.begin(), range.end(), '\0');
    const std::span<const char> effective_range {
        range.begin(), static_cast<std::size_t>(std::distance(range.begin(), null_pos))};

    if(effective_range.empty() || (effective_range.size() != mac_address::MAX_CHAR_LENGTH)) {
        return {};
    }

    std::array<uint8_t, mac_address::OCTET_COUNT> octets {};
    for(size_t i = 0; i < mac_address::OCTET_COUNT; ++i) {
        const size_t pos = i * 3;
        if((i > 0) && (effective_range[pos - 1] != mac_address::SEPARATOR_CHAR)) {
            return {};
        }

        const detail::byte_parse_result parsed_byte =
            detail::try_parse_byte(effective_range[pos], effective_range[pos + 1]);
        if(!parsed_byte.is_valid) {
            return {};
        }
        octets[i] = parsed_byte.value;
    }
    return mac_parse_result {mac_address(octets), true};
}

/*! \brief Parses a range of characters into a MAC-address.
 *
 *  \param[in]  range   The range to parse.
 *  \return             The parsed mac address.
 *
 *  Invalid addresses will fail the compilation.
 */
constexpr auto parse_mac_address(std::span<const char> range) -> mac_address {
    const mac_parse_result res = try_parse_mac_address(range);
    if(!res.is_valid) {
        detail::invalid_mac_input();
    }
    return res.value;
}

namespace literals {

constexpr auto operator""_mac(const char* str, size_t sz) -> mac_address {
    return parse_mac_address(std::span<const char> {str, sz});
}

}    // namespace literals
}    // namespace core

#endif
