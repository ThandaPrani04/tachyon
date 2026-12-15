#include <gtest/gtest.h>

#include <string_view>

#include "tachyon/version.hpp"

// Proves the build, the include path and GoogleTest are wired up.
TEST(Smoke, VersionStringMatchesNumbers) {
    EXPECT_EQ(tachyon::kVersionMajor, 0);
    EXPECT_EQ(std::string_view{tachyon::kVersionString}, "0.1.0");
}
