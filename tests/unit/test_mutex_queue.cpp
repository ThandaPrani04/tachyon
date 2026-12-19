#include <gtest/gtest.h>

#include <thread>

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

// One producer thread, one consumer (this thread), blocking push/pop.
TEST(MutexQueue, BlockingTwoThreads) {
    tachyon::MutexQueue<int> q(16);
    constexpr int kN = 100000;
    std::thread producer([&] {
        for (int i = 0; i < kN; ++i)
            q.push(i);
    });
    long long sum = 0;
    for (int i = 0; i < kN; ++i) {
        const int v = q.pop();
        ASSERT_EQ(v, i);
        sum += v;
    }
    producer.join();
    EXPECT_EQ(sum, static_cast<long long>(kN) * (kN - 1) / 2);
}
