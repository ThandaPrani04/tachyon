// Typed tests: the same tests run against every SPSC version.
#include <gtest/gtest.h>

#include <memory>
#include <string>

#include "tachyon/queue/spsc_queue.hpp"
#include "tachyon/queue/spsc_queue_v1.hpp"
#include "tachyon/queue/spsc_queue_v2.hpp"

template <typename Q>
class SpscTest : public ::testing::Test {};

using SpscTypes = ::testing::Types<tachyon::SpscQueueV1<int, 4>, tachyon::SpscQueueV2<int, 4>,
                                   tachyon::SpscQueue<int, 4>>;
TYPED_TEST_SUITE(SpscTest, SpscTypes);

TYPED_TEST(SpscTest, StartsEmpty) {
    auto q = std::make_unique<TypeParam>();
    int v;
    EXPECT_FALSE(q->try_pop(v));
    EXPECT_EQ(q->size_approx(), 0u);
}

TYPED_TEST(SpscTest, FullAfterCapacityPushes) {
    auto q = std::make_unique<TypeParam>();
    for (int i = 0; i < 4; ++i)
        EXPECT_TRUE(q->try_push(i));
    EXPECT_FALSE(q->try_push(4));
    EXPECT_EQ(q->size_approx(), 4u);
}

TYPED_TEST(SpscTest, FifoOrder) {
    auto q = std::make_unique<TypeParam>();
    for (int i = 0; i < 3; ++i)
        q->try_push(i);
    for (int i = 0; i < 3; ++i) {
        int v = -1;
        ASSERT_TRUE(q->try_pop(v));
        EXPECT_EQ(v, i);
    }
}

TYPED_TEST(SpscTest, WrapsAroundManyTimes) {
    auto q = std::make_unique<TypeParam>();
    int next_in = 0;
    int next_out = 0;
    for (int round = 0; round < 1000; ++round) {
        while (q->try_push(next_in))
            ++next_in;  // fill
        int v;
        for (int k = 0; k < 3 && q->try_pop(v); ++k)
            EXPECT_EQ(v, next_out++);
    }
    int v;
    while (q->try_pop(v))
        EXPECT_EQ(v, next_out++);
    EXPECT_EQ(next_in, next_out);
}

TEST(SpscQueue, MovesNonTrivialTypes) {
    auto q = std::make_unique<tachyon::SpscQueue<std::string, 8>>();
    std::string big(100, 'x');
    ASSERT_TRUE(q->try_push(big));
    std::string out;
    ASSERT_TRUE(q->try_pop(out));
    EXPECT_EQ(out, big);
}
