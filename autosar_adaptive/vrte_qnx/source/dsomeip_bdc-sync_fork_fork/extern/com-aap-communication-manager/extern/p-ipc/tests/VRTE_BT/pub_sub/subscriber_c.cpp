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
#include "pipc/pub_sub/Subscriber.hpp"
#include "pipc/rte/App.hpp"
#include "pipc/utils/Command.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace pub_sub;

/// @defgroup T_PubSub_Subscriber_c_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: T_PubSub_Subscriber_c
///     :id: TS_BT_T_PubSub_Subscriber_c
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     - void pipc::pub_sub::Subscriber::registerSubscriptionStateChangeCbk(utils::Command\<void\*, void(void\*,
///       SubscriberPublicState)\> callback)
///
///         - equivalence classes testing: not applicable in this test, only one lambda function is tested here, more
///           testing regarding this in pub_sub/Subscriber_UT.cpp
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *registerSubscriptionStateChangeCbk* is a public function of the base class
///           of Subscriber class, that being SubscriberBase
///
///     - void pipc::pub_sub::Subscriber::registerEventReceivedCbk(EventReceivedCmd callback)
///
///         - equivalence classes testing: not applicable in this test, only one lambda function is tested here, more
///           testing regarding this in pub_sub/Subscriber_UT.cpp
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *registerEventReceivedCbk* is a public function of the base class of
///           Subscriber class, that being SubscriberBase
///
///     - void pipc::pub_sub::Subscriber::onProviderOnline(Socket& socket, Port port)
///
///         - equivalence classes testing: not applicable in this test, only one value used for socket and port
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *onProviderOnline* is a public function of the base class of Subscriber
///           class, that being User
///
///     - void pipc::pub_sub::Subscriber::subscribe()
///
///         - equivalence classes testing: not applicable, no equivalence classes since the function does not have
///           parameters
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *subscribe* is a protected function of the base class of Subscriber class,
///           that being SubscriberBase
///
///     - bool pipc::pub_sub::Subscriber::tryReceive(T& value)
///
///         - equivalence classes testing: applicable, different values being sent from the publisher, the only
///           partition that is in scope is *valid values are received*
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *tryReceive* is a public function of the Subscriber class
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
///     .. doxygengroup:: T_PubSub_Subscriber_c_Test_Cases
///         :project: PIPC
/// @endverbatim
class T_PubSub_Subscriber_c : public testing::Test
{
public:
    T_PubSub_Subscriber_c()
    {
        // Connected sockets need to be available at the beginning
        // of the test case
        Barrier.wait();
        EXPECT_EQ(socket_c_a.connect("sock_a_c"), ReturnCode::kOk);
        listener_c_a.start();

        // Set up the subscriber's callbacks
        subscriber.registerSubscriptionStateChangeCbk(
            {pipc::utils::CreateWithLambda{},
             [](T_PubSub_Subscriber_c& obj, SubscriberPublicState state) {
                 std::string stateString;

                 PIPC_LOG_DEBUG() << "SubscriptionStateChangeHandler: Changed to new "
                                     "subscription state: "
                                  << ToString(state);
                 obj.subscribed = (state == SubscriberPublicState::kSubscribed);
             },
             *this});
        subscriber.registerEventReceivedCbk(
            {pipc::utils::CreateWithLambda{},
             [](T_PubSub_Subscriber_c&) { PIPC_LOG_DEBUG() << "EventReceiveHandler: Received a new value."; },
             *this});
    }

    ~T_PubSub_Subscriber_c()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_c_a.stop();
    }

    /**
     * @brief The MsgDispatcher, one needed per proc.
     *
     * This dispatcher supports registering receivers at runtime for dynamic
     * configuration.
     */
    transport::MsgDispatcher& dispatcher = transport::Runtime::GetDispatcher();

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_c_a;
    network::Listener<transport::MsgDispatcher> listener_c_a{socket_c_a, dispatcher};

    /** @brief The subscriber. */
    rte::App<pub_sub::Subscriber<DATA_CONTAINER>> subscriber{TopicA};

    /** @brief Subscription flag set by the subscription callback. */
    volatile bool subscribed{false};
};

/// @addtogroup T_PubSub_Subscriber_c_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if sub subscribes successfully and receives the correct data**
///
/// **Test Steps**
///
///     #. Provider is created and registered.
///     #. Subscriber waits for the provider to reach the barrier.
///     #. Subscriber is created (in constructor of the class, which is called when the test starts).
///     #. Subscriber subscribes to the publisher
///     #. After data is sent by the publisher, check if the correct data is received (42U and 43U of type DATA_CONTAINER).
///
/// **Expected Result:**
///
///     #. Same data sent by the pub is received by the subscriber.
/// @endverbatim
TEST_F(T_PubSub_Subscriber_c, Subscribe_Send_Receive)
{
    PIPC_LOG_DEBUG() << "Transport is set up and reachable";

    subscriber.onProviderOnline(socket_c_a, PublisherCtrlPort);
    subscriber.subscribe();
    // Wait for the subscription state change
    PIPC_LOG_DEBUG() << "proc_c: Waiting for subscription acknowledge.";
    while (!subscribed)
        ;
    Barrier.wait();

    // Now poll until we receive something from the publisher
    PIPC_LOG_DEBUG() << "proc_c: Waiting for data from publisher.";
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
