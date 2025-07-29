#include "Metrics.hpp"
#include "common.hpp"
#include "nop.hpp"
#include "qnx/NodeSndrQnx.hpp"

#include <benchmark/benchmark.h>
#include <iostream>
#include <thread>

NodeSndrQnx client{QNX_CHANNEL_NAME};
size_t iterations;
bool quit;

/** @brief Send single messages with given size. */
static void BM_QnxMp_Sizes(benchmark::State& state)
{
    MyMsg<1024 * 64> msg;
    msg.payload[0] = 42;
    iterations     = 1U;

    for (auto _ : state)
    {
        statusExchange->cnt = 1U;
        for (size_t i = 0; i < iterations; i++)
        {
            client.send(reinterpret_cast<uint8_t*>(&msg), state.range(0) + sizeof(_pulse));
        }

        while (statusExchange->cnt > 0U)
        {
            nop<50>();
        };
    }
}
BENCHMARK(BM_QnxMp_Sizes)
    ->ArgName("Byte")
    ->Arg(8)
    ->Arg(16)
    ->Range(32, 1 << 16)
    ->UseRealTime()
    ->Repetitions(3)
    ->ReportAggregatesOnly();

/** @brief Send bursts of n messages of 32 Byte. */
static void BM_QnxMp_Bursts_32B(benchmark::State& state)
{
    MyMsg<1024 * 64> msg;
    msg.payload[0]       = 42;
    iterations           = state.range(0);
    metrics::Loops       = state.range(0);
    statusExchange->mode = 1;

    for (auto _ : state)
    {
        statusExchange->cnt = iterations;
        for (size_t i = 0; i < iterations; i++)
        {
            client.send(reinterpret_cast<uint8_t*>(&msg), 32 + sizeof(_pulse));
        }

        while (statusExchange->cnt > 0U)
        {
            nop<50>();
        };
    }
}
BENCHMARK(BM_QnxMp_Bursts_32B)
    ->ArgName("n_msg")
    ->Arg(1)
    ->Arg(2)
    ->Arg(5)
    ->Arg(10)
    ->UseRealTime()
    ->Repetitions(3)
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

int main(int argc, char** argv)
{
    // Wait for the socket and statusExchange to become available
    Barrier.wait();
    // Set everything up now
    statusExchange.open();
    client.connect();

    // Run benchmarks
    ::benchmark::Initialize(&argc, argv);
    ::benchmark::RunSpecifiedBenchmarks();

    // Quit
    MyMsg<1> msg;
    msg.payload[0] = 0;
    client.send(reinterpret_cast<uint8_t*>(&msg), 1 + sizeof(_pulse));
}