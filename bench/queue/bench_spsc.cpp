// Throughput: how many ints per second can cross from one thread to another?
// Every SPSC version is measured against the mutex baseline.
#include <benchmark/benchmark.h>

#include <cstdint>
#include <memory>

#include "bench/queue/transfer.hpp"
#include "tachyon/queue/mutex_queue.hpp"
#include "tachyon/queue/spsc_queue.hpp"
#include "tachyon/queue/spsc_queue_v1.hpp"
#include "tachyon/queue/spsc_queue_v2.hpp"

namespace {
using tachyon::bench::kQueueCap;

void BM_MutexQueue(benchmark::State& s) {
    tachyon::MutexQueue<std::uint64_t> q(kQueueCap);
    tachyon::bench::transfer(s, q);
}
template <template <class, std::size_t> class Q>
void BM_Spsc(benchmark::State& s) {
    auto q = std::make_unique<Q<std::uint64_t, kQueueCap>>();
    tachyon::bench::transfer(s, *q);
}
}  // namespace

BENCHMARK(BM_MutexQueue)->UseRealTime()->Unit(benchmark::kMillisecond)->MinTime(1.0);
BENCHMARK(BM_Spsc<tachyon::SpscQueueV1>)
    ->Name("BM_SpscV1_naive")
    ->UseRealTime()
    ->Unit(benchmark::kMillisecond)
    ->MinTime(1.0);
BENCHMARK(BM_Spsc<tachyon::SpscQueueV2>)
    ->Name("BM_SpscV2_padded")
    ->UseRealTime()
    ->Unit(benchmark::kMillisecond)
    ->MinTime(1.0);
BENCHMARK(BM_Spsc<tachyon::SpscQueue>)
    ->Name("BM_SpscV3_cached")
    ->UseRealTime()
    ->Unit(benchmark::kMillisecond)
    ->MinTime(1.0);
BENCHMARK_MAIN();
