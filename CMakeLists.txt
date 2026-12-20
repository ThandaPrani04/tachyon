cmake_minimum_required(VERSION 3.25)
project(tachyon VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(TACHYON_BUILD_TESTS "Build unit tests" ON)
option(TACHYON_BUILD_BENCH "Build benchmarks (skipped in sanitizer builds)" ON)
set(TACHYON_SANITIZER "" CACHE STRING "address | undefined | thread | (empty)")

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
include(CompilerWarnings)
include(Sanitizers)
include(Dependencies)

# Header-only for now: the .cpp files arrive with the thread pool (Step 11).
add_library(tachyon INTERFACE)
add_library(tachyon::tachyon ALIAS tachyon)
target_include_directories(tachyon INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(tachyon INTERFACE cxx_std_20)

if(TACHYON_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
if(TACHYON_BUILD_BENCH AND TACHYON_SANITIZER STREQUAL "")
    add_subdirectory(bench)
endif()
