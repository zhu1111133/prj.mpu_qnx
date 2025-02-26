//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef TESTS_CTS_PUB_SUB_COMMON_HPP
#define TESTS_CTS_PUB_SUB_COMMON_HPP

// Mockins etc. first prio
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"
// Mockins etc. second prio
#include "agents/pipc/rte/StandaloneRuntime.hpp"

// Components
#include "pipc/protocol/Layer.hpp"
#include "pipc/protocol/Protocol.hpp"
#include "pipc/pub_sub/SubscriberPublicState.hpp"
#include "pipc/rte/App.hpp"

// Test helpers
#include "Matchers.hpp"
#include "Messages.hpp"

#include <gtest/gtest.h>

using namespace pub_sub;
using namespace protocol;
using namespace network;
using namespace transport;
using namespace session;
using namespace ::testing;

/**
 * @brief A couple of common values & functions for testing publishers & subscribers.
 */

/** @brief Initialize & subscribe a subscriber with the given publisher & socket. */
template<typename TSubscriber>
void InitThenLoanSubscribe(TSubscriber& subscriber, Socket& socket, Port publisherPort, SessionId sessionId, size_t maxSampleCount)
{
    auto subscriberPort = subscriber.endpoint_.template getLayer<static_cast<size_t>(protocol::LayerType::kTransport)>()
                              .getSrcPort();
    auto providerId = subscriber.endpoint_.template getLayer<static_cast<size_t>(protocol::LayerType::kSession)>()
                          .getProviderId();

    // Initial state is not subscribed
    ASSERT_EQ(subscriber.getSubscriptionState(), SubscriberPublicState::kNotSubscribed);
    ASSERT_EQ(subscriber.endpoint_.template getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().getState(),
              LayerState::kInvalid);
    ASSERT_EQ(subscriber.endpoint_.template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getState(),
              SubscriberInternalState::kInvalid);

    // Initializing the endpoint shall make the session layer functional
    subscriber.onProviderOnline(socket, publisherPort);
    ASSERT_EQ(subscriber.endpoint_.template getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().getState(),
              LayerState::kIdle);
    ASSERT_EQ(subscriber.endpoint_.template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getState(),
              SubscriberInternalState::kInvalid);

    // Subscribing shall trigger a connection request
    EXPECT_CALL(socket, trySend_(ContainsMsg(ConnectionRequestMsg(publisherPort, subscriberPort, providerId))));
    subscriber.subscribe(maxSampleCount);
    ASSERT_EQ(subscriber.getSubscriptionState(), SubscriberPublicState::kSubscriptionPending);
    ASSERT_EQ(subscriber.endpoint_.template getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().getState(),
              LayerState::kBusy);
    ASSERT_EQ(subscriber.endpoint_.template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getState(),
              SubscriberInternalState::kInvalid);

    // A connection ACK shall finally trigger a subscription request
    EXPECT_CALL(socket, trySend_(ContainsMsg(SubscriptionRequestMsg(publisherPort, subscriberPort, sessionId))));
    SendConnectionAcknowledgeMsg(subscriber.endpoint_, socket, publisherPort, sessionId, ReturnCode::kOk);
    ASSERT_EQ(subscriber.endpoint_.template getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().getState(),
              LayerState::kValid);
    ASSERT_EQ(subscriber.endpoint_.template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getState(),
              SubscriberInternalState::kSubscriptionPending);

    // Assert we are subscribed now
    SendSubscriptionAcknowledgeMsg(subscriber.endpoint_, socket, publisherPort, sessionId, ReturnCode::kOk);
    ASSERT_EQ(subscriber.endpoint_.template getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().getState(),
              LayerState::kValid);
    ASSERT_EQ(subscriber.endpoint_.template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getState(),
              SubscriberInternalState::kSubscribed);
}

/** @brief Initialize & subscribe a subscriber with the given publisher & socket. */
template<typename TSubscriber>
void InitThenSubscribe(TSubscriber& subscriber, Socket& socket, Port publisherPort, SessionId sessionId)
{
    auto subscriberPort = subscriber.endpoint_.getTransportLayer().getSrcPort();
    auto providerId     = subscriber.endpoint_.getSessionLayer().getProviderId();

    // Initial state is not subscribed
    ASSERT_EQ(subscriber.getSubscriptionState(), SubscriberPublicState::kNotSubscribed);
    ASSERT_EQ(subscriber.endpoint_.getSessionLayer().getState(), LayerState::kInvalid);
    ASSERT_EQ(subscriber.endpoint_.getAppLayer().getState(), SubscriberInternalState::kInvalid);

    // Initializing the endpoint shall make the session layer functional
    subscriber.onProviderOnline(socket, publisherPort);
    ASSERT_EQ(subscriber.endpoint_.getSessionLayer().getState(), LayerState::kIdle);
    ASSERT_EQ(subscriber.endpoint_.getAppLayer().getState(), SubscriberInternalState::kInvalid);

    // Subscribing shall trigger a connection request
    EXPECT_CALL(socket, trySend_(ContainsMsg(ConnectionRequestMsg(publisherPort, subscriberPort, providerId))));
    subscriber.subscribe();
    ASSERT_EQ(subscriber.getSubscriptionState(), SubscriberPublicState::kSubscriptionPending);
    ASSERT_EQ(subscriber.endpoint_.getSessionLayer().getState(), LayerState::kBusy);
    ASSERT_EQ(subscriber.endpoint_.getAppLayer().getState(), SubscriberInternalState::kInvalid);

    // A connection ACK shall finally trigger a subscription request
    EXPECT_CALL(socket, trySend_(ContainsMsg(SubscriptionRequestMsg(publisherPort, subscriberPort, sessionId))));
    SendConnectionAcknowledgeMsg(subscriber.endpoint_, socket, publisherPort, sessionId, ReturnCode::kOk);
    ASSERT_EQ(subscriber.endpoint_.getSessionLayer().getState(), LayerState::kValid);
    ASSERT_EQ(subscriber.endpoint_.getAppLayer().getState(),
              SubscriberInternalState::kSubscriptionPending);

    // Assert we are subscribed now
    SendSubscriptionAcknowledgeMsg(subscriber.endpoint_, socket, publisherPort, sessionId, ReturnCode::kOk);
    ASSERT_EQ(subscriber.endpoint_.getSessionLayer().getState(), LayerState::kValid);
    ASSERT_EQ(subscriber.endpoint_.getAppLayer().getState(), SubscriberInternalState::kSubscribed);
}

/**
 * @brief Connect & subscribe a subscriber to a publisher.
 *
 * @todo
 * Take the sessionId from the publisher's reply instead of setting it manually.
 */
template<typename TPublisher>
void ConnectThenSubscribe(TPublisher& publisher, Socket& socket, Port subscriberPort, SessionId sessionId)
{
    auto publisherPort = publisher.endpoint_.getTransportLayer().getSrcPort();
    auto providerId    = publisher.endpoint_.getSessionLayer().getProviderId();

    EXPECT_CALL(socket, trySend_).Times(2);
    ASSERT_EQ(publisher.endpoint_.receive(ConnectionRequestMsg(publisherPort, subscriberPort, providerId), socket),
              ReturnCode::kOk);
    ASSERT_EQ(publisher.endpoint_.receive(SubscriptionRequestMsg(publisherPort, subscriberPort, sessionId), socket),
              ReturnCode::kOk);
}

#endif // TESTS_CTS_PUB_SUB_COMMON_HPP
