#include <gtest/gtest.h>

#include <atomic>
#include <cstdint>

#include "tachyon/core/cache_line.hpp"
#include "tachyon/core/clock.hpp"
#include "tachyon/core/cpu_relax.hpp"

TEST(Core, PaddedFillsWholeCacheLine) {
    EXPECT_EQ(sizeof(tachyon::Padded<std::atomic<int>>), tachyon::kCacheLine);
    EXPECT_EQ(alignof(tachyon::Padded<std::atomic<int>>), tachyon::kCacheLine);
    tachyon::Padded<int> arr[2];
    auto a = reinterpret_cast<std::uintptr_t>(&arr[0]);
    auto b = reinterpret_cast<std::uintptr_t>(&arr[1]);
    EXPECT_EQ(b - a, tachyon::kCacheLine);  // neighbours never share a line
}

TEST(Core, ClockIsMonotonic) {
    std::uint64_t prev = tachyon::now_ns();
    for (int i = 0; i < 100000; ++i) {
        const std::uint64_t now = tachyon::now_ns();
        ASSERT_GE(now, prev);
        prev = now;
    }
}

TEST(Core, RdtscAdvances) {
    const std::uint64_t a = tachyon::rdtsc();
    for (int i = 0; i < 1000; ++i)
        tachyon::cpu_relax();
    EXPECT_GT(tachyon::rdtsc(), a);
}
