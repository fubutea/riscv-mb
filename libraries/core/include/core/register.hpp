#ifndef CORE_REGISTER_HPP
#define CORE_REGISTER_HPP

#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>

namespace core {
namespace concepts {

template<class T>
concept is_pod = std::is_trivially_copyable_v<T> && std::is_standard_layout_v<T>;
template<class T, class U>
concept register_field = std::is_unsigned_v<T> && (sizeof(T) == sizeof(U)) && is_pod<U>;

template<class T>
concept supported_register_width =
    (sizeof(T) == sizeof(uint8_t)) || (sizeof(T) == sizeof(uint16_t))
    || (sizeof(T) == sizeof(uint32_t)) || (sizeof(T) == sizeof(uint64_t));

template<class T>
concept register_raw_int =
    std::is_unsigned_v<T> && !std::same_as<T, bool> && supported_register_width<T>;

template<size_t N>
struct unsigned_integer_type_match;

template<>
struct unsigned_integer_type_match<sizeof(uint8_t)> {
    using type = uint8_t;
};

template<>
struct unsigned_integer_type_match<sizeof(uint16_t)> {
    using type = uint16_t;
};

template<>
struct unsigned_integer_type_match<sizeof(uint32_t)> {
    using type = uint32_t;
};

template<>
struct unsigned_integer_type_match<sizeof(uint64_t)> {
    using type = uint64_t;
};

template<size_t N>
using unsigned_integer_type_match_t = typename unsigned_integer_type_match<N>::type;

template<class T>
struct register_field_secondary_type;

template<class T>
requires std::is_unsigned_v<T>
struct register_field_secondary_type<T> {
    using raw_type   = T;
    using field_type = T;
};

template<class T>
requires(!std::is_unsigned_v<T>) && requires { typename unsigned_integer_type_match_t<sizeof(T)>; }
        && register_field<unsigned_integer_type_match_t<sizeof(T)>, T>
struct register_field_secondary_type<T> {
    using raw_type   = unsigned_integer_type_match_t<sizeof(T)>;
    using field_type = T;
};

}    // namespace concepts

/*! \brief Abstracts away a device register from MMIO.
 *  \tparam T   Either a bitfield or unsigned integer.
 *
 *  The class abstracts away a memory mapped device register. It provides
 *  read and write access functions for a given register.
 *  The class may be instantiated as:
 *  - device_register<T> with T being a bitfield (struct { uint32_t field: 32;};)
 *  - device_register<T> with T being an unsigned integer, e.g. uint32_t.
 *  Do note that bitfields must be of size u8, u16, u32 or u64.
 *
 *  The access works by instantiating the device register at a given memory address:
 *  struct register_map {
 *      device_register<uint32_t> reg_1;
 *      device_register<uint32_t> reg_2;
 *  };
 *  // assign the register map to your location
 *  auto map_location = reinterpret_cast<register_map*>(0xYOUR_LOCATION);
 *  // access a register
 *  map_location->reg_1.write(0xDEADBEEF);
 */
template<class T>
requires(concepts::register_raw_int<T>
         || (concepts::is_pod<T> && !std::same_as<T, bool> && concepts::supported_register_width<T>
             && concepts::register_field<concepts::unsigned_integer_type_match_t<sizeof(T)>, T>) )
class device_register {
public:
    //! The secondary template parameter that was deduced.
    using deduced_type = concepts::register_field_secondary_type<T>;
    //! The discovered raw integer type.
    using raw_type = std::conditional_t<std::is_unsigned_v<T>, T, typename deduced_type::raw_type>;
    //! The discovered bitfield type.
    using field_type =
        std::conditional_t<std::is_unsigned_v<T>, T, typename deduced_type::field_type>;

    /*! \brief Writes a raw integer value to the register.
     *
     *  \param[in]  value   The value to write to the register.
     */
    auto write(const raw_type value) -> void {
        auto* p = reinterpret_cast<volatile raw_type*>(&register_);
        *p      = value;
    }

    /*! \brief Writes a bitfield value to the register.
     *
     *  \param[in]  value   The value to write to the register.
     *
     *  \note This function is unavailable if the template parameters T and U are
     *  identical.
     */
    auto write_bits(const field_type value) -> void
    requires(!std::same_as<raw_type, field_type>) {
        auto* p = reinterpret_cast<volatile raw_type*>(&register_);
        *p      = std::bit_cast<raw_type>(value);
    }

    /*! \brief Reads a raw value from the register.
     *
     *  \return The value read from the register.
     *
     */
    [[nodiscard]] auto read() const -> raw_type {
        auto* p = reinterpret_cast<const volatile raw_type*>(&register_);
        return *p;
    }

    /*! \brief Reads a bitfield value from the register.
     *
     *  \return The value read from the register.
     *
     *  \note This function is unavailable if the template parameters T and U are
     *  identical.
     */
    [[nodiscard]] auto read_bits() const -> field_type
    requires(!std::same_as<raw_type, field_type>) {
        const raw_type raw = read();
        return std::bit_cast<field_type>(raw);
    }
private:
    //! Used to get the address from where to read the information.
    raw_type register_;
};

template<class T>
consteval auto check_device_register_layout() -> bool {
    static_assert(sizeof(device_register<T>) == sizeof(typename device_register<T>::raw_type),
                  "device_register must not exceed the size of the represented register");
    static_assert(alignof(device_register<T>) == alignof(typename device_register<T>::raw_type),
                  "device_register must preserve the alignment of the given register");
    return true;
}

template<class T>
requires requires { typename device_register<T>::raw_type; }
inline constexpr bool has_valid_device_register_layout = check_device_register_layout<T>();

/*! \brief Helper to bind a register map pointer to an MMIO base address.
 *
 *  \tparam T   The type of the object to bind.
 *  \param[in]  The address at which to bind the object.
 *
 *  The method may be used to cast the given address to the given object type,
 *  e.g. to establish a register map at the given location for memory mapped
 *  devies.
 */
template<class T>
[[nodiscard]] auto mmio_map_at(const std::uintptr_t address) noexcept -> T* {
    static_assert(std::is_trivially_copyable_v<T> && std::is_standard_layout_v<T>);
    return std::launder(reinterpret_cast<T*>(address));
}

}    // namespace core

#endif
