#ifndef OSAL_CHRONO_HPP
#define OSAL_CHRONO_HPP

#include <compare>
#include <concepts>
#include <cstdint>
#include <limits>
#include <numeric>
#include <ratio>
#include <type_traits>

#include "osal/architecture.hpp"
#include "osal/types.hpp"

#if OSAL_PLATFORM_ARCH == OSAL_ARCH_RISCV
extern "C" {
#include <FreeRTOS.h>
}
#endif

namespace osal {
template<class T>
struct is_ratio : std::false_type { };

template<intmax_t Num, intmax_t Den>
struct is_ratio<std::ratio<Num, Den>> : std::true_type { };

template<class T>
concept duration_ratio = is_ratio<T>::value;

template<class T>
struct treat_as_floating_point : std::is_floating_point<T> { };

template<class T>
constexpr bool treat_as_floating_point_v = treat_as_floating_point<T>::value;

using nano  = std::ratio<1, 1'000'000'000>;
using micro = std::ratio<1, 1'000'000>;
using milli = std::ratio<1, 1'000>;

template<class Rep>
struct duration_values {
    static constexpr auto zero() noexcept -> Rep {
        return Rep {0};
    }

    static constexpr auto min() noexcept -> Rep {
        return std::numeric_limits<Rep>::lowest();
    }

    static constexpr auto max() noexcept -> Rep {
        return std::numeric_limits<Rep>::max();
    }
};
template<class Rep, duration_ratio Period = std::ratio<1>>
class duration;

template<class T>
struct is_duration : std::false_type { };

template<class Rep, class Period>
struct is_duration<duration<Rep, Period>> : std::true_type { };

}    // namespace osal

namespace std {
template<class Rep1, osal::duration_ratio Period1, class Rep2, osal::duration_ratio Period2>
requires requires { typename std::common_type_t<Rep1, Rep2>; }
struct common_type<osal::duration<Rep1, Period1>, osal::duration<Rep2, Period2>> {
    using type = osal::duration<
        std::common_type_t<Rep1, Rep2>,
        std::ratio<std::gcd(Period1::num, Period2::num), std::lcm(Period1::den, Period2::den)>>;
};

}    // namespace std

namespace osal {
template<class ToDuration, class Rep, duration_ratio Period>
requires is_duration<ToDuration>::value
constexpr auto duration_cast(const duration<Rep, Period>& d) -> ToDuration {
    if constexpr(std::is_same_v<ToDuration, duration<Rep, Period>>) {
        return d;
    } else {
        using ToRep    = typename ToDuration::rep;
        using ToPeriod = typename ToDuration::period;
        using CF       = std::ratio_divide<Period, ToPeriod>;
        using CR       = std::common_type_t<Rep, ToRep, std::intmax_t>;

        if constexpr((CF::den == 1) && (CF::num == 1)) {
            return ToDuration(static_cast<ToRep>(d.count()));
        } else if constexpr((CF::den == 1) && (CF::num != 1)) {
            return ToDuration(
                static_cast<ToRep>(static_cast<CR>(d.count()) * static_cast<CR>(CF::num)));
        } else if constexpr((CF::den != 1) && (CF::num == 1)) {
            return ToDuration(
                static_cast<ToRep>(static_cast<CR>(d.count()) / static_cast<CR>(CF::den)));
        } else {
            return ToDuration(static_cast<ToRep>(
                static_cast<CR>(d.count()) * static_cast<CR>(CF::num) / static_cast<CR>(CF::den)));
        }
    }
}

template<class Rep, duration_ratio Period>
class duration {
public:
    using rep    = Rep;
    using period = Period;

    constexpr duration()                                 = default;
    constexpr duration(const duration&)                  = default;
    constexpr duration& operator=(const duration& other) = default;

    template<class Rep2>
    requires std::is_convertible_v<const Rep2&, Rep>
             && (treat_as_floating_point<rep>::value || (!treat_as_floating_point<Rep2>::value))
    constexpr explicit duration(const Rep2& r) : ticks_(static_cast<rep>(r)) { }

    template<class Rep2, class Period2>
    requires std::is_convertible_v<const Rep2&, Rep>
             && (treat_as_floating_point<Rep>::value
                 || ((std::ratio_divide<Period2, Period>::den == 1)
                     && (!treat_as_floating_point<Rep2>::value)))
    constexpr duration(const duration<Rep2, Period2>& d) :
        ticks_(duration_cast<duration>(d).count()) { }

    constexpr auto count() const noexcept -> rep {
        return ticks_;
    }

    static constexpr auto zero() noexcept -> duration {
        return duration {duration_values<rep>::zero()};
    }

    static constexpr auto min() noexcept -> duration {
        return duration {duration_values<rep>::min()};
    }

    static constexpr auto max() noexcept -> duration {
        return duration {duration_values<rep>::max()};
    }

    // operators
    constexpr auto operator+() const -> duration<std::common_type_t<rep>, period> {
        return duration<std::common_type_t<rep>, period> {+ticks_};
    }

    constexpr auto operator-() const -> duration<std::common_type_t<rep>, period> {
        return duration<std::common_type_t<rep>, period> {-ticks_};
    }

    constexpr auto operator++() -> duration& {
        ++ticks_;
        return *this;
    }

    constexpr auto operator++(int) -> duration {
        const auto d = duration(ticks_);
        ++ticks_;
        return d;
    }

    constexpr auto operator--() -> duration& {
        --ticks_;
        return *this;
    }

    constexpr auto operator--(int) -> duration {
        const auto d = duration(ticks_);
        --ticks_;
        return d;
    }

    constexpr auto operator+=(const duration& d) -> duration& {
        ticks_ += d.count();
        return *this;
    }

    constexpr auto operator-=(const duration& d) -> duration& {
        ticks_ -= d.count();
        return *this;
    }

    constexpr auto operator*=(const rep& rhs) -> duration& {
        ticks_ *= rhs;
        return *this;
    }

    constexpr auto operator/=(const rep& rhs) -> duration& {
        ticks_ /= rhs;
        return *this;
    }

    constexpr auto operator%=(const rep& rhs) -> duration& {
        ticks_ %= rhs;
        return *this;
    }

    constexpr auto operator%=(const duration& d) -> duration& {
        ticks_ %= d.count();
        return *this;
    }
private:
    rep ticks_ {};
};

using nanoseconds  = duration<int64_t, osal::nano>;
using microseconds = duration<int64_t, osal::micro>;
using milliseconds = duration<int64_t, osal::milli>;
using seconds      = duration<int64_t>;

template<class Rep1, class Period1, class Rep2, class Period2>
constexpr auto operator+(const duration<Rep1, Period1>& lhs, const duration<Rep2, Period2>& rhs) ->
    typename std::common_type<duration<Rep1, Period1>, duration<Rep2, Period2>>::type {
    using cd = typename std::common_type<duration<Rep1, Period1>, duration<Rep2, Period2>>::type;
    return cd(cd(lhs).count() + cd(rhs).count());
}

template<class Rep1, class Period1, class Rep2, class Period2>
constexpr auto operator-(const duration<Rep1, Period1>& lhs, const duration<Rep2, Period2>& rhs) ->
    typename std::common_type<duration<Rep1, Period1>, duration<Rep2, Period2>>::type {
    using cd = typename std::common_type<duration<Rep1, Period1>, duration<Rep2, Period2>>::type;
    return cd(cd(lhs).count() - cd(rhs).count());
}

template<class Rep1, class Period, class Rep2>
constexpr auto operator*(const duration<Rep1, Period>& d, const Rep2& s)
    -> duration<typename std::common_type<Rep1, Rep2>::type, Period> {
    using cd = duration<typename std::common_type<Rep1, Rep2>::type, Period>;
    return cd(cd(d).count() * s);
}

template<class Rep1, class Rep2, class Period>
constexpr auto operator*(const Rep1& s, const duration<Rep2, Period>& d)
    -> duration<typename std::common_type<Rep1, Rep2>::type, Period> {
    using cd = duration<typename std::common_type<Rep1, Rep2>::type, Period>;
    return cd(cd(d).count() * s);
}

template<class Rep1, class Period, class Rep2>
constexpr auto operator/(const duration<Rep1, Period>& d, const Rep2& s)
    -> duration<std::common_type_t<Rep1, Rep2>, Period> {
    using cd = duration<typename std::common_type<Rep1, Rep2>::type, Period>;
    return cd(cd(d).count() / s);
}

template<class Rep1, class Period1, class Rep2, class Period2>
constexpr auto operator/(const duration<Rep1, Period1>& lhs, const duration<Rep2, Period2>& rhs)
    -> std::common_type_t<Rep1, Rep2> {
    using cd = std::common_type_t<duration<Rep1, Period1>, duration<Rep2, Period2>>;
    return cd(cd(lhs).count() / cd(rhs).count()).count();
}

template<class Rep1, class Period, class Rep2>
requires(!is_duration<std::remove_cvref_t<Rep2>>::value)
        && std::is_convertible_v<const Rep2&, std::common_type_t<Rep1, Rep2>>
        && (!treat_as_floating_point_v<std::common_type_t<Rep1, Rep2>>)
constexpr auto operator%(const duration<Rep1, Period>& d, const Rep2& s)
    -> duration<typename std::common_type<Rep1, Rep2>::type, Period> {
    using cd = duration<typename std::common_type<Rep1, Rep2>::type, Period>;
    return cd(cd(d).count() % s);
}

template<class Rep1, class Period1, class Rep2, class Period2>
requires(!treat_as_floating_point_v<
         typename std::common_type_t<duration<Rep1, Period1>, duration<Rep2, Period2>>::rep>)
constexpr auto operator%(const duration<Rep1, Period1>& lhs, const duration<Rep2, Period2>& rhs) ->
    typename std::common_type<duration<Rep1, Period1>, duration<Rep2, Period2>>::type {
    using cd = std::common_type_t<duration<Rep1, Period1>, duration<Rep2, Period2>>;
    return cd(cd(lhs).count() % cd(rhs).count());
}

template<class Rep1, duration_ratio Period1, class Rep2, duration_ratio Period2>
constexpr auto operator==(const duration<Rep1, Period1>& lhs, const duration<Rep2, Period2>& rhs)
    -> bool {
    using cd = std::common_type_t<duration<Rep1, Period1>, duration<Rep2, Period2>>;
    return cd(lhs).count() == cd(rhs).count();
}

template<class Rep1, duration_ratio Period1, class Rep2, duration_ratio Period2>
requires std::three_way_comparable<std::common_type_t<Rep1, Rep2>>
constexpr auto operator<=>(const duration<Rep1, Period1>& lhs, const duration<Rep2, Period2>& rhs) {
    using CT = std::common_type_t<duration<Rep1, Period1>, duration<Rep2, Period2>>;
    return CT(lhs).count() <=> CT(rhs).count();
}

namespace literals {
constexpr auto operator""_ns(unsigned long long ns) -> nanoseconds {
    return nanoseconds(ns);
}

constexpr auto operator""_ns(long double ns) -> duration<long double, nano> {
    return duration<long double, nano>(ns);
}

constexpr auto operator""_us(unsigned long long us) -> microseconds {
    return microseconds(us);
}

constexpr auto operator""_us(long double us) -> duration<long double, micro> {
    return duration<long double, micro>(us);
}

constexpr auto operator""_ms(unsigned long long ms) -> milliseconds {
    return milliseconds(ms);
}

constexpr auto operator""_ms(long double ms) -> duration<long double, milli> {
    return duration<long double, milli>(ms);
}

constexpr auto operator""_s(unsigned long long secs) -> seconds {
    return seconds(secs);
}

constexpr auto operator""_s(long double secs) -> duration<long double> {
    return duration<long double>(secs);
}

}    // namespace literals

template<class Clock, class Duration = typename Clock::duration>
class time_point;
}    // namespace osal

namespace std {
template<class Clock, class Duration1, class Duration2>
struct common_type<osal::time_point<Clock, Duration1>, osal::time_point<Clock, Duration2>> {
    using type = osal::time_point<Clock, ::std::common_type_t<Duration1, Duration2>>;
};

}    // namespace std

namespace osal {

template<class Clock, class Duration>
class time_point {
public:
    using duration = Duration;
    using rep      = typename Duration::rep;
    using period   = typename Duration::period;
    using clock    = Clock;

    constexpr time_point() = default;

    constexpr explicit time_point(const duration& d) : time_since_epoch_(d) { }

    template<class Duration2>
    requires std::is_convertible_v<Duration2, Duration>
    constexpr time_point(const time_point<Clock, Duration2>& t) :
        time_since_epoch_(t.time_since_epoch()) { }

    constexpr auto time_since_epoch() const noexcept -> duration {
        return time_since_epoch_;
    }

    static constexpr auto min() noexcept -> time_point {
        return time_point(duration::min());
    }

    static constexpr auto max() noexcept -> time_point {
        return time_point(duration::max());
    }

    constexpr auto operator+=(const duration& d) -> time_point& {
        time_since_epoch_ += d;
        return *this;
    }

    constexpr auto operator-=(const duration& d) -> time_point& {
        time_since_epoch_ -= d;
        return *this;
    }

    constexpr auto operator++() -> time_point& {
        ++time_since_epoch_;
        return *this;
    }

    constexpr auto operator++(int) -> time_point {
        const duration d = time_since_epoch_;
        ++time_since_epoch_;
        return d;
    }

    constexpr auto operator--() -> time_point& {
        --time_since_epoch_;
        return *this;
    }

    constexpr auto operator--(int) -> time_point {
        const duration d = time_since_epoch_;
        --time_since_epoch_;
        return d;
    }
private:
    duration time_since_epoch_ {};
};

template<class C, class D1, class R2, class P2>
constexpr auto operator+(const time_point<C, D1>& pt, const duration<R2, P2>& d)
    -> time_point<C, std::common_type_t<D1, duration<R2, P2>>> {
    return time_point<C, std::common_type_t<D1, duration<R2, P2>>>(pt.time_since_epoch() + d);
}

template<class R1, class P1, class C, class D2>
constexpr auto operator+(const duration<R1, P1>& d, const time_point<C, D2>& pt)
    -> time_point<C, std::common_type_t<duration<R1, P1>, D2>> {
    return time_point<C, std::common_type_t<duration<R1, P1>, D2>>(pt.time_since_epoch() + d);
}

template<class C, class D1, class R2, class P2>
constexpr auto operator-(const time_point<C, D1>& pt, const duration<R2, P2>& d)
    -> time_point<C, std::common_type_t<D1, duration<R2, P2>>> {
    return time_point<C, std::common_type_t<D1, duration<R2, P2>>>(pt.time_since_epoch() - d);
}

template<class C, class D1, class D2>
constexpr auto operator-(const time_point<C, D1>& pt_lhs, const time_point<C, D2>& pt_rhs)
    -> std::common_type_t<D1, D2> {
    return std::common_type_t<D1, D2>(pt_lhs.time_since_epoch() - pt_rhs.time_since_epoch());
}

template<class Clock, class Dur1, class Dur2>
constexpr auto operator==(const time_point<Clock, Dur1>& lhs, const time_point<Clock, Dur2>& rhs)
    -> bool {
    using cd = std::common_type_t<Dur1, Dur2>;
    return cd(lhs.time_since_epoch()) == cd(rhs.time_since_epoch());
}

template<class Clock, class Dur1, std::three_way_comparable_with<Dur1> Dur2>
constexpr auto operator<=>(const time_point<Clock, Dur1>& lhs, const time_point<Clock, Dur2>& rhs) {
    using cd = std::common_type_t<Dur1, Dur2>;
    return cd(lhs.time_since_epoch()) <=> cd(rhs.time_since_epoch());
}

template<class ToDuration, class Clock, class Duration>
constexpr auto time_point_cast(const time_point<Clock, Duration>& t)
    -> time_point<Clock, ToDuration> {
    return time_point<Clock, ToDuration>(duration_cast<ToDuration>(t.time_since_epoch()));
}

class time_source {
public:
    virtual ~time_source()                           = default;
    virtual auto now() const noexcept -> nanoseconds = 0;
};

class system_clock {
public:
    using duration   = nanoseconds;
    using rep        = duration::rep;
    using period     = duration::period;
    using time_point = ::osal::time_point<system_clock, duration>;

    static constexpr bool is_steady = true;

    static auto now() noexcept -> time_point {
        if(ts_) {
            return time_point(ts_->now());
        } else {
            return time_point(duration::zero());
        }
    }

    static auto reset() -> void {
        ts_ = nullptr;
    }

    static auto set_time_source(time_source& ts) -> void {
        ts_ = &ts;
    }
private:
    inline static time_source* ts_;
};

template<class>
struct is_clock : std::false_type { };

template<class T>
requires requires {
    typename T::rep;
    typename T::period;
    typename T::duration;
    typename T::time_point;
    T::is_steady;
    requires std::same_as<decltype(T::is_steady), bool>;
    { T::now() } -> std::same_as<time_point<T>>;
}
struct is_clock<T> : std::true_type { };

template<class T>
constexpr bool is_clock_v = is_clock<T>::value;

template<class Duration>
using sys_time = time_point<system_clock, Duration>;

using sys_seconds = sys_time<seconds>;

template<class Rep, class Period>
auto duration_to_ticks(const osal::duration<Rep, Period>& dur) noexcept -> tick_type {
#if OSAL_PLATFORM_ARCH == OSAL_ARCH_RISCV
    static_assert(configTICK_RATE_HZ > 0);
    constexpr uint64_t ns_per_tick = osal::nano::den / configTICK_RATE_HZ;

    if(dur < osal::duration<Rep, Period>::zero()) {
        return 0;
    }
    const auto ns = duration_cast<osal::nanoseconds>(dur);
    if(ns.count() <= 0) {
        return 0;
    }
    const auto ns_u64        = static_cast<uint64_t>(ns.count());
    const uint64_t raw_ticks = (ns_u64 - 1ULL) / ns_per_tick + 1ULL;
    // portMAX_DELAY means blocking indefinitely.
    constexpr tick_type max_ticks = portMAX_DELAY - 1U;
    if(raw_ticks > max_ticks) {
        return max_ticks;
    }
    return static_cast<tick_type>(raw_ticks);
#elif OSAL_PLATFORM_ARCH == OSAL_ARCH_X64
    return static_cast<tick_type>(dur.count());
#else
#error "Invalid platform."
#endif
}
}    // namespace osal

#endif
