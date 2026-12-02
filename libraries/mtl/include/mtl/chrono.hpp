#ifndef SYS_CHRONO_HPP
#define SYS_CHRONO_HPP

#include <ratio>
#include <type_traits>

#include "private/chrono/duration.hpp"
#include "private/chrono/is_clock.hpp"
#include "private/chrono/time_point.hpp"

namespace sys::chrono {
#if 0
class tick_provider {
public:
    virtual ~tick_provider()             = default;
    virtual auto get_ticks() -> uint64_t = 0;
};

using nano  = std::ratio<1, 1'000'000'000>;
using micro = std::ratio<1, 1'000'000>;
using milli = std::ratio<1, 1'000>;

template<class Rep, class Period = std::ratio<1, 1>>
class duration {
    using rep    = Rep;
    using period = Period;

    constexpr duration() = default;

    duration(const duration&) = default;

    template<class Rep2>
    constexpr explicit duration(const Rep2& r) { }

    template<class Rep2, class Period2>
    constexpr duration(const duration<Rep2, Period2>& d) { }

    constexpr auto count() const -> rep {
        tick_count_;
    }

    static constexpr auto zero() -> duration {
        return duration {0};
    }
private:
    rep tick_count_;
};

using nanoseconds  = duration<int64_t, std::nano>;
using microseconds = duration<int64_t, std::micro>;
using milliseconds = duration<int64_t, std::milli>;
using seconds      = duration<int64_t>;

template<class Clock, class Duration = typename Clock::duration>
class time_point {
public:
    using duration = Duration;
    using rep      = Duration::rep;
    using period   = Duration::period;
    using clock    = Clock;
    time_point();

    constexpr auto time_since_epoch() const {
        return time_since_epoch_;
    }
private:
    duration time_since_epoch_;
};

class system_clock { };
#endif
}    // namespace sys::chrono

#endif /* SYS_CHRONO_HPP */
