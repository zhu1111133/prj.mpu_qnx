/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#define private public
#define protected public
#include "pipc/sd/Runtime.hpp"
#undef protected
#undef private

#include "Barrier.hpp"
#include "DataContainer.hpp"
#include "SharedBarrier.hpp"
#include "pipc/pub_sub/Publisher.hpp"
#include "pipc/pub_sub/Subscriber.hpp"
#include "pipc/sd/App.hpp"

#include "gtest/gtest.h"

#define DATA_CONTAINER DataContainer<16>

using namespace pipc;
using namespace proc_reg;
using namespace pub_sub;

/**
 * @brief Test that if the publisher and subscriber are both on the same Process then the ConnectionMode should be
 * kLoopback (same channel for rx & tx).
 */
class BT_sd_loopback_pub_sub : public testing::Test
{
public:
    using TestPublisher  = sd::App<Publisher<DATA_CONTAINER>>;
    using TestSubscriber = sd::App<Subscriber<DATA_CONTAINER>>;

    static void SetUpTestSuite()
    {
        sd::Runtime::GetInstance("sd_loopback");
    }

    /** @brief the publisher thread. */
    void publisher_loop()
    {
        auto& sdRuntime = sd::Runtime::GetInstance();

        // The publisher
        TestPublisher publisher{publisherId, sdRuntime};

        publisher.startOffer();

        // wait for 1 subscriber
        while (!publisher.hasSubscribers())
        {
            usleep(100000);
        }

        std::cout << "Publisher Sending data" << std::endl;
        DATA_CONTAINER valTx{42};
        publisher.send(valTx);
        // Check the ConnectionMode
        EXPECT_EQ(sdRuntime.procConnectionsRegistry_.entries_[0].socket.connectionMode_,
                  pimp::ConnectionMode::kLoopBack);
        endTestBarrier.wait();
    }

    /** @brief the subscriber thread. */
    void subscriber_loop()
    {
        // The subscriber
        auto& sdRuntime = sd::Runtime::GetInstance();
        TestSubscriber subscriber{publisherId, sdRuntime};

        subscriber.registerSubscriptionStateChangeCbk([this](pub_sub::SubscriberPublicState state) {
            std::cout << "SubscriptionStateChangeHandler: Changed to " << ToString(state) << std::endl;
        });
        subscriber.registerEventReceivedCbk(
            [this]() { std::cout << "EventReceiveHandler: Received a new value." << std::endl; });

        subscriber.subscribe();

        // wait till subscribed
        while (subscriber.getSubscriptionState() != SubscriberPublicState::kSubscribed)
            ;

        // Now poll until we receive something from the publisher
        std::cout << "Waiting for data from publisher." << std::endl;
        DATA_CONTAINER valRx;
        while (!subscriber.tryReceive(valRx))
            ;
        ASSERT_EQ(valRx.payload[0], 42);
        ASSERT_EQ(valRx.payload[1], 42);
        // Check the ConnectionMode
        EXPECT_EQ(sdRuntime.procConnectionsRegistry_.entries_[0].socket.connectionMode_,
                  pimp::ConnectionMode::kLoopBack);
        endTestBarrier.wait();
    }

    session::ProviderId publisherId{12, 10, 1};
    SharedBarrier endTestBarrier{"end_barrier_2_threads", 2};
};

/** @test  start the subscriber and publisher threads and join after they finish. */
TEST_F(BT_sd_loopback_pub_sub, Subscribe_Send_Receive)
{
    std::thread t1{&BT_sd_loopback_pub_sub::publisher_loop, this};
    std::thread t2{&BT_sd_loopback_pub_sub::subscriber_loop, this};

    t1.join();
    t2.join();
}
