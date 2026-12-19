#pragma once
// MutexQueue: the simple, slow baseline.
//
// A std::deque guarded by one std::mutex. Every push and pop takes the lock,
// so two threads always wait for each other. We measure every lock-free queue
// against this one ("what was your baseline?").
// Not copyable: std::mutex and std::condition_variable already forbid it.
#include <condition_variable>
#include <cstddef>
#include <deque>
#include <mutex>

namespace tachyon {

template <typename T>
class MutexQueue {
public:
    explicit MutexQueue(std::size_t capacity) : capacity_(capacity) {}

    // Returns false if the queue is full. Never blocks (except on the lock).
    template <typename U>
    bool try_push(U&& v) {
        {
            std::lock_guard lock(mu_);
            if (items_.size() == capacity_)
                return false;
            items_.push_back(std::forward<U>(v));
        }
        not_empty_.notify_one();
        return true;
    }

    // Returns false if the queue is empty.
    bool try_pop(T& out) {
        {
            std::lock_guard lock(mu_);
            if (items_.empty())
                return false;
            out = std::move(items_.front());
            items_.pop_front();
        }
        not_full_.notify_one();
        return true;
    }

    // Blocking versions: sleep until there is room / an item.
    template <typename U>
    void push(U&& v) {
        {
            std::unique_lock lock(mu_);
            not_full_.wait(lock, [&] { return items_.size() < capacity_; });
            items_.push_back(std::forward<U>(v));
        }
        not_empty_.notify_one();
    }

    T pop() {
        T out;
        {
            std::unique_lock lock(mu_);
            not_empty_.wait(lock, [&] { return !items_.empty(); });
            out = std::move(items_.front());
            items_.pop_front();
        }
        not_full_.notify_one();
        return out;
    }

    std::size_t size() const {
        std::lock_guard lock(mu_);
        return items_.size();
    }
    std::size_t capacity() const noexcept { return capacity_; }

private:
    mutable std::mutex mu_;
    std::condition_variable not_empty_;
    std::condition_variable not_full_;
    std::deque<T> items_;
    std::size_t capacity_;
};

}  // namespace tachyon
