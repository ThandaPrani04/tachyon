# Third-party libraries. Use the system package if it is installed
# (Ubuntu: sudo apt install libgtest-dev libbenchmark-dev), otherwise download a pinned release.
include(FetchContent)

if(TACHYON_BUILD_TESTS)
    find_package(GTest CONFIG QUIET)
    if(NOT GTest_FOUND)
        # SYSTEM: our -Werror warnings must not fire inside GoogleTest's headers.
        FetchContent_Declare(googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
            SYSTEM)
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()
endif()

# Benchmarks are pointless with sanitizers on (everything is 2-20x slower).
if(TACHYON_BUILD_BENCH AND TACHYON_SANITIZER STREQUAL "")
    find_package(benchmark CONFIG QUIET)
    if(NOT benchmark_FOUND)
        FetchContent_Declare(benchmark
            URL https://github.com/google/benchmark/archive/refs/tags/v1.9.1.tar.gz
            SYSTEM)
        set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
        set(BENCHMARK_ENABLE_WERROR OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(benchmark)
    endif()
endif()
