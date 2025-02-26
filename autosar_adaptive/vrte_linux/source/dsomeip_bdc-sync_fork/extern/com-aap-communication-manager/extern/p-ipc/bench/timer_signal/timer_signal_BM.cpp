#include "SemaTimer.hpp"
#include "Timer.hpp"
#include "nop.hpp"

#include <benchmark/benchmark.h>
#include <iostream>
#include <thread>

// Keep everything a cache line apart, you never know..
alignas(64) std::atomic<bool> ready;
alignas(64) std::atomic<bool> quit;
std::unique_ptr<Timer> timer;
std::unique_ptr<SemaTimer> sema_timer;

#define NOP_TIMES 20

//#define SIG SIGUSR1
#define SIG SIGRTMIN
#define DELAY_USEC 1000

/**
 * @brief Average time delay between desired and effective trigger.
 *
 * @todo
 * Different systems yield different time bases, the unit of the
 * values given by benchmark is not clear.
 */
auto mean_delay = [](const std::vector<double>& v) -> double {
    double mean = 0.;
    for (auto& value : v)
    {
        mean += (value - ((double)DELAY_USEC / 10000));
        std::cout << "Value: " << value << std::endl;
    }
    mean /= static_cast<double>(v.size());
    return mean;
};

static void handler(int)
{
    ready.store(false, std::memory_order_relaxed);
}
static void nophandler(int)
{
    std::cout << "nophandler" << std::endl;
}

/** @test Latency to arm a posix timer. */
static void BM_TimerArming(benchmark::State& state)
{
    timer = std::make_unique<Timer>();
    ready = false;
    timer->create(SIG, handler);
    for (auto _ : state)
    {
        timer->arm(10, 0);
    }
    timer->arm(0, 0);
    timer.reset();
}
BENCHMARK(BM_TimerArming)->UseRealTime()->Repetitions(3)->ReportAggregatesOnly();

/**
 * @test Delay from arming a timer to executing handler.
 *
 * The timer is set to DELAY_USEC, delay measured as the time difference between
 * the desired wakeup and the effective wakeup.
 *
 * Execute the handler code in the same thread.
 */
static void BM_TimerSignal_SameThread(benchmark::State& state)
{
    timer = std::make_unique<Timer>();
    ready = false;
    timer->create(SIG, handler, true);
    for (auto _ : state)
    {
        ready.store(true, std::memory_order_relaxed);
        timer->arm(0, DELAY_USEC * 1000);
        while (ready.load(std::memory_order_relaxed))
        {
            nop<NOP_TIMES>();
        };
    }
    timer.reset();
}
BENCHMARK(BM_TimerSignal_SameThread)->UseRealTime()->Repetitions(3)->ReportAggregatesOnly();
//->ComputeStatistics("mean_delay", mean_delay);

/**
 * @test Latency from arming a DELAY_USEC timer to executing handler.
 *
 * The timer is set to DELAY_USEC, delay measured as the time difference between
 * the desired wakeup and the effective wakeup.
 *
 * Execute the handler code in a different thread.
 */
void Worker_DifferentThread()
{
    timer = std::make_unique<Timer>();
    timer->create(SIG, nophandler, true);
    sigset_t set;
    sigemptyset(&set);
    sigaddset(&set, SIG);
    int sig;
    ready.store(false, std::memory_order_relaxed);
    do
    {
        // Wait until main() sends data
        // TODO: If the thread is not waiting, the
        // signal will be caught by the signal handler
        // We probably want to do the work in the signal handler directly so the
        // triggering doesn't get interrupted again
        sigwait(&set, &sig);
        // Do something
        // NOP_50();
        // NOP_50();
        ready.store(false, std::memory_order_relaxed);
    } while (!quit.load(std::memory_order_relaxed));
}
static void BM_TimerSignal_DifferentThread(benchmark::State& state)
{
    quit  = false;
    ready = true;
    std::thread thread{Worker_DifferentThread};
    while (ready)
        ;
    for (auto _ : state)
    {
        ready.store(true, std::memory_order_release);
        timer->arm(0, DELAY_USEC * 1000);
        while (ready.load(std::memory_order_relaxed))
        {
            nop<NOP_TIMES>();
        };
    }
    quit = true;
    // TODO: How to send signal immediately?
    timer->arm(0, 1);
    thread.join();
    timer.reset();
}
BENCHMARK(BM_TimerSignal_DifferentThread)->UseRealTime()->Repetitions(3)->ReportAggregatesOnly();
//->ComputeStatistics("mean_delay", mean_delay);

/**
 * @test Latency from arming a DELAY_USEC timer to executing handler.
 *
 * The timer is set to DELAY_USEC, delay measured as the time difference between
 * the desired wakeup and the effective wakeup.
 *
 * Use a semaphore together with nanosleep in a separate thread.
 *
 * @todo
 * The latency looks very large. It might be latency but not CPU time, since
 * the scheduler might not be as precise.
 */
void Worker_SemaTimer()
{
    do
    {
        // Wait until the timer is fired
        sema_timer->wait();
        // Do something
        // NOP_50();
        // NOP_50();
        ready.store(false, std::memory_order_relaxed);
    } while (!quit.load(std::memory_order_relaxed));
}
static void BM_TimerSignal_SemaTimer(benchmark::State& state)
{
    quit       = false;
    ready      = true;
    sema_timer = std::make_unique<SemaTimer>();
    std::thread thread{Worker_SemaTimer};
    // Sleep until worker is in wait state, we don't have
    // proper synchronization yet
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    for (auto _ : state)
    {
        ready.store(true, std::memory_order_release);
        sema_timer->arm(0, DELAY_USEC * 1000);
        while (ready.load(std::memory_order_relaxed))
        {
            nop<NOP_TIMES>();
        };
    }
    quit = true;
    sema_timer->arm(0, DELAY_USEC * 1000);
    thread.join();
    sema_timer.reset();
}
BENCHMARK(BM_TimerSignal_SemaTimer)->UseRealTime()->Repetitions(3)->ReportAggregatesOnly();
//->ComputeStatistics("mean_delay", mean_delay);
