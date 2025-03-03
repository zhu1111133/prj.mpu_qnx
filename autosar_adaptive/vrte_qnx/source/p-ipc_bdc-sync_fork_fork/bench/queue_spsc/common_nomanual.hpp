// TODO: Left-over from initial benchmarks, manual timing seemed
// to have an impact here..

#include "DataContainer.hpp"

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
template<template<typename, size_t> typename TQueue, size_t NBytes>
static void BM_PushTillFull(benchmark::State& state)
{
    TQueue<DataContainer<NBytes>, QUEUE_SIZE> queue;
    DataContainer<NBytes> tmp;
    // Touch the whole queue once to get rid of initial cache misses
    touch(queue);
    for (auto _ : state)
    {
        for (size_t i = 0; i < QUEUE_SIZE; i++)
        {
            queue.try_push(tmp);
        }

        for (size_t i = 0; i < QUEUE_SIZE; i++)
        {
            queue.try_pop(tmp);
        }
    }
    state.SetItemsProcessed(state.iterations() * QUEUE_SIZE);
}

/** @brief Push into a full queue, which supports overflows. */
template<template<typename, size_t> typename TQueue, size_t NBytes>
static void BM_PushOverflows(benchmark::State& state)
{
    TQueue<DataContainer<NBytes>, QUEUE_SIZE> queue;
    DataContainer<NBytes> tmp;
    for (size_t i = 0; i < QUEUE_SIZE; i++)
    {
        queue.try_push(tmp);
    }
    for (auto _ : state)
    {
        for (size_t i = 0; i < QUEUE_SIZE; i++)
        {
            queue.try_push(tmp);
        }
    }
    state.SetItemsProcessed(state.iterations() * QUEUE_SIZE);
}

/** @brief Fill the queue and pop until it's empty. */
template<template<typename, size_t> typename TQueue, size_t NBytes>
static void BM_PopTillEmpty(benchmark::State& state)
{
    TQueue<DataContainer<NBytes>, QUEUE_SIZE> queue;
    DataContainer<NBytes> tmp;
    for (size_t i = 0; i < QUEUE_SIZE; i++)
    {
        queue.try_push(tmp);
    }
    for (auto _ : state)
    {
        for (size_t i = 0; i < QUEUE_SIZE; i++)
        {
            queue.try_pop(tmp);
        }

        for (size_t i = 0; i < QUEUE_SIZE; i++)
        {
            queue.try_push(tmp);
        }
    }
    state.SetItemsProcessed(state.iterations() * QUEUE_SIZE);
}

#define REGISTER_QUEUE_BM_SIZE(Queue, Method, Size) \
    BENCHMARK_TEMPLATE(Method, Queue, Size)->UseRealTime()->Iterations(128)->Repetitions(32)->ReportAggregatesOnly(true);

#define REGISTER_QUEUE_BM_SIZES(Queue, Method)                                                                           \
    BENCHMARK_TEMPLATE(Method, Queue, 8)->UseRealTime()->Iterations(128)->Repetitions(32)->ReportAggregatesOnly(true);   \
    BENCHMARK_TEMPLATE(Method, Queue, 16)->UseRealTime()->Iterations(128)->Repetitions(32)->ReportAggregatesOnly(true);  \
    BENCHMARK_TEMPLATE(Method, Queue, 32)->UseRealTime()->Iterations(128)->Repetitions(32)->ReportAggregatesOnly(true);  \
    BENCHMARK_TEMPLATE(Method, Queue, 64)->UseRealTime()->Iterations(128)->Repetitions(32)->ReportAggregatesOnly(true);  \
    BENCHMARK_TEMPLATE(Method, Queue, 128)->UseRealTime()->Iterations(128)->Repetitions(32)->ReportAggregatesOnly(true); \
    BENCHMARK_TEMPLATE(Method, Queue, 256)->UseRealTime()->Iterations(128)->Repetitions(32)->ReportAggregatesOnly(true); \
    BENCHMARK_TEMPLATE(Method, Queue, 512)->UseRealTime()->Iterations(128)->Repetitions(32)->ReportAggregatesOnly(true); \
    BENCHMARK_TEMPLATE(Method, Queue, 1024)->UseRealTime()->Iterations(128)->Repetitions(32)->ReportAggregatesOnly(true);

#define REGISTER_QUEUE_NORMAL(Queue)                 \
    REGISTER_QUEUE_BM_SIZES(Queue, BM_PushTillFull); \
    REGISTER_QUEUE_BM_SIZES(Queue, BM_PopTillEmpty);

#define REGISTER_QUEUE_OV(Queue)                      \
    REGISTER_QUEUE_BM_SIZES(Queue, BM_PushTillFull);  \
    REGISTER_QUEUE_BM_SIZES(Queue, BM_PushOverflows); \
    REGISTER_QUEUE_BM_SIZES(Queue, BM_PopTillEmpty);
