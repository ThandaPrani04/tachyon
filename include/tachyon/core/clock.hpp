// clock.hpp: fast timers for latency measurement.
//
// now_ns(): portable, about 20 ns per call (std::chrono::steady_clock).
// rdtsc():  reads the CPU's time-stamp counter, about 7 ns per call.
//           Ticks are not nanoseconds; TscClock converts them.
//
//   tachyon::TscClock clk;                         // calibrates once (~20 ms)
//   auto t0 = tachyon::rdtsc(); work(); auto t1 = tachyon::rdtsc();
//   double ns = clk.to_ns(t1 - t0);
#pragma once
#include <chrono>
#include <cstdint>
#include <thread>
#if defined(__x86_64__) || defined(__i386__)
#include <x86intrin.h>
#endif

namespace tachyon {

inline std::uint64_t now_ns() noexcept {
    using namespace std::chrono;
    return static_cast<std::uint64_t>(
        duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count());
}

inline std::uint64_t rdtsc() noexcept {
#if defined(__x86_64__) || defined(__i386__)
    return __rdtsc();
#else
    return now_ns();  // fallback: 1 tick == 1 ns
#endif
}

class TscClock {
public:
    TscClock() {
        const auto ns0 = now_ns();
        const auto t0 = rdtsc();
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        const auto ns1 = now_ns();
        const auto t1 = rdtsc();
        ns_per_tick_ = static_cast<double>(ns1 - ns0) / static_cast<double>(t1 - t0);
    }
    double to_ns(std::uint64_t ticks) const noexcept {
        return static_cast<double>(ticks) * ns_per_tick_;
    }
    double ns_per_tick() const noexcept { return ns_per_tick_; }

private:
    double ns_per_tick_ = 1.0;
};

}  // namespace tachyon
