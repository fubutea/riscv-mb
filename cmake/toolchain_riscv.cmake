set(CMAKE_TRY_COMPILE_TARGET_TYPE "STATIC_LIBRARY")

set(CMAKE_CXX_COMPILER       "$ENV{XILINX_VITIS}/gnu/riscv/lin/bin/riscv64-unknown-elf-g++")
set(CMAKE_C_COMPILER         "$ENV{XILINX_VITIS}/gnu/riscv/lin/bin/riscv64-unknown-elf-gcc")
set(CMAKE_ASM_COMPILER       "$ENV{XILINX_VITIS}/gnu/riscv/lin/bin/riscv64-unknown-elf-gcc")
set(CMAKE_LINKER             "$ENV{XILINX_VITIS}/gnu/riscv/lin/bin/riscv64-unknown-elf-ld")
set(CMAKE_OBJDUMP            "$ENV{XILINX_VITIS}/gnu/riscv/lin/bin/riscv64-unknown-elf-objdump")
set(ELF_SIZE_TOOL            "$ENV{XILINX_VITIS}/gnu/riscv/lin/bin/riscv64-unknown-elf-size")
set(SYMBOL_INSPECTION_TOOL   "$ENV{XILINX_VITIS}/gnu/riscv/lin/bin/riscv64-unknown-elf-nm")

set(CMAKE_SYSTEM_NAME  "Generic")

function(add_vitis_cxx_system_includes target_name)
    if(NOT TARGET "${target_name}")
        message(FATAL_ERROR "add_vitis_cxx_system_includes: '${target_name}' is not a valid target.")
    endif()

    set(compiler_include_paths
        "$ENV{XILINX_VITIS}/gnu/riscv/lin/riscv32-xilinx-elf/usr/include/c++/13.4.0/"
        "$ENV{XILINX_VITIS}/gnu/riscv/lin/riscv32-xilinx-elf/usr/include/c++/13.4.0/riscv32-xilinx-elf/"
        "$ENV{XILINX_VITIS}/gnu/riscv/lin/riscv32-xilinx-elf/usr/include"
        ${ARGN})

    foreach(inc_dir IN LISTS compiler_include_paths)
        if(EXISTS "${inc_dir}")
            target_compile_options("${target_name}" PRIVATE
                $<$<COMPILE_LANGUAGE:CXX>:-isystem${inc_dir}>)
        endif()
    endforeach()
endfunction()
