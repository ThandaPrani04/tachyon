# Third-party libraries. Use the system package if it is installed
# (Ubuntu: sudo apt install libgtest-dev), otherwise download a pinned release.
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
