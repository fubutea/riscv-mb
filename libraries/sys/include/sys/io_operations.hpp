#ifndef SYSTEM_IO_OPERATIONS_HPP
#define SYSTEM_IO_OPERATIONS_HPP

#include <cstddef>
#include <span>

namespace sys {
class io_operations {
public:
    virtual ~io_operations()                                         = default;
    virtual auto write(std::span<std::byte> data) -> std::ptrdiff_t  = 0;
    virtual auto read(std::span<std::byte> buffer) -> std::ptrdiff_t = 0;
};
}    // namespace sys

#endif
