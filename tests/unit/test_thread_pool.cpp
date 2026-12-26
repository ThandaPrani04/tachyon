#include <gtest/gtest.h>

#include <atomic>
#include <vector>

#include "tachyon/sched/thread_pool.hpp"

TEST(ThreadPool, RunsEveryJobExactlyOnce) {
    constexpr int kJobs = 1'000'000;
    std::vector<std::atomic<int>> hits(kJobs);
    {
        tachyon::ThreadPool pool(4);
        for (int i = 0; i < kJobs; ++i) {
            pool.submit([&hits, i] {
                hits[static_cast<std::size_t>(i)].fetch_add(1, std::memory_order_relaxed);
            });
        }
        pool.wait_idle();
    }
    for (auto& h : hits)
        ASSERT_EQ(h.load(), 1);
}

TEST(ThreadPool, DestructorDrainsPendingJobs) {
    std::atomic<int> count{0};
    {
        tachyon::ThreadPool pool(2);
        for (int i = 0; i < 1000; ++i)
            pool.submit([&] { count.fetch_add(1); });
    }  // no wait_idle(): the destructor must still run them all
    EXPECT_EQ(count.load(), 1000);
}

TEST(ThreadPool, JobsCanSubmitJobs) {
    std::atomic<int> count{0};
    tachyon::ThreadPool pool(3);
    for (int i = 0; i < 100; ++i) {
        pool.submit([&] {
            count.fetch_add(1);
            pool.submit([&] { count.fetch_add(1); });
        });
    }
    pool.wait_idle();
    EXPECT_EQ(count.load(), 200);
}
