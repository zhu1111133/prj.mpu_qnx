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
#include "pipc/utils/Command.hpp"

#include "gtest/gtest.h"

using namespace sd;
using namespace pub_sub;

/// @defgroup BT_SD_Pub_Sub_Loan_Subscriber_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: SD_Pub_Sub_Loan_Subscriber
///     :id: TS_BT_SD_Pub_Sub_Loan_Subscriber
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_interface
///
///     **Extended Test Method Rationale**
///
///     - void pipc::pub_sub::SubscriberBase::registerSubscriptionStateChangeCbk(utils::Command<void*, void(void*,
///       SubscriberPublicState)> callback)
///
///         - interface testing: applicable, we test *registerSubscriptionStateChangeCbk* which is a public function of
///           SubscriberBase.
///
///     - void pipc::pub_sub::SubscriberBase::registerEventReceivedCbk(EventReceivedCmd callback)
///
///         - interface testing: applicable, we test *registerEventReceivedCbk* which is a public function of
///           SubscriberBase.
///
///     - void pipc::pub_sub::SubscriberBase::subscribe(utils::NoLock)
///
///         - interface testing: applicable, we test *subscribe* which is a protected function of SubscriberBase.
///
///     - bool pipc::pub_sub::LoanSubscriber::tryReceive(SamplePtr& ptr)
///
///         - interface testing: applicable, we test *tryReceive* which is a public function of the LoanSubscriber class.
///
///     .. doxygengroup:: SD_Pub_Sub_Loan_Subscriber_Test_Case
///         :project: PIPC
/// @endverbatim
class SD_Pub_Sub_Loan_Subscriber : public testing::Test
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

/// @addtogroup SD_Pub_Sub_Loan_Subscriber_Test_Case
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Subscribe to a publisher and receive messages from it**
///
/// **Test Steps**
///
///     #. Initialize a subscriber.
///     #. Send subscribe to publisher.
///     #. Poll until subscriber receive something from the publisher.
///     #. Subscriber receives messages from the publisher.
///     #. Check received messages for correct payload (0 and 1).
///
/// **Expected Result**
///
///     Subscriber receives correct messages from publisher.
/// @endverbatim
TEST_F(SD_Pub_Sub_Loan_Subscriber, Subscribe_Send_Receive)
{
    sd::App<pub_sub::LoanSubscriber<DATA_CONTAINER>> subscriber{publisherId, sd::Runtime::GetInstance()};

    subscriber.registerSubscriptionStateChangeCbk({pipc::utils::CreateWithLambda{},
                                                   [](decltype(*this)&, pub_sub::SubscriberPublicState state) {
                                                       PIPC_LOG_DEBUG() << "SubscriptionStateChangeHandler: Changed to "
                                                                        << ToString(state);
                                                   },
                                                   *this});
    subscriber.registerEventReceivedCbk(
        {pipc::utils::CreateWithLambda{},
         [](decltype(*this)&) { PIPC_LOG_DEBUG() << "EventReceiveHandler: Received a new value."; },
         *this});

    // Default Value of subscribe is 1UL.
    subscriber.subscribe(5UL);

    while (subscriber.getSubscriptionState() != SubscriberPublicState::kSubscribed)
        ;

    // Now poll until we receive something from the publisher
    PIPC_LOG_DEBUG() << "Subscriber: Waiting for data from publisher.";
    loan::LoanedSamplePtr<const DATA_CONTAINER> valRx;
    for (size_t i = 0; i < N_MSGS; i++)
    {
        while (!subscriber.tryReceive(valRx))
            ;
        PIPC_LOG_DEBUG() << "received some data";
        ASSERT_EQ(valRx->payload[0], i);
        ASSERT_EQ(valRx->payload[1], i);
    }
}
