#ifndef OSAL_STOPWATCH_HPP
#define OSAL_STOPWATCH_HPP

#include "osal/chrono.hpp"

namespace osal {

/*! \brief Stopwatch class to measure time intervals.
 *  \tparam Clock   The clock class to use
 */
template<class Clock = osal::system_clock>
class stopwatch {
public:
    using clock_type = Clock;
    using duration   = typename Clock::duration;
    using time_point = typename Clock::time_point;

    //! The default constructor.
    constexpr stopwatch() noexcept = default;

    /*! \brief Constructs the object and optionally immediately calls start().
     *
     *  \param[in]  start_immediately   True if start() should be called immediately.
     */
    explicit stopwatch(bool start_immediately) {
        if(start_immediately) {
            start();
        }
    }

    /*! \brief Begins the time measurement.
     */
    auto start() -> void {
        if(!running_) {
            start_point_ = Clock::now();
            running_     = true;
        }
    }

    /*! \brief Stops the time measurement.
     */
    auto stop() -> void {
        if(running_) {
            const auto current  = clock_type::now();
            const auto delta    = (current >= start_point_)
                                      ? duration_cast<duration>(current - start_point_)
                                      : duration::zero();
            accumulated_       += delta;
            running_            = false;
        }
    }

    /*! \brief Resets the accumulated time and optionally restarts the watch.
     *
     *  \param[in]  restart True if start() should be called immediately, else false.
     */
    auto reset(bool restart = false) -> void {
        accumulated_ = duration::zero();
        if(restart) {
            start_point_ = Clock::now();
            running_     = true;
        } else {
            running_ = false;
        }
    }

    /*! \brief Returns the time since start() was called.
     *
     *  \return The duration since start() was called.
     *
     *  The method returns the time since start was called, clears the accumulated
     *  time and restarts the stopwatch.
     */
    auto lap() -> duration {
        const auto total = elapsed();
        if(running_) {
            start_point_ = Clock::now();
        }
        accumulated_ = duration::zero();
        return total;
    }

    /*! \brief Returns the elapsed time since start() was called.
     *
     *  \return The elapsed time.
     */
    [[nodiscard]] auto elapsed() const -> duration {
        if(running_) {
            const auto current = clock_type::now();
            const auto delta   = (current >= start_point_)
                                     ? duration_cast<duration>(current - start_point_)
                                     : duration::zero();
            return accumulated_ + delta;
        }
        return accumulated_;
    }

    /*! \brief Inspection method to see if stopwatch is running.
     *
     *  \return True if running, else false.
     */
    [[nodiscard]] constexpr auto is_running() const noexcept -> bool {
        return running_;
    }
private:
    duration accumulated_ {duration::zero()};    //! The time since start().
    time_point start_point_ {};                  //!< The start point.
    bool running_ {false};                       //!< Indicates if stopwatch is active.
};
}    // namespace osal

#endif
