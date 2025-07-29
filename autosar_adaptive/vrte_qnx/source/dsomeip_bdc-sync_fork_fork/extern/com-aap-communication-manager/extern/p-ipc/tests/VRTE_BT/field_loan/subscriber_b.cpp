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
#include "pipc/field/LoanSubscriber.hpp"
#include "pipc/network/Listener.hpp"
#include "pipc/rte/App.hpp"
#include "pipc/utils/Command.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace loan;
using namespace field;

// clang-format off
/// @defgroup BT_field_loan_subscriber_b_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_field_loan_subscriber_b
///     :id: TS_BT_field_loan_subscriber_b
///     :status: accepted
///     :tests: SB_EXE_PIPC_DAEMON, SB_LIB_PIPC_DAEMON
///     :tags: test_equi_class, test_interface
///
///     - void onProviderOnline(Socket& socket, Port port) override
///
///         - equivalence classes: not applicable, test is about receiving events from the publisher via receive method. In the Runtime UT, there are some partitions that are defined (regarding the status of different users)
///         - boundary testing: not applicable, the boundaries are described in the receive mechanism.
///         - requirements testing: not applicable, no requirements defined for PUB-SUB in PIPC. Requirements affecting the sending of Events (COM) affect PUB-SUB (PIPC). The requirements are tested in COM.
///         - interface testing: it is applicable, however not being directly tested; it rather contributes to the proper creation of the scenario of the test (by using various methods on the object)
///
///     - void pipc::pub_sub::SubscriberBase<TSubscriberPtpLayer>::subscribe(size_t maxSampleCount)
///
///         - equivalence classes: applicable. Test is about receiving events with a specific maxSampleCount. The equivalence class is to add one valid maxSampleCount of 10UL to check that a subscriber with a high number of sample slots receives more samples.
///         - boundary testing: not applicable, the boundaries are described in the receive mechanism.
///         - requirements testing: not applicable, no requirements defined for PUB-SUB in PIPC. Requirements affecting the sending of Events (COM) affect PUB-SUB (PIPC). The requirements are tested in COM.
///         - interface testing: it is applicable, however not being directly tested; it rather contributes to the proper creation of the scenario of the test (by using various methods on the object)
///
///     - template<typename T> ReturnCode tryReceive(T& val)
///
///         - equivalence classes:
///
///             - nullptr -- receive nothing
///             - val{} -- receive an empty message
///             - val{v,...}  -- receive a valid message
///             - val{iv,...} -- receive an invalid message
///
///           The val{} and val{v,...} equi classes are tested in this BT; All others are tested in LoanSubscriber_UT or
///           the LoanSubscriber Parent classes UTs.
///
///             - equivalence classes for sequences: applicable. The identified equivalence classes are:
///
///                 - receiving if
///
///                     - slot is busy
///                     - slot is free
///
///           The first sequence is tested in this BT, the second in the LoanSubscriber_UT or the LoanSubscriber parent
///           classes UTs. The third equi class "receiving if" is the test goal of this BT. The situation that some
///           subscribers have free slots is tested in this BT. The other two situations are tested in COM
///           BT_SlowEventReceiver.
///         - interface testing: applicable. The send interface of the LoanSubscriber is used according to its interface specification.
///
///     .. doxygengroup:: BT_field_loan_subscriber_b_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class BT_field_loan_subscriber_b : public testing::Test
{
public:
    BT_field_loan_subscriber_b()
    {
        // Connected sockets and the publisher need to be available at the beginning
        // of the test case
        Barrier.wait();
        EXPECT_EQ(socket_b_a.connect("sock_a_b"), ReturnCode::kOk);
        listener_b_a.start();

        // Set up the subscriber's callbacks
        subscriber.registerSubscriptionStateChangeCbk(
            {pipc::utils::CreateWithLambda{},
             [](BT_field_loan_subscriber_b& obj, pub_sub::SubscriberPublicState state) {
                 std::string stateString;

                 PIPC_LOG_DEBUG() << "proc_b: Changed to new subscription state: " << ToString(state);
                 obj.subscribed = (state == pub_sub::SubscriberPublicState::kSubscribed);
             },
             *this});
        subscriber.registerEventReceivedCbk(
            {pipc::utils::CreateWithLambda{},
             [](BT_field_loan_subscriber_b&) { PIPC_LOG_DEBUG() << "proc_b: Received a new value."; },
             *this});
    }

    ~BT_field_loan_subscriber_b()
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
    rte::App<LoanSubscriber<DATA_CONTAINER>> subscriber{TopicA};

    /** @brief Subscription flag set by the subscription callback. */
    volatile bool subscribed{false};
};

/// @addtogroup BT_field_loan_subscriber_b_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Wait for initial notification for subscribe acknowledge, and wait for all loans (subscribe ACKs) to be
/// properly received and correctly constructed.**
///
/// **Test Steps**
///
///  #. Notify that the subscriber becomes online (connection is established).
///  #. Make a subscription.
///  #. Wait for the subscription acknowledge (subscribe ACK).
///  #. Wait for the initial notification after the successful subscription to arrive.
///  #. Upon receiving the notification, check the payload (make sure both elements are set to 42, the default value for
///     the CurrentLoanID).
///  #. Poll and wait for each subscribe ACK to be received from the publisher. All N_MSGS loans shall be received.
///  #. Make sure that each loan has the corresponding header (that is loan number).
///
/// **Expected Result**
///
///  Initial notification is properly received from the publisher, connection is established and all
///  subscribe ack entries are received properly. Loan headers are constructed accordingly, and they
///  contain, for each loan, it's order number.
///
/// @endverbatim
TEST_F(BT_field_loan_subscriber_b, Subscribe_Send_Receive)
{
    PIPC_LOG_DEBUG() << "Transport is set up and reachable";

    subscriber.onProviderOnline(socket_b_a, PublisherPort);
    subscriber.subscribe(10UL);
    // Wait for the subscription state change
    PIPC_LOG_DEBUG() << "proc_b: Waiting for subscription acknowledge.";
    while (!subscribed)
        ;
    // Wait for the initial notification after successful subscription.
    {
        LoanedSamplePtr<const DATA_CONTAINER> initRx;
        while (!subscriber.tryReceive(initRx))
            ;
        ASSERT_EQ(initRx->payload[0], 42);
        ASSERT_EQ(initRx->payload[1], 42);
    }
    Barrier.wait();

    // Now poll until we receive something from the publisher
    PIPC_LOG_DEBUG() << "proc_b: Waiting for data from publisher.";

    for (size_t i = 0; i < N_MSGS; i++)
    {
        LoanedSamplePtr<const DATA_CONTAINER> valRx;
        while (!subscriber.tryReceive(valRx))
            ;
        ASSERT_EQ(valRx->payload[0], i);
        ASSERT_EQ(valRx->payload[1], i);
    }
}
