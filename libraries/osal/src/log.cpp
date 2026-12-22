#include <cstddef>
#include <span>

#if defined(OSAL_ENABLE_NANOPRINTF)
#define NANOPRINTF_IMPLEMENTATION
#define NANOPRINTF_USE_LARGE_FORMAT_SPECIFIERS       (1)
#define NANOPRINTF_USE_FIELD_WIDTH_FORMAT_SPECIFIERS (1)
#define NANOPRINTF_USE_PRECISION_FORMAT_SPECIFIERS   (1)
#define NANOPRINTF_USE_FLOAT_FORMAT_SPECIFIERS       (0)
#define NANOPRINTF_USE_SMALL_FORMAT_SPECIFIERS       (1)
#define NANOPRINTF_USE_BINARY_FORMAT_SPECIFIERS      (1)
#define NANOPRINTF_USE_WRITEBACK_FORMAT_SPECIFIERS   (0)
#include <nanoprintf.h>
#endif

#include "osal/chrono.hpp"
#include "osal/error.hpp"
#include "osal/io_operations.hpp"
#include "osal/log.hpp"

namespace osal {

auto dev_null::write(std::span<const std::byte> data, [[maybe_unused]] osal::nanoseconds timeout)
    -> osal::io_operations::io_result {
    return osal::io_operations::io_result {.status            = osal::error_code::ok,
                                           .bytes_transferred = data.size()};
}

auto dev_null::read([[maybe_unused]] std::span<std::byte> buffer,
                    [[maybe_unused]] osal::nanoseconds timeout) -> osal::io_operations::io_result {
    return osal::io_operations::io_result {.status = osal::error_code::ok, .bytes_transferred = 0U};
}

static dev_null null_device {};

logger::logger(io_operations& io_device) : io_device_(&io_device) { }

auto logger::set_io_device(io_operations& io_device) -> void {
    io_device_ = &io_device;
}

auto logger::putc(int c, void* ctx) -> void {
    auto* instance = reinterpret_cast<logger*>(ctx);
    instance->io_device_->write(
        std::span<std::byte> {reinterpret_cast<std::byte*>(&c), sizeof(char)});
}

logger sysout {null_device};

}    // namespace osal
