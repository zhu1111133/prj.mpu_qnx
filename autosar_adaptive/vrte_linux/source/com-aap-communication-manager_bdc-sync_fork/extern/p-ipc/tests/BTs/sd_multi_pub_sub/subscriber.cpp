#include "pipc/pub_sub/Subscriber.hpp"

#include "Barrier.hpp"
#include "common.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"

#include "gtest/gtest.h"

using namespace proc_reg;
using namespace pub_sub;

class T_SD_Multi_Pub_Sub : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        sd::Runtime::GetInstance("Subscriber_1");
    }

    void testThread()
    {
        barrier.wait();

        auto& sdRuntime = sd::Runtime::GetInstance();
        sd::App<Subscriber<DATA_CONTAINER>> subscriber{publisherId, sdRuntime};

        subscriber.registerSubscriptionStateChangeCbk([this](pub_sub::SubscriberPublicState state) {
            std::cout << "SubscriptionStateChangeHandler: Changed to " << ToString(state) << std::endl;
        });
        subscriber.registerEventReceivedCbk(
            [this]() { std::cout << "EventReceiveHandler: Received a new value." << std::endl; });

        subscriber.subscribe();

        while (subscriber.getSubscriptionState() != SubscriberPublicState::kSubscribed)
            ;

        // Now poll until we receive something from the publisher
        std::cout << "Waiting for data from publisher." << std::endl;
        DATA_CONTAINER valRx;
        while (!subscriber.tryReceive(valRx))
            ;
        ASSERT_EQ(valRx.payload[0], 42);
        ASSERT_EQ(valRx.payload[1], 42);
        while (!subscriber.tryReceive(valRx))
            ;
        ASSERT_EQ(valRx.payload[0], 43);
        ASSERT_EQ(valRx.payload[1], 43);
    }

    Barrier barrier{6};
};

TEST_F(T_SD_Multi_Pub_Sub, Subscribe_Send_Receive)
{
    std::thread t1{&T_SD_Multi_Pub_Sub::testThread, this};
    std::thread t2{&T_SD_Multi_Pub_Sub::testThread, this};
    std::thread t3{&T_SD_Multi_Pub_Sub::testThread, this};
    std::thread t4{&T_SD_Multi_Pub_Sub::testThread, this};
    std::thread t5{&T_SD_Multi_Pub_Sub::testThread, this};

    barrier.wait();

    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();

    endTestBarrier.wait();
}
