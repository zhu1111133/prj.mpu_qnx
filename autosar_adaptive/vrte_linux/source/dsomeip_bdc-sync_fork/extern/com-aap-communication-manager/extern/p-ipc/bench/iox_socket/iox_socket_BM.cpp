#include "DataContainer.hpp"
#include "ext_wrappers/IoxFiFo.hpp"
#include "ext_wrappers/IoxSoFi.hpp"
#include "nop.hpp"
#include "pipc/utils/Semaphore.hpp"

#include <atomic>
#include <benchmark/benchmark.h>
#include <iostream>
#include <thread>

#define NBYTES 32
#define N_WORK_NOPS 100
#define MAX_MESSAGES 16
#define DATA_CONTAINER DataContainer<NBYTES>

struct IoxChannel
{
    IoxSoFiQueue<DATA_CONTAINER, MAX_MESSAGES> queue;
    alignas(64) utils::Semaphore signal{0, true};

    inline ReturnCode send(const DATA_CONTAINER& msg)
    {
        auto ret = queue.try_push(msg);
        if (ret == ReturnCode::kOk)
        {
            signal.post();
        }
        else
        {
            std::cout << "Error during socket send: " << (int)ret << std::endl;
        }
        return ret;
    }

    inline ReturnCode send_no_notify(const DATA_CONTAINER& msg)
    {
        auto ret = queue.try_push(msg);
        if (ret == ReturnCode::kOk)
        {
        }
        else
        {
            std::cout << "Error during socket send: " << (int)ret << std::endl;
        }
        return ret;
    }

    inline ReturnCode try_receive(DATA_CONTAINER& msg)
    {
        return queue.try_pop(msg);
    }

    inline ReturnCode receive(DATA_CONTAINER& msg)
    {
        signal.wait();
        return queue.try_pop(msg);
    }
};

IoxChannel channel;
std::atomic<bool> ready;
size_t iterations;
bool quit;

auto lat_per_msg = [](const std::vector<double>& v) -> double {
    double tmp = 0.;
    for (auto& value : v)
    {
        tmp += value;
    }
    tmp /= static_cast<double>(v.size() * iterations);
    return tmp;
};

// Send with notification mechanism
void worker_thread_notify()
{
    DATA_CONTAINER tmp;
    ready = false;
    do
    {
        for (size_t i = 0; i < iterations; i++)
        {
            channel.receive(tmp);
            // Simulate some workload
            nop(N_WORK_NOPS);
        }
        ready = false;
    } while (!quit);
}
static void BM_PimpSocket_notify(benchmark::State& state)
{
    DATA_CONTAINER tmp;
    quit       = false;
    ready      = true;
    iterations = state.range(0);
    std::thread worker(worker_thread_notify);
    while (ready)
        ;
    for (auto _ : state)
    {
        ready = true;
        for (size_t i = 0; i < iterations; i++)
            channel.send(tmp);
        while (ready)
        {
            nop<50>();
        };
    }

    quit = true;
    for (size_t i = 0; i < iterations; i++)
        channel.send(tmp);
    worker.join();
}
BENCHMARK(BM_PimpSocket_notify)
    ->ArgName("n_msg")
    ->Arg(1)
    ->Arg(2)
    ->Arg(5)
    ->Arg(10)
    ->UseRealTime()
    ->Repetitions(3)
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", lat_per_msg);

// Send with polling mechanism
void worker_thread_poll()
{
    DATA_CONTAINER tmp;
    ready = false;
    ReturnCode ret;
    do
    {
        for (size_t i = 0; i < iterations; i++)
        {
            do
            {
                ret = channel.try_receive(tmp);
            } while (ret != ReturnCode::kOk);
            // Simulate some workload
            nop(N_WORK_NOPS);
        }
        ready = false;
    } while (!quit);
}
static void BM_PimpSocket_poll(benchmark::State& state)
{
    DATA_CONTAINER tmp;
    quit       = false;
    ready      = true;
    iterations = state.range(0);
    std::thread worker(worker_thread_poll);
    while (ready)
        ;
    for (auto _ : state)
    {
        ready = true;
        for (size_t i = 0; i < iterations; i++)
            channel.send_no_notify(tmp);
        while (ready)
        {
            nop<50>();
        };
    }

    quit = true;
    for (size_t i = 0; i < iterations; i++)
        channel.send_no_notify(tmp);
    worker.join();
}
BENCHMARK(BM_PimpSocket_poll)
    ->ArgName("n_msg")
    ->Arg(1)
    ->Arg(2)
    ->Arg(5)
    ->Arg(10)
    ->UseRealTime()
    ->Repetitions(3)
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", lat_per_msg);
