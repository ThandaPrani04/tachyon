// pool_workloads.hpp: the same two workloads for every kind of pool.
#pragma once
#include <benchmark/benchmark.h>

#include <atomic>
#include <cstdint>

namespace tachyon::bench {

inline constexpr int kTreeDepth = 16;  // 2^16 = 65,536 leaf jobs

// Binary tree of jobs: each job submits one child and does the other half itself.
template <class Pool>
void tree(Pool& pool, int depth, std::atomic<std::uint64_t>& leaves) {
    if (depth == 0) {
        leaves.fetch_add(1, std::memory_order_relaxed);
        return;
    }
    pool.submit([&pool, depth, &leaves] { tree(pool, depth - 1, leaves); });
    tree(pool, depth - 1, leaves);
}

template <class Pool>
void fork_join(benchmark::State& state, Pool& pool) {
    for (auto _ : state) {
        std::atomic<std::uint64_t> leaves{0};
        pool.submit([&] { tree(pool, kTreeDepth, leaves); });
        pool.wait_idle();
    }
    state.SetItemsProcessed(state.iterations() * (1 << kTreeDepth));
}

// One outside thread submits many tiny jobs.
template <class Pool>
void flat_submit(benchmark::State& state, Pool& pool) {
    constexpr int kJobs = 100'000;
    for (auto _ : state) {
        std::atomic<int> done{0};
        for (int i = 0; i < kJobs; ++i) {
            pool.submit([&done] { done.fetch_add(1, std::memory_order_relaxed); });
        }
        pool.wait_idle();
    }
    state.SetItemsProcessed(state.iterations() * kJobs);
}

}  // namespace tachyon::bench

// 1 to 16 worker threads.
#define TACHYON_BENCH_THREADS \
    ->Arg(1)->Arg(2)->Arg(4)->Arg(8)->Arg(12)->Arg(16)->UseRealTime()->Unit(benchmark::kMillisecond)
