#ifndef OSAL_ARCHITECTURE_HPP
#define OSAL_ARCHITECTURE_HPP

namespace osal {
enum class architecture { x64 = 0x0, riscv = 0x1 };
#define ARCH_X64   (0x0)
#define ARCH_RISCV (0x1)

#ifdef __riscv
inline constexpr architecture platform_arch = architecture::riscv;
#define PLATFORM_ARCH ARCH_RISCV
#elif defined(__linux__) && defined(__STDC_HOSTED__) && __STDC_HOSTED__ == 1
inline constexpr architecture platform_arch = architecture::x64;
#define PLATFORM_ARCH ARCH_X64
#else
#error "Invalid platform."
#endif

#if !defined(PLATFORM_ARCH)
#error "PLATFORM_ARCH not defined."
#endif

}    // namespace osal

#endif
