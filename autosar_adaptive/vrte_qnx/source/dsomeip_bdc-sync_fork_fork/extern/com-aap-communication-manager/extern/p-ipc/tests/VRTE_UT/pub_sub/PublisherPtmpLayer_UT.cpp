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

#undef PIPC_USE_ARA_DEPS

// Mockins
#include "mockins/pipc/network/Socket.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/PublisherPtmpLayer.hpp"
#undef private
#undef protected

// Regular Includes
#include "MockFunctionWrapper.hpp"
#include "pipc/network/PtpLayer.hpp"
// #include "pipc/pub_sub/PublisherPtpLayer.hpp"
#include "pipc/transport/PtpLayer.hpp"

#include "gtest/gtest.h"
#include <array>
#include <cstdint>
#include <gmock/gmock-actions.h>

using namespace pipc;
using namespace protocol;
using namespace pub_sub;
using namespace ::testing;
using namespace network;

namespace test
{
namespace pub_sub_ut
{
// clang-format off
/// @defgroup PublisherPtmpLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PublisherPtmpLayer_UT
///     :id: TS_UT_PublisherPtmpLayer
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///         Scope of this test is to verify the behavior of the PublisherPtpLayer class, therefore the following functionalities are tested:
///             - Subscription handling
///             - The subscriber bitmask
///             - State management of the Publisher
///             - Base functions for sending data
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, different type of values are used/checked, different layers are checked.
///         - **boundary testing** not applicable. No superior nor inferior limits are being tested.
///         - **requirement based testing** is not applicable, the requirements are tested in COM.
///         - **interface testing** is applicable, the return value of the public class functions is asserted. See extended rationale.
///
///     *Extended test techniques rationale*
///
///     - void pipc::pub_sub::PublisherPtmpLayer::startOfferSubscription(TPtmpEndpoint\& endpoint)      
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Call startOfferSubscription without any subscribers.
///             - Call startOfferSubscription with one active subscriber.
///             - Call startOfferSubscription in the case when send\_ method ends with kNetworkError code.
///
///         - interface testing: applicable, *startOfferSubscription* is a public method of PublisherPtmpLayer class and it is tested.
///
///     - void pipc::pub_sub::PublisherPtmpLayer::stopOfferSubscription(TPtmpEndpoint\& endpoint)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Call stopOfferSubscription without any subscribers.
///             - Call stopOfferSubscription with one active subscriber.
///             - Call stopOfferSubscription in the case when send\_ method ends with kNetworkError code.
///
///         - interface testing: applicable, *stopOfferSubscription* is a public method of PublisherPtmpLayer class and it is tested.
///
///     - bool pipc::pub_sub::PublisherPtmpLayer::hasSubscribers()
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Call hasSubscribers without any subscribers, return code is false.
///             - Call hasSubscribers with at least one active subscriber, return code is true.
///
///         - interface testing: applicable, *hasSubscribers* is a public method of PublisherPtmpLayer class and it is tested.
///
///     - ReturnCode pipc::pub_sub::PublisherPtmpLayer::receive(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>\& endpoint,TMsg\& pdu, protocol::PtpEndpoint<T0, T1, T2, T3>\& subscriber)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - receive correct message
///             - receive incorrect message
///
///         - interface testing: applicable, *receive* is a public method of PublisherPtmpLayer class and it is tested.
///
///     - ReturnCode pipc::pub_sub::PublisherPtmpLayer::sendData(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>\& endpoint, const TMsg\& msg, bool isOffering)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Publisher call sendData method while currently is not offering subscription.
///             - Publisher call sendData method while currently is offering subscription.
///
///         - interface testing: applicable, *sendData* is a public method of PublisherPtmpLayer class and it is tested.
///
///     .. doxygengroup:: PublisherPtmpLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
using PtmpEndpoint = PtmpEndpoint<3u,
                                  network::PtpLayer,
                                  transport::PtpLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  PublisherPtmpLayer<>>;
using PtpEndpoint  = PtmpEndpoint::PtpEndpoint;
class PublisherPtmpLayer_UT : public ::testing::Test
{
public:
    void SetUp() override
    {
        for (size_t i = 0; i < 3; i++)
        {
            EndpointId idx;
            auto endpoint = ptmpEndpoint.allocate(idx);
            ASSERT_NE(endpoint, nullptr);
            endpoint->getLayer<static_cast<size_t>(protocol::LayerType::kNetwork)>().init(sockets[i]);
        }
        buf = std::cout.rdbuf();
        std::cout.rdbuf(logBuf.rdbuf());
    }

    void TearDown() override
    {
        std::cout.rdbuf(buf);
        buf = nullptr;
    }

    PtmpEndpoint ptmpEndpoint;
    Socket sockets[3U];
    PtpEndpoint& subscriber         = *ptmpEndpoint.getEndpointEntries()[0].endpoint_;
    PtpEndpoint& subscriber1        = *ptmpEndpoint.getEndpointEntries()[1].endpoint_;
    PublisherPtmpLayer<>& testLayer = ptmpEndpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>();

    // Buffer for logging
    std::stringstream logBuf{};
    // Save origin buffer
    std::streambuf* buf;
};

/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to activateSubscriber and deactivateSubscriber.**
///
/// **Test Steps**
///     #. Call activateSubscriber on the first endpoint.
///     #. Check that the return code is true because it is the first subscriber.
///     #. Check number of active subscribers is equal to 0b01(1).
///     #. Call activateSubscriber with second endpoint.
///     #. Check that the return code is false because it is not the first subscriber.
///     #. Check number of active subscribers is equal to 0b11(3).
///     #. Call deactivateSubscriber for the second subscriber.
///     #. Check that the return code is false because the endpoint is not possessed by the last subscriber.
///     #. Check number of active subscribers is equal to 0b01(1).
///     #. Call deactivateSubscriber for first subscriber.
///     #. Check that the return code is true because the endpoint is possessed by the last subscriber.
///     #. Check number of active subscribers is equal to 0b00(0).
///
/// **Expected Result**
///     #. activateSubscriber and deactivateSubscriber works properly, subscribers are activated and deactivated correctly.
///
/// @endverbatim
TEST_F(PublisherPtmpLayer_UT, activateSubscriber_deactivateSubscriber)
{
    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));
    EXPECT_EQ(testLayer.activeSubscribers_, 0b01);

    EXPECT_FALSE(testLayer.activateSubscriber(ptmpEndpoint, 1));
    EXPECT_EQ(testLayer.activeSubscribers_, 0b11);

    EXPECT_FALSE(testLayer.deactivateSubscriber(1));
    EXPECT_EQ(testLayer.activeSubscribers_, 0b01);

    EXPECT_TRUE(testLayer.deactivateSubscriber(0));
    EXPECT_EQ(testLayer.activeSubscribers_, 0b00);
}

/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to hasSubscribersCbk in receive.**
///
/// **Test Steps**
///     #. Register a custom callback for checking the subscribers status.
///     #. The publisher receives a subscription message.
///     #. Call hasSubscribersCbk.
///     #. Check the return code is true.
///     #. The publisher receives a unsubscription message.
///     #. Call hasSubscribersCbk.
///     #. Check the return code is false.
///     #. Check that the publisher has its callback installed.
///
/// **Expected Result**
///     #. hasSubscribersCbk works properly.
///     #. In case of active subscribers, hasSubscribersCbk return true.
///     #. In case of no active subscribers, hasSubscribersCbk return false.
///
/// @endverbatim
TEST_F(PublisherPtmpLayer_UT, receive_hasSubscribersCbk)
{
    PtpEndpoint::Message<SubscriberMsg, static_cast<size_t>(protocol::LayerType::kApp)> pdu;
    MockFunctionWrapper<void(bool)> hasSubscribersCbk;
    testLayer.registerHasSubscribersCbk(hasSubscribersCbk.asCommand());

    // A user subscribes, shall call hasSubscribersCbk(true)
    pdu.payload().emplace<SubscriberMsgs::SubscriptionIndication>();
    EXPECT_CALL(sockets[0], trySend_);
    EXPECT_CALL(hasSubscribersCbk, Call(true));
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber), ReturnCode::kOk);

    // Unsubscription shall call hasSubscribersCbk(false)
    pdu.payload().emplace<SubscriberMsgs::UnsubscriptionIndication>();
    EXPECT_CALL(sockets[0], trySend_);
    EXPECT_CALL(hasSubscribersCbk, Call(false));
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber), ReturnCode::kOk);

    // Also cover the unregister callback
    testLayer.unregisterHasSubscribersCbk();
}

// clang-format off
/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to startOfferSubscription and stopOfferSubscription.**
///
/// **Test Steps**
///     #. Call startOfferSubscription without any subscribers.
///     #. Call stopOfferSubscription.
///     #. Call startOfferSubscription with one active subscriber at endpoint id 1.
///     #. Expect that the trySend\_ method will be called on publisher socket.
///     #. Start the subscription offer of the publisher.
///     #. The active subscriber receives the subscription offer.
///     #. Call stopOfferSubscription.
///     #. Expect that the trySend\_ method will be called on publisher socket.
///     #. Activate a subscriber.
///     #. Call startOfferSubscription with kNetworkError.
///     #. Expect that the trySend\_ method will be called on publisher socket.
///     #. Call stopOfferSubscription.
///     #. Expect that the trySend\_ method will be called on publisher socket.
///
/// **Expected Result**
///     #. Call startOfferSubscription without any subscribers and call stopOfferSubscription, expect that methods work properly.
///     #. Call startOfferSubscription with one active subscriber at the endpoint with id 1, expect that subscriber receives the subscription offer and stopOfferSubscription works properly.
///     #. Call startOfferSubscription with one active subscriber at the endpoint with id 1 and send subscription offer with kNetworkError, expect error message.
///
///
/// @endverbatim
// clang-format on
TEST_F(PublisherPtmpLayer_UT, startOfferSubscription_stopOfferSubscription)
{
    // Calls without any subscribers
    testLayer.startOfferSubscription(ptmpEndpoint);
    testLayer.stopOfferSubscription(ptmpEndpoint);
    testLayer.stopOfferSubscription(ptmpEndpoint);

    // Call with one active subscriber at endpoint id 1
    testLayer.activateSubscriber(ptmpEndpoint, 1U);
    EXPECT_CALL(sockets[1], trySend_);
    testLayer.startOfferSubscription(ptmpEndpoint);
    EXPECT_CALL(sockets[1], trySend_);
    testLayer.stopOfferSubscription(ptmpEndpoint);

    // Check whether a faulty transmission is logged
    testLayer.activateSubscriber(ptmpEndpoint, 1U);
    EXPECT_CALL(sockets[1], trySend_);
    testLayer.startOfferSubscription(ptmpEndpoint);
    EXPECT_CALL(sockets[1], trySend_).WillOnce(Return(ReturnCode::kNetworkError));
    testLayer.stopOfferSubscription(ptmpEndpoint);
    EXPECT_THAT(logBuf.str(), HasSubstr("PublisherPtmpLayer: Error during transmission!"));
}

/** @test Check if an incorrectly set index is intercepted.  */
TEST_F(PublisherPtmpLayer_UT, startOfferSubscription_stopOfferSubscription_withWrongActivatedSubscriber)
{
    // Calls without any subscribers
    testLayer.startOfferSubscription(ptmpEndpoint);
    testLayer.stopOfferSubscription(ptmpEndpoint);
    testLayer.stopOfferSubscription(ptmpEndpoint);

    // Call with one active subscriber at endpoint id 1
    std::cerr << "TESTTEST ";
    testLayer.activateSubscriber(ptmpEndpoint, 1U);
    EXPECT_CALL(sockets[1], trySend_);
    testLayer.startOfferSubscription(ptmpEndpoint);
    EXPECT_CALL(sockets[1], trySend_);
    testLayer.stopOfferSubscription(ptmpEndpoint);

    // Check with a wrong activated subscribers
    testLayer.deactivateSubscriberImpl(1U);
    testLayer.activateSubscriber(ptmpEndpoint, 5U);
    testLayer.startOfferSubscription(ptmpEndpoint);
    testLayer.stopOfferSubscription(ptmpEndpoint);
}

/** @test onNotification in the ptmp layer. */
/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call onNotification in the ptmp layer only for coverage purposes.**
///
/// **Test Steps**
///     #. Call onNotification with StateIdle for the subscriber.
///
/// **Expected Result**
///     #. Expect that the onNotification method works properly.
///
/// @endverbatim
TEST_F(PublisherPtmpLayer_UT, onNotification_Ptmp)
{
    // Just a call for coverage, no code present in this layer

    testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, LayerStateChange::kIdle);
}

// clang-format off
/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call onNotification with StateIdle**
///
/// **Test Steps**
///     #. Activate 2 subscribers on index 0 and 1.
///     #. Check that the number of active subscribers is equal to 0b11(3).
///     #. Call onNotification with StateIdle.
///     #. Check that the number of active subscribers is equal to 0b11(3).
///
/// **Expected Result**
///     #. Expect that the onNotification call with StateIdle works properly and after the call number of active subscribers remain the same.
///
/// @endverbatim
// clang-format on
TEST_F(PublisherPtmpLayer_UT, onNotification_StateIdle)
{
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);

    // EXPECT_CALL(ptmpEndpoint, idx).Times(0);
    testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, LayerStateChange::kIdle, subscriber);
    // No subscriber should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);
}

// clang-format off
/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call onNotification with StateValid**
///
/// **Test Steps**
///     #. Activate 2 subscribers with index 0 and 1.
///     #. Check that the number of active subscribers is equal to 0b11(3).
///     #. Call onNotification with StateValid.
///     #. Check that the number of active subscribers is equal to 0b11(3).
///
/// **Expected Result**
///     #. Expect that the onNotification call with StateValid works properly and after the call, the number of active subscribers remains the same.
///
/// @endverbatim
// clang-format on
TEST_F(PublisherPtmpLayer_UT, onNotification_StateValid)
{
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);

    testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, LayerStateChange::kValid, subscriber);
    // No subscriber should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);
}

// clang-format off
/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call onNotification with StateInvalid**
///
/// **Test Steps**
///     #. Activate 2 subscribers with index 0 and 1.
///     #. Check  the number of active subscribers is equal to 0b11(3).
///     #. Call onNotification with StateInvalid for the subscriber at index 0. 
///     #. Check that the subscriber from index 0 is deactivated.
///     #. Check that the number of active subscribers is equal to 0b10(1).
///     #. Expect that there is at least one active subscriber.
///     #. Call onNotification with StateInvalid for the subscriber from index 1. 
///     #. Check that the subscriber from index 1 is deactivated.
///     #. Expect that there are no active subscribers.
///
/// **Expected Result**
///     #. Expect that the onNotification call with StateInvalid works properly and after calls for each subscriber, both will be deactivated.
///
/// @endverbatim
// clang-format on
TEST_F(PublisherPtmpLayer_UT, onNotification_StateInvalid)
{
    // activate subscriber 0 and 1
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);

    testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, LayerStateChange::kInvalid, subscriber);
    // Subscriber from index 0 should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b10);
    ASSERT_TRUE(testLayer.hasSubscribers());

    testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint,
                                                                   LayerStateChange::kInvalid,
                                                                   subscriber1);
    // Subscriber from index 1 should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b00);
    ASSERT_FALSE(testLayer.hasSubscribers());
}

// clang-format off
/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to hasSubscribersCbk in onNotification.**
///
/// **Test Steps**
///     #. Register registerHasSubscribersCbk.
///     #. Check that the number of active subscribers is equal to 0.
///     #. Call onNotification with StateInvalid for the subscriber.
///     #. Check that hasSubscribersCbk is called and the return value is false.
///     #. Call onNotification with StateInvalid for the already deactivated subscriber.
///     #. Check that the hasSubscribersCbk is not called again.
///
/// **Expected Result**
///     #. Expect that, after the call of onNotification with StateInvalid for the subscriber, the call of hasSubscribersCbk is triggered and its value is false.
///     #. Expect that, after the call of onNotification for an already deactivated subscriber, the call of hasSubscribersCbk is not triggered.
///
/// @endverbatim
// clang-format on
TEST_F(PublisherPtmpLayer_UT, onNotification_StateInvalid_CallHasSubscribersCbk)
{
    MockFunctionWrapper<void(bool)> hasSubscribersCbk;
    testLayer.registerHasSubscribersCbk(hasSubscribersCbk.asCommand());

    // StateInvalid notification for the last active subscriber shall call hasSubscribersCbk(false)
    {
        testLayer.activateSubscriber(ptmpEndpoint, 0);

        EXPECT_CALL(hasSubscribersCbk, Call(false));
        testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint,
                                                                       LayerStateChange::kInvalid,
                                                                       subscriber);
    }

    // StateInvalid notification for an already deactivated subscriber shall not call hasSubscribersCbk again
    {
        EXPECT_CALL(hasSubscribersCbk, Call(false)).Times(0);
        testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint,
                                                                       LayerStateChange::kInvalid,
                                                                       subscriber);
    }
}

// clang-format off
/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test receive method for the following messages: SubscriptionIndication, UnsubscriptionIndication and invalid message.**
///
/// **Test Steps**
///     #. Check that the publisher has no active subscriptions.
///     #. Check that the number of active subscribers is 0b00(0).
///     #. Create a message to inform the publisher that a client wants to subscribe.
///     #. Receiving the message for the subscriber at index 0 happens successfully
///     #. Check that the number of active subscribers is 0b01(1).
///     #. Create message to inform the publisher that a client wants to subscribe.
///     #. Receiving the message for the subscriber at index 1 happens successfully
///     #. Check that the number of active subscribers is 0b11(3).
///     #. Create a message to inform the publisher that a client wants to unsubscribe.
///     #. Receiving the message for the subscriber at index 0 happens successfully
///     #. Check that the number of active subscribers is 0b01(1).
///     #. Create an invalid subscription message with invalid payload.
///     #. Receiving the message for the subscriber at index 0 ends with the kInvalidSubscriptionMsg return code.
///     #. Check that the number of active subscribers is 0b01(1).
///
/// **Expected Result**
///     #. Expect that the method receive works properly with an SubscriptionIndication message, return code will be kOk and number of active subscriptions will increase.
///     #. Expect that the method receive works properly with an UnsubscriptionIndication message, return code will be kOk and number of active subscriptions will decrease.
///     #. Expect that the method receive works properly with an invalid message, return code will be kInvalidSubscriptionMsg and number of active subscriptions will not be changed.
///
/// @endverbatim
// clang-format on
TEST_F(PublisherPtmpLayer_UT, receive_FullScenario)
{
    PtpEndpoint::Message<SubscriberMsg, static_cast<size_t>(protocol::LayerType::kApp)> pdu;

    ASSERT_FALSE(testLayer.hasSubscribers());
    ASSERT_EQ(testLayer.activeSubscribers_, 0b00);
    pdu.payload().emplace<SubscriberMsgs::SubscriptionIndication>();
    EXPECT_CALL(sockets[0], trySend_).Times(1);
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber), ReturnCode::kOk);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b01);
    EXPECT_CALL(sockets[1], trySend_).Times(1);
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber1), ReturnCode::kOk);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);
    pdu.payload().emplace<SubscriberMsgs::UnsubscriptionIndication>();
    EXPECT_CALL(sockets[0], trySend_).Times(1);
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber), ReturnCode::kOk);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b10);
    pdu.payload().idx_ = 42U;
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber),
              ReturnCode::kInvalidSubscriptionMsg);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b10);
}

/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive an error in SubscriptionIndication**
///
/// **Test Steps**
///     #. Create message with payload set to SubscriptionIndication.
///     #. Call receive and check the return code is kOk.
///     #. Check that the trySend\_ method is called and has its return code kNetworkError.
///     #. Check that the error message appears.
///
/// **Expected Result**
///     #. An error message is expected if an error occurs during the SubscriptionIndication.
///
/// @endverbatim
TEST_F(PublisherPtmpLayer_UT, receive_ErrorInSubscriptionIndication)
{
    PtpEndpoint::Message<SubscriberMsg, static_cast<size_t>(protocol::LayerType::kApp)> pdu;
    pdu.payload().emplace<SubscriberMsgs::SubscriptionIndication>();
    EXPECT_CALL(sockets[0], trySend_).WillOnce(Return(ReturnCode::kNetworkError));
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber), ReturnCode::kOk);
    EXPECT_THAT(logBuf.str(), HasSubstr("PublisherPtmpLayer: Error during transmission!"));
}

/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive an error in UnsubscriptionIndication**
///
/// **Test Steps**
///     #. Create a message with its payload containing UnsubscriptionIndication
///     #. Call receive and check the return code is kOk.
///     #. Check that the trySend\_ method is called and has its return code kNetworkError.
///     #. Check that the error message appears.
///
/// **Expected Result**
///     #. An error message is expected if an error occurs during the UnsubscriptionIndication.
///
/// @endverbatim
TEST_F(PublisherPtmpLayer_UT, receive_ErrorInUnsubscriptionIndication)
{
    PtpEndpoint::Message<SubscriberMsg, static_cast<size_t>(protocol::LayerType::kApp)> pdu;
    pdu.payload().emplace<SubscriberMsgs::UnsubscriptionIndication>();
    EXPECT_CALL(sockets[0], trySend_).WillOnce(Return(ReturnCode::kNetworkError));
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber), ReturnCode::kOk);
    EXPECT_THAT(logBuf.str(), HasSubstr("PublisherPtmpLayer: Error during transmission!"));
}

/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive a subscription indication message while not offering subscription.**
///
/// **Test Steps**
///     #. Create message with payload set to SubscriptionIndication.
///     #. Set isOfferingSubscription to false.
///     #. Call receive function and check the return code is kOk.
///     #. Check that the publisher has active subscribers.
///     #. Check that the publisher has one active subscriber.
///
/// **Expected Result**
///     #. The publisher is expected to have one active subscriber.
///
/// @endverbatim
TEST_F(PublisherPtmpLayer_UT, receive_SubscriptionIndication_NotOfferingSubscription)
{
    PtpEndpoint::Message<SubscriberMsg, static_cast<size_t>(protocol::LayerType::kApp)> pdu;
    pdu.payload().emplace<SubscriberMsgs::SubscriptionIndication>();

    EXPECT_CALL(sockets[0], trySend_).Times(0);
    testLayer.isOfferingSubscription_ = false;
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber), ReturnCode::kOk);

    ASSERT_TRUE(testLayer.hasSubscribers());
    ASSERT_EQ(testLayer.activeSubscribers_, 0b01);
}

/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send data while publisher is not offering subscription.**
///
/// **Test Steps**
///     #. Check that the publisher has no active subscribers.
///     #. Publisher calls sendData method while currently is not offering subscription.
///     #. Check that the data is not sent.
///
/// **Expected Result**
///     #. Expect that the data is not sent while publisher has no active subscribers and is not offering subscription.
///
/// @endverbatim
TEST_F(PublisherPtmpLayer_UT, send_not_offering)
{
    uint64_t data = 0U;

    EXPECT_CALL(sockets[0], trySend_).Times(0);
    ASSERT_FALSE(testLayer.hasSubscribers());
    EXPECT_EQ(testLayer.sendData<>(ptmpEndpoint, data, false), ReturnCode::kServiceNotOffered);
}

/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send data while publisher has no active subscribers.**
///
/// **Test Steps**
///     #. Check that the publisher has no active subscribers.
///     #. Publisher calls sendData method while currently is offering subscription.
///     #. Check that the data is not sent.
///
/// **Expected Result**
///     #. Expect that the data is not sent if the publisher does not have any active subscribers.
///
/// @endverbatim
TEST_F(PublisherPtmpLayer_UT, send_no_subscribers)
{
    uint64_t data = 0U;

    EXPECT_CALL(sockets[0], trySend_).Times(0);
    ASSERT_FALSE(testLayer.hasSubscribers());
    EXPECT_EQ(testLayer.sendData<>(ptmpEndpoint, data, true), ReturnCode::kOk);
}

/// @addtogroup PublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send data to active subscribers.**
///
/// **Test Steps**
///     #. Activate subscriber 1.
///     #. Activate subscriber 2.
///     #. Check that the publisher has 2 active subscribers.
///     #. Send data to subscribers.
///     #. Check that for subscriber 0 data is not sent.
///     #. Check that for subscribers 1 and 2 data is sent.
///     #. Check that the return code for sending data to subscriber 1 has its return code equal to kGeneralError.
///
/// **Expected Result**
///     #. Expect the publisher to send the data to the active subscribers.
///
/// @endverbatim
TEST_F(PublisherPtmpLayer_UT, send_full_scenario)
{
    uint64_t data = 0U;

    // activate subscriber 1 and 2 (subscriber 0 is not activated)
    testLayer.activateSubscriber(ptmpEndpoint, 1);
    testLayer.activateSubscriber(ptmpEndpoint, 2);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b110);

    // calling sendData() will call sendDatagram() for active subscribers only (1 and 2)
    EXPECT_CALL(sockets[0], trySend_).Times(0);
    EXPECT_CALL(sockets[1], trySend_)
        .Times(1)
        .WillOnce(Return(ReturnCode::kGeneralError)); // logs error but can't be tested
    EXPECT_CALL(sockets[2], trySend_).Times(1);

    EXPECT_EQ(testLayer.sendData<>(ptmpEndpoint, data, true), ReturnCode::kOk);
}

} // namespace pub_sub_ut
} // namespace test
