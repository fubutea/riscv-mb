project(mtl_tests LANGUAGES CXX)

add_executable(${PROJECT_NAME}
    "${CMAKE_CURRENT_SOURCE_DIR}/src/chrono.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

target_link_libraries(${PROJECT_NAME} PUBLIC
    ${PROJECT_NAMESPACE}::mtl
    doctest)

target_compile_options(${PROJECT_NAME} PUBLIC
    $<$<COMPILE_LANGUAGE:CXX>:${COMMON_CXX_WARNINGS} ${COMMON_CXX_FLAGS}>
    $<$<COMPILE_LANGUAGE:C>:${COMMON_C_WARNINGS} ${COMMON_C_FLAGS}>)

add_test(NAME ${PROJECT_NAME}
    COMMAND ${PROJECT_NAME})
