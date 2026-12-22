#ifndef OSAL_ARCHITECTURE_HPP
#define OSAL_ARCHITECTURE_HPP

#define OSAL_ARCH_X64   (0x0)
#define OSAL_ARCH_RISCV (0x1)

#if defined(__riscv)
#define OSAL_PLATFORM_ARCH OSAL_ARCH_RISCV
#elif defined(__linux__) && defined(__STDC_HOSTED__) && (__STDC_HOSTED__ == 1)                     \
    && (defined(__x86_64__) || defined(_M_X64))
#define OSAL_PLATFORM_ARCH OSAL_ARCH_X64
#else
#error "Unsupported architecture."
#endif

namespace osal {
enum class architecture { x64 = OSAL_ARCH_X64, riscv = OSAL_ARCH_RISCV };

#if OSAL_PLATFORM_ARCH == OSAL_ARCH_RISCV
inline constexpr architecture platform_arch = architecture::riscv;
#elif OSAL_PLATFORM_ARCH == OSAL_ARCH_X64
inline constexpr architecture platform_arch = architecture::x64;
#endif

}    // namespace osal

#endif
