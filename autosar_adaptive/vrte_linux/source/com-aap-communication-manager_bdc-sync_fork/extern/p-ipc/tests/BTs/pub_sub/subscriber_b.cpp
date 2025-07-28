#include "common.hpp"
#include "pipc/network/Listener.hpp"
#include "pipc/pub_sub/Subscriber.hpp"
#include "pipc/rte/App.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace pub_sub;

class T_PubSub_Subscriber_b : public testing::Test
{
public:
    T_PubSub_Subscriber_b()
    {
        // Connected sockets need to be available at the beginning
        // of the test case
        Barrier.wait();
        EXPECT_EQ(socket_b_a.connect("sock_a_b"), ReturnCode::kOk);
        listener_b_a.start();

        // Set up the subscriber's callbacks
        subscriber.registerSubscriptionStateChangeCbk([this](SubscriberPublicState state) {
            std::string stateString;

            std::cout << "SubscriptionStateChangeHandler: Changed to new "
                         "subscription state: "
                      << ToString(state) << std::endl;
            subscribed = (state == SubscriberPublicState::kSubscribed);
        });
        subscriber.registerEventReceivedCbk(
            [this]() { std::cout << "EventReceiveHandler: Received a new value." << std::endl; });
    }

    ~T_PubSub_Subscriber_b()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_b_a.stop();
    }

    /**
     * @brief The default MsgDispatcher from the transport runtime.
     */
    transport::MsgDispatcher& dispatcher = transport::Runtime::GetDispatcher();

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_b_a;
    network::Listener<transport::MsgDispatcher> listener_b_a{socket_b_a, dispatcher};

    /** @brief The subscriber. */
    rte::App<pub_sub::Subscriber<DATA_CONTAINER>> subscriber{TopicA};

    /** @brief Subscription flag set by the subscription callback. */
    volatile bool subscribed{false};
};

TEST_F(T_PubSub_Subscriber_b, Subscribe_Send_Receive)
{
    std::cout << "Transport is set up and reachable" << std::endl;

    subscriber.onProviderOnline(socket_b_a, PublisherCtrlPort);
    subscriber.subscribe();
    // Wait for the subscription state change
    std::cout << "proc_b: Waiting for subscription acknowledge." << std::endl;
    while (!subscribed)
        ;
    Barrier.wait();

    // Now poll until we receive something from the publisher
    std::cout << "proc_b: Waiting for data from publisher." << std::endl;
    DATA_CONTAINER valRx;
    while (!subscriber.tryReceive(valRx))
        ;
    ASSERT_EQ(valRx.payload[0], 42u);
    ASSERT_EQ(valRx.payload[1], 42u);
    while (!subscriber.tryReceive(valRx))
        ;
    ASSERT_EQ(valRx.payload[0], 43u);
    ASSERT_EQ(valRx.payload[1], 43u);
}
