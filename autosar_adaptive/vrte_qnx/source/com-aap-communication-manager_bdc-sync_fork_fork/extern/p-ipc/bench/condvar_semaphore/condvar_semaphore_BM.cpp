//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ClockTimer.hpp"
#include "nop.hpp"
#include "pipc/utils/NamedSemaphore.hpp"
#include "pipc/utils/Semaphore.hpp"

#include <atomic>
#include <benchmark/benchmark.h>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

using namespace utils;

// Keep everything a cache line apart, you never know..
alignas(64) std::mutex m;
alignas(64) std::condition_variable cv;
alignas(64) std::unique_ptr<Semaphore> semaphore;
alignas(64) std::unique_ptr<NamedSemaphore> named_semaphore;
alignas(64) std::atomic<bool> ready;
alignas(64) std::atomic<bool> quit;

// Use a C++ CondVar for wakeup
void Worker_CondVar()
{
    std::unique_lock<std::mutex> lk(m);
    ready = false;
    do
    {
        // Wait until main() sends data
        cv.wait(lk, [] { return ready.load(std::memory_order_relaxed); });
        // HINT: If we do something long we might have to unlock the worker part
        // in practice, as otherwise the notifier might be blocked for a while
        // lk.unlock();
        // lk.lock();
        ready.store(false, std::memory_order_relaxed);
    } while (!quit);
}
static void BM_CondVar(benchmark::State& state)
{
    quit  = false;
    ready = true;

    std::thread worker(Worker_CondVar);
    // Wait until the worker thread is created and blocks
    while (ready.load(std::memory_order_relaxed))
    {
        nop<50>();
    };

    for (auto _ : state)
    {
        // Give the worker some time to lay low
        nop<100>();
        // send data to the worker thread
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
            std::lock_guard<std::mutex> lk(m);
            // clang-format on
            ready.store(true, std::memory_order_relaxed);
        }
        cv.notify_one();

        while (ready.load(std::memory_order_relaxed))
        {
            nop<10>();
        };
    }

    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk(m);
        // clang-format on
        quit  = true;
        ready = true;
    }
    cv.notify_one();
    worker.join();
}
BENCHMARK(BM_CondVar)->UseRealTime()->Iterations(10000)->Repetitions(50)->ReportAggregatesOnly();

// Use a semaphore for wakeup
void Worker_Semaphore()
{
    ready = false;
    do
    {
        // Wait until main() sends data
        semaphore->wait();
        // Reset the ready flag
        ready.store(false, std::memory_order_relaxed);
    } while (!quit);
}
static void BM_Semaphore(benchmark::State& state)
{
    quit  = false;
    ready = true;
    if (state.range(0) == 0)
    {
        semaphore = std::make_unique<Semaphore>(0, false);
    }
    else if (state.range(0) == 1)
    {
        semaphore = std::make_unique<Semaphore>(0, true);
    }
    std::thread worker(Worker_Semaphore);
    // Wait until the worker thread is created and blocks
    while (ready.load(std::memory_order_relaxed))
    {
        nop<50>();
    };

    for (auto _ : state)
    {
        // Give the worker some time to lay low
        nop<100>();
        // send data to the worker thread
        ready = true;
        semaphore->post();
        while (ready.load(std::memory_order_relaxed))
        {
            nop<50>();
        };
    }

    quit = true;
    semaphore->post();
    worker.join();
}
BENCHMARK(BM_Semaphore)->Arg(0)->Arg(1)->UseRealTime()->Iterations(10000)->Repetitions(50)->ReportAggregatesOnly();

// Use a named semaphore for wakeup
void Worker_NamedSemaphore()
{
    ready = false;
    do
    {
        // Wait until main() sends data
        named_semaphore->wait();
        // Reset the ready flag
        ready.store(false, std::memory_order_relaxed);
    } while (!quit);
}
static void BM_NamedSemaphore(benchmark::State& state)
{
    quit  = false;
    ready = true;
    named_semaphore.reset(new NamedSemaphore(0, "my_sema"));
    std::thread worker(Worker_NamedSemaphore);
    // Wait until the worker thread is created and blocks
    while (ready.load(std::memory_order_relaxed))
    {
        nop<50>();
    };

    for (auto _ : state)
    {
        // Give the worker some time to lay low
        nop<100>();
        // send data to the worker thread
        ready = true;
        named_semaphore->post();
        while (ready.load(std::memory_order_relaxed))
        {
            nop<50>();
        };
    }

    quit = true;
    named_semaphore->post();
    worker.join();
    named_semaphore.reset();
}
BENCHMARK(BM_NamedSemaphore)->UseRealTime()->Iterations(10000)->Repetitions(50)->ReportAggregatesOnly();
