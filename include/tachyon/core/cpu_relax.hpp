// cpu_relax.hpp: a hint for spin loops.
//
// When a thread spins ("is it ready yet? is it ready yet?"), the PAUSE
// instruction tells the CPU it is waiting. That saves power and lets the
// other hyper-thread on the same core run faster.
#pragma once
#if defined(__x86_64__) || defined(__i386__)
#include <immintrin.h>
#endif

namespace tachyon {

inline void cpu_relax() noexcept {
#if defined(__x86_64__) || defined(__i386__)
    _mm_pause();
#elif defined(__aarch64__)
    asm volatile("yield" ::: "memory");
#endif
}

}  // namespace tachyon
