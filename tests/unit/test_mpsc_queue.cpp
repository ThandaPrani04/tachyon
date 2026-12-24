#include <gtest/gtest.h>

#include <memory>
#include <string>

#include "tachyon/queue/mpsc_queue.hpp"

TEST(MpscQueue, EmptyAtStart) {
    tachyon::MpscQueue<int> q;
    int v;
    EXPECT_TRUE(q.empty());
    EXPECT_FALSE(q.try_pop(v));
}

TEST(MpscQueue, SingleThreadFifo) {
    tachyon::MpscQueue<int> q;
    for (int i = 0; i < 1000; ++i)
        q.push(i);
    for (int i = 0; i < 1000; ++i) {
        int v = -1;
        ASSERT_TRUE(q.try_pop(v));
        EXPECT_EQ(v, i);
    }
    EXPECT_TRUE(q.empty());
}

TEST(MpscQueue, DestructorFreesRemainingItems) {
    // Run under ASan: nothing may leak.
    tachyon::MpscQueue<std::string> q;
    for (int i = 0; i < 100; ++i)
        q.push(std::string(64, 'a'));
}

TEST(MpscQueue, MoveOnlyValues) {
    tachyon::MpscQueue<std::unique_ptr<int>> q;
    q.push(std::make_unique<int>(7));
    std::unique_ptr<int> out;
    ASSERT_TRUE(q.try_pop(out));
    EXPECT_EQ(*out, 7);
}
