cmake_minimum_required(VERSION 3.15)
project(rfmel CXX)

add_subdirectory(ams-vita)
add_subdirectory(ams-math)

add_library(rfmel INTERFACE)
target_compile_features(rfmel INTERFACE cxx_std_20)
target_include_directories(rfmel INTERFACE include)
target_link_libraries(rfmel INTERFACE ams_vita ams_math)

if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    set(RFMEL_BUILD_TESTS_DEFAULT ON)
else()
    set(RFMEL_BUILD_TESTS_DEFAULT OFF)
endif()

option(RFMEL_BUILD_TESTS "Build RF MEL smoke tests" ${RFMEL_BUILD_TESTS_DEFAULT})

if(RFMEL_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
