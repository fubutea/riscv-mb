project(core)

set(SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/log.cpp")

add_library(${PROJECT_NAME} ${SOURCES})
add_library(${PROJECT_NAMESPACE}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:${COMMON_CXX_WARNINGS} ${COMMON_CXX_FLAGS}>
    $<$<COMPILE_LANGUAGE:C>:${COMMON_C_WARNINGS} ${COMMON_C_FLAGS}>)

if(NOT ${ARCHITECTURE} STREQUAL "x64")
    add_vitis_cxx_system_includes(${PROJECT_NAME})
endif()

target_include_directories(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

target_link_libraries(${PROJECT_NAME} PUBLIC
    ${PROJECT_NAMESPACE}::osal
    nanoprintf)

if(${CORE_WITH_TESTS})
    enable_testing()
    add_subdirectory(tests)
endif()
