project(mtl LANGUAGES CXX)

add_library(${PROJECT_NAME} INTERFACE)

add_library(${PROJECT_NAMESPACE}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_include_directories(${PROJECT_NAME} INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

target_compile_options(${PROJECT_NAME} INTERFACE
    $<$<COMPILE_LANGUAGE:CXX>:${COMMON_CXX_WARNINGS} ${COMMON_CXX_FLAGS}>
    $<$<COMPILE_LANGUAGE:C>:${COMMON_C_WARNINGS} ${COMMON_C_FLAGS}>)

if(${MTL_WITH_TESTS})
    enable_testing()
    add_subdirectory(tests)
endif()

