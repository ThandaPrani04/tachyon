#pragma once
// SpscQueueV2: same algorithm as V1, but head_ and tail_ each get their own
// cache line. Now a producer write to tail_ no longer kicks the consumer's
// copy of head_ out of its cache (no more false sharing).
#include <array>
#include <atomic>
#include <cstddef>
#include <utility>

#include "tachyon/core/cache_line.hpp"

namespace tachyon {

template <typename T, std::size_t N>
class SpscQueueV2 {
    static_assert(N >= 2 && (N & (N - 1)) == 0, "N must be a power of two");

public:
    template <typename U>
    bool try_push(U&& v) {
        const std::size_t t = tail_.load(std::memory_order_relaxed);  // own counter
        // acquire: consumer finished with the slot before we reuse it.
        if (t - head_.load(std::memory_order_acquire) == N)
            return false;
        buf_[t & (N - 1)] = std::forward<U>(v);
        tail_.store(t + 1, std::memory_order_release);  // publish the slot
        return true;
    }

    bool try_pop(T& out) {
        const std::size_t h = head_.load(std::memory_order_relaxed);  // own counter
        // acquire: see the slot contents the producer wrote.
        if (h == tail_.load(std::memory_order_acquire))
            return false;
        out = std::move(buf_[h & (N - 1)]);
        head_.store(h + 1, std::memory_order_release);  // hand the slot back
        return true;
    }

    std::size_t size_approx() const noexcept {
        return tail_.load(std::memory_order_acquire) - head_.load(std::memory_order_acquire);
    }
    static constexpr std::size_t capacity() noexcept { return N; }

private:
    alignas(kCacheLine) std::atomic<std::size_t> head_{0};
    alignas(kCacheLine) std::atomic<std::size_t> tail_{0};
    alignas(kCacheLine) std::array<T, N> buf_{};
};

}  // namespace tachyon
