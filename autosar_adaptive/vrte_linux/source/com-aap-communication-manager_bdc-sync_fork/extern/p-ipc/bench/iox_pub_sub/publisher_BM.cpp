#include "ClockTimer.hpp"
#include "DataContainer.hpp"
#include "Metrics.hpp"
#include "common.hpp"
#include "iceoryx_posh/popo/publisher.hpp"
#include "iceoryx_posh/runtime/posh_runtime.hpp"
#include "iceoryx_utils/posix_wrapper/signal_handler.hpp"
#include "nop.hpp"

#include <benchmark/benchmark.h>
#include <iostream>
#include <vector>

/** @brief No. of NOPs used for workload simulation. */
#define N_WORK_NOPS 100
/** @brief The payload to be sent. */
#define NBYTES 32U
using PAYLOAD_DATA = DataContainer<32>;

/**
 * @test Send messages and wait until the handler is called.
 *
 * Once the subscriber is subscribed successfully, the publisher sends 1..n
 * messages with notification. The subscriber's receive handler decrements a
 * counter everytime it receives a message, the counter is initialized to the
 * no. of message we expect to receive. We poll for the counter to become 0.
 * The time measured is the total time from the beginning
 * of sending messages to the last message received at the subscriber side.
 */
static void BM_PubSub_ReceiveHandler(benchmark::State& state)
{
    ClockTimer timer;
    metrics::Loops = state.range(0);
    PAYLOAD_DATA tmp{42};

    // Set up the publisher
    iox::popo::Publisher<PAYLOAD_DATA> publisher{{"foo", "foo", "foo"}};
    // Wait until the subscriber is ready
    while (!statusExchange->subscribed)
        ;

    for (auto _ : state)
    {
        statusExchange->cnt = metrics::Loops;
        timer.start();
        for (size_t i = 0; i < metrics::Loops; i++)
        {
            static_cast<void>(publisher.publishCopyOf(tmp));
        }
        do
        {
            nop<50>();
        } while (statusExchange->cnt > 0U);
        timer.stop();
        state.SetIterationTime(timer.timeInS());
        // Give the sender some time to sleep
        nop<100>();
    }
}
BENCHMARK(BM_PubSub_ReceiveHandler)
    ->ArgName("n_msg")
    ->Arg(1)
    ->Arg(2)
    ->Arg(4)
    ->Arg(8)
    ->Arg(32)
    ->Arg(64)
    ->UseManualTime()
    ->Repetitions(3)
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

/**
 * @test Send messages and wait until the handler is called.
 *
 * Same as before, but with pre-loaned samples.
 */
static void BM_PubSub_ReceiveHandler_Preloaned(benchmark::State& state)
{
    ClockTimer timer;
    metrics::Loops = state.range(0);
    PAYLOAD_DATA tmp{42};

    // Set up the publisher
    iox::popo::Publisher<PAYLOAD_DATA> publisher{{"foo", "foo", "foo"}};
    // Wait until the subscriber is ready
    while (!statusExchange->subscribed)
        ;

    for (auto _ : state)
    {
        statusExchange->cnt = metrics::Loops;
        std::vector<
            iox::cxx::expected<iox::popo::Sample<PAYLOAD_DATA, iox::mepoo::NoUserHeader>, iox::popo::AllocationError>>
            loans;
        for (size_t i = 0; i < metrics::Loops; i++)
        {
            loans.emplace_back(publisher.loan());
        }
        timer.start();
        for (size_t i = 0; i < metrics::Loops; i++)
        {
            static_cast<void>(publisher.publish(std::move(loans[i].value())));
        }
        do
        {
            nop<50>();
        } while (statusExchange->cnt > 0U);
        timer.stop();
        state.SetIterationTime(timer.timeInS());
        // Give the sender some time to sleep
        nop<100>();
    }
}
BENCHMARK(BM_PubSub_ReceiveHandler_Preloaned)
    ->ArgName("n_msg")
    ->Arg(1)
    ->Arg(2)
    ->Arg(4)
    ->Arg(8)
    ->Arg(32)
    ->Arg(64)
    ->UseManualTime()
    ->Repetitions(3)
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

int main(int argc, char** argv)
{
    iox::runtime::PoshRuntime::initRuntime("iox_pub_sub_BM_publisher");
    // Set up the statusExchange
    statusExchange.create();
    Barrier.wait();

    // Run benchmarks
    ::benchmark::Initialize(&argc, argv);
    ::benchmark::RunSpecifiedBenchmarks();

    // Shut down
    statusExchange->quit = true;
}