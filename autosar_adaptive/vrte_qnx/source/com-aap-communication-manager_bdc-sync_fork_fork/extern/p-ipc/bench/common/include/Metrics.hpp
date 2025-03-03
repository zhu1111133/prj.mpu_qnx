#ifndef BENCH_COMMON_METRICS_HPP
#define BENCH_COMMON_METRICS_HPP

#include <cstddef>
#include <vector>

namespace metrics
{

/** @brief No. of processed loops. */
// TODO: Create a static library and make this variable global
static size_t Loops;

/**
 * @brief Calculate the average time per loop.
 *
 * This metric can be used if a benchmark has an internal loop, which is not
 * seen by the benchmark, and one is interested in the average time per single
 * loop iteration.
 */
static auto time_per_loop = [](const std::vector<double>& v) -> double {
    double tmp = 0.;
    for (auto& value : v)
    {
        tmp += value;
    }
    tmp /= static_cast<double>(v.size() * Loops);
    return tmp;
};

} // namespace metrics

#endif // BENCH_COMMON_METRICS_HPP