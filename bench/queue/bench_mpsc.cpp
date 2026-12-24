// Throughput: P producers -> 1 consumer, P = 1..15 (one CPU left for the consumer).
// Vyukov MPSC vs the mutex queue.
#include <benchmark/benchmark.h>

#include <cstdint>
#include <thread>
#include <vector>

#include "tachyon/core/cpu_relax.hpp"
#include "tachyon/queue/mpsc_queue.hpp"
#include "tachyon/queue/mutex_queue.hpp"

namespace {
constexpr std::uint64_t kItems = 1 << 21;  // total per iteration

struct MpscAdapter {
    tachyon::MpscQueue<std::uint64_t> q;
    bool try_push(std::uint64_t v) {
        q.push(v);
        return true;
    }
    bool try_pop(std::uint64_t& v) { return q.try_pop(v); }
};
struct MutexAdapter {
    tachyon::MutexQueue<std::uint64_t> q{1 << 16};
    bool try_push(std::uint64_t v) { return q.try_push(v); }
    bool try_pop(std::uint64_t& v) { return q.try_pop(v); }
};

template <class Q>
void BM_ManyToOne(benchmark::State& state) {
    const auto producers = static_cast<std::uint64_t>(state.range(0));
    const std::uint64_t per = kItems / producers;
    for (auto _ : state) {
        Q q;
        std::vector<std::thread> ts;
        for (std::uint64_t p = 0; p < producers; ++p) {
            ts.emplace_back([&q, per] {
                for (std::uint64_t i = 0; i < per; ++i) {
                    while (!q.try_push(i))
                        tachyon::cpu_relax();
                }
            });
        }
        std::uint64_t v = 0;
        for (std::uint64_t got = 0; got < per * producers;) {
            if (q.try_pop(v))
                ++got;
        }
        for (auto& t : ts)
            t.join();
        benchmark::DoNotOptimize(v);
    }
    state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(per * producers));
}
}  // namespace

BENCHMARK(BM_ManyToOne<MpscAdapter>)
    ->Name("BM_Mpsc_Vyukov")
    ->Arg(1)
    ->Arg(2)
    ->Arg(4)
    ->Arg(8)
    ->Arg(15)
    ->UseRealTime()
    ->Unit(benchmark::kMillisecond);
BENCHMARK(BM_ManyToOne<MutexAdapter>)
    ->Name("BM_Mpsc_Mutex")
    ->Arg(1)
    ->Arg(2)
    ->Arg(4)
    ->Arg(8)
    ->Arg(15)
    ->UseRealTime()
    ->Unit(benchmark::kMillisecond);
BENCHMARK_MAIN();
