#ifndef OSAL_QUEUE_HPP
#define OSAL_QUEUE_HPP

#include <cstddef>
#include <type_traits>

#include "osal/architecture.hpp"
#include "osal/chrono.hpp"

#if PLATFORM_ARCH == ARCH_RISCV
extern "C" {
#include <FreeRTOS.h>
#include <queue.h>
}
#endif

namespace osal {

#if PLATFORM_ARCH == ARCH_RISCV
template<class T, size_t N>
requires std::is_trivially_copyable_v<T>
class queue {
    static_assert(N > 0, "Capacity must be > 0");
public:
    using value_type      = T;
    using reference       = T&;
    using const_reference = const T&;

    queue() noexcept {
        handle_ = xQueueCreateStatic(N, sizeof(value_type), &storage_[0], &queue_);
    }

    queue(const queue&)            = delete;
    queue& operator=(const queue&) = delete;

    ~queue() noexcept {
        if(handle_) {
            vQueueDelete(handle_);
        }
    }

    // Element access
    template<class Rep, class Period>
    auto front(reference out,
               const osal::duration<Rep, Period>& timeout =
                   osal::duration<Rep, Period>::zero()) const noexcept -> bool {
        if(handle_ == nullptr) {
            return false;
        }
        const auto ticks_to_wait = duration_to_ticks(timeout);
        return xQueuePeek(handle_, &out, ticks_to_wait) == pdTRUE;
    }

    template<class Dur>
    requires is_duration<Dur>::value
    auto front(reference value, const Dur& timeout = Dur::zero()) const noexcept -> bool {
        return front(value, timeout);
    }

    auto front_blocking(reference value) const noexcept -> bool {
        return handle_ != nullptr ? xQueuePeek(handle_, &value, portMAX_DELAY) == pdTRUE : false;
    }

    // Capacity
    [[nodiscard]] auto empty() const noexcept -> bool {
        return size() == 0;
    }

    [[nodiscard]] auto capacity() const noexcept -> size_t {
        return N;
    }

    auto clear() noexcept -> void {
        if(handle_ != nullptr) {
            xQueueReset(handle_);
        }
    }

    [[nodiscard]] auto size() const noexcept -> size_t {
        return handle_ != nullptr ? uxQueueMessagesWaiting(handle_) : 0;
    }

    [[nodiscard]] auto size_from_isr() const noexcept -> size_t {
        return handle_ != nullptr ? uxQueueMessagesWaitingFromISR(handle_) : 0;
    }

    // Modifiers
    template<class Rep, class Period>
    auto push(
        const_reference value,
        const osal::duration<Rep, Period>& timeout = osal::duration<Rep, Period>::zero()) noexcept
        -> bool {
        const TickType_t ticks_to_wait = duration_to_ticks(timeout);
        return handle_ != nullptr ? xQueueSend(handle_, &value, ticks_to_wait) == pdTRUE : false;
    }

    template<class Dur>
    requires osal::is_duration<Dur>::value
    auto push(const_reference value, const Dur& timeout = Dur::zero()) noexcept -> bool {
        return push(value, timeout);
    }

    auto push_blocking(const_reference value) noexcept -> bool {
        return handle_ != nullptr ? xQueueSend(handle_, &value, portMAX_DELAY) == pdTRUE : false;
    }

    auto push_from_isr(const_reference value, bool* const can_yield = nullptr) noexcept -> bool {
        if(handle_ == nullptr) {
            return false;
        }
        BaseType_t woken = pdFALSE;
        bool popped      = xQueueSendFromISR(handle_, &value, &woken) == pdTRUE;
        if(can_yield != nullptr) {
            *can_yield = woken == pdTRUE;
        }
        return popped;
    }

    template<class Rep, class Period>
    auto pop(
        reference out,
        const osal::duration<Rep, Period>& timeout = osal::duration<Rep, Period>::zero()) noexcept
        -> bool {
        const TickType_t ticks_to_wait = duration_to_ticks(timeout);
        return handle_ != nullptr ? xQueueReceive(handle_, &out, ticks_to_wait) == pdTRUE : false;
    }

    template<class Dur>
    requires osal::is_duration<Dur>::value
    auto pop(reference out, const Dur& timeout = Dur::zero()) noexcept -> bool {
        return pop(out, timeout);
    }

    /*! \brief Blocks until queue has a value to pop.
     *
     *  \param[out] out Reference the output value of the queue is written to.
     *  \return         True if a value was popped without issue.
     */
    auto pop_blocking(reference out) noexcept -> bool {
        return handle_ != nullptr ? xQueueReceive(handle_, &out, portMAX_DELAY) == pdTRUE : false;
    }

    auto pop_from_isr(reference out, bool* const can_yield = nullptr) noexcept -> bool {
        if(handle_ == nullptr) {
            return false;
        }
        BaseType_t woken = pdFALSE;
        bool popped      = xQueueReceiveFromISR(handle_, &out, &woken) == pdTRUE;
        if(can_yield != nullptr) {
            *can_yield = woken == pdTRUE;
        }
        return popped;
    }
private:
    uint8_t storage_[N * sizeof(value_type)];

    StaticQueue_t queue_ {};
    QueueHandle_t handle_ {nullptr};
};

#endif    // ARCH_RISCV

}    // namespace osal
#endif
