#include "ClockTimer.hpp"
#include "DataContainer.hpp"
#include "Metrics.hpp"
#include "common.hpp"
#include "nop.hpp"
#include "pipc/pub_sub/Publisher.hpp"
#include "pipc/pub_sub/Subscriber.hpp"
#include "pipc/transport/Listener.hpp"

#include <benchmark/benchmark.h>
#include <iostream>

/** @brief No. of NOPs used for workload simulation. */
#define N_WORK_NOPS 100
/** @brief The payload to be sent. */
#define NBYTES 32U
using PAYLOAD_DATA = DataContainer<32>;

using namespace network;
using namespace pub_sub;
using namespace transport;

Socket server;
MsgDispatcher<Socket> Dispatcher;
Listener<Socket> ListenerServer{server, Dispatcher};
pub_sub::Publisher<PAYLOAD_DATA> publisher{TopicA, Dispatcher};

/**
 * @test Send bursts of messages and wait until the handler is called.
 *
 * Once the subscriber is subscribed successfully, the publisher sends 1..n
 * messages with notification. The subscriber's receive handler decrements a
 * counter everytime it receives a message, the counter is initialized to the
 * no. of message we expect to receive. We poll for the counter to become 0.
 * The time measured is the total time from the beginning
 * of sending messages to the last message received at the subscriber side.
 *
 * @remark
 * We need manual timing to give the sender enough time to sleep again.
 */
static void BM_PubSub_ReceiveHandler(benchmark::State& state)
{
    ClockTimer timer;
    metrics::Loops = state.range(0);
    PAYLOAD_DATA tmp{42};

    for (auto _ : state)
    {
        statusExchange->cnt = metrics::Loops;
        timer.start();
        for (size_t i = 0; i < metrics::Loops; i++)
        {
            publisher.send(tmp);
        }
        do
        {
            nop<50>();
        } while (statusExchange->cnt > 0U);
        timer.stop();
        state.SetIterationTime(timer.timeInS());
        // Give the receiver some time to sleep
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

int main(int argc, char** argv)
{
    // Set up the socket and statusExchange
    server.create(SOCKET_NAME);
    statusExchange.create();
    ListenerServer.start();
    Barrier.wait();
    // Wait until the subscriber is ready
    while (!statusExchange->subscribed)
        ;

    // Run benchmarks
    ::benchmark::Initialize(&argc, argv);
    ::benchmark::RunSpecifiedBenchmarks();

    // Shut down
    ListenerServer.stop();
    statusExchange->quit = true;
}
