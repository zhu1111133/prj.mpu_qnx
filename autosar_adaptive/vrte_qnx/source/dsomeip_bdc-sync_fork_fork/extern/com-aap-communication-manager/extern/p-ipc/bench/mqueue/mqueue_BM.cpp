#include "ClockTimer.hpp"
#include "mq.hpp"
#include "nop.hpp"

#include <atomic>
#include <benchmark/benchmark.h>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

#define NBYTES 32
#define N_WORK_NOPS 100
#define MSG_QUEUE_NAME "/sp-example-server"
#define MAX_MESSAGES 10

MessageQueue server{MSG_QUEUE_NAME, NBYTES, MAX_MESSAGES};
MessageQueue client{MSG_QUEUE_NAME};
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

void worker_thread()
{
    ready = false;
    do
    {
        for (size_t i = 0; i < iterations; i++)
        {
            server.receive<NBYTES>();
            // Simulate some workload
            nop(N_WORK_NOPS);
        }
        ready = false;
    } while (!quit);
}

static void BM_MQueue(benchmark::State& state)
{
    quit       = false;
    ready      = true;
    iterations = state.range(0);
    std::thread worker(worker_thread);
    while (ready)
        ;
    for (auto _ : state)
    {
        ready = true;
        for (size_t i = 0; i < iterations; i++)
            client.send<NBYTES>();
        while (ready)
        {
            nop<50>();
        };
    }

    quit = true;
    for (size_t i = 0; i < iterations; i++)
        client.send<NBYTES>();
    worker.join();
}

BENCHMARK(BM_MQueue)
    ->ArgName("n_msg")
    ->Arg(1)
    ->Arg(2)
    ->Arg(5)
    ->Arg(10)
    ->UseRealTime()
    ->Repetitions(3)
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", lat_per_msg);
