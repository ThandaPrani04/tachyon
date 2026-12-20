// Throughput of the baseline: how many ints per second cross a MutexQueue?
#include <benchmark/benchmark.h>

#include <cstdint>

#include "bench/queue/transfer.hpp"
#include "tachyon/queue/mutex_queue.hpp"

namespace {
void BM_MutexQueue(benchmark::State& s) {
    tachyon::MutexQueue<std::uint64_t> q(tachyon::bench::kQueueCap);
    tachyon::bench::transfer(s, q);
}
}  // namespace

BENCHMARK(BM_MutexQueue)->UseRealTime()->Unit(benchmark::kMillisecond)->MinTime(1.0);
BENCHMARK_MAIN();
