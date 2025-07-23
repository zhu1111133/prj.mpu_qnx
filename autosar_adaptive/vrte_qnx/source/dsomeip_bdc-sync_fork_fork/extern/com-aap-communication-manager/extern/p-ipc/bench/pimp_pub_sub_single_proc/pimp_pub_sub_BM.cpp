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
Socket client;
std::atomic<bool> subscribed;

MsgDispatcher<Socket> Dispatcher;
pub_sub::Publisher<PAYLOAD_DATA> publisher{TopicA, Dispatcher};
Endpoint_2<> publisherEndpoint{&client, PIPC_MAX_STATIC_PORTS};
pub_sub::Subscriber<PAYLOAD_DATA> subscriber{TopicA, Dispatcher};

Listener<Socket> ListenerServer{server, Dispatcher};
Listener<Socket> ListenerClient{client, Dispatcher};

/**
 * @test Send messages and wait until they are received.
 *
 * Once the subscriber is subscribed successfully, the publisher sends 1..n
 * messages with notification. We poll for the availability of the messages at
 * the subscriber side.
 * The time measured is the total time from the beginning
 * of sending messages to the last message received at the subscriber side.
 */
static void BM_PubSub_MsgReception(benchmark::State& state)
{
    metrics::Loops = state.range(0);
    PAYLOAD_DATA tmp{42};
    subscribed = false;
    server.create(SOCKET_NAME);
    client.loop_back(server);
    ListenerServer.start();
    ListenerClient.start();
    subscriber.setPublisher(publisherEndpoint);
    subscriber.registerSubscriptionStateChangeCbk(
        [](SubscriberPublicState state) { subscribed = (state == SubscriberPublicState::kSubscribed); });
    subscriber.subscribe();
    while (!subscribed)
        ;

    for (auto _ : state)
    {
        size_t cnt = metrics::Loops;
        for (size_t i = 0; i < metrics::Loops; i++)
        {
            publisher.send(tmp);
        }
        do
        {
            if (subscriber.try_receive(tmp))
            {
                cnt--;
            }
            nop<50>();
        } while (cnt > 0U);
    }

    subscriber.unsubscribe();
    while (subscribed)
        ;
    ListenerServer.stop();
    ListenerClient.stop();
    server.close();
    client.close();
}
BENCHMARK(BM_PubSub_MsgReception)
    ->ArgName("n_msg")
    ->Arg(1)
    ->Arg(2)
    ->Arg(5)
    ->Arg(10)
    ->UseRealTime()
    ->Repetitions(3)
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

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
    size_t cnt;
    metrics::Loops = state.range(0);
    PAYLOAD_DATA tmp{42};
    subscribed = false;
    server.create(SOCKET_NAME);
    client.loop_back(server);
    ListenerServer.start();
    ListenerClient.start();
    subscriber.setPublisher(publisherEndpoint);
    subscriber.registerSubscriptionStateChangeCbk(
        [](SubscriberPublicState state) { subscribed = (state == SubscriberPublicState::kSubscribed); });
    subscriber.registerEventReceivedCbk([&cnt]() {
        PAYLOAD_DATA tmp;
        subscriber.try_receive(tmp);
        cnt--;
    });
    subscriber.subscribe();
    while (!subscribed)
        ;

    for (auto _ : state)
    {
        cnt = metrics::Loops;
        for (size_t i = 0; i < metrics::Loops; i++)
        {
            publisher.send(tmp);
        }
        do
        {
            nop<50>();
        } while (cnt > 0U);
    }

    subscriber.unsubscribe();
    while (subscribed)
        ;
    ListenerServer.stop();
    ListenerClient.stop();
    server.close();
    client.close();
}
BENCHMARK(BM_PubSub_ReceiveHandler)
    ->ArgName("n_msg")
    ->Arg(1)
    ->Arg(2)
    ->Arg(5)
    ->Arg(10)
    ->UseRealTime()
    ->Repetitions(3)
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);
