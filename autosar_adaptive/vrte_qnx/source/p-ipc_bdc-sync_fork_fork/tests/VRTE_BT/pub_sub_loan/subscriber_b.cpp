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
#include "pipc/network/Listener.hpp"
#include "pipc/pub_sub/LoanSubscriber.hpp"
#include "pipc/rte/App.hpp"
#include "pipc/utils/Command.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace loan;
using namespace pub_sub;

/// @defgroup Pub_sub_loan_IT_subscriber_b_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Pub_sub_loan_IT_subscriber_b
///     :id: TS_BT_Pub_sub_loan_IT_subscriber_b
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     - void pipc::pub_sub::LoanSubscriber::registerSubscriptionStateChangeCbk(utils::Command\<void\*, void(void\*,
///       SubscriberPublicState)\> callback)
///
///         - equivalence classes testing: not applicable in this test, only one lambda function is tested here, more
///           testing regarding this in pub_sub/LoanSubscriber_UT.cpp
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *registerSubscriptionStateChangeCbk* is a public function of the base class
///           of LoanSubscriber class, that being LoanSubscriberBase
///
///     - void pipc::pub_sub::LoanSubscriber::registerEventReceivedCbk(EventReceivedCmd callback)
///
///         - equivalence classes testing: not applicable in this test, only one lambda function is tested here, more
///           testing regarding this in pub_sub/LoanSubscriber_UT.cpp
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *registerEventReceivedCbk* is a public function of the base class of
///           LoanSubscriber class, that being LoanSubscriberBase
///
///     - void pipc::pub_sub::LoanSubscriber::onProviderOnline(Socket& socket, Port port)
///
///         - equivalence classes testing: not applicable in this test, only one values used for socket and port
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *onProviderOnline* is a public function of base class of LoanSubscriber
///           class, that being LoanSubscriberBase
///
///     - void pipc::pub_sub::LoanSubscriber::subscribe(size_t maxSampleCount)
///
///         - equivalence classes testing: applicable, although not all values are tested here, more testing regarding
///           this in pub_sub/LoanSubscriberBase_UT.cpp
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *subscribe* is a public function of the base class of LoanSubscriber class
///
///     - bool pipc::pub_sub::LoanSubscriber::bool tryReceive(SamplePtr& ptr)
///
///         - equivalence classes testing: applicable, different values being sent from the publisher, only partition
///           that is in scope of this BT is *valid values are received*
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *tryReceive* is a public function of the LoanSubscriber class
///
///     - network::Socket / transport::Msg_Dispatcher / network::Listener classes and methods
///
///         - equivalence class testing: not applicable, the objects are created as fundamentals of the test design. The
///           used classes are tested in there respective UTs (Socket_UT, Listener_UT, MsgDispatcher_UT).
///         - boundary testing: not applicable, the objects are created as fundamentals of the test design. The used
///           classes are tested in there respective UTs (Socket_UT, Listener_UT, MsgDispatcher_UT).
///         - requirement based testing: not applicable, as the classes are not tested in this BT.
///         - interface testing: not applicable, the objects are created as fundamentals of the test design. The used
///           classes are tested in there respective UTs (Socket_UT, Listener_UT, MsgDispatcher_UT).
///
///
///     .. doxygengroup:: Pub_sub_loan_IT_subscriber_b_Test_Cases
///         :project: PIPC
/// @endverbatim
class Pub_sub_loan_IT_subscriber_b : public testing::Test
{
public:
    Pub_sub_loan_IT_subscriber_b()
    {
        // Connected sockets and the publisher need to be available at the beginning
        // of the test case
        Barrier.wait();
        EXPECT_EQ(socket_b_a.connect("sock_a_b"), ReturnCode::kOk);
        listener_b_a.start();

        // Set up the subscriber's callbacks
        subscriber.registerSubscriptionStateChangeCbk(
            {pipc::utils::CreateWithLambda{},
             [](Pub_sub_loan_IT_subscriber_b& obj, SubscriberPublicState state) {
                 std::string stateString;

                 PIPC_LOG_DEBUG() << "proc_b: Changed to new subscription state: " << ToString(state);
                 obj.subscribed = (state == SubscriberPublicState::kSubscribed);
             },
             *this});
        subscriber.registerEventReceivedCbk(
            {pipc::utils::CreateWithLambda{},
             [](Pub_sub_loan_IT_subscriber_b&) { PIPC_LOG_DEBUG() << "proc_b: Received a new value."; },
             *this});
    }

    ~Pub_sub_loan_IT_subscriber_b()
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
    LoanSubscriberConfiguration subscriberConfiguration{sizeof(DATA_CONTAINER), MAX_LOANS, MAX_LOANS + 5};
    rte::App<LoanSubscriber<DATA_CONTAINER>> subscriber{TopicA,
                                                        rte::StandaloneRuntime::GetInstance(),
                                                        subscriberConfiguration};

    /** @brief Subscription flag set by the subscription callback. */
    volatile bool subscribed{false};
};

/// @addtogroup Pub_sub_loan_IT_subscriber_b_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if sub subscribes successfully and receives the correct data**
///
/// **Test Steps**
///
///     #. Provider is created and registered.
///     #. Subscriber waits for the provider to reach the barrier.
///     #. Subscriber is created (in constructor of the class, which is called when the test starts).
///     #. Subscriber subscribes to the publisher
///     #. After data is sent by the publisher, check if the correct data is received using LoanedSamplePtr instead of
///        DATA_CONTAINER directly. Data that is received contains values in range [0, N_MSGS]. N_MSGS is
///        PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS(10U) / 2 = 5U
///
/// **Expected Result:**
///
///     #. Same data sent by the pub is received by the subscriber.
/// @endverbatim
TEST_F(Pub_sub_loan_IT_subscriber_b, Subscribe_Send_Receive)
{
    PIPC_LOG_DEBUG() << "Transport is set up and reachable";

    subscriber.onProviderOnline(socket_b_a, PublisherPort);
    subscriber.subscribe(N_MSGS);
    // Wait for the subscription state change
    PIPC_LOG_DEBUG() << "proc_b: Waiting for subscription acknowledge.";
    while (!subscribed)
        ;
    Barrier.wait();

    // Now poll until we receive something from the publisher
    PIPC_LOG_DEBUG() << "proc_b: Waiting for data from publisher.";
    LoanedSamplePtr<const DATA_CONTAINER> valRx;

    for (size_t i = 0; i < N_MSGS; i++)
    {
        while (!subscriber.tryReceive(valRx))
            ;
        ASSERT_EQ(valRx->payload[0], i);
        ASSERT_EQ(valRx->payload[1], i);
    }
}
