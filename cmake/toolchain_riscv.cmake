set(CMAKE_TRY_COMPILE_TARGET_TYPE "STATIC_LIBRARY")

set(CMAKE_CXX_COMPILER "$ENV{XILINX_VITIS}/gnu/riscv/lin/bin/riscv64-unknown-elf-g++")
set(CMAKE_C_COMPILER   "$ENV{XILINX_VITIS}/gnu/riscv/lin/bin/riscv64-unknown-elf-gcc")
set(CMAKE_LINKER       "$ENV{XILINX_VITIS}/gnu/riscv/lin/bin/riscv64-unknown-elf-ld")
