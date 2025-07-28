#include "pipc/pub_sub/Subscriber.hpp"

#include "DataContainer.hpp"
#include "Metrics.hpp"
#include "common.hpp"
#include "nop.hpp"
#include "pipc/pub_sub/Publisher.hpp"
#include "pipc/shmem/MappedPtr.hpp"
#include "pipc/transport/Listener.hpp"

#include <iostream>

/** @brief No. of NOPs used for workload simulation. */
#define N_WORK_NOPS 100
/** @brief The payload to be sent. */
#define NBYTES 32U
using PAYLOAD_DATA = DataContainer<32>;

using namespace network;
using namespace pub_sub;
using namespace transport;

Socket client;
MsgDispatcher<Socket> Dispatcher;
Listener<Socket> ListenerClient{client, Dispatcher};
pub_sub::Subscriber<PAYLOAD_DATA> subscriber{TopicA, Dispatcher};
Endpoint_2<> publisherEndpoint{&client, PIPC_MAX_STATIC_PORTS};

int main()
{
    // Wait for the socket and statusExchange to become available
    Barrier.wait();
    // Set everything up now
    statusExchange.open();
    client.connect(SOCKET_NAME);
    ListenerClient.start();
    subscriber.setPublisher(publisherEndpoint);
    subscriber.registerSubscriptionStateChangeCbk([](SubscriberPublicState state) {
        statusExchange->subscribed = (state == SubscriberPublicState::kSubscribed);
    });
    subscriber.registerEventReceivedCbk([]() {
        PAYLOAD_DATA tmp;
        subscriber.try_receive(tmp);
        statusExchange->cnt--;
    });
    subscriber.subscribe();

    // Check whether we should quit every 500ms
    do
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    } while (!statusExchange->quit);

    ListenerClient.stop();
}
