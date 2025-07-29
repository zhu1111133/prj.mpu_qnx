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
/// @defgroup CT_rpc_Client_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_rpc_client
///     :id: TS_CT_rpc_client
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     *Extended test techniques rationale*
///
///     - ReturnCode receive(PtpEndpoint<TArgs...>& endpoint, TMsg& msg)
///
///         - equivalence class testing: applicable. equi classes that are identified here:
///
///             - receive(endpoint, msg) receive a message from a valid (connected endpoint)
///             - receive(endpointI, msg) receive a message from an invalid (not connected endpoint)
///             - receive(endpoint, msgI) receive an invalid message from a valid (connected endpoint)
///             - receive(endpointI, msgI) receive an invalid message from an invalid (not connected endpoint)
///
///         In this CT, only the first equi class is present and being tested.
///
///         - interface testing: applicable. The function is tested for its return code, reflecting the success (or
///           failure) of the operation.
///
///     - LayerState getConnectionState()
///
///         - equivalence classes testing: applicable. Following equi classes are identified:
///
///             - getConnectionState() -> kValid layer is valid
///             - getConnectionState() -> kInvalid layer is unusable (eg. broken socket, denied connection)
///             - getConnectionState() -> kIdle not valid yet, but can request to trigger a validation (eg. invalid
///               session)
///             - getConnectionState() -> kBusy connection is busy (eg. pending connection)
///
///           For the current CT, only first and last equi classes are involved. Further, for the rest of the classes,
///           they are tested in CT and UT rte.
///         - interface testing: applicable, the function is tested in different cases (mentioned above).
///
///     - pipc::rte::UserEndpoint<TAppLayer>::getSessionLayer()
///
///         - equivalence classes testing: not applicable. Result is not tested, it is rather used, just contributing to
///           the test.
///         - interface testing: applicable. However, not directly applicable, as it acts as an intermediary between
///           main object and some fields from its layer, the fields are tested.
///
///     - ReturnCode Client::sendRequest(const ClientMsg& reqMsg, ServerMsg& repMsg)
///
///         - equivalence class testing method: applicable. Equivalence classes:
///
///             - nullptr
///             - reqMsg{} empty request
///             - reqMsg{val,...} (assuming that client is connected) valid request
///             - reqMsg{val,...} (assuming that client is NOT connected) valid request
///
///           The reqMsg{val,...} (while the client is connected) is tested in this CT. In other tests, namely UT_rpc
///           (client), the other equi classes are involved and tested.
///
///         - interface testing: applicable, the returned value of the function is tested (and therefore, the normal and
///           expected behaviour of the function). Other functions of the class Client are tested as well in the Client
///           code from rpc UT.
///
///     .. doxygengroup:: CT_rpc_client_Test_Cases
///        :project: PIPC
///
/// @endverbatim

class CT_rpc_client : public testing::Test
{
public:
    CT_rpc_client()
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

/// @addtogroup CT_rpc_client_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Client connecting, client sending request, waiting for response from and analyzing the response content.**
///
/// **Test Steps**
///
///     #. create the Client application which is under test and register the replyReceive callback function
///     #. start the initialization of the Client
///     #. prepare a connection acknowledgement message and pass it to the Client's underlying layers to trigger the
///        initialization sequence of the Client to be finished successfully.
///     #. call Client's sendRequest public function and send some test data
///     #. prepare a valid reply message for the sent request and trigger the Client's underlying layers to trigger the
///        replyReceive callback function.
///     #. check the data received by calling Client's receiveReply function.
///     #. check that the Client connection is successfully deinitialized by sending the disconnectNotification when the
///        Client goes out of scope when the test ends.
///
/// **Expected results:**
///
///     #. initialization started but not finished as the acknowledgement message is not received
///     #. initialization successfully finished and all underlying layers are in a valid state
///     #. Client's sendRequest(..) can be executed with ReturnCode\::kOK
///     #. Clients receiveReply(..) returns valid values for the request
///     #. The DisconnectionNotificationMsg is send successfully when the Client destructs.
///
/// @endverbatim

TEST_F(CT_rpc_client, RequestReply_OK)
{
    using TestClient   = rte::App<Client<size_t, size_t>>;
    MockFunctionWrapper<void(const utils::Optional<size_t>&, RequestId)> replyReceivedCbk;
    TestClient client{providerId, replyReceivedCbk.asCommand()};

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

/// @addtogroup CT_rpc_client_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Client connecting, client sending request, waiting for response from and analyzing the response
/// content. Output is void type in this case.**
///
/// **Test Steps**
///
///     #. create socket for client. void type is used for the callback in this case.
///     #. prepare a connection acknowledgement message and pass it to the Client's underlying layers to trigger the
///        initialization sequence of the Client to be finished successfully.
///     #. receive a connection acknowledge and make sure that after this connection is available.
///     #. send the RPC request with request ID set to 42
///     #. wait for the RPC response and check that it contains proper data (request ID, set to 42 and request body,
///        set to 43)
///     #. make sure that after test ends, more precisely after client destruction, connection becomes offline
///        (disconnect notification was sent)
///
/// **Expected Result:**
///
///     Client attempts to connect, receives an acknowledgement, confirms that the connection is online,
///     sends an RPC request with request ID set to 42, waits for response arrival, response should contain correct
///     information. In the end, connection becomes offline (as socket is destroyed).
///
/// @endverbatim

TEST_F(CT_rpc_client, VoidOutput_RequestReply_OK)
{
    using TestClient = rte::App<Client<void, size_t>>;
    MockFunctionWrapper<void(const utils::Optional<void>&, RequestId)> replyReceivedCbk;
    TestClient client{providerId, replyReceivedCbk.asCommand()};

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

/// @addtogroup CT_rpc_client_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Client connecting, client sending request, waiting for response from and analyzing the response
/// content. Input is void type in this case.**
///
/// **Test Steps**
///
///     #. create socket for client. void type is used for the callback in this case.
///     #. prepare a connection acknowledgement message and pass it to the Client's underlying layers to trigger the
///        initialization sequence of the Client to be finished successfully.
///     #. receive a connection acknowledge and make sure that after this connection is available.
///     #. send the RPC request with request ID set to 42
///     #. wait for the RPC response and check that it contains proper data (request ID, set to 42 and request body,
///        set to 43)
///     #. make sure that after test ends, more precisely after client destruction, connection becomes offline
///        (disconnect notification was sent)
///
/// **Expected Result:**
///
///     Client attempts to connect, receives an acknowledgement, confirms that the connection is online,
///     sends an RPC request with request ID set to 42, waits for response arrival, response should contain correct
///     information. In the end, connection becomes offline (as socket is destroyed).
///
/// @endverbatim

TEST_F(CT_rpc_client, VoidInput_RequestReply_OK)
{
    using TestClient = rte::App<Client<size_t, void>>;
    MockFunctionWrapper<void(const utils::Optional<size_t>&, RequestId)> replyReceivedCbk;
    TestClient client{providerId, replyReceivedCbk.asCommand()};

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
