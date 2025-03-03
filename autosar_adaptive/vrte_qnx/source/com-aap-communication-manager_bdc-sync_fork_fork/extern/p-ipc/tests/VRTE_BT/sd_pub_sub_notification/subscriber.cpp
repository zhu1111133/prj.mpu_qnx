//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "common.hpp"
#include "pipc/pub_sub/LoanSubscriber.hpp"
#define private public
#include "pipc/sd/Runtime.hpp"
#undef private
#include "gtest/gtest.h"

using namespace sd;
using namespace pub_sub;

/// @defgroup BT_SD_Pub_Sub_Notification_Subscriber_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_SD_Pub_Sub_Notification_Subscriber
///     :id: TS_BT_SD_Pub_Sub_Notification_Subscriber
///     :status: accepted
///     :tests: SB_LIB_PIPC, SB_EXE_PIPC_DAEMON
///     :tags: test_interface, test_equi_class
///
///     **Extended Test Method Rationale**
///
///     - inline pipc::pub_sub::SubscriberPublicState pipc::pub_sub::SubscriberBase<>::getSubscriptionState() const
///         - equivalence class testing method: is applicable, Equivalence classes:
///             - Subscription requested, waiting for publisher's response (kSubscriptionPending).
///             - Subscribed with publisher's confirmation (kSubscribed).
///
///         - interface testing: is applicable, testing the function to get the subscription state for a client.
///
///
///     - void pipc::pub_sub::SubscriberBase::subscribe(utils::NoLock)
///         - equivalence classes testing: not applicable, we send only one subscribe to a publisher.
///         - interface testing: applicable, *subscribe* is a protected function of SubscriberBase.
///
///     .. doxygengroup:: BT_SD_Pub_Sub_Notification_Subscriber_TestCases
///         :project: PIPC
/// @endverbatim

class BT_SD_Pub_Sub_Notification_Subscriber : public testing::Test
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
        SwitchToRootUser();
    }
};

/// @addtogroup BT_SD_Pub_Sub_Notification_Subscriber_TestCases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if sub receives notification**
///
/// **Test Steps**
///     #. Provider is created and registered.
///     #. Subscriber waits for the publisher to reach the barrier.
///     #. Subscriber is created, registered and subscribes.
///     #. Checking if subscription is pending.
///     #. Publisher starts offering.
///     #. Checking if subscription is successful.
///
/// **Expected Result:**
///     Subscription state is kSubscribed.
///
/// @endverbatim
TEST_F(BT_SD_Pub_Sub_Notification_Subscriber, Subscribe_Send_Notification)
{
    Barrier.wait();
    sd::App<pub_sub::LoanSubscriber<DATA_CONTAINER>> subscriber{publisherId, sd::Runtime::GetInstance()};
    sd::Runtime::GetInstance().registerUser(subscriber);
    subscriber.subscribe(5UL);

    EXPECT_EQ(subscriber.getSubscriptionState(), SubscriberPublicState::kSubscriptionPending);

    Barrier.wait();
    uint8_t counter = 0;

    while (subscriber.getSubscriptionState() != SubscriberPublicState::kSubscribed)
    {
        usleep(100000);

        if (counter > 5)
        {
            EXPECT_EQ(subscriber.getSubscriptionState(), SubscriberPublicState::kSubscribed);
            break;
        }

        counter++;
    }

    Barrier.wait();
}
