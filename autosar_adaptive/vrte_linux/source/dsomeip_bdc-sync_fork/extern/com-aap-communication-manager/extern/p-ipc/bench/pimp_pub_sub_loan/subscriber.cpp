#include "pub_sub_loan/Subscriber.hpp"

#include "DataContainer.hpp"
#include "Metrics.hpp"
#include "common.hpp"
#include "nop.hpp"
#include "pipc/shmem/MappedPtr.hpp"
#include "pipc/transport/Listener.hpp"

#include <iostream>

using namespace network;
using namespace pub_sub;
using namespace pub_sub_loan;
using namespace loan;
using namespace transport;

Socket client;
MsgDispatcher<Socket> Dispatcher;
Listener<Socket> ListenerClient{client, Dispatcher};
Endpoint_2<> publisherEndpoint{&client, PIPC_MAX_STATIC_PORTS, PIPC_MAX_STATIC_PORTS + 1};

int main()
{
    // Wait for the socket, statusExchange and publisher to become available
    Barrier.wait();
    // Set everything up now
    // Use a storage of 1024 messages to give the receiver more time to process
    // restitute messages
    Subscriber<PAYLOAD_DATA, SUBSCRIBER_MAX_SAMPLES, PUBLISHER_MAX_SAMPLES> subscriber{TopicA, Dispatcher};
    statusExchange.open();
    client.connect(SOCKET_NAME);
    ListenerClient.start();
    subscriber.setPublisher(publisherEndpoint);
    subscriber.registerSubscriptionStateChangeCbk([](SubscriberPublicState state) {
        std::cout << "New subscription state: " << (int)state << std::endl;
        statusExchange->subscribed = (state == SubscriberPublicState::kSubscribed);
    });
    subscriber.registerEventReceivedCbk([&subscriber]() {
        LoanedSamplePtr<PAYLOAD_DATA> tmp;
        auto ret = subscriber.try_receive(tmp);
        if (!ret)
        {
            std::cout << "Something went wrong, good bye" << std::endl;
            std::abort();
        }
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
