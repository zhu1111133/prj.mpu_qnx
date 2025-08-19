#include "common.hpp"
#include "pipc/network/Listener.hpp"
#include "pipc/pub_sub/LoanSubscriber.hpp"
#include "pipc/rte/App.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace loan;
using namespace pub_sub;

class pub_sub_loan_IT_subscriber_c : public testing::Test
{
public:
    pub_sub_loan_IT_subscriber_c()
    {
        // Connected sockets and the publisher need to be available at the beginning
        // of the test case
        Barrier.wait();
        EXPECT_EQ(socket_c_a.connect("sock_a_c"), ReturnCode::kOk);
        listener_c_a.start();

        // Set up the subscriber's callbacks
        subscriber.registerSubscriptionStateChangeCbk([this](SubscriberPublicState state) {
            std::string stateString;

            std::cout << "proc_c: Changed to new subscription state: " << ToString(state) << std::endl;
            subscribed = (state == SubscriberPublicState::kSubscribed);
        });
        subscriber.registerEventReceivedCbk([this]() { std::cout << "proc_c: Received a new value." << std::endl; });
    }

    ~pub_sub_loan_IT_subscriber_c()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_c_a.stop();
    }

    /**
     * @brief The default MsgDispatcher from the transport runtime.
     */
    transport::MsgDispatcher& dispatcher = transport::Runtime::GetDispatcher();

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_c_a;
    network::Listener<transport::MsgDispatcher> listener_c_a{socket_c_a, dispatcher};

    /** @brief The subscriber. */
    rte::App<LoanSubscriber<DATA_CONTAINER>> subscriber{TopicA};

    /** @brief Subscription flag set by the subscription callback. */
    volatile bool subscribed{false};
};

TEST_F(pub_sub_loan_IT_subscriber_c, Subscribe_Send_Receive)
{
    std::cout << "Transport is set up and reachable" << std::endl;

    subscriber.onProviderOnline(socket_c_a, PublisherPort);
    subscriber.subscribe();
    // Wait for the subscription state change
    std::cout << "proc_c: Waiting for subscription acknowledge." << std::endl;
    while (!subscribed)
        ;
    Barrier.wait();

    // Now poll until we receive something from the publisher
    std::cout << "proc_c: Waiting for data from publisher." << std::endl;
    LoanedSamplePtr<const DATA_CONTAINER> valRx;
    for (size_t i = 0; i < N_MSGS; i++)
    {
        while (!subscriber.tryReceive(valRx))
            ;
        ASSERT_EQ(valRx->payload[0], i);
        ASSERT_EQ(valRx->payload[1], i);
    }
}
