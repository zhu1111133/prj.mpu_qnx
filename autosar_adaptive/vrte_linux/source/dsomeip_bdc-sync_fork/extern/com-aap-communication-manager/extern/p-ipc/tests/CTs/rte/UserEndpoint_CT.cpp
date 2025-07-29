#include "mockins/pipc/network/Socket.hpp"
#define private public
#include "pipc/rte/UserEndpoint.hpp"
#undef private
#include "Matchers.hpp"
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

#include "gtest/gtest.h"

using namespace pipc;
using transport::MakePort;
using namespace session;
using namespace protocol;

using namespace testing;

class UserEndpoint_CT : public testing::Test
{
public:
    using UserEndpoint = rte::UserEndpoint<protocol::mock::Mock_DefaultLayer>;

    UserEndpoint_CT()
    {
        endpoint.getLayer<protocol::kSession>().sessionId_ = 10;
    }

    network::Socket socket;
    UserEndpoint endpoint{ProviderId{1, 3, 37}, socket, 10, 20};
};

/** @test Receive a message for the app layer. */
TEST_F(UserEndpoint_CT, Receive_AppLayer)
{
    // std::cout << "Receive app layer (correct session Id):" << std::endl;
    UserEndpoint::Message<uint32_t> msg;
    msg.getHeader<protocol::kTransport>().dstPort = transport::MakePort(20);
    msg.getHeader<protocol::kTransport>().srcPort = transport::MakePort(10);
    msg.getHeader<protocol::kSession>().sessionId = 10;
    msg.payload()                                 = 42;
    auto& appLayer                                = endpoint.getLayer<protocol::kApp>();
    EXPECT_CALL(appLayer, receive_);
    ASSERT_EQ(endpoint.receive(msg, socket), ReturnCode::kOk);

    // std::cout << "Receive app layer (incorrect session Id):" << std::endl;
    msg.getHeader<protocol::kSession>().sessionId = 9;
    ASSERT_EQ(endpoint.receive(msg, socket), ReturnCode::kSessionError);
}

/** @test Request a connection and receive an acknowledge. */
TEST_F(UserEndpoint_CT, Connect_Ok)
{
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kIdle);

    // Request a connection
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(endpoint.requestConnection(), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kBusy);

    // Receive an acknowledge
    UserEndpoint::Message<ProviderMsg, protocol::kSession> pdu;
    pdu.getHeader<protocol::kTransport>().srcPort = MakePort(10);
    pdu.getHeader<protocol::kTransport>().dstPort = MakePort(20);
    pdu.header().sessionId                        = INVALID_SESSION_ID;
    pdu.payload().emplace<ProviderMsgs::ConnectionAcknowledge>(static_cast<SessionId>(123));
    auto& appLayer = endpoint.getLayer<protocol::kApp>();
    EXPECT_CALL(appLayer, onNotification_);
    ASSERT_EQ(endpoint.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kValid);
    ASSERT_EQ(endpoint.getLayer<protocol::kSession>().sessionId_, 123);
}

/** @test Send a connection request and receive a deny. */
TEST_F(UserEndpoint_CT, SessionUser_Connection_Request_Deny)
{
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kIdle);

    // Request a connection
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(endpoint.requestConnection(), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kBusy);

    // Receive a denial
    UserEndpoint::Message<ProviderMsg, protocol::kSession> pdu;
    pdu.getHeader<protocol::kTransport>().srcPort = MakePort(10);
    pdu.getHeader<protocol::kTransport>().dstPort = MakePort(20);
    pdu.header().sessionId                        = INVALID_SESSION_ID;
    pdu.payload().emplace<ProviderMsgs::ConnectionDeny>();
    auto& appLayer = endpoint.getLayer<protocol::kApp>();
    EXPECT_CALL(appLayer, onNotification_);
    ASSERT_EQ(endpoint.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kInvalid);
}
