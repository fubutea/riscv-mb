#include <cstddef>

// provide empty stubs so del_ops from libstdc++ is not pulled in.

void operator delete(void*) noexcept { }

void operator delete(void*, std::size_t) noexcept { }

void operator delete[](void*) noexcept { }

void operator delete[](void*, std::size_t) noexcept { }

extern "C" {
[[noreturn]] void __wrap__exit([[maybe_unused]] int status) {
    __builtin_trap();
}

[[noreturn]] void __wrap_exit([[maybe_unused]] int status) {
    __builtin_trap();
}

int __wrap_atexit([[maybe_unused]] void (*func)(void)) noexcept {
    // pretend registration was successful.
    return 0;
}
}
