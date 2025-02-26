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

/** @brief Send bursts of pulses. */
static void BM_QnxMp_Bursts_Pulse(benchmark::State& state)
{
    iterations     = state.range(0);
    metrics::Loops = state.range(0);

    for (auto _ : state)
    {
        statusExchange->cnt = iterations;
        for (size_t i = 0; i < iterations; i++)
        {
            client.sendPulse(_PULSE_CODE_MINAVAIL, 42);
        }

        while (statusExchange->cnt > 0U)
        {
            nop<50>();
        };
    }
}
BENCHMARK(BM_QnxMp_Bursts_Pulse)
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
    client.sendPulse(_PULSE_CODE_MINAVAIL, 0);
}