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
#include <chrono>
#include <iostream>

using namespace std::chrono_literals;
using namespace loan;
using namespace pub_sub;

/// @defgroup BT_pub_sub_loan_maxSampleCount_subscriber_e_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_pub_sub_loan_maxSampleCount_subscriber_e
///     :id: TS_BT_pub_sub_loan_maxSampleCount_subscriber_e
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     **Extended Test Method Rational**
///
///     - void onProviderOnline(Socket\& socket, Port port) override
///
///         - equivalence classes: not applicable, test is about receiving events from the publisher via receive method.
///           In the Runtime UT, there are some partitions that are defined (regarding the status of different users)
///         - boundary testing: not applicable, the boundaries are described in the receive mechanism.
///         - requirements testing: not applicable, no requirements defined for PUB-SUB in PIPC. Requirements affecting
///           the sending of Events (COM) affect PUB-SUB (PIPC). The requirements are tested in COM.
///         - interface testing: it is applicable, however not being directly tested; it rather contributes to the
///           proper creation of the scenario of the test (by using various methods on the object)
///
///     - void pipc\::pub_sub\::SubscriberBase\<TSubscriberPtpLayer\>\::subscribe(size_t maxSampleCount)
///
///         - equivalence classes: applicable. Test is about receiving events with a specific maxSampleCount. The
///           equivalence class is to add one valid maxSampleCount of 1UL to check that a subscriber with a high number
///           of sample slots receives more samples.
///         - boundary testing: not applicable, the boundaries are described in the receive mechanism.
///         - requirements testing: not applicable, no requirements defined for PUB-SUB in PIPC. Requirements affecting
///           the sending of Events (COM) affect PUB-SUB (PIPC). The requirements are tested in COM.
///         - interface testing: it is applicable, however not being directly tested; it rather contributes to the
///           proper creation of the scenario of the test (by using various methods on the object)
///
///     - template\<typename T\> ReturnCode tryReceive(T\& val)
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
///         - equivalence classes for sequences: applicable. The identified equivalence classes are:
///
///             - receiving if
///
///                 - slot is busy
///                 - slot is free
///
///           The first sequence is tested in this BT, the second in the LoanSubscriber_UT or the LoanSubscriber
///           parent classes UTs. The third equi class "receiving if" is the test goal of this BT. The situation that
///           some subscribers have free slots is tested in this BT. The other two situations are tested in COM
///           BT_SlowEventReceiver.
///         - boundary testing: applicable. The reached upper boundary is the maxSampleCount passed as parameter of the
///           subscriberConfiguration.
///         - requirements testing: not applicable, no requirements defined for PUB-SUB in PIPC. Requirements affecting
///           the sending of Events (COM) affect PUB-SUB (PIPC). The requirements are tested in COM.
///         - interface testing: it is applicable, however not being directly tested; it rather contributes to the
///           proper creation of the scenario of the test (by using various methods on the object)
///
///     .. doxygengroup:: BT_pub_sub_loan_maxSampleCount_subscriber_e_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class BT_pub_sub_loan_maxSampleCount_subscriber_e : public testing::Test
{
public:
    BT_pub_sub_loan_maxSampleCount_subscriber_e()
    {
        // Connected sockets and the publisher need to be available at the beginning
        // of the test case
        Barrier.wait();
        EXPECT_EQ(socket_e_a.connect("sock_a_e"), ReturnCode::kOk);
        listener_e_a.start();

        // Set up the subscriber's callbacks
        subscriber.registerSubscriptionStateChangeCbk(
            {pipc::utils::CreateWithLambda{},
             [](BT_pub_sub_loan_maxSampleCount_subscriber_e& obj, SubscriberPublicState state) {
                 std::string stateString;

                 PIPC_LOG_DEBUG() << "proc_e: Changed to new subscription state: " << ToString(state);
                 obj.subscribed = (state == SubscriberPublicState::kSubscribed);
             },
             *this});

        subscriber.registerEventReceivedCbk({pipc::utils::CreateWithLambda{},
                                             [](BT_pub_sub_loan_maxSampleCount_subscriber_e& obj) { obj.rxCount++; },
                                             *this});
    }

    ~BT_pub_sub_loan_maxSampleCount_subscriber_e()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_e_a.stop();
    }

    /**
     * @brief The default MsgDispatcher from the transport runtime.
     */
    transport::MsgDispatcher& dispatcher = transport::Runtime::GetDispatcher();

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_e_a;
    network::Listener<transport::MsgDispatcher> listener_e_a{socket_e_a, dispatcher};

    /** @brief The subscriber. */
    LoanSubscriberConfiguration subscriberConfiguration{sizeof(DATA_CONTAINER), MAX_LOANS, MAX_LOANS};
    rte::App<LoanSubscriber<DATA_CONTAINER>> subscriber{TopicA,
                                                        rte::StandaloneRuntime::GetInstance(),
                                                        subscriberConfiguration};

    /** @brief Subscription flag set by the subscription callback. */
    volatile bool subscribed{false};

    /** @brief Counter to indicate receptions. */
    volatile size_t rxCount{0};
};

/// @addtogroup BT_pub_sub_loan_maxSampleCount_subscriber_e_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test case at a subscriber with maxSampleCount = 1U**
///
/// **Test Steps**
///
///     #. Subscriber to pub A.
///     #. Wait for the subscription state change
///     #. Now poll until we receive something from the publisher
///     #. Add a 2ms delay to simulate slow subscriber
///
///     *Note: It relates to the FMEA function 7: Send events to 1 or n receivers*
///
/// **Expected Result:**
///
///     Subscriber drops some message as the queue will be full and the delay is making it slow.
///     rxCount will be less than the number of messages sent by the publisher.
///
/// @endverbatim
TEST_F(BT_pub_sub_loan_maxSampleCount_subscriber_e, Subscribe_Send_Receive)
{
    PIPC_LOG_DEBUG() << "Transport is set up and reachable";

    subscriber.onProviderOnline(socket_e_a, PublisherPort);
    subscriber.subscribe(1UL);
    // Wait for the subscription state change
    PIPC_LOG_DEBUG() << "proc_e: Waiting for subscription acknowledge.";
    while (!subscribed)
        ;
    Barrier.wait();

    // Now poll until we receive something from the publisher
    PIPC_LOG_DEBUG() << "proc_e: Waiting for data from publisher.";
    LoanedSamplePtr<const DATA_CONTAINER> valRx;

    // N_MSGS is just used to poll as often as the publisher sends. We do not wait for a successfull tryReceive because
    // otherwise we could not use the for loop due to missing samples because the maxSampleCount limit is reached.
    // The slow subscriber is simulated with the sleep.
    for (size_t i = 0; i < N_MSGS; i++)
    {
        std::this_thread::sleep_for(2ms);
        subscriber.tryReceive(valRx);
        valRx.reset();
    }
    PIPC_LOG_DEBUG() << "proc_e: Received " << rxCount << " Loans.";
}
