#ifndef OSAL_TYPES_HPP
#define OSAL_TYPES_HPP

#include <concepts>
#include <cstdint>

#include "osal/architecture.hpp"

#if PLATFORM_ARCH == ARCH_RISCV
extern "C" {
#include <FreeRTOS.h>
}
#endif

// clang-format off
template <std::integral T>
consteval auto type_to_stdint() {
    if constexpr (std::unsigned_integral<T>) {
        if constexpr (sizeof(T) == 1) return uint8_t{};
        else if constexpr (sizeof(T) == 2) return uint16_t{};
        else if constexpr (sizeof(T) == 4) return uint32_t{};
        else if constexpr (sizeof(T) == 8) return uint64_t{};
    } else if constexpr (std::signed_integral<T>) {
        if constexpr (sizeof(T) == 1) return int8_t{};
        else if constexpr (sizeof(T) == 2) return int16_t{};
        else if constexpr (sizeof(T) == 4) return int32_t{};
        else if constexpr (sizeof(T) == 8) return int64_t{};
    }
}

// clang-format on
#if PLATFORM_ARCH == ARCH_RISCV
using base_type  = decltype(type_to_stdint<BaseType_t>());
using ubase_type = decltype(type_to_stdint<UBaseType_t>());
using tick_type  = ubase_type;
#elif PLATFORM_ARCH == ARCH_X64
using base_type  = decltype(type_to_stdint<int64_t>());
using ubase_type = decltype(type_to_stdint<uint64_t>());
using tick_type  = ubase_type;
#endif

#endif
