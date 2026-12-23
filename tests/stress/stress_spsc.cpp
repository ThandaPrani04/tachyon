// Producer sends 0, 1, 2, ... ; consumer checks it sees exactly that sequence.
// Any lost, duplicated or reordered item fails the test. Run under TSan too.
#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <thread>

#include "tachyon/core/cpu_relax.hpp"
#include "tachyon/queue/spsc_queue.hpp"
#include "tachyon/queue/spsc_queue_v1.hpp"
#include "tachyon/queue/spsc_queue_v2.hpp"
#include "tests/stress_config.hpp"

template <typename Q>
class SpscStress : public ::testing::Test {};
using Types = ::testing::Types<tachyon::SpscQueueV1<std::uint64_t, 1024>,
                               tachyon::SpscQueueV2<std::uint64_t, 1024>,
                               tachyon::SpscQueue<std::uint64_t, 1024>,
                               tachyon::SpscQueue<std::uint64_t, 2>>;  // tiny: always full/empty
TYPED_TEST_SUITE(SpscStress, Types);

TYPED_TEST(SpscStress, SequencedItemsArriveInOrder) {
    const std::uint64_t n = tachyon::test::stress_iters(10'000'000);
    auto q = std::make_unique<TypeParam>();
    std::thread producer([&] {
        for (std::uint64_t i = 0; i < n; ++i) {
            while (!q->try_push(i))
                tachyon::cpu_relax();
        }
    });
    std::uint64_t expected = 0;
    std::uint64_t v = 0;
    while (expected < n) {
        if (q->try_pop(v)) {
            ASSERT_EQ(v, expected);
            ++expected;
        } else {
            tachyon::cpu_relax();
        }
    }
    producer.join();
    EXPECT_FALSE(q->try_pop(v));
}
