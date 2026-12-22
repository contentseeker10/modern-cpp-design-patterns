cmake_minimum_required(VERSION 3.28...4.3)

project(ModernCppDesignPatterns LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# --- GoogleTest ---
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.18.0
    GIT_SHALLOW    TRUE
)

# --- Google Benchmark ---
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    benchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG        v1.10.0
    GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(googletest benchmark)

enable_testing()
include(GoogleTest)

if(MSVC)
    add_compile_options(/W4 /permissive- /utf-8)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

include_guard(GLOBAL)

option(ENABLE_CLANG_TIDY "Run clang-tidy during compilation" OFF)

if(ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE NAMES clang-tidy)
    if(CLANG_TIDY_EXE)
        set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
        if(MSVC)
            list(APPEND CMAKE_CXX_CLANG_TIDY "--extra-arg=/EHsc")
        endif()
    else()
        message(FATAL_ERROR "ENABLE_CLANG_TIDY is ON, but clang-tidy was not found")
    endif()
endif()

# --- Add new pattern to build ---
# Directory and files must already exist
function(add_pattern category name)
    set(dir "${CMAKE_CURRENT_SOURCE_DIR}/patterns/${category}/${name}")

    if(EXISTS "${dir}/${name}_test.cpp")
        add_executable(${name}_test "${dir}/${name}_test.cpp")
        target_link_libraries(${name}_test PRIVATE GTest::gtest_main)
        target_include_directories(${name}_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
        gtest_discover_tests(${name}_test)
    endif()

    if(EXISTS "${dir}/${name}_benchmark.cpp")
        add_executable(${name}_benchmark "${dir}/${name}_benchmark.cpp")
        target_link_libraries(${name}_benchmark PRIVATE benchmark::benchmark_main)
        target_include_directories(${name}_benchmark PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    endif()

endfunction()

add_pattern(behavioral strategy)