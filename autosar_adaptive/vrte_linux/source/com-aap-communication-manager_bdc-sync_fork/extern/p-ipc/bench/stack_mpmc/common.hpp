#include "ClockTimer.hpp"
#include "DataContainer.hpp"
#include "Metrics.hpp"

#include <benchmark/benchmark.h>
#include <iostream>

#define QUEUE_SIZE 1024U

// Manual timing required, as google's measurement calls inflict too much
// overhead

/** @brief Bring an object into cache by touching it. */
template<typename T>
static void touch(T& obj)
{
    volatile uint8_t* ptr = reinterpret_cast<volatile uint8_t*>(&obj);
    for (size_t i = 0; i < sizeof(T); i++)
    {
        static_cast<void>(*ptr++);
    }
    atomic_thread_fence(std::memory_order_acq_rel);
}

/** @brief Push until the queue is full. */
template<template<typename, size_t> class TQueue, size_t NBytes>
static void BM_PushTillFull(TQueue<DataContainer<NBytes>, QUEUE_SIZE>& queue, benchmark::State& state)
{
    metrics::Loops = QUEUE_SIZE;
    DataContainer<NBytes> tmp;
    ClockTimer timer;
    // Touch the whole queue once to get rid of initial cache misses
    touch(queue);
    auto nPushes = QUEUE_SIZE / state.threads();
    for (auto _ : state)
    {
        timer.start();
        for (size_t i = 0; i < nPushes; i++)
        {
            queue.try_push(tmp);
        }
        timer.stop();
        // We are interested in the time per push, not in total pushes/sec
        state.SetIterationTime(timer.timeInS() * state.threads());
        for (size_t i = 0; i < nPushes; i++)
        {
            queue.try_pop(tmp);
        }
    }
    state.SetItemsProcessed(state.iterations() * nPushes);
}

/**
 * @brief Push until the queue is full (multi-threaded).
 *
 * @todo Broken?
 */
template<template<typename, size_t> class TQueue, size_t NBytes>
static void BM_PushTillFull_MT(TQueue<DataContainer<NBytes>, QUEUE_SIZE>& queue, benchmark::State& state)
{
    metrics::Loops = QUEUE_SIZE / state.threads();
    DataContainer<NBytes> tmp;
    ClockTimer timer;
    // Touch the whole queue once to get rid of initial cache misses
    touch(queue);
    auto nPushes = QUEUE_SIZE / state.threads();
    for (auto _ : state)
    {
        timer.start();
        for (size_t i = 0; i < nPushes; i++)
        {
            queue.try_push(tmp);
        }
        timer.stop();
        // We are interested in the time per push, not in total pushes/sec
        state.SetIterationTime(timer.timeInS() * state.threads());
        for (size_t i = 0; i < nPushes; i++)
        {
            queue.try_pop(tmp);
        }
    }
    state.SetItemsProcessed(state.iterations() * nPushes);
}

/** @brief Pop from a full queue until it's empty. */
template<template<typename, size_t> class TQueue, size_t NBytes>
static void BM_PopTillEmpty(TQueue<DataContainer<NBytes>, QUEUE_SIZE>& queue, benchmark::State& state)
{
    metrics::Loops = QUEUE_SIZE;
    DataContainer<NBytes> tmp;
    ClockTimer timer;

    auto nPops = QUEUE_SIZE;
    for (auto _ : state)
    {
        for (size_t i = 0; i < nPops; i++)
        {
            queue.try_push(tmp);
        }
        timer.start();
        for (size_t i = 0; i < nPops; i++)
        {
            queue.try_pop(tmp);
        }
        timer.stop();
        // We are interested in the time per push, not in total pushes/sec
        state.SetIterationTime(timer.timeInS() * state.threads());
    }
    state.SetItemsProcessed(state.iterations() * nPops);
}

/** @brief Fixture for a MPMC benchmark. */
template<template<typename, size_t> class TQueue, size_t NBytes>
class MpMcBenchmark : public benchmark::Fixture
{
public:
    void SetUp(const ::benchmark::State&)
    {
    }

    void TearDown(const ::benchmark::State&)
    {
    }

    TQueue<DataContainer<NBytes>, QUEUE_SIZE> queue;
    static constexpr size_t nBytes = NBytes;
};

#define REGISTER_BM_MULTITHREADING(Queue, Method, Size)                          \
    BENCHMARK_TEMPLATE_DEFINE_F(MpMcBenchmark, Method##Queue##Size, Queue, Size) \
    (benchmark::State & state)                                                   \
    {                                                                            \
        Method(queue, state);                                                    \
    }                                                                            \
    BENCHMARK_REGISTER_F(MpMcBenchmark, Method##Queue##Size)                     \
        ->ThreadRange(1, 32)                                                     \
        ->UseManualTime()                                                        \
        ->Repetitions(3)                                                         \
        ->ReportAggregatesOnly()                                                 \
        ->ComputeStatistics("time_per_op", metrics::time_per_loop)

#define REGISTER_QUEUE_BM_MULTITHREADING(Queue) REGISTER_BM_MULTITHREADING(Queue, BM_PushTillFull_MT, 16)

#define REGISTER_BM_SIZES(Queue, Method, Size)                                   \
    BENCHMARK_TEMPLATE_DEFINE_F(MpMcBenchmark, Method##Queue##Size, Queue, Size) \
    (benchmark::State & state)                                                   \
    {                                                                            \
        Method(queue, state);                                                    \
    }                                                                            \
    BENCHMARK_REGISTER_F(MpMcBenchmark, Method##Queue##Size)                     \
        ->UseManualTime()                                                        \
        ->Repetitions(3)                                                         \
        ->ReportAggregatesOnly()                                                 \
        ->ComputeStatistics("time_per_op", metrics::time_per_loop)

#define REGISTER_QUEUE_BM_SIZES(Queue)              \
    REGISTER_BM_SIZES(Queue, BM_PushTillFull, 8);   \
    REGISTER_BM_SIZES(Queue, BM_PushTillFull, 16);  \
    REGISTER_BM_SIZES(Queue, BM_PushTillFull, 24);  \
    REGISTER_BM_SIZES(Queue, BM_PushTillFull, 32);  \
    REGISTER_BM_SIZES(Queue, BM_PushTillFull, 40);  \
    REGISTER_BM_SIZES(Queue, BM_PushTillFull, 56);  \
    REGISTER_BM_SIZES(Queue, BM_PushTillFull, 64);  \
    REGISTER_BM_SIZES(Queue, BM_PushTillFull, 128); \
    REGISTER_BM_SIZES(Queue, BM_PushTillFull, 256); \
    REGISTER_BM_SIZES(Queue, BM_PushTillFull, 512)
