#include "tachyon/sched/thread_pool.hpp"

namespace tachyon {

ThreadPool::ThreadPool(std::size_t num_threads) {
    if (num_threads == 0)
        num_threads = 1;
    workers_.reserve(num_threads);
    for (std::size_t i = 0; i < num_threads; ++i) {
        workers_.emplace_back([this] { worker_loop(); });
    }
}

ThreadPool::~ThreadPool() {
    {
        std::lock_guard lock(mu_);
        stopping_ = true;
    }
    cv_work_.notify_all();
    for (auto& t : workers_)
        t.join();
}

void ThreadPool::submit(Job job) {
    {
        std::lock_guard lock(mu_);
        jobs_.push_back(std::move(job));
    }
    cv_work_.notify_one();
}

void ThreadPool::wait_idle() {
    std::unique_lock lock(mu_);
    cv_idle_.wait(lock, [&] { return jobs_.empty() && active_ == 0; });
}

void ThreadPool::worker_loop() {
    std::unique_lock lock(mu_);
    for (;;) {
        // Sleep until there is a job, or we are stopping.
        cv_work_.wait(lock, [&] { return stopping_ || !jobs_.empty(); });
        // Graceful shutdown: keep running jobs until the queue is empty.
        if (jobs_.empty())
            return;  // only reached when stopping_
        Job job = std::move(jobs_.front());
        jobs_.pop_front();
        ++active_;
        lock.unlock();
        job();        // run without holding the lock
        job = Job{};  // destroy captures outside the lock too
        lock.lock();
        --active_;
        if (jobs_.empty() && active_ == 0)
            cv_idle_.notify_all();
    }
}

}  // namespace tachyon
