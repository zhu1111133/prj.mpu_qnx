/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/network/Socket.hpp"

// Unit Under Test
#define private public
#include "pipc/rte/ProviderEndpoint.hpp"
#undef private

// Other includes
#include "Matchers.hpp"
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace pipc;
using namespace network;

using transport::GetPort;
using transport::MakePort;
using transport::PtpLayer;
using namespace transport;
using namespace rte;
using namespace session;
using namespace protocol::mock;

static constexpr Port ProviderSrcPort = 10;
static constexpr Port User0SrcPort    = 11;
// static constexpr Port User1SrcPort    = 12;
static constexpr ProviderId MyProviderId{1, 2, 3};

/** @todo Should be a component test? **/
class ProviderEndpoint_CT : public testing::Test
{
public:
    using Endpoint     = ProviderEndpoint<6U, protocol::DefaultLayer, Mock_DefaultLayer>;
    using UserEndpoint = Endpoint::PtpEndpoint;

    ProviderEndpoint_CT()
    {
        // We need to set the state to offering manually
        endpoint.getLayer<protocol::kSession>().state_ = protocol::LayerState::kValid;
        endpoint.getLayer<protocol::kSession>().init(MyProviderId);
        endpoint.getLayer<protocol::kTransport>().setSrcPort(ProviderSrcPort);
    }

    network::Socket user0Socket;
    network::Socket user1Socket;
    /** @brief Unit Under Test. */
    Endpoint endpoint;
};

/**
 * @test Receive a connection request and acknowledge it.
 */
TEST_F(ProviderEndpoint_CT, Receive_ConnectionRequest_Ok)
{
    // Receive a connection request.
    UserEndpoint::Message<UserMsg, protocol::kSession> requestMsg;
    requestMsg.getHeader<protocol::kTransport>().srcPort = MakePort(User0SrcPort);
    requestMsg.getHeader<protocol::kTransport>().dstPort = MakePort(ProviderSrcPort);
    requestMsg.header().sessionId                        = INVALID_SESSION_ID;
    requestMsg.payload().emplace<UserMsgs::ConnectionRequest>(MyProviderId);

    // This shall be the reply of the provider.
    UserEndpoint::Message<ProviderMsg, protocol::kSession> replyMsg;
    replyMsg.getHeader<protocol::kTransport>().srcPort = MakePort(ProviderSrcPort);
    replyMsg.getHeader<protocol::kTransport>().dstPort = MakePort(User0SrcPort);
    replyMsg.header().sessionId                        = INVALID_SESSION_ID;
    replyMsg.payload().emplace<ProviderMsgs::ConnectionAcknowledge>(static_cast<SessionId>(0));

    // TODO: We need operator== for TrivialVariant.
    // EXPECT_CALL(user0Socket, send_(Contains(replyMsg)));
    EXPECT_CALL(user0Socket, trySend_);
    auto& appLayer = endpoint.getLayer<protocol::kApp>();
    EXPECT_CALL(appLayer, onNotification_(protocol::LayerStateChange::kValid));
    ASSERT_EQ(endpoint.receive(requestMsg, user0Socket), ReturnCode::kOk);
    // auto& providerLayer = endpoint.template getLayer<protocol::kSession>();
    // ASSERT_EQ(providerLayer.users_[0].connectionState, ConnectionState::kConnected);
}

TEST_F(ProviderEndpoint_CT, Disconnect_ForwardNotification_OK)
{
    // Allocate endpoints.
    protocol::EndpointId subscriberIdx;

    auto subscriber0 = endpoint.allocate(subscriberIdx);
    auto subscriber1 = endpoint.allocate(subscriberIdx);
    auto subscriber2 = endpoint.allocate(subscriberIdx);
    auto subscriber3 = endpoint.allocate(subscriberIdx);
    auto subscriber4 = endpoint.allocate(subscriberIdx);
    auto subscriber5 = endpoint.allocate(subscriberIdx);

    // Set sockets.
    subscriber0->init(user0Socket, ProviderSrcPort);
    subscriber1->init(user1Socket, ProviderSrcPort);
    subscriber2->init(user0Socket, ProviderSrcPort);
    subscriber3->init(user1Socket, ProviderSrcPort);
    subscriber4->init(user0Socket, ProviderSrcPort);
    subscriber5->init(user1Socket, ProviderSrcPort);

    // Check endpointEntries before calling disconnect.
    EXPECT_TRUE(endpoint.endpointEntries_[0].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[1].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[2].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[3].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[4].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[5].isValid());

    EXPECT_CALL(endpoint.template getLayer<protocol::kApp>(), onNotification_).Times(3);

    // Disconnect socket 0.
    endpoint.disconnect(user0Socket);

    EXPECT_FALSE(endpoint.endpointEntries_[0].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[1].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[2].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[3].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[4].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[5].isValid());

    // Reset Mock Layer.
    testing::Mock::VerifyAndClearExpectations(&(endpoint.template getLayer<protocol::kApp>()));
    EXPECT_CALL(endpoint.template getLayer<protocol::kApp>(), onNotification_).Times(3);

    // Disconnect socket 1.
    endpoint.disconnect(user1Socket);

    EXPECT_FALSE(endpoint.endpointEntries_[0].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[1].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[2].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[3].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[4].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[5].isValid());
}
