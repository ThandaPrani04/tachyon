#pragma once
// SpscQueue (v3, final): padded counters + cached opposite index.
//
// In V2 the producer still reads head_ (the consumer's line) on EVERY push.
// Here the producer keeps a private copy, cached_head_. It only re-reads the
// real head_ when the copy says "full". Example with N = 1024: the producer
// reads head_ roughly once per 1024 pushes instead of 1024 times.
// The consumer does the same with cached_tail_.
#include <array>
#include <atomic>
#include <cstddef>
#include <utility>

#include "tachyon/core/cache_line.hpp"

namespace tachyon {

template <typename T, std::size_t N>
class SpscQueue {
    static_assert(N >= 2 && (N & (N - 1)) == 0, "N must be a power of two");

public:
    // Producer thread only.
    template <typename U>
    bool try_push(U&& v) {
        const std::size_t t = tail_.load(std::memory_order_relaxed);  // own counter
        if (t - cached_head_ == N) {
            // Looks full: refresh our copy. acquire pairs with the consumer's
            // release, so it has finished reading the slot we will overwrite.
            cached_head_ = head_.load(std::memory_order_acquire);
            if (t - cached_head_ == N)
                return false;
        }
        buf_[t & (N - 1)] = std::forward<U>(v);
        tail_.store(t + 1, std::memory_order_release);  // publish the slot
        return true;
    }

    // Consumer thread only.
    bool try_pop(T& out) {
        const std::size_t h = head_.load(std::memory_order_relaxed);  // own counter
        if (h == cached_tail_) {
            // Looks empty: refresh. acquire makes the slot contents visible.
            cached_tail_ = tail_.load(std::memory_order_acquire);
            if (h == cached_tail_)
                return false;
        }
        out = std::move(buf_[h & (N - 1)]);
        head_.store(h + 1, std::memory_order_release);  // hand the slot back
        return true;
    }

    std::size_t size_approx() const noexcept {
        return tail_.load(std::memory_order_acquire) - head_.load(std::memory_order_acquire);
    }
    static constexpr std::size_t capacity() noexcept { return N; }

private:
    // Producer's cache line: what it writes and its private copy of head.
    alignas(kCacheLine) std::atomic<std::size_t> tail_{0};
    std::size_t cached_head_{0};
    // Consumer's cache line.
    alignas(kCacheLine) std::atomic<std::size_t> head_{0};
    std::size_t cached_tail_{0};
    alignas(kCacheLine) std::array<T, N> buf_{};
};

}  // namespace tachyon
