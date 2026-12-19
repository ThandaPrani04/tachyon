#include <gtest/gtest.h>

#include "tachyon/queue/mutex_queue.hpp"

TEST(MutexQueue, PushPopInOrder) {
    tachyon::MutexQueue<int> q(4);
    for (int i = 0; i < 4; ++i)
        EXPECT_TRUE(q.try_push(i));
    EXPECT_FALSE(q.try_push(99));  // full
    for (int i = 0; i < 4; ++i) {
        int v = -1;
        ASSERT_TRUE(q.try_pop(v));
        EXPECT_EQ(v, i);
    }
    int v;
    EXPECT_FALSE(q.try_pop(v));  // empty
}

TEST(MutexQueue, SizeAndCapacity) {
    tachyon::MutexQueue<int> q(3);
    EXPECT_EQ(q.capacity(), 3U);
    EXPECT_EQ(q.size(), 0U);
    q.push(1);
    q.push(2);
    EXPECT_EQ(q.size(), 2U);
    EXPECT_EQ(q.pop(), 1);
    EXPECT_EQ(q.size(), 1U);
}
