if(${ARCHITECTURE} STREQUAL "x64")
    set(COMMON_C_FLAGS "-std=c11")

    set(COMMON_CXX_FLAGS "-std=c++20")
else()
    set(COMMON_C_FLAGS
    "-std=c11"
    "-nostdlib"
    "-ffreestanding"
    "-march=rv32ima_zicsr_zifencei"
    "-mabi=ilp32")

    set(COMMON_CXX_FLAGS
    "-std=c++20"
    "-nostdlib"
    "-ffreestanding"
    "-fno-exceptions"
    "-fdata-sections"
    "-ffunction-sections"
    "-fno-use-cxa-atexit"
    "-fno-rtti"
    "-march=rv32ima_zicsr_zifencei"
    "-mabi=ilp32")

    set(COMMON_LINK_OPTIONS
    "-Wl,--wrap=exit"
    "-Wl,--wrap=_exit"
    "-Wl,--wrap=atexit"
    "-Wl,--build-id=none"
    "-Wl,--gc-sections")
endif()
