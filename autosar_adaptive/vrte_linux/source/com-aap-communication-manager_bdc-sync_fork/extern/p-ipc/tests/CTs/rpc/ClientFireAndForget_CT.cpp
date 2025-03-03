/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins 1st prio
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"
// Mockins 2nd prio
#include "agents/pipc/rte/StandaloneRuntime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/ClientFireAndForget.hpp"
#undef private
#undef protected
#include "Matchers.hpp"
#include "Messages.hpp"

// Other includes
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
 * @brief Basic function tests for a ClientFireAndForget.
 *
 * @defgroup CT_ClientFireAndForget_Tests CT ClientFireAndForget Tests
 * @verbatim embed:rst:leading-asterisks
 * .. test_spec:: CT_ClientFireAndForget
 *     :id: TS_CT_ClientFireAndForget
 *     :status: new
 *     :tests: SC_PIPC_RPC
 *
 *         **Test Design**
 *
 *            Testing the public APIs of ClientFireAndForget.
 * @endverbatim
 */
class ClientFireAndForget_CT : public testing::Test
{
public:
    ClientFireAndForget_CT()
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
 * @test Common scenario with a TRequest = size_t.
 *
 * Initialize the client normally and send a request.
 */
TEST_F(ClientFireAndForget_CT, Request_OK)
{
    using TestClient = rte::App<ClientFireAndForget<size_t>>;
    TestClient client{providerId};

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
    ASSERT_EQ(client.sendRequest(42), ReturnCode::kOk);

    // Client destruction will lead to a disconnect notification
    EXPECT_CALL(socket, trySend_(ContainsMsg(DisconnectNotificationMsg(clientPort, serverPort))));
}

/**
 * @test Common scenario with a TRequest = void.
 *
 * Initialize the client normally and send a request.
 */
TEST_F(ClientFireAndForget_CT, VoidInput_Request_OK)
{
    using TestClient = rte::App<ClientFireAndForget<void>>;
    TestClient client{providerId};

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
    ASSERT_EQ(client.sendRequest(), ReturnCode::kOk);

    // Client destruction will lead to a disconnect notification
    EXPECT_CALL(socket, trySend_(ContainsMsg(DisconnectNotificationMsg(clientPort, serverPort))));
}

} // namespace rpc_ct
} // namespace test
