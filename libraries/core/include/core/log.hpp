#ifndef CORE_LOG_HPP
#define CORE_LOG_HPP

#include <cstddef>
#include <nanoprintf.h>

#include <osal/mutex.hpp>

#include "core/io_operations.hpp"

namespace core {

class dev_null final : public io_operations {
public:
    auto write(std::span<const std::byte> data,
               osal::nanoseconds timeout = osal::nanoseconds::zero())
        -> core::io_operations::io_result override;

    auto read(std::span<std::byte> buffer, osal::nanoseconds timeout = osal::nanoseconds::zero())
        -> core::io_operations::io_result override;
};

class logger {
public:
    logger(io_operations& io_device);

    template<class... Args>
    auto log(const char* fmt, Args... argsj) -> void;

    auto set_io_device(io_operations& io_device) -> void;
private:
    static auto putc(int c, void* ctx) -> void;

    io_operations* io_device_ {};
    osal::mutex mutex_ {};
};

extern logger sysout;

template<class... Args>
auto logger::log(const char* fmt, Args... args) -> void {
    osal::lock_guard guard {mutex_};
    npf_pprintf(&core::logger::putc, this, fmt, args...);
}

}    // namespace core
#endif
