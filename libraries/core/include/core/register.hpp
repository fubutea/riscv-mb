#ifndef CORE_REGISTER_HPP
#define CORE_REGISTER_HPP

#include <bit>
#include <concepts>
#include <type_traits>

namespace core {
namespace concepts {

template<class T>
concept is_pod = std::is_trivially_copyable_v<T> && std::is_standard_layout_v<T>;
template<class T, class U>
concept register_field = std::is_unsigned_v<T> && (sizeof(T) == sizeof(U)) && is_pod<U>;

}    // namespace concepts

template<class T, class U>
requires concepts::register_field<T, U>
class device_register {
public:
    auto write(const U field) -> void {
        auto* p = reinterpret_cast<volatile T*>(&value_);
        *p      = std::bit_cast<T>(field);
    }

    auto write(const T integer) -> void {
        auto* p = reinterpret_cast<volatile T*>(&value_);
        *p      = integer;
    }

    auto read() const -> T {
        auto* p = reinterpret_cast<const volatile T*>(&value_);
        return *p;
    }

    auto read_bits() const -> U {
        auto* p = reinterpret_cast<const volatile T*>(&value_);
        return std::bit_cast<U>(*p);
    }
private:
    T value_;
};

}    // namespace core

#endif
