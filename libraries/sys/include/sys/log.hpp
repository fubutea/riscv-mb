#ifndef SYSTEM_LOG_HPP
#define SYSTEM_LOG_HPP

#include <nanoprintf.h>

#include "sys/io_operations.hpp"

namespace sys {

class dev_null final : public io_operations {
public:
    auto write(std::span<std::byte> data) -> std::ptrdiff_t override;

    auto read(std::span<std::byte> buffer) -> std::ptrdiff_t override;
};

class logger {
public:
    logger(io_operations& io_device);

    template<class... Args>
    auto log(const char* fmt, Args... argsj) -> void;

    auto set_io_device(io_operations& io_device) -> void;
private:
    static auto putc(int c, void* ctx) -> void;
    io_operations* io_device_;
};

extern logger sysout;

template<class... Args>
auto logger::log(const char* fmt, Args... args) -> void {
    npf_pprintf(&sys::logger::putc, this, fmt, args...);
}

}    // namespace sys
#endif
