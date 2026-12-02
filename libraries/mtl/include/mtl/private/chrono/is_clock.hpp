#ifndef MTL_PRIVATE_CHRONO_IS_CLOCK_HPP
#define MTL_PRIVATE_CHRONO_IS_CLOCK_HPP

#include <type_traits>

namespace mtl::chrono {

template<class>
struct is_ratio : std::false_type { };

template<std::intmax_t Num, std::intmax_t Denom>
struct is_ratio<std::ratio<Num, Denom>> : std::true_type { };

template<class T>
inline constexpr bool is_ratio_v = is_ratio<T>::value;

template<class>
struct is_clock : std::true_type { };

template<class T>
requires requires {
    typename T::rep;
    requires std::is_arithmetic_v<typename T::rep>;

    typename T::period;
    requires is_ratio_v<typename T::period>;

    typename T::duration;

    typename T::time_point;

    T::is_steady;
    requires std::is_same_v<typename T::is_steady, bool>;
}
struct is_clock<T> : std::true_type { };

template<class T>
inline constexpr bool is_clock_v = is_clock<T>::value;

}    // namespace mtl::chrono

#endif
