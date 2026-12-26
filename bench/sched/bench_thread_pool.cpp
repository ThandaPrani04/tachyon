// Shared-queue ThreadPool throughput as the number of threads grows.
//  * ForkJoin: every job spawns two children (binary tree, 2^16 leaves).
//  * FlatSubmit: one outside thread submits many tiny jobs.
// Every job goes through ONE locked queue, so more threads means more
// fighting over that lock. The work-stealing pool (bench_work_stealing) fixes it.
#include <benchmark/benchmark.h>

#include <atomic>
#include <cstdint>

#include "bench/sched/pool_workloads.hpp"
#include "tachyon/sched/thread_pool.hpp"

namespace {
void BM_ForkJoin_SharedQueue(benchmark::State& state) {
    tachyon::ThreadPool pool(static_cast<std::size_t>(state.range(0)));
    tachyon::bench::fork_join(state, pool);
}
void BM_FlatSubmit_SharedQueue(benchmark::State& state) {
    tachyon::ThreadPool pool(static_cast<std::size_t>(state.range(0)));
    tachyon::bench::flat_submit(state, pool);
}
}  // namespace

BENCHMARK(BM_ForkJoin_SharedQueue) TACHYON_BENCH_THREADS;
BENCHMARK(BM_FlatSubmit_SharedQueue) TACHYON_BENCH_THREADS;
BENCHMARK_MAIN();
