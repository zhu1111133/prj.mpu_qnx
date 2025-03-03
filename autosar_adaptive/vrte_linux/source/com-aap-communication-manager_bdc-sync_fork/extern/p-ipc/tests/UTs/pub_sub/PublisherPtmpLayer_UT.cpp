/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mocks
#include "mocks/pipc/protocol/Mock_Message.hpp"
#include "mocks/pipc/utils/Mock_TrivialVariant.hpp"

// Mockins
#include "mockins/pipc/protocol/Protocol.hpp"
#include "mockins/pipc/protocol/PtmpEndpoint.hpp"

// Regular Includes
#include "MockFunctionWrapper.hpp"
#include "pipc/utils/TrivialVariant.hpp"

#include <array>
#include <cstdint>
#include <gmock/gmock-actions.h>

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/PublisherPtmpLayer.hpp"
#undef private
#undef protected

#include "MockFunctionWrapper.hpp"

#include "gtest/gtest.h"

using namespace pipc;
using namespace protocol;
using namespace protocol::mock;
using namespace utils::mock;
using namespace pub_sub;
using namespace ::testing;

namespace test
{
namespace pub_sub_ut
{
/**
 * @brief Basic function tests for PublisherPtmpLayer.
 */
using PtmpEndpoint = PtmpEndpoint<3u,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer>;
using PtpEndpoint  = PtpEndpoint<DefaultLayer, DefaultLayer, DefaultLayer, DefaultLayer>;
class PublisherPtmpLayer_UT : public ::testing::Test
{
public:
    void SetUp() override
    {
        ASSERT_TRUE(endpointEntries[0].tryAllocate());
        ASSERT_TRUE(endpointEntries[1].tryAllocate());
        ASSERT_TRUE(endpointEntries[2].tryAllocate());
    }

    PtmpEndpoint ptmpEndpoint;
    std::array<PtmpEndpoint::PtpEndpointEntry, 3u> endpointEntries;
    PtpEndpoint& subscriber = endpointEntries[0].getEndpoint();
    pub_sub::PublisherPtmpLayer testLayer;
};

/** @test Calls to activateSubscriber & deactivateSubscriber. */
TEST_F(PublisherPtmpLayer_UT, activateSubscriber_deactivateSubscriber)
{
    // EXPECT_CALL(hasSubscribersCbk, Call(true));
    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));
    EXPECT_FALSE(testLayer.activateSubscriber(ptmpEndpoint, 1));

    EXPECT_FALSE(testLayer.deactivateSubscriber(1));
    EXPECT_TRUE(testLayer.deactivateSubscriber(0));
}

/** @test Calls to hasSubscribersCbk in receive. */
TEST_F(PublisherPtmpLayer_UT, hasSubscribersCbk)
{
    Mock_Message<Mock_TrivialVariant<uint64_t>, LayerType::kApp, DefaultLayer, DefaultLayer, DefaultLayer, DefaultLayer>
        pdu;
    Mock_TrivialVariant<uint64_t> trivialPayload;
    // Call both functions with a mocked hasSubscribersCbk.
    MockFunctionWrapper<void(bool)> hasSubscribersCbk;
    testLayer.registerHasSubscribersCbk(hasSubscribersCbk.AsStdFunction());

    // A user subscribes, shall call hasSubscribersCbk(true)
    EXPECT_CALL(pdu, payload).WillOnce(ReturnRef(trivialPayload));
    EXPECT_CALL(trivialPayload, index).WillOnce(Return(SubscriberMsgs::kSubscriptionIndication));
    EXPECT_CALL(ptmpEndpoint, idx).WillOnce(Return(0));
    EXPECT_CALL(subscriber, send_);
    EXPECT_CALL(hasSubscribersCbk, Call(true));
    ASSERT_EQ(testLayer.receive<LayerType::kApp>(ptmpEndpoint, pdu, subscriber), ReturnCode::kOk);

    // The same user unsubscribes, shall call hasSubscribersCbk(false)
    EXPECT_CALL(pdu, payload).WillOnce(ReturnRef(trivialPayload));
    EXPECT_CALL(trivialPayload, index).WillOnce(Return(SubscriberMsgs::kUnsubscriptionIndication));
    EXPECT_CALL(ptmpEndpoint, idx).WillOnce(Return(0));
    EXPECT_CALL(subscriber, send_);
    EXPECT_CALL(hasSubscribersCbk, Call(false));
    ASSERT_EQ(testLayer.receive<LayerType::kApp>(ptmpEndpoint, pdu, subscriber), ReturnCode::kOk);

    // Also cover the unregister callback
    testLayer.unregisterHasSubscribersCbk();
}

/** @test Calls to startOfferSubscription & stopOfferSubscription. */
TEST_F(PublisherPtmpLayer_UT, startOfferSubscription_stopOfferSubscription)
{
    // Calls without any subscribers
    testLayer.startOfferSubscription(ptmpEndpoint);
    testLayer.stopOfferSubscription(ptmpEndpoint);
    testLayer.stopOfferSubscription(ptmpEndpoint);

    // Call with one active subscriber at endpoint id 1
    testLayer.activateSubscriber(ptmpEndpoint, 1U);
    EXPECT_CALL(ptmpEndpoint, get(1U)).Times(1).WillOnce(Return(&endpointEntries[0].getEndpoint()));
    EXPECT_CALL(endpointEntries[0].getEndpoint(), send_).Times(1);
    testLayer.startOfferSubscription(ptmpEndpoint);
    EXPECT_CALL(ptmpEndpoint, get(1U)).Times(1).WillOnce(Return(&endpointEntries[0].getEndpoint()));
    EXPECT_CALL(endpointEntries[0].getEndpoint(), send_).Times(1);
    testLayer.stopOfferSubscription(ptmpEndpoint);
}

/** @test onNotification in the ptmp layer. */
TEST_F(PublisherPtmpLayer_UT, onNotification_Ptmp)
{
    // Just a call for coverage, no code present in this layer

    testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kIdle);
}

TEST_F(PublisherPtmpLayer_UT, onNotification_StateIdle)
{
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);

    EXPECT_CALL(ptmpEndpoint, idx).Times(0);
    testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kIdle, subscriber);
    // No subscriber should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);
}

TEST_F(PublisherPtmpLayer_UT, onNotification_StateValid)
{
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);

    EXPECT_CALL(ptmpEndpoint, idx).Times(0);
    testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kValid, subscriber);
    // No subscriber should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);
}

TEST_F(PublisherPtmpLayer_UT, onNotification_StateInvalid)
{
    // activate subscriber 0 & 1
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);

    EXPECT_CALL(ptmpEndpoint, idx).Times(1).WillOnce(Return(0));
    testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kInvalid, subscriber);
    // Subscriber from index 0 should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b10);
    ASSERT_TRUE(testLayer.hasSubscribers());

    testing::Mock::VerifyAndClearExpectations(&ptmpEndpoint);

    EXPECT_CALL(ptmpEndpoint, idx).Times(1).WillOnce(Return(1));
    testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kInvalid, subscriber);
    // Subscriber from index 1 should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b00);
    ASSERT_FALSE(testLayer.hasSubscribers());
}

/** @test Calls to hasSubscribersCbk in onNotification. */
TEST_F(PublisherPtmpLayer_UT, onNotification_StateInvalid_CallHasSubscribersCbk)
{
    MockFunctionWrapper<void(bool)> hasSubscribersCbk;
    testLayer.registerHasSubscribersCbk(hasSubscribersCbk.AsStdFunction());

    // StateInvalid notification for the last active subscriber shall call hasSubscribersCbk(false)
    {
        testLayer.activateSubscriber(ptmpEndpoint, 0);

        EXPECT_CALL(ptmpEndpoint, idx).Times(1).WillOnce(Return(0));
        EXPECT_CALL(hasSubscribersCbk, Call(false));
        testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kInvalid, subscriber);
    }

    // StateInvalid notification for an already deactivated subscriber shall not call hasSubscribersCbk again
    {
        EXPECT_CALL(ptmpEndpoint, idx).Times(1).WillOnce(Return(0));
        EXPECT_CALL(hasSubscribersCbk, Call(false)).Times(0);
        testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kInvalid, subscriber);
    }
}

TEST_F(PublisherPtmpLayer_UT, receive_FullScenario)
{
    Mock_Message<Mock_TrivialVariant<uint64_t>, LayerType::kApp, DefaultLayer, DefaultLayer, DefaultLayer, DefaultLayer>
        pdu;
    Mock_TrivialVariant<uint64_t> trivialPayload;
    EXPECT_CALL(pdu, payload).Times(4).WillRepeatedly(ReturnRef(trivialPayload));
    // calling receive() 4 times with payload.index()
    // returning: subscribe (id 0) -> subscribe (id 1) -> unsubscribe (id 1) -> out of boundary value
    EXPECT_CALL(trivialPayload, index)
        .Times(4)
        .WillOnce(Return(SubscriberMsgs::kSubscriptionIndication))
        .WillOnce(Return(SubscriberMsgs::kSubscriptionIndication))
        .WillOnce(Return(SubscriberMsgs::kUnsubscriptionIndication))
        .WillOnce(Return(5u));
    EXPECT_CALL(subscriber, send_).Times(3);
    // return ids in each receive call in sequence ( 0 -> 1 -> 0 )
    EXPECT_CALL(ptmpEndpoint, idx).Times(3).WillOnce(Return(0)).WillOnce(Return(1)).WillOnce(Return(0));

    ASSERT_FALSE(testLayer.hasSubscribers());
    ASSERT_EQ(testLayer.activeSubscribers_, 0b00);
    ASSERT_EQ(testLayer.receive<LayerType::kApp>(ptmpEndpoint, pdu, subscriber), ReturnCode::kOk);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b01);
    ASSERT_EQ(testLayer.receive<LayerType::kApp>(ptmpEndpoint, pdu, subscriber), ReturnCode::kOk);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);
    ASSERT_EQ(testLayer.receive<LayerType::kApp>(ptmpEndpoint, pdu, subscriber), ReturnCode::kOk);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b10);
    ASSERT_EQ(testLayer.receive<LayerType::kApp>(ptmpEndpoint, pdu, subscriber), ReturnCode::kInvalidSubscriptionMsg);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b10);
}

/** @test Receive a subscription indication msg while not offering. */
TEST_F(PublisherPtmpLayer_UT, receive_SubscriptionIndication_NotOffering)
{
    Mock_Message<Mock_TrivialVariant<uint64_t>, LayerType::kApp, DefaultLayer, DefaultLayer, DefaultLayer, DefaultLayer>
        pdu;
    Mock_TrivialVariant<uint64_t> trivialPayload;

    EXPECT_CALL(pdu, payload).WillOnce(ReturnRef(trivialPayload));
    EXPECT_CALL(trivialPayload, index).WillOnce(Return(SubscriberMsgs::kSubscriptionIndication));
    EXPECT_CALL(ptmpEndpoint, idx).WillOnce(Return(0));
    EXPECT_CALL(subscriber, send_).Times(0);

    testLayer.isOfferingSubscription_ = false;
    ASSERT_EQ(testLayer.receive<LayerType::kApp>(ptmpEndpoint, pdu, subscriber), ReturnCode::kOk);

    ASSERT_TRUE(testLayer.hasSubscribers());
    ASSERT_EQ(testLayer.activeSubscribers_, 0b01);
}

TEST_F(PublisherPtmpLayer_UT, send_not_offering)
{
    Mock_Message<Mock_TrivialVariant<uint64_t>, LayerType::kApp, DefaultLayer, DefaultLayer, DefaultLayer, DefaultLayer>
        pdu;

    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(0);
    testLayer.sendData<>(ptmpEndpoint, pdu, false);
    ASSERT_FALSE(testLayer.hasSubscribers());
}

TEST_F(PublisherPtmpLayer_UT, send_no_subscribers)
{
    Mock_Message<Mock_TrivialVariant<uint64_t>, LayerType::kApp, DefaultLayer, DefaultLayer, DefaultLayer, DefaultLayer>
        pdu;

    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(0);
    testLayer.sendData<>(ptmpEndpoint, pdu, true);
    ASSERT_FALSE(testLayer.hasSubscribers());
}

TEST_F(PublisherPtmpLayer_UT, send_full_scenario)
{
    // PtpEndpoint subscriber;
    Mock_Message<Mock_TrivialVariant<uint64_t>, LayerType::kApp, DefaultLayer, DefaultLayer, DefaultLayer, DefaultLayer>
        pdu;
    Mock_TrivialVariant<uint64_t> trivialPayload;
    // activate subscriber 1 & 2 (subscriber 0 is not activated)
    testLayer.activateSubscriber(ptmpEndpoint, 1);
    testLayer.activateSubscriber(ptmpEndpoint, 2);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b110);

    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(1).WillOnce(ReturnRef(endpointEntries));

    // calling sendData() will call sendDatagram() for active subscribers only (1 & 2)
    EXPECT_CALL(endpointEntries[0].getEndpoint(), sendDatagram_).Times(0);
    EXPECT_CALL(endpointEntries[1].getEndpoint(), sendDatagram_)
        .Times(1)
        .WillOnce(Return(ReturnCode::kGeneralError)); // logs error but can't be tested
    EXPECT_CALL(endpointEntries[2].getEndpoint(), sendDatagram_).Times(1).WillOnce(Return(ReturnCode::kOk));

    testLayer.sendData<>(ptmpEndpoint, pdu, true);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b110);
}
} // namespace pub_sub_ut
} // namespace test
