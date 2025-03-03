/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#include "Common.hpp"

// Mockins
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/pub_sub/PublisherBase.hpp"
#undef private
#undef protected
#include "pipc/protocol/Layer.hpp"
#include "pipc/pub_sub/SubscriberMsg.hpp"
#include "pipc/session/UserMsg.hpp"

// Test helpers
#include "Matchers.hpp"
#include "Messages.hpp"

#include <functional>
#include <gtest/gtest.h>
#include <iostream>

using namespace network;
using namespace protocol;
using namespace pub_sub;
using namespace pub_sub::internal;
using namespace transport;
using namespace ::testing;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace pub_sub_ct
{
/**
 * @brief Basic function test.
 * @defgroup CT_PublisherBase_Tests CT PublisherBase Tests
 * @verbatim embed:rst:leading-asterisks
 * .. test_spec:: CT_PublisherBase
 *     :id: TS_CT_PublisherBase
 *     :status: new
 *     :tests: SC_PIPC_PUB_SUB
 *
 *         **Test Design**
 *
 *            Testing the publisher base (non zero copy case).
 * @endverbatim
 */
class PublisherBase_CT : public ::testing::Test
{
public:
    PublisherBase_CT()
    {
        // Register manually, as PublisherBase doesn't initiate registration upon construction
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), unregisterCbk(PublisherPort));
        publisher.endpoint_.getLayer<protocol::kTransport>().setSrcPort(PublisherPort);
        EXPECT_EQ(publisher.endpoint_.getLayer<protocol::kSession>().state_, LayerState::kBusy);
        publisher.runtime_.registerProvider(publisher);
        EXPECT_EQ(publisher.endpoint_.template getLayer<protocol::kSession>().state_, protocol::LayerState::kIdle);
        EXPECT_EQ(publisher.startOffer(), ReturnCode::kOk);
        EXPECT_EQ(publisher.endpoint_.template getLayer<protocol::kSession>().state_, protocol::LayerState::kValid);
    }

    ~PublisherBase_CT()
    {
        publisher.doUnregistration();
    }

    /** @brief Two sockets with 2 endpoints each. */
    Socket socket0;
    Socket socket1;

    /**
     * @brief Unit under Test.
     *
     * @todo
     * Mock the runtime to add EXPECT_CALLs.
     */
    PublisherBase<> publisher{MyProviderId};

    static constexpr Port SubscriberPort0 = 0;
    static constexpr Port SubscriberPort1 = 1;
    static constexpr Port PublisherPort   = 1;
};

/**
 * @test Basic function tests for offering.
 */
TEST_F(PublisherBase_CT, Offer)
{
    ASSERT_EQ(publisher.startOffer(), ReturnCode::kOk);
    EXPECT_EQ(publisher.endpoint_.template getLayer<protocol::kSession>().state_, protocol::LayerState::kValid);
    publisher.stopOffer();
    EXPECT_EQ(publisher.endpoint_.template getLayer<protocol::kSession>().state_, protocol::LayerState::kIdle);
}

/**
 * @test Basic function tests for subscription.
 */
TEST_F(PublisherBase_CT, Subscription)
{
    // Connect two subscribers
    // TODO: Match two connect ACK messages
    EXPECT_CALL(socket0, trySend_).Times(2);
    ASSERT_EQ(publisher.endpoint_.receive(ConnectionRequestMsg(PublisherPort, SubscriberPort0, MyProviderId), socket0),
              ReturnCode::kOk);
    ASSERT_EQ(publisher.endpoint_.receive(ConnectionRequestMsg(PublisherPort, SubscriberPort1, MyProviderId), socket0),
              ReturnCode::kOk);

    // Now subscribe them
    // TODO: Match two subscribe ACK messages
    EXPECT_CALL(socket0, trySend_).Times(2);
    ASSERT_EQ(publisher.endpoint_.template getLayer<protocol::kApp>().activeSubscribers_, 0);
    ASSERT_EQ(publisher.endpoint_.receive(SubscriptionRequestMsg(PublisherPort, SubscriberPort0, 0), socket0),
              ReturnCode::kOk);
    ASSERT_EQ(publisher.endpoint_.template getLayer<protocol::kApp>().activeSubscribers_, 1);
    ASSERT_EQ(publisher.endpoint_.receive(SubscriptionRequestMsg(PublisherPort, SubscriberPort1, 1), socket0),
              ReturnCode::kOk);
    ASSERT_EQ(publisher.endpoint_.template getLayer<protocol::kApp>().activeSubscribers_, 3);
}

/**
 * @test Basic function tests for notify socket offline.
 */
TEST_F(PublisherBase_CT, OnSocketOffline)
{
    ConnectThenSubscribe(publisher, socket0, SubscriberPort0, 0);
    ConnectThenSubscribe(publisher, socket1, SubscriberPort1, 1);

    // Check active subscribers before calling notify offline
    EXPECT_EQ(publisher.endpoint_.template getLayer<protocol::kApp>().activeSubscribers_, 0b11);

    publisher.onSocketOffline(socket0);
    // Subscriber 0 should be deactivated
    EXPECT_EQ(publisher.endpoint_.template getLayer<protocol::kApp>().activeSubscribers_, 0b10);

    publisher.onSocketOffline(socket1);
    // Subscriber 1 should be deativated
    EXPECT_EQ(publisher.endpoint_.template getLayer<protocol::kApp>().activeSubscribers_, 0b00);
}

} // namespace pub_sub_ct
} // namespace test
