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

find_package(Threads REQUIRED)

# Templates live in headers (include/tachyon/); normal classes in src/.
add_library(tachyon
    src/sched/thread_pool.cpp)
add_library(tachyon::tachyon ALIAS tachyon)
target_include_directories(tachyon PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(tachyon PUBLIC cxx_std_20)
target_link_libraries(tachyon PUBLIC Threads::Threads)
tachyon_set_warnings(tachyon)

if(TACHYON_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
if(TACHYON_BUILD_BENCH AND TACHYON_SANITIZER STREQUAL "")
    add_subdirectory(bench)
endif()
