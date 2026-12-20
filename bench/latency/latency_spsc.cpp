// Latency: ping-pong round trip through two queues, A -> B -> A.
// Thread A stamps the time, sends a ping; B echoes it back; A measures
// the round trip. One-way latency is roughly half the round trip.
// Usage: latency_spsc [samples] [json_out]
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <thread>

#include "bench/common/bench_utils.hpp"
#include "tachyon/core/clock.hpp"
#include "tachyon/core/cpu_relax.hpp"
#include "tachyon/queue/mutex_queue.hpp"

namespace {
constexpr std::size_t kCap = 1024;

template <class Q>
tachyon::bench::LatencyHistogram ping_pong(Q& to_b, Q& to_a, std::uint64_t samples,
                                           const tachyon::TscClock& clk) {
    constexpr std::uint64_t kWarmup = 10'000;
    std::thread echo([&] {
        tachyon::bench::pin_to_cpu(tachyon::bench::cpu_b());
        for (std::uint64_t i = 0; i < samples + kWarmup; ++i) {
            std::uint64_t v = 0;
            while (!to_b.try_pop(v))
                tachyon::cpu_relax();
            while (!to_a.try_push(v))
                tachyon::cpu_relax();
        }
    });
    tachyon::bench::pin_to_cpu(tachyon::bench::cpu_a());
    tachyon::bench::LatencyHistogram h;
    h.reserve(samples);
    for (std::uint64_t i = 0; i < samples + kWarmup; ++i) {
        const auto t0 = tachyon::rdtsc();
        while (!to_b.try_push(t0))
            tachyon::cpu_relax();
        std::uint64_t back = 0;
        while (!to_a.try_pop(back))
            tachyon::cpu_relax();
        const auto t1 = tachyon::rdtsc();
        if (i >= kWarmup)
            h.add(clk.to_ns(t1 - t0));
    }
    echo.join();
    return h;
}
}  // namespace

int main(int argc, char** argv) {
    const std::uint64_t n = argc > 1 ? std::strtoull(argv[1], nullptr, 10) : 1'000'000;
    std::FILE* json = argc > 2 ? std::fopen(argv[2], "w") : nullptr;
    if (json != nullptr)
        std::fprintf(json, "[\n");
    const tachyon::TscClock clk;
    std::printf("Round-trip latency, CPUs %d <-> %d, %llu samples (ns)\n", tachyon::bench::cpu_a(),
                tachyon::bench::cpu_b(), static_cast<unsigned long long>(n));

    tachyon::MutexQueue<std::uint64_t> ma(kCap), mb(kCap);
    auto hm = ping_pong(ma, mb, n, clk);
    tachyon::bench::report(json, "rtt_mutex_queue", hm, true);

    if (json != nullptr) {
        std::fprintf(json, "]\n");
        std::fclose(json);
    }
    return 0;
}
