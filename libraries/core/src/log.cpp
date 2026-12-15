#include <cstddef>
#include <span>

#define NANOPRINTF_IMPLEMENTATION
#define NANOPRINTF_USE_LARGE_FORMAT_SPECIFIERS       (1)
#define NANOPRINTF_USE_FIELD_WIDTH_FORMAT_SPECIFIERS (1)
#define NANOPRINTF_USE_PRECISION_FORMAT_SPECIFIERS   (1)
#define NANOPRINTF_USE_FLOAT_FORMAT_SPECIFIERS       (0)
#define NANOPRINTF_USE_SMALL_FORMAT_SPECIFIERS       (1)
#define NANOPRINTF_USE_BINARY_FORMAT_SPECIFIERS      (1)
#define NANOPRINTF_USE_WRITEBACK_FORMAT_SPECIFIERS   (0)
#include <nanoprintf.h>

#include "core/chrono.hpp"
#include "core/io_operations.hpp"
#include "core/log.hpp"

namespace core {
auto dev_null::write(std::span<std::byte> data) -> std::ptrdiff_t {
    return static_cast<std::ptrdiff_t>(data.size());
}

auto dev_null::read([[maybe_unused]] std::span<std::byte> buffer) -> std::ptrdiff_t {
    return 0;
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
