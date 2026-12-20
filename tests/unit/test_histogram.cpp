#include <gtest/gtest.h>

#include "bench/common/latency_histogram.hpp"

TEST(LatencyHistogram, PercentilesOnKnownData) {
    tachyon::bench::LatencyHistogram h;
    for (int i = 1; i <= 1000; ++i)
        h.add(i);  // 1..1000 ns
    EXPECT_DOUBLE_EQ(h.percentile(50), 500);
    EXPECT_DOUBLE_EQ(h.percentile(99), 990);
    EXPECT_DOUBLE_EQ(h.percentile(99.9), 999);
    EXPECT_DOUBLE_EQ(h.percentile(100), 1000);
    EXPECT_DOUBLE_EQ(h.min(), 1);
    EXPECT_NEAR(h.mean(), 500.5, 1e-9);
}

TEST(LatencyHistogram, EmptyIsZero) {
    tachyon::bench::LatencyHistogram h;
    EXPECT_EQ(h.count(), 0u);
    EXPECT_DOUBLE_EQ(h.percentile(99), 0);
}
