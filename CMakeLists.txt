cmake_minimum_required(VERSION 3.26)
project(riscv_mb LANGUAGES ASM C CXX)

include(cmake/compiler_flags.cmake)
include(cmake/compiler_warnings.cmake)
include(cmake/utils.cmake)

if(NOT DEFINED ENV{XILINX_VITIS})
    message(FATAL_ERROR "Xilinx toolchain not sourced.")
endif()

set(BSP_INCLUDE_PATH
    "${CMAKE_CURRENT_SOURCE_DIR}/firmware/vitis_ws/platform/export/platform/sw/standalone_microblaze_riscv_0/include")

set(PROJECT_NAMESPACE "3sm")
set(FREERTOS_PORT "GCC_RISC_V_GENERIC" CACHE STRING "" FORCE)
set(FREERTOS_RISCV_EXTENSION "RISCV_no_extensions" CACHE STRING "" FORCE)

add_library(nanoprintf INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/nanoprintf/nanoprintf.h)
target_include_directories(nanoprintf SYSTEM INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/dependencies/nanoprintf>)

if(${ARCHITECTURE} STREQUAL "x64")
    if(${CORE_WITH_TESTS})
        enable_testing()
        add_subdirectory(dependencies/doctest)
        add_subdirectory(dependencies/fakeit)
    endif()
    add_subdirectory(libraries/core)
    add_subdirectory(libraries/osal)
else()
    add_subdirectory(libraries/freertos_config)
    add_subdirectory(dependencies/freertos SYSTEM)
    add_subdirectory(libraries/osal)
    add_subdirectory(libraries/drivers)
    add_subdirectory(libraries/core)
    add_subdirectory(app)

    target_compile_options(freertos_kernel PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:${COMMON_CXX_WARNINGS} ${COMMON_CXX_FLAGS}>
    $<$<COMPILE_LANGUAGE:C>:${COMMON_C_WARNINGS} ${COMMON_C_FLAGS}>)
endif()

message(STATUS "BINARY DIR: ${CMAKE_BINARY_DIR}")
add_custom_target(compile_commands_symlink ALL
    COMMAND ln -snf ${CMAKE_BINARY_DIR}/compile_commands.json
        "${CMAKE_CURRENT_SOURCE_DIR}/compile_commands.json"
    COMMENT "Creating symlink to ${CMAKE_BINARY_DIR}/compile_commands.json")

add_dependencies(compile_commands_symlink core)
