if(${ARCHITECTURE} STREQUAL "x64")
    set(COMMON_C_FLAGS "-std=c11")

    set(COMMON_CXX_FLAGS "-std=c++20")
else()
    set(COMMON_C_FLAGS
    "-std=c11"
    "-march=rv32ima_zicsr_zifencei"
    "-mabi=ilp32")
    #    "-march=rv32imacb_zicsr_zifencei_zbc"
    #    "-mabi=ilp32")

    set(COMMON_CXX_FLAGS
    "-std=c++20"
    "-ffreestanding"
    "-fno-exceptions"
    "-fdata-sections"
    "-ffunction-sections"
    "-fno-rtti"
    "-march=rv32ima_zicsr_zifencei"
    "-mabi=ilp32")
    #"-march=rv32imacb_zicsr_zifencei_zbc"
    #    "-mabi=ilp32")

    set(COMMON_LINK_OPTIONS
    "-Wl,--gc-sections")
endif()
