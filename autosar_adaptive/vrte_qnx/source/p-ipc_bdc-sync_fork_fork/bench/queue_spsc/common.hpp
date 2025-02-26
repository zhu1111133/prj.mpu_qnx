#include "ClockTimer.hpp"
#include "DataContainer.hpp"
#include "Metrics.hpp"

#include <benchmark/benchmark.h>
#include <iostream>

#define QUEUE_SIZE 256U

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

/** @brief Push to a queue until it's full. */
template<template<typename, size_t> class TQueue, size_t NBytes>
static void BM_PushTillFull(benchmark::State& state)
{
    metrics::Loops = QUEUE_SIZE;
    TQueue<DataContainer<NBytes>, QUEUE_SIZE> queue;
    DataContainer<NBytes> tmp;
    ClockTimer timer;
    // Touch the whole queue once to get rid of initial cache misses
    touch(queue);
    for (auto _ : state)
    {
        timer.start();
        for (size_t i = 0; i < QUEUE_SIZE; i++)
        {
            queue.try_push(tmp);
        }
        timer.stop();
        state.SetIterationTime(timer.timeInS());

        for (size_t i = 0; i < QUEUE_SIZE; i++)
        {
            queue.try_pop(tmp);
        }
    }
    state.SetItemsProcessed(state.iterations() * QUEUE_SIZE);
}

/** @brief Push into a full queue, which supports overflows. */
template<template<typename, size_t> class TQueue, size_t NBytes>
static void BM_PushOverflows(benchmark::State& state)
{
    metrics::Loops = QUEUE_SIZE;
    TQueue<DataContainer<NBytes>, QUEUE_SIZE> queue;
    DataContainer<NBytes> tmp;
    ClockTimer timer;
    for (size_t i = 0; i < QUEUE_SIZE; i++)
    {
        queue.try_push(tmp);
    }
    for (auto _ : state)
    {
        timer.start();
        for (size_t i = 0; i < QUEUE_SIZE; i++)
        {
            queue.try_push(tmp);
        }
        timer.stop();
        state.SetIterationTime(timer.timeInS());
    }
    state.SetItemsProcessed(state.iterations() * QUEUE_SIZE);
}

/** @brief Fill the queue and pop until it's empty. */
template<template<typename, size_t> class TQueue, size_t NBytes>
static void BM_PopTillEmpty(benchmark::State& state)
{
    metrics::Loops = QUEUE_SIZE;
    TQueue<DataContainer<NBytes>, QUEUE_SIZE> queue;
    DataContainer<NBytes> tmp;
    ClockTimer timer;
    for (size_t i = 0; i < QUEUE_SIZE; i++)
    {
        queue.try_push(tmp);
    }
    for (auto _ : state)
    {
        timer.start();
        for (size_t i = 0; i < QUEUE_SIZE; i++)
        {
            queue.try_pop(tmp);
        }
        timer.stop();
        state.SetIterationTime(timer.timeInS());

        for (size_t i = 0; i < QUEUE_SIZE; i++)
        {
            queue.try_push(tmp);
        }
    }
    state.SetItemsProcessed(state.iterations() * QUEUE_SIZE);
}

#define REGISTER_QUEUE_BM_SIZE(Queue, Method, Size) \
    BENCHMARK_TEMPLATE(Method, Queue, Size)         \
        ->UseManualTime()                           \
        ->Repetitions(3)                            \
        ->ReportAggregatesOnly(true)                \
        ->ComputeStatistics("time_per_op", metrics::time_per_loop)

#define REGISTER_QUEUE_BM_SIZES(Queue, Method)  \
    REGISTER_QUEUE_BM_SIZE(Queue, Method, 8);   \
    REGISTER_QUEUE_BM_SIZE(Queue, Method, 16);  \
    REGISTER_QUEUE_BM_SIZE(Queue, Method, 32);  \
    REGISTER_QUEUE_BM_SIZE(Queue, Method, 64);  \
    REGISTER_QUEUE_BM_SIZE(Queue, Method, 128); \
    REGISTER_QUEUE_BM_SIZE(Queue, Method, 256); \
    REGISTER_QUEUE_BM_SIZE(Queue, Method, 512); \
    REGISTER_QUEUE_BM_SIZE(Queue, Method, 1024)

#define REGISTER_QUEUE_NORMAL(Queue)                 \
    REGISTER_QUEUE_BM_SIZES(Queue, BM_PushTillFull); \
    REGISTER_QUEUE_BM_SIZES(Queue, BM_PopTillEmpty)

#define REGISTER_QUEUE_OV(Queue)                      \
    REGISTER_QUEUE_BM_SIZES(Queue, BM_PushTillFull);  \
    REGISTER_QUEUE_BM_SIZES(Queue, BM_PushOverflows); \
    REGISTER_QUEUE_BM_SIZES(Queue, BM_PopTillEmpty)
