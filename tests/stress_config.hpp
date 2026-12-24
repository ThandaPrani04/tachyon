#pragma once
// How many operations a stress test runs.
// Default is short; set TACHYON_STRESS_ITERS=100000000 for a long local run.
// Under TSan every atomic op is ~10x slower, so the default is smaller there.
#include <cstdint>
#include <cstdlib>

namespace tachyon::test {

inline std::uint64_t stress_iters(std::uint64_t normal_default) {
    const char* s = std::getenv("TACHYON_STRESS_ITERS");
    if (s != nullptr && *s != '\0')
        return std::strtoull(s, nullptr, 10);  // empty = not set
#if defined(__has_feature)
#if __has_feature(thread_sanitizer) || __has_feature(address_sanitizer)
#define TACHYON_TEST_SANITIZED 1  // clang
#endif
#endif
#if defined(__SANITIZE_THREAD__) || defined(__SANITIZE_ADDRESS__) || defined(TACHYON_TEST_SANITIZED)
    return normal_default / 20;
#else
    return normal_default;
#endif
}

}  // namespace tachyon::test
