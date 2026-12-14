#ifndef CORE_IO_OPERATIONS_HPP
#define CORE_IO_OPERATIONS_HPP

#include <cstddef>
#include <span>

namespace core {
class io_operations {
public:
    virtual ~io_operations()                                         = default;
    virtual auto write(std::span<std::byte> data) -> std::ptrdiff_t  = 0;
    virtual auto read(std::span<std::byte> buffer) -> std::ptrdiff_t = 0;
};
}    // namespace core

#endif
