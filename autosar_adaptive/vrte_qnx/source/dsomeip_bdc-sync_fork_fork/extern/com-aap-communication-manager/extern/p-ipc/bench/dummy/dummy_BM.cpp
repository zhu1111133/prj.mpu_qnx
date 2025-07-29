#include "ClockTimer.hpp"
#include "nop.hpp"

#include <atomic>
#include <benchmark/benchmark.h>
#include <iostream>

#define QUEUE_SIZE 256U

uint32_t Val;
uint32_t Val2;
volatile uint32_t VolatileVal;
std::atomic<uint32_t> AtomicVal;
volatile uint8_t OneMegaByte[1024 * 1024 * 4];

static void BM_Dummy(benchmark::State& state)
{
    for (auto _ : state)
    {
    }
}
BENCHMARK(BM_Dummy)->UseRealTime();

static void BM_Dummy_StartClockTimer(benchmark::State& state)
{
    ClockTimer timer;
    for (auto _ : state)
    {
        timer.start();
        volatile uint32_t test = Val * 2;
        static_cast<void>(test);
    }
}
BENCHMARK(BM_Dummy_StartClockTimer)->UseRealTime();

static void BM_Dummy_Manual(benchmark::State& state)
{
    ClockTimer timer;
    for (auto _ : state)
    {
        timer.start();
        timer.stop();
        state.SetIterationTime(timer.timeInS());
    }
}
BENCHMARK(BM_Dummy_Manual)->UseManualTime();

static void BM_Nops(benchmark::State& state)
{
    for (auto _ : state)
    {
        nop(500);
    }
}
BENCHMARK(BM_Nops);

static void BM_Nops_Manual(benchmark::State& state)
{
    ClockTimer timer;
    for (auto _ : state)
    {
        timer.start();
        nop(500);
        timer.stop();
        state.SetIterationTime(timer.timeInS());
    }
}
BENCHMARK(BM_Nops_Manual);

static void BM_RamAccess_Manual(benchmark::State& state)
{
    ClockTimer timer;
    for (auto _ : state)
    {
        for (auto& val : OneMegaByte)
        {
            val = 42;
        }
        std::atomic_thread_fence(std::memory_order_seq_cst);
        timer.start();
        AtomicVal.compare_exchange_strong(Val, Val * 2);
        // static_cast<void>(VolatileVal);
        std::atomic_thread_fence(std::memory_order_seq_cst);
        timer.stop();
        state.SetIterationTime(timer.timeInS());
    }
}
BENCHMARK(BM_RamAccess_Manual)->UseManualTime()->Repetitions(10)->Iterations(10)->ReportAggregatesOnly();

static void BM_CompareExchange(benchmark::State& state)
{
    std::atomic<int> atom{0};
    for (auto _ : state)
    {
        auto tmp = atom.load(std::memory_order_relaxed);
        for (size_t i = 0; i < 1000; i++)
        {
            atom.compare_exchange_strong(tmp, tmp + 1, std::memory_order_acq_rel);
            tmp += 1;
            atom.compare_exchange_strong(tmp, tmp - 1, std::memory_order_acq_rel);
            tmp -= 1;
        }
    }
    state.SetItemsProcessed(state.iterations() * 1000);
}
BENCHMARK(BM_CompareExchange)->UseRealTime()->Iterations(10)->Repetitions(50)->ReportAggregatesOnly();