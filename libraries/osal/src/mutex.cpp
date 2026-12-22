#include "osal/mutex.hpp"

#if OSAL_PLATFORM_ARCH == OSAL_ARCH_RISCV
extern "C" {
#include <FreeRTOS.h>
#include <queue.h>
}

namespace osal {
mutex::mutex() noexcept {
    handle_ = xSemaphoreCreateMutexStatic(&storage_);
}

mutex::~mutex() noexcept {
    if(handle_ == nullptr) {
        return;
    }
    vSemaphoreDelete(handle_);
    handle_ = nullptr;
}

auto mutex::lock() noexcept -> void {
    if(handle_ == nullptr) {
        return;
    }
    (void) xSemaphoreTake(handle_, portMAX_DELAY);
}

auto mutex::unlock() noexcept -> void {
    if(handle_ == nullptr) {
        return;
    }
    xSemaphoreGive(handle_);
}

auto mutex::try_lock() noexcept -> bool {
    if(handle_ == nullptr) {
        return false;
    }
    return xSemaphoreTake(handle_, 0) == pdPASS;
}
}    // namespace osal

#endif
