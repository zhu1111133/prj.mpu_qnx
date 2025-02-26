/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins 1st prio
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"
// Mockins 2nd prio
#include "agents/pipc/rte/StandaloneRuntime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/Client.hpp"
#undef private
#undef protected
#include "Matchers.hpp"
#include "Messages.hpp"

// Other includes
#include "MockFunctionWrapper.hpp"
#include "pipc/rte/App.hpp"

#include "gtest/gtest.h"

using namespace session;
using namespace protocol;
using namespace rpc;

using namespace testing;

namespace test
{
namespace rpc_ct
{
/**
 * @brief Basic function tests for a Client.
 *
 * @defgroup CT_Client_Tests CT Client Tests
 * @verbatim embed:rst:leading-asterisks
 * .. test_spec:: CT_Client
 *     :id: TS_CT_Client
 *     :status: new
 *     :tests: SC_PIPC_RPC
 *
 *         **Test Design**
 *
 *            Testing the public APIs of Client.
 * @endverbatim
 */
class Client_CT : public testing::Test
{
public:
    Client_CT()
    {
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), registerCbk).WillOnce(Return(clientPort));
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), unregisterCbk(clientPort));
    }

    /** @brief The socket to the server. */
    network::Socket socket;
    /** @brief The ProviderId used to connect to the server. */
    ProviderId providerId{1, 3, 37};

    const transport::Port serverPort   = 42;
    const transport::Port clientPort   = 1;
    const session::SessionId sessionId = 2;
};

/**
 * @test Common scenario with a TReply = size_t, TRequest = size_t.
 *
 * Initialize the client normally, send a request & receive a reply.
 */
TEST_F(Client_CT, RequestReply_OK)
{
    using TestClient = rte::App<Client<size_t, size_t>>;
    MockFunctionWrapper<void(const utils::Optional<size_t>&, RequestId)> replyReceivedCbk;
    TestClient client{providerId, replyReceivedCbk.AsStdFunction()};

    // Initialize the client, will lead to connection request
    EXPECT_CALL(socket, trySend_(ContainsMsg(ConnectionRequestMsg(serverPort, clientPort, providerId))));
    client.onProviderOnline(socket, serverPort);
    ASSERT_EQ(client.endpoint_.getConnectionState(), LayerState::kBusy);

    // Receive a connection acknowledge
    auto pdu = ConnectionAcknowledgeMsg(client.endpoint_, serverPort, sessionId);
    ASSERT_EQ(client.endpoint_.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(client.endpoint_.getConnectionState(), LayerState::kValid);
    ASSERT_EQ(client.getSessionLayer().sessionId_, sessionId);

    // Send a RPC request
    EXPECT_CALL(socket, trySend_);
    RequestId requestId{};
    ASSERT_EQ(client.sendRequest(42, requestId), ReturnCode::kOk);

    // Receive the reply
    TestClient::ReplyDatagram reply;
    reply.header().dstPort    = clientPort;
    reply.payload().requestId = requestId;
    reply.payload().data      = 43;
    EXPECT_CALL(replyReceivedCbk, Call(reply.payload().data, reply.payload().requestId));
    client.receiveReply(socket, reply);

    // Client destruction will lead to a disconnect notification
    EXPECT_CALL(socket, trySend_(ContainsMsg(DisconnectNotificationMsg(clientPort, serverPort))));
}

/**
 * @test Common scenario with a TReply = void, TRequest = size_t.
 *
 * Initialize the client normally, send a request & receive a reply.
 */
TEST_F(Client_CT, VoidOutput_RequestReply_OK)
{
    using TestClient = rte::App<Client<void, size_t>>;
    MockFunctionWrapper<void(const utils::Optional<void>&, RequestId)> replyReceivedCbk;
    TestClient client{providerId, replyReceivedCbk.AsStdFunction()};

    // Initialize the client, will lead to connection request
    EXPECT_CALL(socket, trySend_(ContainsMsg(ConnectionRequestMsg(serverPort, clientPort, providerId))));
    client.onProviderOnline(socket, serverPort);
    ASSERT_EQ(client.endpoint_.getConnectionState(), LayerState::kBusy);

    // Receive a connection acknowledge
    auto pdu = ConnectionAcknowledgeMsg(client.endpoint_, serverPort, sessionId);
    ASSERT_EQ(client.endpoint_.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(client.endpoint_.getConnectionState(), LayerState::kValid);
    ASSERT_EQ(client.getSessionLayer().sessionId_, sessionId);

    // Send a RPC request
    EXPECT_CALL(socket, trySend_);
    RequestId requestId{};
    ASSERT_EQ(client.sendRequest(42, requestId), ReturnCode::kOk);

    // Receive the reply
    TestClient::ReplyDatagram reply;
    reply.header().dstPort    = clientPort;
    reply.payload().requestId = requestId;
    reply.payload().data      = 43;
    EXPECT_CALL(replyReceivedCbk, Call(reply.payload().data, reply.payload().requestId));
    client.receiveReply(socket, reply);

    // Client destruction will lead to a disconnect notification
    EXPECT_CALL(socket, trySend_(ContainsMsg(DisconnectNotificationMsg(clientPort, serverPort))));
}

/**
 * @test Common scenario with a TReply = size_t, TRequest = void.
 *
 * Initialize the client normally, send a request & receive a reply.
 */
TEST_F(Client_CT, VoidInput_RequestReply_OK)
{
    using TestClient = rte::App<Client<size_t, void>>;
    MockFunctionWrapper<void(const utils::Optional<size_t>&, RequestId)> replyReceivedCbk;
    TestClient client{providerId, replyReceivedCbk.AsStdFunction()};

    // Initialize the client, will lead to connection request
    EXPECT_CALL(socket, trySend_(ContainsMsg(ConnectionRequestMsg(serverPort, clientPort, providerId))));
    client.onProviderOnline(socket, serverPort);
    ASSERT_EQ(client.endpoint_.getConnectionState(), LayerState::kBusy);

    // Receive a connection acknowledge
    auto pdu = ConnectionAcknowledgeMsg(client.endpoint_, serverPort, sessionId);
    ASSERT_EQ(client.endpoint_.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(client.endpoint_.getConnectionState(), LayerState::kValid);
    ASSERT_EQ(client.getSessionLayer().sessionId_, sessionId);

    // Send a RPC request
    EXPECT_CALL(socket, trySend_);
    RequestId requestId{};
    ASSERT_EQ(client.sendRequest(requestId), ReturnCode::kOk);

    // Receive the reply
    TestClient::ReplyDatagram reply;
    reply.header().dstPort    = clientPort;
    reply.payload().requestId = requestId;
    reply.payload().data      = 43;
    EXPECT_CALL(replyReceivedCbk, Call(reply.payload().data, reply.payload().requestId));
    client.receiveReply(socket, reply);

    // Client destruction will lead to a disconnect notification
    EXPECT_CALL(socket, trySend_(ContainsMsg(DisconnectNotificationMsg(clientPort, serverPort))));
}

} // namespace rpc_ct
} // namespace test
