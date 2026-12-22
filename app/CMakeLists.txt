project(riscv_mb_app)

set(SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/boot.S"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/freertos.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/system.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:${COMMON_CXX_WARNINGS} ${COMMON_CXX_FLAGS}>
    $<$<COMPILE_LANGUAGE:C>:${COMMON_C_WARNINGS} ${COMMON_C_FLAGS}>)

target_link_options(${PROJECT_NAME} PRIVATE
    ${COMMON_LINK_OPTIONS}
    "-T${CMAKE_CURRENT_SOURCE_DIR}/lscript.ld"
    "-Wl,-Map=$<TARGET_FILE:${PROJECT_NAME}>.map")

target_include_directories(${PROJECT_NAME} SYSTEM PRIVATE
    $<BUILD_INTERFACE:${BSP_INCLUDE_PATH}>)

add_vitis_cxx_system_includes(${PROJECT_NAME})

target_include_directories(${PROJECT_NAME} PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>/src)

target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROJECT_NAMESPACE}::osal
    ${PROJECT_NAMESPACE}::drivers
    ${PROJECT_NAMESPACE}::freertos_config
    freertos_kernel)

# Post-processing of ELF file.
add_custom_target(${PROJECT_NAME}_diagnostics ALL
    COMMAND ${ELF_SIZE_TOOL} $<TARGET_FILE:${PROJECT_NAME}>
    COMMAND ${SYMBOL_INSPECTION_TOOL} --size-sort -C $<TARGET_FILE:${PROJECT_NAME}>
        > "$<TARGET_FILE:${PROJECT_NAME}>.sz"
    COMMAND ${CMAKE_OBJDUMP} -d -S $<TARGET_FILE:${PROJECT_NAME}> > "$<TARGET_FILE:${PROJECT_NAME}>.s"
)
