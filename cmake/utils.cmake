function(add_system_includes TARGET)
    set(GNU_PATH
        "gnu/riscv/lin/x86_64-oesdk-linux/usr/lib/riscv32-xilinx-elf/gcc/riscv32-xilinx-elf")
    target_include_directories(${TARGET} SYSTEM PRIVATE
        $<BUILD_INTERFACE:$ENV{XILINX_VITIS}/${GNU_PATH}/13.4.0/include>
        $<BUILD_INTERFACE:$ENV{XILINX_VITIS}/${GNU_PATH}/13.4.0/include-fixed>)
endfunction(add_system_includes)
