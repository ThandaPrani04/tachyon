#pragma once
// ThreadPool: N worker threads sharing ONE job queue (mutex + condition var).
//
//   tachyon::ThreadPool pool(4);
//   pool.submit([] { do_work(); });
//   pool.wait_idle();            // until every submitted job has run
//
// Simple and fair, but all workers fight for the same lock. The
// WorkStealingPool fixes that with one queue per worker.
#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <deque>
#include <mutex>
#include <thread>
#include <vector>

#include "tachyon/sched/job.hpp"

namespace tachyon {

class ThreadPool {
public:
    explicit ThreadPool(std::size_t num_threads = std::thread::hardware_concurrency());
    ~ThreadPool();  // drains all pending jobs, then joins the workers

    void submit(Job job);
    void wait_idle();  // block until no job is queued or running
    std::size_t size() const noexcept { return workers_.size(); }

private:
    void worker_loop();

    std::mutex mu_;
    std::condition_variable cv_work_;
    std::condition_variable cv_idle_;
    std::deque<Job> jobs_;
    std::size_t active_ = 0;  // jobs being run right now (guarded by mu_)
    bool stopping_ = false;
    std::vector<std::thread> workers_;
};

}  // namespace tachyon
