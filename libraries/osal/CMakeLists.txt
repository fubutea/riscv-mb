project(osal)

option(OSAL_ENABLE_NANOPRINTF "Use nanoprintf for formatted logging, else a stub is used" ON)

set(SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/mutex.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/log.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/stdlib_stubs.cpp"
)

add_library(${PROJECT_NAME} ${SOURCES})
add_library(${PROJECT_NAMESPACE}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:${COMMON_CXX_WARNINGS} ${COMMON_CXX_FLAGS}>
    $<$<COMPILE_LANGUAGE:C>:${COMMON_C_WARNINGS} ${COMMON_C_FLAGS}>)

target_include_directories(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

if(OSAL_ENABLE_NANOPRINTF)
    target_compile_definitions(${PROJECT_NAME} PUBLIC OSAL_ENABLE_NANOPRINTF)
    target_link_libraries(${PROJECT_NAME} PUBLIC nanoprintf)
endif()

if(NOT ${ARCHITECTURE} STREQUAL "x64")
    add_vitis_cxx_system_includes(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PUBLIC
        freertos_kernel)
endif()

if(${OSAL_WITH_TESTS})
    enable_testing()
    add_subdirectory(tests)
endif()
