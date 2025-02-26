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
/// @defgroup CT_rpc_ClientFireAndForget_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_rpc_ClientFireAndForget
///     :id: TS_CT_rpc_ClientFireAndForget
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     *Extended test techniques rationale*
///
///     - ReturnCode receive(PtpEndpoint<TArgs...>& endpoint, TMsg& msg)
///         - equivalence class testing: applicable. equi classes that are identified here:
///             - receive(endpoint, msg) receive a message from a valid (connected endpoint)
///             - receive(endpointI, msg) receive a message from an invalid (not connected endpoint)
///             - receive(endpoint, msgI) receive an invalid message from a valid (connected endpoint)
///             - receive(endpointI, msgI) receive an invalid message from an invalid (not connected endpoint)
///
///         In this CT, only the first equi class is present and being tested.
///          
///         - interface testing: applicable. The function is tested for its return code, reflecting the success (or failure) of the operation.
///
///     - LayerState getConnectionState()
///         - equivalence classes testing: applicable. Following equi classes are identified:
///             - getConnectionState() -> kValid layer is valid
///             - getConnectionState() -> kInvalid layer is unusable (eg. broken socket, denied connection)
///             - getConnectionState() -> kIdle not valid yet, but can request to trigger a validation (eg. invalid session)
///             - getConnectionState() -> kBusy connection is busy (eg. pending connection)
///
///         For the current CT, only first and last equi classes are involved. Further, for the rest of the classes, they are tested in CT and UT rte.
///         - interface testing: applicable, the function is tested in different cases (mentioned above).
///
///     - pipc::rte::UserEndpoint<TAppLayer>::getSessionLayer()
///         - equivalence classes testing: not applicable. Result is not tested, it is rather used, just contributing to the test.
///         - interface testing: applicable. However, not directly applicable, as it acts as an intermediary between main object and some fields from its layer, the fields are tested.
///
///     - ReturnCode Client::sendRequest(const ClientMsg& reqMsg, ServerMsg& repMsg)
///         - equivalence class testing method: applicable. Equivalence classes:
///             - nullptr
///             - reqMsg{} empty request
///             - reqMsg{val,...} (assuming that client is connected) valid request
///             - reqMsg{val,...} (assuming that client is NOT connected) valid request
///
///           The reqMsg{val,...} (while the client is connected) is tested in this CT. In other tests, namely UT_rpc (client), the other equi classes are involved and tested.
///
///         - interface testing: applicable, the returned value of the function is tested (and therefore, the normal and expected behaviour of the function). Other functions of the class Client are tested as well in the Client code from rpc UT.
///
///     .. doxygengroup:: CT_rpc_ClientFireAndForget_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class CT_rpc_ClientFireAndForget : public testing::Test
{
public:
    CT_rpc_ClientFireAndForget()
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

/// @addtogroup CT_rpc_ClientFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Client connecting to server, client sending method request, no response (since it's a FireAndForget method).**
///
/// **Test Steps**
///     #. create socket for client. size_t type is used for the callback in this case.
///     #. connect the socket to the server. make sure proper functions are called (the ones that lead to establishing the connection)
///     #. wait for the server to become available
///     #. receive a connection acknowledge and make sure that after this connection is available.
///     #. send the RPC request with request ID set to 42
///     #. make sure that after test ends, more precisely after client destruction, connection becomes offline (disconnect notification was sent)
///
/// **Expected Result:**
///     Client attempts to connect to the server, receives an acknowledgement from the server, confirms that the connection is online,
///     sends an RPC request with request ID set to 42. In the end, connection becomes offline (as socket is destroyed).
///
/// @endverbatim
TEST_F(CT_rpc_ClientFireAndForget, Request_OK)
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

/// @addtogroup CT_rpc_ClientFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Client connecting to server, client sending method request, no response (since it's a FireAndForget method).**
///
/// **Test Steps**
///     #. create socket for client. void type is used for the callback in this case.
///     #. connect the socket to the server. make sure proper functions are called (the ones that lead to establishing the connection)
///     #. wait for the server to become available
///     #. receive a connection acknowledge and make sure that after this connection is available.
///     #. send the RPC request (no request ID provided since void type is involved here)
///     #. make sure that after test ends, more precisely after client destruction, connection becomes offline (disconnect notification was sent)
///
/// **Expected Result:**
///     Client attempts to connect to the server, receives an acknowledgement from the server, confirms that the connection is online,
///     sends an  RPC request with request ID set to 42. In the end, connection becomes offline (as socket is destroyed).
///
/// @endverbatim
TEST_F(CT_rpc_ClientFireAndForget, VoidInput_Request_OK)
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
