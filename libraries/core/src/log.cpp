#include <cstddef>
#include <span>

#include <osal/chrono.hpp>

#include "core/io_operations.hpp"
#include "core/log.hpp"

#define NANOPRINTF_IMPLEMENTATION
#define NANOPRINTF_USE_LARGE_FORMAT_SPECIFIERS       (1)
#define NANOPRINTF_USE_FIELD_WIDTH_FORMAT_SPECIFIERS (1)
#define NANOPRINTF_USE_PRECISION_FORMAT_SPECIFIERS   (1)
#define NANOPRINTF_USE_FLOAT_FORMAT_SPECIFIERS       (0)
#define NANOPRINTF_USE_SMALL_FORMAT_SPECIFIERS       (1)
#define NANOPRINTF_USE_BINARY_FORMAT_SPECIFIERS      (1)
#define NANOPRINTF_USE_WRITEBACK_FORMAT_SPECIFIERS   (0)
#include <nanoprintf.h>

namespace core {

auto dev_null::write(std::span<std::byte> data, [[maybe_unused]] osal::nanoseconds timeout)
    -> core::io_operations::io_result {

    return core::io_operations::io_result {.status            = core::io_operations::io_status::ok,
                                           .bytes_transferred = data.size()};
}

auto dev_null::read([[maybe_unused]] std::span<std::byte> buffer,
                    [[maybe_unused]] osal::nanoseconds timeout) -> core::io_operations::io_result {
    return core::io_operations::io_result {.status            = io_operations::io_status::ok,
                                           .bytes_transferred = 0U};
}

static dev_null nulldevice {};

logger::logger(io_operations& io_device) : io_device_(&io_device) { }

auto logger::set_io_device(io_operations& io_device) -> void {
    io_device_ = &io_device;
}

auto logger::putc(int c, void* ctx) -> void {
    auto* instance = reinterpret_cast<logger*>(ctx);
    instance->io_device_->write(
        std::span<std::byte> {reinterpret_cast<std::byte*>(&c), sizeof(char)});
}

logger sysout {nulldevice};

}    // namespace core
