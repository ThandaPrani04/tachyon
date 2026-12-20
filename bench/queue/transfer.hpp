// transfer.hpp: the shared throughput test for every queue.
// One producer thread pushes kItems integers, this thread pops them all.
// Producer and consumer are pinned to different physical cores.
#pragma once
#include <benchmark/benchmark.h>

#include <cstdint>
#include <thread>

#include "bench/common/bench_utils.hpp"
#include "tachyon/core/cpu_relax.hpp"

namespace tachyon::bench {

inline constexpr std::size_t kQueueCap = 4096;
inline constexpr std::uint64_t kItems = 1 << 22;  // 4M items per iteration

template <class Q>
void transfer(benchmark::State& state, Q& q) {
    pin_to_cpu(cpu_a());
    for (auto _ : state) {
        std::thread producer([&] {
            pin_to_cpu(cpu_b());
            for (std::uint64_t i = 0; i < kItems; ++i) {
                while (!q.try_push(i))
                    tachyon::cpu_relax();
            }
        });
        std::uint64_t got = 0;
        std::uint64_t sum = 0;
        for (std::uint64_t i = 0; i < kItems; ++i) {
            while (!q.try_pop(got))
                tachyon::cpu_relax();
            sum += got;
        }
        producer.join();
        benchmark::DoNotOptimize(sum);
    }
    state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kItems));
}

}  // namespace tachyon::bench
