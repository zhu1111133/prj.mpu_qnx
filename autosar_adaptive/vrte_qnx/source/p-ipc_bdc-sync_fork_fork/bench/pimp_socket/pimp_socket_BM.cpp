#include "DataContainer.hpp"
#include "nop.hpp"
#include "pipc/pimp/Socket.hpp"

#include <atomic>
#include <benchmark/benchmark.h>
#include <iostream>
#include <thread>

#define NBYTES 32
#define N_WORK_NOPS 100
#define SOCKET_NAME "/pimp_loopback"
#define MAX_MESSAGES 16
#define DATA_CONTAINER DataContainer<NBYTES>

using namespace network;

Socket server;
Socket client;
std::atomic<bool> ready;
size_t iterations;
bool quit;

auto lat_per_msg = [](const std::vector<double>& v) -> double {
    double tmp = 0.;
    for (auto& value : v)
    {
        tmp += value;
    }
    tmp /= static_cast<double>((v.size() * iterations));
    return tmp;
};

// Send with notification mechanism
void worker_thread_notify()
{
    Socket::SlotStorage tmp;
    // TODO: No copy function for unprotected socket available yet
    // DATA_CONTAINER tmp;
    ready = false;
    do
    {
        for (size_t i = 0; i < iterations; i++)
        {
            server.wait();
            server.tryReceive(tmp);
            // Simulate some workload
            nop(N_WORK_NOPS);
        }
        ready = false;
    } while (!quit);
}
static void BM_PimpSocket_notify(benchmark::State& state)
{
    DATA_CONTAINER tmp;
    quit  = false;
    ready = true;
    server.create(SOCKET_NAME);
    client.loopBack(server);
    iterations = state.range(0);
    std::thread worker(worker_thread_notify);
    while (ready)
        ;
    for (auto _ : state)
    {
        ready = true;
        for (size_t i = 0; i < iterations; i++)
            client.send(tmp);
        while (ready)
        {
            nop<50>();
        };
    }

    quit = true;
    for (size_t i = 0; i < iterations; i++)
        client.send(tmp);
    worker.join();
    server.close();
    client.close();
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
    Socket::SlotStorage tmp;
    // TODO: No copy function for unprotected socket available yet
    // DATA_CONTAINER tmp;
    ready = false;
    ReturnCode ret;
    do
    {
        for (size_t i = 0; i < iterations; i++)
        {
            do
            {
                ret = server.tryReceive(tmp);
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
    quit  = false;
    ready = true;
    server.create(SOCKET_NAME);
    client.loopBack(server);
    iterations = state.range(0);
    std::thread worker(worker_thread_poll);
    while (ready)
        ;
    for (auto _ : state)
    {
        ready = true;
        for (size_t i = 0; i < iterations; i++)
            client.sendNoNotify(tmp);
        while (ready)
        {
            nop<50>();
        };
    }

    quit = true;
    for (size_t i = 0; i < iterations; i++)
        client.sendNoNotify(tmp);
    worker.join();
    server.close();
    client.close();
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
