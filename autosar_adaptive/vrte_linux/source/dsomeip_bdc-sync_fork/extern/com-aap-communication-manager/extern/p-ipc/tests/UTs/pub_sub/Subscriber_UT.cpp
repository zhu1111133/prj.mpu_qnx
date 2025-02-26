/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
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
/**
 * @brief Basic function tests for a Subscriber.
 */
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

/** @test Call to doRegistration. */
TEST_F(Subscriber_UT, doRegistration)
{
    subscriber.doRegistration();
}

/**
 * @test Calling tryReceive with a non-empty mailbox.
 *
 * @remark
 * Mailbox could also be mocked/stubbed, but in simple cases like this
 * we could as well prepare the test scenario with the real class.
 */
TEST_F(Subscriber_UT, tryReceive_GotMsg)
{
    ASSERT_EQ(subscriber.mailbox_.try_push(42), ReturnCode::kOk);
    size_t val;
    ASSERT_TRUE(subscriber.tryReceive(val));
    ASSERT_EQ(val, 42);
}

/**
 * @test Calling tryReceive with an empty mailbox.
 *
 * @remark
 * Mailbox could also be mocked/stubbed, but in simple cases like this
 * we could as well prepare the test scenario with the real class.
 */
TEST_F(Subscriber_UT, tryReceive_NoMsg)
{
    size_t val;
    ASSERT_FALSE(subscriber.tryReceive(val));
}

/**
 * @test Calling ReceiveValue.
 *
 * @remark
 * No real test, just for covering the function call.
 */
TEST_F(Subscriber_UT, ReceiveValue)
{
    transport::Datagram<size_t> msg;
    pub_sub::Subscriber<size_t>::ReceiveValue(subscriber, socket, &msg);
}

/**
 * @test Calling receiveValue with a "good case".
 */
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
    subscriber.registerEventReceivedCbk(eventReceiveHandler.AsStdFunction());
    EXPECT_CALL(eventReceiveHandler, Call);
    subscriber.receiveValue(socket, msg);
    ASSERT_TRUE(subscriber.tryReceive(val));
    ASSERT_EQ(val, 123);
}

/**
 * @test Calling receiveValue with a "wrong" socket.
 */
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

/**
 * @test Calling receiveValue while not subscribed.
 */
TEST_F(Subscriber_UT, receiveValue_Err_NotSubscribed)
{
    transport::Datagram<size_t> msg;
    msg.header().dstPort = MakePort(42) | 1U;
    subscriber.onProviderOnline(socket, 42);

    subscriber.receiveValue(socket, msg);
    size_t val;
    ASSERT_FALSE(subscriber.tryReceive(val));
}

/**
 * @test Calling subscribe results in sending a subscriptionIndication.
 */
TEST_F(Subscriber_UT, subscribe_Ok_sendSubscriptionIndication)
{
    subscriber.onProviderOnline(socket, 42);
    subscriber.getAppLayer().state_ = SubscriberInternalState::kNotSubscribed;

    subscriber.subscribe();
    // if not type cast state_ to SubscriberInternalState some obscure gtest compile error results so casting state_
    ASSERT_EQ(static_cast<SubscriberInternalState>(subscriber.getAppLayer().state_), SubscriberInternalState::kSubscriptionPending);
}

/**
 * @test Calling subscribe results in sending a unsubscriptionIndication.
 */
TEST_F(Subscriber_UT, unsubscribe_Ok_sendUnsubscriptionIndication)
{
    subscriber.onProviderOnline(socket, 42);
    subscriber.getAppLayer().state_ = SubscriberInternalState::kSubscribed;

    subscriber.unsubscribe();
    // Type cast required, because the subscriber internal state is volatile
    ASSERT_EQ(static_cast<SubscriberInternalState>(subscriber.getAppLayer().state_), SubscriberInternalState::kUnsubscriptionPending);
}

/**
 * @test Calling subscribe results in sending a subscriptionIndication.
 */
TEST_F(Subscriber_UT, registerSubscriptionStateChangeCbk_Ok_setAndGetsCalled)
{
    subscriber.getAppLayer().state_ = SubscriberInternalState::kSubscriptionPending;
    MockFunctionWrapper<void(SubscriberPublicState)> stateChangeHandler;
    subscriber.registerSubscriptionStateChangeCbk(stateChangeHandler.AsStdFunction());

    protocol::
        Message<PublisherMsg, protocol::kApp, network::PtpLayer, transport::PtpLayer, session::UserPtpLayer, SubscriberPtpLayer>
            msg;
    msg.payload().emplace<PublisherMsgs::SubscriptionAcknowledge>();

    EXPECT_CALL(stateChangeHandler, Call);
    subscriber.getAppLayer().receive(subscriber.endpoint_, msg);
}

} // namespace pub_sub_ut
} // namespace test
