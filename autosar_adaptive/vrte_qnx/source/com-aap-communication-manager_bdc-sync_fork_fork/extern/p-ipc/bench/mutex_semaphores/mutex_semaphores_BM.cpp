#include "Metrics.hpp"
#include "nop.hpp"
#include "pipc/utils/FastSemaphore.hpp"

#include <atomic>
#include <benchmark/benchmark.h>
#include <iostream>
#include <mutex>
#include <thread>

#define N_LOOPS 1000

using namespace utils;

// Keep everything a cache line apart, you never know..
alignas(64) std::mutex mutex;
alignas(64) Semaphore sema{1, false};
alignas(64) FastSemaphore fast_sema{1, false};
std::atomic<int> atom{0};

// C++ mutex lock & unlock
static void BM_Mutex(benchmark::State& state)
{
    metrics::Loops = N_LOOPS;
    for (auto _ : state)
    {
        for (size_t i = 0; i < N_LOOPS; i++)
        {
            mutex.lock();
            mutex.unlock();
        }
    }
    state.SetItemsProcessed(state.iterations() * N_LOOPS);
}
BENCHMARK(BM_Mutex)->UseRealTime()->Repetitions(3)->ReportAggregatesOnly()->ComputeStatistics("timer_per_lock_unlock",
                                                                                              metrics::time_per_loop);

// Posix unnamed semaphore lock & unlock
static void BM_Semaphore(benchmark::State& state)
{
    metrics::Loops = N_LOOPS;
    for (auto _ : state)
    {
        for (size_t i = 0; i < N_LOOPS; i++)
        {
            sema.wait();
            sema.post();
        }
    }
    state.SetItemsProcessed(state.iterations() * N_LOOPS);
}
BENCHMARK(BM_Semaphore)
    ->UseRealTime()
    ->Repetitions(3)
    ->ReportAggregatesOnly()
    ->ComputeStatistics("timer_per_lock_unlock", metrics::time_per_loop);

// Fast semaphore with posix unnamed fallback to block
static void BM_FastSemaphore(benchmark::State& state)
{
    metrics::Loops = N_LOOPS;
    for (auto _ : state)
    {
        for (size_t i = 0; i < N_LOOPS; i++)
        {
            fast_sema.wait();
            fast_sema.post();
        }
    }
    state.SetItemsProcessed(state.iterations() * N_LOOPS);
}
BENCHMARK(BM_FastSemaphore)
    ->UseRealTime()
    ->Repetitions(3)
    ->ReportAggregatesOnly()
    ->ComputeStatistics("timer_per_lock_unlock", metrics::time_per_loop);

// Posix signal
