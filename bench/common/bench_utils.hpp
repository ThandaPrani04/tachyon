// bench_utils.hpp: small helpers shared by the benchmarks.
#pragma once
#include <pthread.h>
#include <sched.h>

#include <cstdlib>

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

}  // namespace tachyon::bench
