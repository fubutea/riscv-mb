#ifndef OSAL_MUTEX_HPP
#define OSAL_MUTEX_HPP

#include "osal/chrono.hpp"

#if OSAL_PLATFORM_ARCH == OSAL_ARCH_X64
#include <mutex>
#elif OSAL_PLATFORM_ARCH == OSAL_ARCH_RISCV
extern "C" {
#include <FreeRTOS.h>
#include <semphr.h>
}
#endif

namespace osal {
#if OSAL_PLATFORM_ARCH == OSAL_ARCH_RISCV

template<class T>
concept basic_lockable = requires(T t) {
    t.lock();
    t.unlock();
};

class mutex {
public:
    explicit mutex() noexcept;

    mutex(const mutex&)            = delete;
    mutex& operator=(const mutex&) = delete;

    ~mutex() noexcept;

    auto lock() noexcept -> void;

    auto unlock() noexcept -> void;

    auto try_lock() noexcept -> bool;
private:
    StaticSemaphore_t storage_ = {};
    SemaphoreHandle_t handle_ {nullptr};
};

class timed_mutex {
public:
    timed_mutex() noexcept {
        handle_ = xSemaphoreCreateMutexStatic(&storage_);
    }

    timed_mutex(const timed_mutex&)            = delete;
    timed_mutex& operator=(const timed_mutex&) = delete;

    ~timed_mutex() noexcept {
        if(handle_ == nullptr) {
            return;
        }
        vSemaphoreDelete(handle_);
        handle_ = nullptr;
    }

    auto lock() noexcept -> void {
        if(handle_ == nullptr) {
            return;
        }
        (void) xSemaphoreTake(handle_, portMAX_DELAY);
    }

    auto try_lock() noexcept -> bool {
        if(handle_ == nullptr) {
            return false;
        }
        return xSemaphoreTake(handle_, 0) == pdPASS;
    }

    template<class Rep, class Period>
    auto try_lock_for(const osal::duration<Rep, Period>& timeout_duration) noexcept -> bool {
        if(handle_ == nullptr) {
            return false;
        }
        if(timeout_duration <= osal::duration<Rep, Period>::zero()) {
            return try_lock();
        }
        const TickType_t ticks_to_wait = osal::duration_to_ticks(timeout_duration);
        return xSemaphoreTake(handle_, ticks_to_wait) == pdPASS;
    }

    template<class Clock, class Duration>
    auto try_lock_until(const osal::time_point<Clock, Duration>& timeout_time) noexcept -> bool {
        const auto now = Clock::now();
        if(now >= timeout_time) {
            return try_lock();
        }
        return try_lock_for(timeout_time - now);
    }

    auto unlock() noexcept -> void {
        if(handle_ == nullptr) {
            return;
        }
        xSemaphoreGive(handle_);
    }
private:
    StaticSemaphore_t storage_ = {};
    SemaphoreHandle_t handle_ {nullptr};
};

template<basic_lockable T>
class lock_guard {
public:
    explicit lock_guard(T& m) noexcept : m_(m) {
        m_.lock();
    }

    lock_guard(const lock_guard&)            = delete;
    lock_guard& operator=(const lock_guard&) = delete;
    lock_guard(lock_guard&&)                 = delete;
    lock_guard& operator=(lock_guard&&)      = delete;

    ~lock_guard() noexcept {
        m_.unlock();
    }
private:
    T& m_;
};

#elif OSAL_PLATFORM_ARCH == OSAL_ARCH_X64
using mutex       = std::mutex;
using timed_mutex = std::timed_mutex;

template<class T>
using lock_guard = std::lock_guard<T>;
#endif

}    // namespace osal
#endif
