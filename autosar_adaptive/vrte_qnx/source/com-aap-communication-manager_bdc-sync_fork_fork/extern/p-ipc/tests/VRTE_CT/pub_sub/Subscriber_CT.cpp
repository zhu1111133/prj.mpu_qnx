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

/// @defgroup CT_Pub_Sub_Subscriber
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Subscriber_CT
///     :id: TS_CT_pub_sub_Subscriber
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB, SWS_PIPC_00505
///     :tags: test_equi_class, test_interface, test_req_based
///
///     **Test Design**
///
///         This component test verify the Subscriber's methods of subscribing and unsubscribing to a publisher
///         and verifying the Subscriber's methods for receiving multiple messages from the publisher.
///
///     **Test techniques rationale:**
///         - **equivalence classes method** is applicable, because we test subscribe() before and after initializing the endpoint and check getSubscriptionState() for different states.
///         - **interface method** is applicable because we are checking the functions of the pub_sub components.
///         - **boundary testing method** is not applicable, no boundary testing in scope of this CT.
///         - **requirement based method** is applicable. The following requirement is trace SWS_PIPC_00505.
///
///     **Extended Test Method Rational**
///         - inline void pipc::pub_sub::SubscriberBase<>::subscribe()
///             - equivalence class testing method: is applicable, we send subscribe before and after initializing the endpoint.
///             - requirements testing: not applicable, no requirements defined for this function in this CT. They are checked in COM, in tests.
///             - interface testing: is applicable, testing the function for subscribing to a publisher
///
///         - inline pipc::pub_sub::SubscriberPublicState pipc::pub_sub::SubscriberBase<>::getSubscriptionState() const
///             - equivalence class testing method: is applicable, Equivalence classes:
///                 - Client is not subscribed (kNotSubscribed)
///                 - Subscription requested, waiting for publisher's response (kSubscriptionPending)
///
///             - requirements testing: not applicable, no requirements defined for this function in this CT. They are checked in COM, in tests.
///             - interface testing: is applicable, testing the function to get the subscription state for a client.
///
///         - inline void pipc::pub_sub::SubscriberBase<>::unsubscribe()
///             - equivalence class testing method: not applicable, we test the unsubscribe function only once.
///             - requirements testing: not applicable, no requirements defined for this function in this CT. They are checked in COM, in tests.
///             - interface testing: is applicable, we are testing the client unsubscribe function.
///
///         - inline void pipc::pub_sub::Subscriber<size_t>::receiveValue(pipc::network::mockin::Socket &socket, const pipc::transport::Datagram<size_t> &msg)
///             - equivalence class testing method: not applicable, the subscriber function to receive  messages test only one case, receiving messages from the same publisher with messages that have similar values (messages have a payload between 0 and 2 and are sent to the same subscriber)
///             - requirements testing: is applicable, the following requirement is traced SWS_PIPC_00505.
///             - interface testing: is applicable, the tested methods are to verify the reception of messages from  the publisher.
///
///         - inline bool pipc::pub_sub::Subscriber<size_t>::tryReceive(size_t &value)
///             - equivalence class testing method: not applicable, the subscriber function to receive  messages test only one case, receiving messages from a queue that contains elements
///             - requirements testing: is applicable, the following requirement is traced SWS_PIPC_00505.
///             - interface testing: is applicable, tested methods to receive messages from the mailbox of subscribers.
///
///     .. doxygengroup:: CT_Pub_Sub_Subscriber_Test_Cases
///         :project: PIPC
/// @endverbatim
class Subscriber_CT : public ::testing::Test
{
public:
    Subscriber_CT()
    {
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), registerCbk).WillOnce(Return(subscriberPort));
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), unregisterCbk(subscriberPort));
        subscriber.emplace(MyProviderId);
    }

    ~Subscriber_CT()
    {
        // On destruction socket receives disconnect notification
        EXPECT_CALL(socket0, trySend_(ContainsMsg(UserMsgs::DisconnectNotification())));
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

/// @addtogroup CT_Pub_Sub_Subscriber_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Initialize a subscriber first and then subscribe to a publisher.**
///
/// **Test Steps**
///
///  #. Initialize and subscribe a subscriber with the given publisher and socket
///
/// **Expected Result**
///
///  Subscriber is subscribed to a publisher
///
/// @endverbatim

TEST_F(Subscriber_CT, InitThenSubscribe)
{
    InitThenSubscribe(*subscriber, socket0, publisherPort, sessionId);
}

/// @addtogroup CT_Pub_Sub_Subscriber_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Subscribe first and then initialize.**
///
/// **Test Steps**
///
///  #. Check if initial state is not subscribed for subscriber
///  #. Subscriber send subscribe without a valid publisher
///  #. Check if only the public state of subscriber is change to SubscriptionPending, waiting for publisher's response
///  #. Initialize the endpoint for publisher
///  #. Check if connection request is trigger from subscriber to publisher
///  #. Publisher send a connection acknowledge message
///  #. Check if subscription request is trigger from subscriber to publisher
///  #. Publisher send a subscription acknowledge message
///  #. Check if subscriber is subscribed to publisher
///
/// **Expected Result**
///
/// Subscriber is subscribed to publisher
///
/// @endverbatim

TEST_F(Subscriber_CT, SubscribeThenInit)
{
    // Initial state is not subscribed
    ASSERT_EQ(subscriber->getSubscriptionState(), SubscriberPublicState::kNotSubscribed);
    ASSERT_EQ(subscriber->endpoint_.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().getState(),
              LayerState::kInvalid);
    ASSERT_EQ(subscriber->endpoint_.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getState(),
              SubscriberInternalState::kInvalid);

    // Subscribing without valid publisher shall only change the public state
    subscriber->subscribe();
    ASSERT_EQ(subscriber->getSubscriptionState(), SubscriberPublicState::kSubscriptionPending);
    ASSERT_EQ(subscriber->endpoint_.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().getState(),
              LayerState::kInvalid);
    ASSERT_EQ(subscriber->endpoint_.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getState(),
              SubscriberInternalState::kInvalid);

    // Initializing the endpoint shall trigger an immediate connection request
    EXPECT_CALL(socket0, trySend_(ContainsMsg(ConnectionRequestMsg(publisherPort, subscriberPort, MyProviderId))));
    subscriber->onProviderOnline(socket0, publisherPort);
    ASSERT_EQ(subscriber->endpoint_.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().getState(),
              LayerState::kBusy);
    ASSERT_EQ(subscriber->endpoint_.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getState(),
              SubscriberInternalState::kInvalid);

    // A connection ACK shall finally trigger a subscription request
    EXPECT_CALL(socket0, trySend_(ContainsMsg(SubscriptionRequestMsg(publisherPort, subscriberPort, sessionId))));
    SendConnectionAcknowledgeMsg(subscriber->endpoint_, socket0, publisherPort, sessionId, ReturnCode::kOk);
    ASSERT_EQ(subscriber->endpoint_.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().getState(),
              LayerState::kValid);
    ASSERT_EQ(subscriber->endpoint_.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getState(),
              SubscriberInternalState::kSubscriptionPending);

    // Assert we are subscribed now
    SendSubscriptionAcknowledgeMsg(subscriber->endpoint_, socket0, publisherPort, sessionId, ReturnCode::kOk);
    ASSERT_EQ(subscriber->endpoint_.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().getState(),
              LayerState::kValid);
    ASSERT_EQ(subscriber->endpoint_.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getState(),
              SubscriberInternalState::kSubscribed);
}

/// @addtogroup CT_Pub_Sub_Subscriber_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Subscribe and then unsubscribe.**
///
/// **Test Steps**
///
///  #. Initialize a subscriber 
///  #. Subscribe to publisher
///  #. Unsubscribe from the publisher
///  #. Check if internal subscriber state is UnsubscriptionPending
///  #. Check if public subscriber state is NotSubscribed
///  #. Publisher send unsubscription acknowledge message
///  #. Check if internal subscriber state is NotSubscribed
///  #. Check if public subscriber state is NotSubscribed
///
/// **Expected Result**
///
/// Subscriber is unsubscribed from publisher
///
/// @endverbatim

TEST_F(Subscriber_CT, SubscribeThenUnsubscribe)
{
    InitThenSubscribe(*subscriber, socket0, publisherPort, sessionId);
    auto& endpoint = subscriber->endpoint_;

    // Unsubscription shall trigger an unsubscription message
    EXPECT_CALL(socket0, trySend_(ContainsMsg(UnsubscriptionRequestMsg(publisherPort, subscriberPort, sessionId))));
    subscriber->unsubscribe();
    ASSERT_EQ(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getState(),
              SubscriberInternalState::kUnsubscriptionPending);
    ASSERT_EQ(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getSubscriptionState(),
              SubscriberPublicState::kNotSubscribed);

    // The internal subscriber state shall change to kNotSubscribed after receiving an acknowledge
    ASSERT_EQ(endpoint.receive(UnsubscriptionAcknowledgeMsg(subscriberPort, publisherPort, sessionId), socket0),
              ReturnCode::kOk);
    ASSERT_EQ(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getState(), // internatl state
              SubscriberInternalState::kNotSubscribed);
    ASSERT_EQ(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getSubscriptionState(), // public state
              SubscriberPublicState::kNotSubscribed);
}

/// @addtogroup CT_Pub_Sub_Subscriber_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Receive multiple events while being subscribed.
///
/// **Test Steps**
///  #. Initialize and subscribe to a publisher through socket with the given publisher and socket
///  #. Sets the payload for 3 messages with the value of 0, 1 and 2
///  #. Subscriber receive 3 messages
///  #. Pull 3 messages from the subscriber mailbox
///  #. Check if the values for the returned messages are in the order 0, 1 and 2 from the subscriber's mailbox
///
/// **Expected Result:**
///
///  The messages returned by the subscriber appear in the same order 0, 1, 2 as they were received.
///
/// @endverbatim
//@ID{[SWS_PIPC_00505]}
TEST_F(Subscriber_CT, ReceiveValue_OK)
{
    InitThenSubscribe(*subscriber, socket0, publisherPort, sessionId);

    Datagram<size_t> msg;
    msg.header().dstPort = subscriberPort;
    for (size_t i = 0; i < 3; i++)
    {
        msg.payload() = i;
        subscriber->receiveValue(socket0, msg);
    }

    for (size_t i = 0; i < 3; i++)
    {
        size_t val;
        ASSERT_TRUE(subscriber->tryReceive(val));
        ASSERT_EQ(val, i);
    }
}

} // namespace pub_sub_ct
} // namespace test
