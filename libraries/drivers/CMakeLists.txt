project(drivers)

set(SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/axi_gpio.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/axi_intc.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/axi_timer.cpp"
    #"${CMAKE_CURRENT_SOURCE_DIR}/src/axi_uart16550.cpp"
    # "${CMAKE_CURRENT_SOURCE_DIR}/src/cadence_gem.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/uart.cpp")

add_library(${PROJECT_NAME} ${SOURCES})
add_library(${PROJECT_NAMESPACE}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:${COMMON_CXX_WARNINGS} ${COMMON_CXX_FLAGS}>
    $<$<COMPILE_LANGUAGE:C>:${COMMON_C_WARNINGS} ${COMMON_C_FLAGS}>)

add_vitis_cxx_system_includes(${PROJECT_NAME})

target_include_directories(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

target_link_libraries(${PROJECT_NAME} PUBLIC
    ${PROJECT_NAMESPACE}::osal
    ${PROJECT_NAMESPACE}::core
    freertos_kernel)

