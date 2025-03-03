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

// Mockins
#include "mockins/pipc/network/Socket.hpp"

// Mocks

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/Subscriber.hpp"
#undef private
#undef protected

// Regular includes
#include "MockFunctionWrapper.hpp"

#include "gtest/gtest.h"

using namespace pipc;
using namespace protocol;
using namespace transport;
using namespace pub_sub;
using namespace ::testing;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace pub_sub_ut
{
/// @defgroup Subscriber_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Subscriber_UT
///     :id: TS_UT_Subscriber
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///         Scope of this test is to verify the behavior of the Subscriber class to subscribe ,to receive data and to test the registration mechanism.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, different type of values are used/checked, different layers are checked.
///         - **boundary testing** not applicable. No superior nor inferior limits are being tested.
///         - **requirement based testing** is not applicable, the requirements are tested in COM.
///         - **interface testing** is applicable, the return value of the public class functions is asserted. See extended rationale.
///
///     *Extended test techniques rationale*
///
///     - void pipc::pub_sub::Subscriber<size_t>::doRegistration()        
///         - equivalence classes testing: not applicable, the function is performing the registration of the current subscriber.
///         - interface testing: is not applicable, the result of the function is not checked. The method is used only to demonstrate the behaviour of registration mechanism.
///
///     - bool pipc::pub_sub::Subscriber<size_t>::tryReceive(size_t \&value)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Calling tryReceive with a non-empty mailbox, return code is true.
///             - Calling tryReceive with an empty mailbox, return code is false.
///
///         - interface testing: applicable, *tryReceive* is a public method of Subscriber class and it is tested.
///
///     - void pipc::pub_sub::Subscriber<size_t>::receiveValue(pipc::network::mockin::Socket \&socket, const pipc::transport::Datagram<size_t> \&msg)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Calling receiveValue with a "wrong" socket
///             - Calling receiveValue while not subscribed
///             - Calling receiveValue with correct parameters
///
///         - interface testing: applicable, *receiveValue* is a public method of Subscriber class and it is tested.
///
///     - void pipc::pub_sub::SubscriberBase<>::subscribe()
///         - equivalence classes testing: not applicable, the function is performing the subscription of the current subscriber.
///         - interface testing: applicable, *subscribe* is a public method of Subscriber class and it is tested.
///
///     - void pipc::pub_sub::SubscriberBase<>::unsubscribe()
///         - equivalence classes testing: not applicable, the function is performing the unsubscription of the current subscriber.
///         - interface testing: applicable, *unsubscribe* is a public method of Subscriber class and it is tested.
///
///     - void pipc::pub_sub::SubscriberBase<>::getSubscriptionState()
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Calling getSubscriptionState with a valid enum value of the subscriptionState\_ variable of the App layer
///             - Calling getSubscriptionState with an invalid enum value of the subscriptionState\_ variable of the App layer
///
///         - interface testing: applicable, *getSubscriptionState* is a publicly inherited public method of Subscriber class and it is tested.
///
///     .. doxygengroup:: Subscriber_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim

class Subscriber_UT : public ::testing::Test
{
public:
    /** @brief A stub socket. */
    network::Socket socket;

    /**
     * @brief Unit under test.
     */
    pub_sub::Subscriber<size_t> subscriber{MyProviderId};
};

/// @addtogroup Subscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call doRegistration only for coverage purposes.**
///
/// **Test Steps**
///     #. Call the doRegistration method. Make sure it succeeds.
///
/// **Expected Result**
///     #. Expectation is that the doRegistration method works accordingly.
///
/// @endverbatim
TEST_F(Subscriber_UT, doRegistration)
{
    subscriber.doRegistration();
}

/// @addtogroup Subscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling tryReceive with a non-empty mailbox.**
///
/// **Test Steps**
///     #. Insert the value 42 in the subscriber's mailbox.
///     #. Call tryReceive, check that the return code is true.
///     #. Verify that the received value is equal to 42.
///
/// **Expected Result**
///     #. tryReceive method returns the popped element from the mailbox (if any).
///
/// @endverbatim
TEST_F(Subscriber_UT, tryReceive_GotMsg)
{
    ASSERT_EQ(subscriber.mailbox_.try_push(42), ReturnCode::kOk);
    size_t val;
    ASSERT_TRUE(subscriber.tryReceive(val));
    ASSERT_EQ(val, 42);
}

/// @addtogroup Subscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling tryReceive with an empty mailbox.**
///
/// **Test Steps**
///     #. Call tryReceive when the subscriber's mailbox is empty, check that the return code is false.
///
/// **Expected Result**
///     #. tryReceive method returns false in case of empty mailbox.
///
/// @endverbatim
TEST_F(Subscriber_UT, tryReceive_NoMsg)
{
    size_t val;
    ASSERT_FALSE(subscriber.tryReceive(val));
}

/// @addtogroup Subscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling ReceiveValue (coverage purposes).**
///
/// **Test Steps**
///     #. Call ReceiveValue.
///
/// **Expected Result**
///     #. Expect that ReceiveValue works properly.
///
/// @endverbatim
TEST_F(Subscriber_UT, ReceiveValue)
{
    transport::Datagram<size_t> msg;
    pub_sub::Subscriber<size_t>::ReceiveValue(subscriber, socket, msg);
}

/// @addtogroup Subscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling receiveValue with a "good case".**
///
/// **Test Steps**
///     #. Create a message with payload containing the value 123.
///     #. Inform the app that the subscriber has become available on the given and port.
///     #. Set subscriptionState of subscriber to kSubscribed.
///     #. Call receive with given socket and with the created message.
///     #. Call tryReceive and store the message in val, expect that the return code is true.
///     #. Check that the val is equal to 123.
///     #. Register registerEventReceivedCbk for subscriber.
///     #. Call receive with given socket and with the created message.
///     #. Expect that the eventReceiveHandler is called.
///     #. Call tryReceive and store the message in val, expect that the return code is true.
///     #. Check that the val is equal to 123.
///
/// **Expected Result**
///     #. Expect that ReceiveValue method works (if the subscriber is subscribed to the publisher) and received message is stored in the subscriber's mailbox.
///     #. Expect that the eventReceiveHandler is called when a subscriber receives a new message and the message is stored in the mailbox.
///
/// @endverbatim
TEST_F(Subscriber_UT, receiveValue_Ok)
{
    transport::Datagram<size_t> msg;
    msg.payload() = 123;
    subscriber.onProviderOnline(socket, 42);
    subscriber.getAppLayer().subscriptionState_ = SubscriberPublicState::kSubscribed;

    // Call one without a receiveHandler
    size_t val;
    subscriber.receiveValue(socket, msg);
    ASSERT_TRUE(subscriber.tryReceive(val));
    ASSERT_EQ(val, 123);

    // Now do the same with a receiveHandler
    MockFunctionWrapper<void()> eventReceiveHandler;
    subscriber.registerEventReceivedCbk(eventReceiveHandler.asCommand());
    EXPECT_CALL(eventReceiveHandler, Call);
    subscriber.receiveValue(socket, msg);
    ASSERT_TRUE(subscriber.tryReceive(val));
    ASSERT_EQ(val, 123);
}

/// @addtogroup Subscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling receiveValue with a "wrong" socket.**
///
/// **Test Steps**
///     #. Inform the app that the subscriber has become available on the given and port.
///     #. Set subscriptionState of subscriber to kSubscribed.
///     #. Try to receiveValue on wrongSocket.
///     #. Call tryReceive, check that return code is false.
///
/// **Expected Result**
///     #. Expect that the receiveValue call on wrongSocket will not save the message in the subscriber's mailbox and tryReceive call returns false.
///
/// @endverbatim
TEST_F(Subscriber_UT, receiveValue_Err_WrongSocket)
{
    transport::Datagram<size_t> msg;
    subscriber.onProviderOnline(socket, 42);
    subscriber.getAppLayer().subscriptionState_ = SubscriberPublicState::kSubscribed;

    network::Socket wrongSocket;
    subscriber.receiveValue(wrongSocket, msg);
    size_t val;
    ASSERT_FALSE(subscriber.tryReceive(val));
}

/// @addtogroup Subscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling receiveValue while not subscribed.**
///
/// **Test Steps**
///     #. Inform the app that the subscriber has become available on the given and port.
///     #. Call receiveValue with given socket and msg.
///     #. Call tryReceive, check that the return code is false.
///
/// **Expected Result**
///     #. Expect that, when the subscriber is not subscribed, the receiveValue call will not insert the message in the subscriber's mailbox.
///     #. Expect that the call of tryReceive returns false.
///
/// @endverbatim
TEST_F(Subscriber_UT, receiveValue_Err_NotSubscribed)
{
    transport::Datagram<size_t> msg;
    msg.header().dstPort = MakePort(42) | 1U;
    subscriber.onProviderOnline(socket, 42);

    subscriber.receiveValue(socket, msg);
    size_t val;
    ASSERT_FALSE(subscriber.tryReceive(val));
}

/// @addtogroup Subscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling subscribe results in sending a subscriptionIndication**
///
/// **Test Steps**
///     #. Inform the app that the subscriber has become available on the given and port.
///     #. Set subscriptionState of subscriber to kNotSubscribed.
///     #. Call subscribe.
///     #. Check that the SubscriberInternalState is kSubscriptionPending.
///
/// **Expected Result**
///     #. Expect after calling subscribe, SubscriberInternalState is changed to kSubscriptionPending.
///
/// @endverbatim
TEST_F(Subscriber_UT, subscribe_Ok_sendSubscriptionIndication)
{
    subscriber.onProviderOnline(socket, 42);
    subscriber.getAppLayer().state_ = SubscriberInternalState::kNotSubscribed;

    subscriber.subscribe();
    // if not type cast state_ to SubscriberInternalState some obscure gtest compile error results so casting state_
    ASSERT_EQ(static_cast<SubscriberInternalState>(subscriber.getAppLayer().state_), SubscriberInternalState::kSubscriptionPending);
}

/// @addtogroup Subscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling unsubscribe results in sending a unsubscriptionIndication**
///
/// **Test Steps**
///     #. Inform the app that the subscriber has become available on the given and port.
///     #. Set subscriptionState of subscriber to kSubscribed.
///     #. Call unsubscribe.
///     #. Check that the SubscriberInternalState is kUnsubscriptionPending.
///
/// **Expected Result**
///     #. After calling unsubscribe SubscriberInternalState is changed to kUnsubscriptionPending.
///
/// @endverbatim
TEST_F(Subscriber_UT, unsubscribe_Ok_sendUnsubscriptionIndication)
{
    subscriber.onProviderOnline(socket, 42);
    subscriber.getAppLayer().state_ = SubscriberInternalState::kSubscribed;

    subscriber.unsubscribe();
    // Type cast required, because the subscriber internal state is volatile
    ASSERT_EQ(static_cast<SubscriberInternalState>(subscriber.getAppLayer().state_), SubscriberInternalState::kUnsubscriptionPending);
}

/// @addtogroup Subscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set registerSubscriptionStateChangeCbk and verify that it is called**
///
/// **Test Steps**
///     #. Set subscriptionState of subscriber to kSubscriptionPending.
///     #. Register registerSubscriptionStateChangeCbk.
///     #. Set message payload to SubscriptionAcknowledge.
///     #. Call receive.
///     #. Check that the stateChangeHandler is called.
///
/// **Expected Result**
///     #. Expect that the state change handler is working accordingly.
///
/// @endverbatim
TEST_F(Subscriber_UT, registerSubscriptionStateChangeCbk_Ok_setAndGetsCalled)
{
    subscriber.getAppLayer().state_ = SubscriberInternalState::kSubscriptionPending;
    MockFunctionWrapper<void(SubscriberPublicState)> stateChangeHandler;
    subscriber.registerSubscriptionStateChangeCbk(stateChangeHandler.asCommand());

    protocol::Message<PublisherMsg,
                      static_cast<size_t>(protocol::LayerType::kApp),
                      network::PtpLayer,
                      transport::PtpLayer,
                      session::UserPtpLayer,
                      SubscriberPtpLayer<>>
        msg;
    msg.payload().emplace<PublisherMsgs::SubscriptionAcknowledge>();

    EXPECT_CALL(stateChangeHandler, Call);
    subscriber.getAppLayer().receive(subscriber.endpoint_, msg);
}


/// @addtogroup Subscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call getSubscriptionState for different values of the subscriptionState\_**
///
/// **Test Steps**
///     #. Set subscriptionState\_ of the App layer to a value
///     #. Call getSubscriptionState and check for the returned value
///
/// **Expected Result**
///     #. Expect that the returned SubscriberPublicState is equal to the one of the App layer
///
/// @endverbatim
TEST_F(Subscriber_UT, getSubscriptionState)
{
    SubscriberPublicState test_conditions[4]{SubscriberPublicState::kNotSubscribed,
                                             SubscriberPublicState::kSubscriptionPending,
                                             SubscriberPublicState::kSubscribed,
                                             static_cast<SubscriberPublicState>(42)};

    for (SubscriberPublicState test_condition : test_conditions)
    {
        subscriber.getAppLayer().subscriptionState_ = test_condition;
        EXPECT_EQ(subscriber.getSubscriptionState(), test_condition);
    }
}

} // namespace pub_sub_ut
} // namespace test
