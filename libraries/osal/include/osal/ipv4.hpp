#ifndef OSAL_IPV4_HPP
#define OSAL_IPV4_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>

namespace osal {
namespace detail {

/*! \brief Intentionally non-constexpr to fail compilation, instead
 * of using compile time exceptions.
 */
inline auto invalid_ipv4_input() -> void { }

struct digit_parse_result {
    uint8_t value = {};
    bool is_valid = false;
};

/*! \brief Converts a numerical char in ascii-format to its decimal value.
 *
 * \param[in]   ch  The char in ascii-format to convert to a decimal value.
 * \return          The converted char.
 */
constexpr auto try_parse_digit(char ch) -> digit_parse_result {
    if(ch >= '0' && ch <= '9') {
        return digit_parse_result {static_cast<uint8_t>(ch - '0'), true};
    }
    return {};
}

}    // namespace detail

/*! \brief Abstraction class for IPv4-addresses.
 *
 *  Provides compile-time and runtime parsing for IP-addresses from strings.
 *  IP-addresses are stored as follows:
 *  192.168.1.42:
 *  octets[0] = 42, octets[1] = 1, octets[2] = 168, octets[3] = 192.
 */
class ipv4_address {
public:
    //! The character that is used to separate the octets.
    static constexpr char SEPARATOR_CHAR = '.';
    //! The number of chars a IPv4 address has (excluding the 0 termination);
    static constexpr uint8_t MAX_CHAR_LENGTH = 15U;
    //! The number of octets in a IPv4 address.
    static constexpr uint16_t OCTET_COUNT = 4U;

    constexpr ipv4_address() = default;

    /*! \brief Alternative constructor.
     *
     *  \param[in]  octests Raw octests from an IP-address.
     */
    constexpr ipv4_address(std::array<uint8_t, OCTET_COUNT> octets) : octets_(octets) { }

    constexpr auto operator==(const ipv4_address&) const -> bool = default;

    /*! \brief Returns a reference to the raw octests.
     *
     *  \return The raw IP octets.
     */
    constexpr auto octets() const noexcept -> const std::array<uint8_t, OCTET_COUNT>& {
        return octets_;
    }
private:
    std::array<uint8_t, 4U> octets_ {};    //!< The IP address octets.
};

/*! \brief The result struct for parsing operations.
 */
struct ipv4_parse_result {
    ipv4_address value {};    //!< The parsed address, if available.
    bool is_valid = false;    //!< Indicates if parsing was successful.
};

/*! \brief Tries to parse an IP-address from a range of chars.
 *
 *  \param[in]  range   The range to parse.
 *  \return             A parse result, indication the success or failure.
 */
constexpr auto try_parse_ipv4_address(std::span<const char> range) -> ipv4_parse_result {
    const auto null_pos = std::find(range.begin(), range.end(), '\0');
    const std::span<const char> effective_range {
        range.begin(), static_cast<std::size_t>(std::distance(range.begin(), null_pos))};

    if(effective_range.empty() || (effective_range.size() > ipv4_address::MAX_CHAR_LENGTH)) {
        return {};
    }

    std::array<uint8_t, ipv4_address::OCTET_COUNT> octets {};
    std::size_t octet_index     = 0;
    std::size_t digits_in_octet = 0;
    uint16_t current_value      = 0;

    for(char ch: effective_range) {
        const auto digit = detail::try_parse_digit(ch);
        if(digit.is_valid) {
            if(digits_in_octet >= 3) {
                return {};
            }
            current_value = static_cast<uint16_t>(current_value * 10U + digit.value);
            if(current_value > std::numeric_limits<uint8_t>::max()) {
                return {};
            }
            ++digits_in_octet;
        } else if(ch == ipv4_address::SEPARATOR_CHAR) {
            if((digits_in_octet == 0) || (octet_index >= (ipv4_address::OCTET_COUNT - 1))) {
                return {};
            }
            octets[octet_index] = static_cast<uint8_t>(current_value);
            ++octet_index;
            digits_in_octet = 0;
            current_value   = 0;
        } else {
            return {};
        }
    }

    // Commit and validate the final octet; must have seen 3 separators (4 octets).
    if(digits_in_octet == 0 || octet_index != ipv4_address::OCTET_COUNT - 1) {
        return {};
    }
    octets[octet_index] = static_cast<uint8_t>(current_value);
    std::reverse(octets.begin(), octets.end());

    return ipv4_parse_result {ipv4_address {octets}, true};
}

/*! \brief Tries to parse an IP-address from a range of chars.
 *
 *  \param[in]  range   The range to parse.
 *  \return             A parse result, indication the success or failure.
 *
 *  This method should only be used at compile time to parse IP-addresses.
 *  For runtime use try_parse_ipv4_address instead.
 */
constexpr auto parse_ipv4_address(std::span<const char> range) -> ipv4_address {
    const ipv4_parse_result res = try_parse_ipv4_address(range);
    if(!res.is_valid) {
        detail::invalid_ipv4_input();
    }
    return res.value;
}

namespace literals {
constexpr auto operator""_ipv4(const char* str, size_t sz) -> ipv4_address {
    return parse_ipv4_address(std::span<const char> {str, sz});
}
}    // namespace literals

}    // namespace osal

#endif
