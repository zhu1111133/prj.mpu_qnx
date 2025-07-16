#include "ClockTimer.hpp"
#include "DataContainer.hpp"
#include "Metrics.hpp"
#include "common.hpp"
#include "nop.hpp"
#define private public
#include "pub_sub_loan/Publisher.hpp"
#undef private
#include <benchmark/benchmark.h>
#include <iostream>

using namespace network;
using namespace pub_sub_loan;
using namespace pub_sub;
using namespace transport;

Socket server;
MsgDispatcher<Socket> Dispatcher;
Listener<Socket> ListenerServer{server, Dispatcher};
Publisher<PAYLOAD_DATA, PUBLISHER_MAX_SAMPLES> publisher{TopicA, Dispatcher};

/**
 * @test Send messages and wait until the handler is called.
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
            auto ptr = publisher.allocate();
            if (!ptr)
            {
                std::cout << "Pointer not valid, good bye..." << std::endl;
            }
            publisher.send(std::move(ptr));
        }
        do
        {
            nop<N_POLL_NOPS>();
        } while (statusExchange->cnt > 0U);
        timer.stop();
        state.SetIterationTime(timer.timeInS());
        // Give the publisher some time to process restitutions
        size_t size;
        size_t loops = metrics::Loops;
        do
        {
            nop<N_POLL_NOPS>();
            size = publisher.samplePool_.freeList_.size();
        } while (size <= loops);
    }
    do
    {
        nop<N_POLL_NOPS>();
    } while (!publisher.samplePool_.freeList_.full());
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

    std::cout << "Shutting down..." << std::endl;

    // Shut down
    ListenerServer.stop();
    statusExchange->quit = true;
}
