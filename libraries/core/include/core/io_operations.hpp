#ifndef CORE_IO_OPERATIONS_HPP
#define CORE_IO_OPERATIONS_HPP

#include <cstddef>
#include <span>

#include <osal/chrono.hpp>

namespace core {

class io_operations {
public:
    enum class io_status { ok, invalid_arg, timeout, not_available };

    struct io_result {
        io_status status;
        size_t bytes_transferred;
    };
    enum class operating_mode {
        blocking,
        blocking_timed,
        non_blocking,
    };

    virtual ~io_operations() = default;

    virtual auto write(std::span<std::byte> data,
                       osal::nanoseconds timeout = osal::nanoseconds::zero()) -> io_result = 0;

    virtual auto read(std::span<std::byte> buffer,
                      osal::nanoseconds timeout = osal::nanoseconds::zero()) -> io_result = 0;
};
}    // namespace core

#endif
