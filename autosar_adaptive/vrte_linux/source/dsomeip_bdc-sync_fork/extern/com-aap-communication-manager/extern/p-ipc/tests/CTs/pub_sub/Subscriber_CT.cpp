/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
// Common includes for this test
#include "Common.hpp"
#include "Messages.hpp"
#include "pipc/Config.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/Subscriber.hpp"
#undef private
#undef protected
#include "Matchers.hpp"
#include "pipc/utils/Optional.hpp"

static ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace pub_sub_ct
{
/**
 * @brief Basic function tests for a Subscriber.
 *
 * @defgroup CT_Subscriber_Tests CT Subscriber Tests
 * @verbatim embed:rst:leading-asterisks
 * .. test_spec:: CT_Subscriber
 *     :id: TS_CT_Subscriber
 *     :status: new
 *     :tests: SC_PIPC_PUB_SUB
 *
 *         **Test Design**
 *
 *            Testing the public APIs of Subscriber and message send/receive functions.
 * @endverbatim
 */
class Subscriber_CT : public ::testing::Test
{
public:
    Subscriber_CT()
    {
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), registerCbk).WillOnce(Return(subscriberPort));
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), unregisterCbk(subscriberPort));
        subscriber.emplace(MyProviderId);
    }

    /** @brief One socket to the publisher. */
    Socket socket0;

    /**
     * @brief Unit under test.
     *
     * Needs to be in the test, as we need to add the EXPECT_CALLs for the MsgDispatcher first.
     * We can change this if we have optional...
     */
    utils::Optional<rte::App<Subscriber<size_t>>> subscriber;

    const Port publisherPort  = 42;
    const Port subscriberPort = PIPC_MAX_STATIC_PORTS;
    const SessionId sessionId = 123;
};

/**
 * @test Initialize first and then subscribe.
 */
TEST_F(Subscriber_CT, InitThenSubscribe)
{
    InitThenSubscribe(*subscriber, socket0, publisherPort, sessionId);

    // On destruction socket receives disconnect notification
    EXPECT_CALL(socket0, trySend_(ContainsMsg(UserMsgs::DisconnectNotification())));
}

/**
 * @test Subscribe first and then initialize.
 */
TEST_F(Subscriber_CT, SubscribeThenInit)
{
    // Initial state is not subscribed
    ASSERT_EQ(subscriber->getSubscriptionState(), SubscriberPublicState::kNotSubscribed);
    ASSERT_EQ(subscriber->endpoint_.getLayer<protocol::kSession>().getState(), LayerState::kInvalid);
    ASSERT_EQ(subscriber->endpoint_.getLayer<protocol::kApp>().getState(), SubscriberInternalState::kInvalid);

    // Subscribing without valid publisher shall only change the public state
    subscriber->subscribe();
    ASSERT_EQ(subscriber->getSubscriptionState(), SubscriberPublicState::kSubscriptionPending);
    ASSERT_EQ(subscriber->endpoint_.getLayer<protocol::kSession>().getState(), LayerState::kInvalid);
    ASSERT_EQ(subscriber->endpoint_.getLayer<protocol::kApp>().getState(), SubscriberInternalState::kInvalid);

    // Initializing the endpoint shall trigger an immediate connection request
    EXPECT_CALL(socket0, trySend_(ContainsMsg(ConnectionRequestMsg(publisherPort, subscriberPort, MyProviderId))));
    subscriber->onProviderOnline(socket0, publisherPort);
    ASSERT_EQ(subscriber->endpoint_.getLayer<protocol::kSession>().getState(), LayerState::kBusy);
    ASSERT_EQ(subscriber->endpoint_.getLayer<protocol::kApp>().getState(), SubscriberInternalState::kInvalid);

    // A connection ACK shall finally trigger a subscription request
    EXPECT_CALL(socket0, trySend_(ContainsMsg(SubscriptionRequestMsg(publisherPort, subscriberPort, sessionId))));
    SendConnectionAcknowledgeMsg(subscriber->endpoint_, socket0, publisherPort, sessionId, ReturnCode::kOk);
    ASSERT_EQ(subscriber->endpoint_.getLayer<protocol::kSession>().getState(), LayerState::kValid);
    ASSERT_EQ(subscriber->endpoint_.getLayer<protocol::kApp>().getState(),
              SubscriberInternalState::kSubscriptionPending);

    // Assert we are subscribed now
    SendSubscriptionAcknowledgeMsg(subscriber->endpoint_, socket0, publisherPort, sessionId, ReturnCode::kOk);
    ASSERT_EQ(subscriber->endpoint_.getLayer<protocol::kSession>().getState(), LayerState::kValid);
    ASSERT_EQ(subscriber->endpoint_.getLayer<protocol::kApp>().getState(), SubscriberInternalState::kSubscribed);

    // On destruction socket receives disconnect notification
    EXPECT_CALL(socket0, trySend_);
}

/**
 * @test Subscribe and then unsubscribe.
 */
TEST_F(Subscriber_CT, SubscribeThenUnsubscribe)
{
    InitThenSubscribe(*subscriber, socket0, publisherPort, sessionId);
    auto& endpoint = subscriber->endpoint_;

    // Unsubscription shall trigger an unsubscription message
    EXPECT_CALL(socket0, trySend_(ContainsMsg(UnsubscriptionRequestMsg(publisherPort, subscriberPort, sessionId))));
    subscriber->unsubscribe();
    ASSERT_EQ(endpoint.getLayer<protocol::kApp>().getState(), SubscriberInternalState::kUnsubscriptionPending);
    ASSERT_EQ(endpoint.getLayer<protocol::kApp>().getSubscriptionState(), SubscriberPublicState::kNotSubscribed);

    // The internal subscriber state shall change to kNotSubscribed after receiving an acknowledge
    ASSERT_EQ(endpoint.receive(UnsubscriptionAcknowledgeMsg(subscriberPort, publisherPort, sessionId), socket0),
              ReturnCode::kOk);
    ASSERT_EQ(endpoint.getLayer<protocol::kApp>().getState(), SubscriberInternalState::kNotSubscribed);
    ASSERT_EQ(endpoint.getLayer<protocol::kApp>().getSubscriptionState(), SubscriberPublicState::kNotSubscribed);

    // On destruction socket receives disconnect notification
    EXPECT_CALL(socket0, trySend_(ContainsMsg(UserMsgs::DisconnectNotification())));
}

/**
 * @test Receive a datagram while being subscribed.
 */
TEST_F(Subscriber_CT, ReceiveValue_OK)
{
    InitThenSubscribe(*subscriber, socket0, publisherPort, sessionId);

    Datagram<size_t> msg;
    msg.header().dstPort = subscriberPort;
    msg.payload()        = 42;
    subscriber->receiveValue(socket0, msg);

    size_t val;
    ASSERT_TRUE(subscriber->tryReceive(val));
    ASSERT_EQ(val, 42);

    // On destruction socket receives disconnect notification
    EXPECT_CALL(socket0, trySend_(ContainsMsg(UserMsgs::DisconnectNotification())));
}

} // namespace pub_sub_ct
} // namespace test
