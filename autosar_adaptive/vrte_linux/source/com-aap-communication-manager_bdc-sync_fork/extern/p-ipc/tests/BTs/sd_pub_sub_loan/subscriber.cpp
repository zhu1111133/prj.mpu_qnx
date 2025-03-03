#include "common.hpp"
#include "pipc/pub_sub/LoanSubscriber.hpp"

#include "gtest/gtest.h"

using namespace sd;
using namespace pub_sub;

class T_SD_Pub_Sub_Loan : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        // Verify that we can run this app without root privileges
        SwitchToNonRoot(9999);
        sd::Runtime::GetInstance("Subscriber_1");
    }

    static void TearDownTestSuite()
    {
        // Root privileges still needed to write test result file
        SwitchToRoot();
    }
};

TEST_F(T_SD_Pub_Sub_Loan, Subscribe_Send_Receive)
{
    sd::App<pub_sub::LoanSubscriber<DATA_CONTAINER>> subscriber{publisherId, sd::Runtime::GetInstance()};

    subscriber.registerSubscriptionStateChangeCbk([this](pub_sub::SubscriberPublicState state) {
        std::cout << "SubscriptionStateChangeHandler: Changed to " << ToString(state) << std::endl;
    });
    subscriber.registerEventReceivedCbk(
        [this]() { std::cout << "EventReceiveHandler: Received a new value." << std::endl; });

    subscriber.subscribe();

    while (subscriber.getSubscriptionState() != SubscriberPublicState::kSubscribed)
        ;

    // Now poll until we receive something from the publisher
    std::cout << "Subscriber: Waiting for data from publisher." << std::endl;
    loan::LoanedSamplePtr<const DATA_CONTAINER> valRx;
    for (size_t i = 0; i < N_MSGS; i++)
    {
        while (!subscriber.tryReceive(valRx))
            ;
        ASSERT_EQ(valRx->payload[0], i);
        ASSERT_EQ(valRx->payload[1], i);
    }
}
