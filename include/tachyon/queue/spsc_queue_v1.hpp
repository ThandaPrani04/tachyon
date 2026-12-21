#pragma once
// SpscQueueV1: bounded Single-Producer Single-Consumer ring buffer.
// Version 1: correct, but head_ and tail_ share a cache line (false sharing).
//
// Picture with N = 4:   [ a ][ b ][   ][   ]
//                         ^head      ^tail     (2 items inside)
// head_ and tail_ only grow. The slot is index & (N - 1), which is index % N
// because N is a power of two. Full when tail - head == N.
#include <array>
#include <atomic>
#include <cstddef>
#include <utility>

namespace tachyon {

template <typename T, std::size_t N>
class SpscQueueV1 {
    static_assert(N >= 2 && (N & (N - 1)) == 0, "N must be a power of two");

public:
    // Producer thread only.
    template <typename U>
    bool try_push(U&& v) {
        // relaxed: only the producer writes tail_, so it reads its own value.
        const std::size_t t = tail_.load(std::memory_order_relaxed);
        // acquire: pairs with the consumer's release on head_, so the consumer
        // has finished reading the slot before we overwrite it.
        if (t - head_.load(std::memory_order_acquire) == N)
            return false;
        buf_[t & (N - 1)] = std::forward<U>(v);
        // release: the slot write above becomes visible before the new tail.
        tail_.store(t + 1, std::memory_order_release);
        return true;
    }

    // Consumer thread only.
    bool try_pop(T& out) {
        // relaxed: only the consumer writes head_.
        const std::size_t h = head_.load(std::memory_order_relaxed);
        // acquire: pairs with the producer's release, so the slot is ready.
        if (h == tail_.load(std::memory_order_acquire))
            return false;
        out = std::move(buf_[h & (N - 1)]);
        // release: we are done with the slot; the producer may reuse it.
        head_.store(h + 1, std::memory_order_release);
        return true;
    }

    std::size_t size_approx() const noexcept {
        return tail_.load(std::memory_order_acquire) - head_.load(std::memory_order_acquire);
    }
    static constexpr std::size_t capacity() noexcept { return N; }

private:
    std::atomic<std::size_t> head_{0};  // next slot to read  (consumer writes)
    std::atomic<std::size_t> tail_{0};  // next slot to write (producer writes)
    std::array<T, N> buf_{};
};

}  // namespace tachyon
