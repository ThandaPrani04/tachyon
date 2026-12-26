#include <gtest/gtest.h>

#include <array>
#include <memory>

#include "tachyon/sched/job.hpp"

TEST(Job, SmallLambdaIsInline) {
    int x = 0;
    tachyon::Job j([&x] { ++x; });
    EXPECT_TRUE(j.is_inline());
    j();
    EXPECT_EQ(x, 1);
}

TEST(Job, LargeLambdaGoesToHeap) {
    std::array<char, 200> big{};
    big[0] = 42;
    int seen = 0;
    tachyon::Job j([big, &seen] { seen = big[0]; });
    EXPECT_FALSE(j.is_inline());
    j();
    EXPECT_EQ(seen, 42);
}

TEST(Job, MoveTransfersOwnership) {
    int x = 0;
    tachyon::Job a([&x] { x = 5; });
    tachyon::Job b(std::move(a));
    EXPECT_FALSE(a);  // NOLINT: checking moved-from state on purpose
    EXPECT_TRUE(b);
    b();
    EXPECT_EQ(x, 5);
    tachyon::Job c;
    c = std::move(b);
    c();
    EXPECT_EQ(x, 5);
}

TEST(Job, DestroysCapturesExactlyOnce) {
    auto p = std::make_shared<int>(1);
    {
        tachyon::Job a([p] {});
        EXPECT_EQ(p.use_count(), 2);
        tachyon::Job b(std::move(a));
        EXPECT_EQ(p.use_count(), 2);
    }
    EXPECT_EQ(p.use_count(), 1);
}

TEST(Job, MoveOnlyCapture) {
    auto up = std::make_unique<int>(9);
    int seen = 0;
    tachyon::Job j([u = std::move(up), &seen] { seen = *u; });
    j();
    EXPECT_EQ(seen, 9);
}
