// bench_utils.hpp: small helpers shared by the benchmarks.
#pragma once
#include <pthread.h>
#include <sched.h>

#include <cstdio>
#include <cstdlib>
#include <string>

#include "bench/common/latency_histogram.hpp"

namespace tachyon::bench {

// Two CPUs on DIFFERENT physical cores (not hyper-thread siblings).
// Override with TACHYON_CPU_A / TACHYON_CPU_B. Default 2 and 4 suit Intel laptops
// where CPUs (0,1), (2,3), (4,5)... are sibling pairs.
inline int env_int(const char* name, int fallback) {
    const char* s = std::getenv(name);
    return s != nullptr ? std::atoi(s) : fallback;
}
inline int cpu_a() {
    return env_int("TACHYON_CPU_A", 2);
}
inline int cpu_b() {
    return env_int("TACHYON_CPU_B", 4);
}

// Keep the calling thread on one CPU so the OS can't move it mid-measurement.
inline void pin_to_cpu(int cpu) {
    cpu_set_t set;
    CPU_ZERO(&set);
    CPU_SET(static_cast<unsigned>(cpu), &set);
    pthread_setaffinity_np(pthread_self(), sizeof(set), &set);
}

// Prints one aligned row and appends one JSON object to `json` (if open).
inline void report(std::FILE* json, const std::string& name, LatencyHistogram& h, bool last) {
    std::printf("%-28s n=%-9zu p50=%8.1f  p99=%8.1f  p99.9=%9.1f  max=%10.1f ns\n", name.c_str(),
                h.count(), h.percentile(50), h.percentile(99), h.percentile(99.9), h.max());
    if (json != nullptr) {
        std::fprintf(json,
                     "  {\"name\": \"%s\", \"count\": %zu, \"p50_ns\": %.1f, \"p99_ns\": %.1f, "
                     "\"p999_ns\": %.1f, \"max_ns\": %.1f}%s\n",
                     name.c_str(), h.count(), h.percentile(50), h.percentile(99),
                     h.percentile(99.9), h.max(), last ? "" : ",");
    }
}

}  // namespace tachyon::bench
