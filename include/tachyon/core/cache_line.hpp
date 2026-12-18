// cache_line.hpp: the cache line size and a "padded" wrapper.
//
// A CPU moves memory in 64-byte blocks called cache lines. If two threads
// write two different variables that sit in the SAME line, the line bounces
// between cores ("false sharing"). Padded<T> gives a value a whole line.
//
//   tachyon::Padded<std::atomic<int>> counter;   // alignof == sizeof == 64
#pragma once
#include <cstddef>

namespace tachyon {

inline constexpr std::size_t kCacheLine = 64;

template <class T>
struct alignas(kCacheLine) Padded {
    T value{};
};

}  // namespace tachyon
