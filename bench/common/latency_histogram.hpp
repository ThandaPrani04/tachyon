// latency_histogram.hpp: collect latency samples, then ask for percentiles.
//
// p99 = 990 ns means: 99 out of 100 samples took 990 ns or less.
// We keep every sample and sort once at the end. That is exact and simple;
// 10 million samples cost 80 MB, which is fine for a benchmark.
// (Log buckets, as in HdrHistogram, would save memory but round the answer.)
//
//   tachyon::bench::LatencyHistogram h;
//   h.add(120.0); h.add(95.0); ...
//   double p999 = h.percentile(99.9);
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <vector>

namespace tachyon::bench {

class LatencyHistogram {
public:
    void reserve(std::size_t n) { samples_.reserve(n); }
    void add(double ns) {
        samples_.push_back(ns);
        sorted_ = false;
    }
    std::size_t count() const noexcept { return samples_.size(); }

    // Nearest-rank percentile: the smallest sample with at least p% at or below.
    double percentile(double p) {
        if (samples_.empty())
            return 0;
        sort();
        // The tiny subtraction stops float rounding (99.9% of 1000 = 999.0000001)
        // from pushing the rank up by one.
        const double rank = std::ceil(p / 100.0 * static_cast<double>(samples_.size()) - 1e-9);
        const auto idx = static_cast<std::size_t>(std::max(rank, 1.0)) - 1;
        return samples_[std::min(idx, samples_.size() - 1)];
    }
    double min() { return percentile(0); }
    double max() { return percentile(100); }
    double mean() const {
        if (samples_.empty())
            return 0;
        return std::accumulate(samples_.begin(), samples_.end(), 0.0) /
               static_cast<double>(samples_.size());
    }

private:
    void sort() {
        if (!sorted_) {
            std::sort(samples_.begin(), samples_.end());
            sorted_ = true;
        }
    }
    std::vector<double> samples_;
    bool sorted_ = true;
};

}  // namespace tachyon::bench
