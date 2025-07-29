#include "ClockTimer.hpp"
#include "nop.hpp"
#include "uds_client.hpp"
#include "uds_server.hpp"

#include <atomic>
#include <benchmark/benchmark.h>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

#define NBYTES 32
#define N_WORK_NOPS 100

std::unique_ptr<ServerSocket> server;
std::unique_ptr<ClientSocket> client;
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
            server->receive<NBYTES>();
            // Simulate some workload
            nop(N_WORK_NOPS);
        }
        ready = false;
    } while (!quit);
}

static void BM_UDS(benchmark::State& state)
{
    quit       = false;
    ready      = false;
    iterations = state.range(0);
    server     = std::make_unique<ServerSocket>();
    std::thread worker(worker_thread);
    while (ready)
        ;
    client = std::make_unique<ClientSocket>();

    for (auto _ : state)
    {
        ready = true;
        for (size_t i = 0; i < iterations; i++)
        {
            client->send<NBYTES>();
        }

        while (ready)
        {
            nop<50>();
        };
    }

    quit = true;
    for (size_t i = 0; i < iterations; i++)
    {
        client->send<NBYTES>();
    }

    worker.join();
}

BENCHMARK(BM_UDS)
    ->ArgName("n_msg")
    ->Arg(1)
    ->Arg(2)
    ->Arg(5)
    ->Arg(10)
    ->UseRealTime()
    ->Repetitions(3)
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", lat_per_msg);
