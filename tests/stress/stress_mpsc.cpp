// P producers each send (id, 0..n). The consumer checks every producer's
// numbers arrive in order (FIFO per producer) and that nothing is lost.
#include <gtest/gtest.h>

#include <cstdint>
#include <thread>
#include <vector>

#include "tachyon/core/cpu_relax.hpp"
#include "tachyon/queue/mpsc_queue.hpp"
#include "tests/stress_config.hpp"

namespace {

struct Msg {
    std::uint32_t producer = 0;
    std::uint64_t seq = 0;
};

void run(int producers) {
    const std::uint64_t per =
        tachyon::test::stress_iters(2'000'000) / static_cast<std::uint64_t>(producers);
    tachyon::MpscQueue<Msg> q;
    std::vector<std::thread> threads;
    for (int p = 0; p < producers; ++p) {
        threads.emplace_back([&q, p, per] {
            for (std::uint64_t i = 0; i < per; ++i)
                q.push(Msg{static_cast<std::uint32_t>(p), i});
        });
    }
    std::vector<std::uint64_t> next(static_cast<std::size_t>(producers), 0);
    const std::uint64_t total = per * static_cast<std::uint64_t>(producers);
    Msg m;
    for (std::uint64_t got = 0; got < total;) {
        if (!q.try_pop(m)) {
            tachyon::cpu_relax();
            continue;
        }
        ASSERT_EQ(m.seq, next[m.producer]) << "producer " << m.producer;
        ++next[m.producer];
        ++got;
    }
    for (auto& t : threads)
        t.join();
    EXPECT_FALSE(q.try_pop(m));
}

}  // namespace

TEST(MpscStress, OneProducer) {
    run(1);
}
TEST(MpscStress, FourProducers) {
    run(4);
}
TEST(MpscStress, SixteenProducers) {
    run(16);
}
