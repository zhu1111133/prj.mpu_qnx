#include "mockins/pipc/network/Socket.hpp"
#define private public
#define protected public
#include "pipc/rte/User.hpp"
#undef private
#undef protected
#include "Matchers.hpp"
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

#include "gtest/gtest.h"

using namespace pipc;
using transport::MakePort;
using namespace session;
using namespace protocol;

using namespace testing;

class User_CT : public testing::Test
{
public:
    using User         = rte::User<protocol::mock::Mock_DefaultLayer>;
    using UserEndpoint = rte::UserEndpoint<protocol::mock::Mock_DefaultLayer>;

    User_CT() : endpoint(user.endpoint_)
    {
    }

    network::Socket socket;
    ProviderId providerId{1, 3, 37};
    User user{providerId};
    UserEndpoint& endpoint;
};

/** @test Disconnect via user class after having set up a connection at the endpoint. */
TEST_F(User_CT, AppUser_Disconnect_Via_ProviderOffline_After_Setting_Up_A_Connection)
{
    // Get Provider info
    EXPECT_CALL(endpoint.getLayer<protocol::kApp>(), onNotification_(LayerStateChange::kIdle));
    user.onProviderOnline(socket, 10);
    endpoint.getLayer<protocol::kTransport>().setSrcPort(20);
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
    EXPECT_CALL(endpoint.getLayer<protocol::kApp>(), onNotification_(LayerStateChange::kValid));
    ASSERT_EQ(endpoint.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kValid);
    ASSERT_EQ(endpoint.getLayer<protocol::kSession>().sessionId_, 123);

    // Disconnect afterwards via user class
    EXPECT_CALL(endpoint.getLayer<protocol::kApp>(), onNotification_(LayerStateChange::kInvalid));
    user.onProviderOffline();
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kInvalid);
}

/** @test Disconnect via user class after having set up a connection at the endpoint. */
TEST_F(User_CT, AppUser_Disconnect_Via_SocketOffline_After_Setting_Up_A_Connection)
{
    // Get Provider info
    EXPECT_CALL(endpoint.getLayer<protocol::kApp>(), onNotification_(LayerStateChange::kIdle));
    user.onProviderOnline(socket, 10);
    endpoint.getLayer<protocol::kTransport>().setSrcPort(20);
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
    EXPECT_CALL(endpoint.getLayer<protocol::kApp>(), onNotification_(LayerStateChange::kValid));
    ASSERT_EQ(endpoint.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kValid);
    ASSERT_EQ(endpoint.getLayer<protocol::kSession>().sessionId_, 123);

    // Disconnect afterwards via user class
    EXPECT_CALL(endpoint.getLayer<protocol::kApp>(), onNotification_(LayerStateChange::kInvalid));
    user.onSocketOffline(socket);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kInvalid);
}

/** @test Disconnect via user class after having set up a connection at the endpoint. */
TEST_F(User_CT, AppUser_Send_Disconnect_Message_On_Destruction_After_Setting_Up_A_Connection)
{
    // Get Provider info
    EXPECT_CALL(endpoint.getLayer<protocol::kApp>(), onNotification_(LayerStateChange::kIdle));
    user.onProviderOnline(socket, 10);
    endpoint.getLayer<protocol::kTransport>().setSrcPort(20);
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
    EXPECT_CALL(endpoint.getLayer<protocol::kApp>(), onNotification_(LayerStateChange::kValid));
    ASSERT_EQ(endpoint.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kValid);
    ASSERT_EQ(endpoint.getLayer<protocol::kSession>().sessionId_, 123);

    // Disconnect afterwards via user class destruction
    EXPECT_CALL(socket, trySend_);
    user.doUnregistration();
}

/** @test Disconnect via user class before receiving acknowledge. */
TEST_F(User_CT, AppUser_Send_Disconnect_Message_On_Destruction_During_Connection_Setup)
{
    // Get Provider info
    EXPECT_CALL(endpoint.getLayer<protocol::kApp>(), onNotification_(LayerStateChange::kIdle));
    user.onProviderOnline(socket, 10);
    endpoint.getLayer<protocol::kTransport>().setSrcPort(20);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kIdle);

    // Request a connection
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(endpoint.requestConnection(), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kBusy);

    // Disconnect before getting the acknowledge
    EXPECT_CALL(socket, trySend_);
    user.doUnregistration();
}
