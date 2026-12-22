project(tests_libcore)

set(SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/duration.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ipv4_address.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/mac_address.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/stopwatch.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/system_clock.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/time_point.cpp"
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME} PUBLIC
    ${PROJECT_NAMESPACE}::osal
    nanoprintf
    doctest
    FakeIt::FakeIt-doctest)

target_compile_options(${PROJECT_NAME} PUBLIC
    $<$<COMPILE_LANGUAGE:CXX>:${COMMON_CXX_WARNINGS} ${COMMON_CXX_FLAGS}>
    $<$<COMPILE_LANGUAGE:C>:${COMMON_C_WARNINGS} ${COMMON_C_FLAGS}>)

add_test(NAME ${PROJECT_NAME}
    COMMAND ${PROJECT_NAME})
