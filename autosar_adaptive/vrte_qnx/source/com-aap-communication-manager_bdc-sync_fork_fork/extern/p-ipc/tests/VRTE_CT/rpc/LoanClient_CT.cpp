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
#include "pipc/rpc/LoanClient.hpp"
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
/// @defgroup CT_rpc_LoanClient_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_rpc_LoanClient
///     :id: TS_CT_rpc_LoanClient
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     In addition to the test design above, this test has its main goal to check the loan ID,
///     making use of the callbacks handling SamplePtrs. As it involves the usage of the shared memory segments, it
///     relies on a Creditor - Debitor pattern, to emphasize that the loans are used (representing samples that are
///     credited to the debitor).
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
///         In this CT, only the first equi class is present and being tested. It is also tested in PtpEndpoint_UT (in
///         protocol UT). No other cases from above except the first are being tested.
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
///     - ReturnCode Client::sendRequest(const ClientMsg& reqMsg, ServerMsg& repMsg)
///
///         - equivalence class testing method: applicable. Equivalence classes:
///
///             - nullptr
///             - reqMsg{} empty request
///             - reqMsg{val,...} (assuming that client is connected) valid request
///             - reqMsg{val,...} (assuming that client is NOT connected) valid request
///
///           The reqMsg{val,...} (while the client is connected) is tested in this BT. In other tests, namely UT_rpc
///           (client), the other equi classes are involved and tested.
///
///         - interface testing: applicable, the returned value of the function is tested (and therefore, the normal and
///           expected behaviour of the function). Other functions of the class Client are tested as well in the Client
///           code from rpc UT.
///
///     .. doxygengroup:: CT_rpc_LoanClient_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class CT_rpc_LoanClient : public testing::Test
{
public:
    CT_rpc_LoanClient()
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

/// @addtogroup CT_rpc_LoanClient_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Client connecting to server, sending method request, waiting for response from the server and analysing
/// the response content.**
///
/// **Test Steps**
///
///     #. create socket for client. size_t type is used for the callback in this case.
///     #. connect the socket to the server. make sure proper functions are called (the ones that lead to establishing
///        the connection). Session ID is set to 2.
///     #. wait for the server to become available
///     #. receive a connection acknowledge and make sure that after this connection is available.
///     #. send the RPC request with request ID set to 42
///     #. wait for the RPC response and check that it contains proper data (request ID, set to 42 and request body, set
///        to 43)
///     #. make sure that after test ends, more precisely after client destruction, connection becomes offline
///        (disconnect notification was sent)
///
/// **Expected Result:**
///
///     Client attempts to connect to the server, receives an acknowledgement from the server, confirms that the
///     connection is online, sends an RPC request with request ID set to 42, waits for response arrival, response
///     should contain correct information. In the end, connection becomes offline (as socket is destroyed).
///
/// @endverbatim
TEST_F(CT_rpc_LoanClient, RequestReply_OK)
{
    using TestClient = rte::App<LoanClient<size_t, size_t>>;
    MockFunctionWrapper<void(loan::SamplePtr<size_t>&&, RequestId, bool)> replyReceivedCbk;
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
    loan::LoanId sentLoanId;
    EXPECT_CALL(socket, trySend_).WillOnce([&sentLoanId](const void* msg) {
        sentLoanId = GetLoanIdFromRequestDatagram(msg);
        return ReturnCode::kOk;
    });
    RequestId requestId{};
    ASSERT_EQ(client.sendRequest(42, requestId), ReturnCode::kOk);

    // Check the request content and write a reply into shm
    TestClient::RpcSample* sample = reinterpret_cast<TestClient::RpcSample*>(
        client.samplePool_.getAddress(sentLoanId.getSampleId()));
    ASSERT_EQ(sample->request, 42);
    sample->reply = 43;

    // Receive the reply
    TestClient::ReplyDatagram reply;
    reply.header().dstPort             = clientPort;
    reply.payload().requestId          = requestId;
    reply.payload().data               = sentLoanId;
    reply.payload().hasValidReply      = true;
    reply.payload().isApplicationError = true;
    EXPECT_CALL(replyReceivedCbk, Call(_, reply.payload().requestId, reply.payload().isApplicationError))
        .WillOnce([](loan::SamplePtr<size_t>&& reply, RequestId, bool) { EXPECT_EQ(*reply, 43); });
    client.receiveReply(socket, reply);

    // Client destruction will lead to a disconnect notification
    EXPECT_CALL(socket, trySend_(ContainsMsg(DisconnectNotificationMsg(clientPort, serverPort))));
}

/// @addtogroup CT_rpc_LoanClient_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Client connecting to server, sending method request, waiting for response from the server and analysing
/// the response content.**
///
/// **Test Steps**
///
///     #. create socket for client. void type is used for the callback in this case.
///     #. connect the socket to the server. make sure proper functions are called (the ones that lead to establishing
///        the connection). Session ID is set to 2.
///     #. wait for the server to become available
///     #. receive a connection acknowledge and make sure that after this connection is available.
///     #. send the RPC request with request ID set to 42 and the loan ID retrieved earlier
///     #. wait for the RPC response and check that it contains proper data (request ID, set to 42 and request body, set
///        to loan ID value)
///     #. make sure that after test ends, more precisely after client destruction, connection becomes offline
///        (disconnect notification was sent)
///
/// **Expected Result:**
///
///     Client attempts to connect to the server, receives an acknowledgement from the server, confirms that the
///     connection is online, sends an RPC request with request ID set to 42, waits for response arrival, response
///     should contain correct information. In the end, connection becomes offline (as socket is destroyed).
///
/// @endverbatim
TEST_F(CT_rpc_LoanClient, VoidOutput_RequestReply_OK)
{
    using TestClient = rte::App<LoanClient<void, size_t>>;
    MockFunctionWrapper<void(const utils::Optional<void>&, RequestId, bool)> replyReceivedCbk;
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
    loan::LoanId sentLoanId;
    EXPECT_CALL(socket, trySend_).WillOnce([&sentLoanId](const void* msg) {
        sentLoanId = GetLoanIdFromRequestDatagram(msg);
        return ReturnCode::kOk;
    });
    RequestId requestId{};
    ASSERT_EQ(client.sendRequest(42, requestId), ReturnCode::kOk);

    // Check the request content
    TestClient::RpcSample* sample = reinterpret_cast<TestClient::RpcSample*>(
        client.samplePool_.getAddress(sentLoanId.getSampleId()));
    ASSERT_EQ(sample->request, 42);

    // Receive the reply
    TestClient::ReplyDatagram reply;
    reply.header().dstPort             = clientPort;
    reply.payload().requestId          = requestId;
    reply.payload().data               = sentLoanId;
    reply.payload().hasValidReply      = true;
    reply.payload().isApplicationError = true;
    EXPECT_CALL(replyReceivedCbk, Call(_, reply.payload().requestId, reply.payload().isApplicationError));
    client.receiveReply(socket, reply);

    // Client destruction will lead to a disconnect notification
    EXPECT_CALL(socket, trySend_(ContainsMsg(DisconnectNotificationMsg(clientPort, serverPort))));
}

/// @addtogroup CT_rpc_LoanClient_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Client connecting to server, sending method request, waiting for response from the server and analysing
/// the response content.**
///
/// **Test Steps**
///
///     #. create socket for client. void type is used for the callback in this case.
///     #. connect the socket to the server. make sure proper functions are called (the ones that lead to establishing
///        the connection). Session ID is set to 2.
///     #. wait for the server to become available
///     #. receive a connection acknowledge and make sure that after this connection is available.
///     #. send the RPC request with request ID set to 42. request body contains loanID, retrieved from the datagram
///     #. wait for the RPC response and check that it contains proper data (request ID, set to 42 and request body, set
///        to corresponding loanID)
///     #. make sure that after test ends, more precisely after client destruction, connection becomes offline
///        (disconnect notification was sent)
///
/// **Expected Result:**
///
///     Client attempts to connect to the server, receives an acknowledgement from the server, confirms that the
///     connection is online, sends an RPC request with request ID set to 42, waits for response arrival, response
///     should contain correct information. In the end, connection becomes offline (as socket is destroyed).
///
/// @endverbatim

TEST_F(CT_rpc_LoanClient, VoidInput_RequestReply_OK)
{
    using TestClient = rte::App<LoanClient<size_t, void>>;
    MockFunctionWrapper<void(loan::SamplePtr<size_t>&&, RequestId, bool)> replyReceivedCbk;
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
    loan::LoanId sentLoanId;
    EXPECT_CALL(socket, trySend_).WillOnce([&sentLoanId](const void* msg) {
        sentLoanId = GetLoanIdFromRequestDatagram(msg);
        return ReturnCode::kOk;
    });
    RequestId requestId{};
    ASSERT_EQ(client.sendRequest(requestId), ReturnCode::kOk);

    // Write a reply into shm
    TestClient::RpcSample* sample = reinterpret_cast<TestClient::RpcSample*>(
        client.samplePool_.getAddress(sentLoanId.getSampleId()));
    sample->reply = 43;

    // Receive the reply
    TestClient::ReplyDatagram reply;
    reply.header().dstPort             = clientPort;
    reply.payload().requestId          = requestId;
    reply.payload().data               = sentLoanId;
    reply.payload().hasValidReply      = true;
    reply.payload().isApplicationError = true;
    EXPECT_CALL(replyReceivedCbk, Call(_, reply.payload().requestId, reply.payload().isApplicationError))
        .WillOnce([](loan::SamplePtr<size_t>&& reply, RequestId, bool) { EXPECT_EQ(*reply, 43); });
    client.receiveReply(socket, reply);

    // Client destruction will lead to a disconnect notification
    EXPECT_CALL(socket, trySend_(ContainsMsg(DisconnectNotificationMsg(clientPort, serverPort))));
}

/// @addtogroup CT_rpc_LoanClient_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Creating a client with the corresponding options (sample pool stride, sample pool slots, number of loan
/// slots). Check that it is created accordingly.**
///
/// **Test Steps**
///
///     #. Create and initialise the reply callback for received notifications.
///     #. Create and initialise the client configuration, used for the number of slots for the pool. Set the value to 10.
///     #. Check that pool stride is set accordingly to 10.
///     #. Check that pool slots are set accordingly to 10.
///     #. Check the number of loan slots, should be 10.
///
/// **Expected Result:**
///
///     Client is created with the established configuration. Expect that all 3 corresponding parameters are set accordingly.
///
/// @endverbatim
TEST_F(CT_rpc_LoanClient, ConstructorSampleConfig)
{
    using TestClient = rte::App<LoanClient<size_t, size_t>>;
    MockFunctionWrapper<void(loan::SamplePtr<size_t>&&, RequestId, bool)> replyReceivedCbk;
    loan::ClientConfiguration clientConfiguration{sizeof(size_t), 10U};
    TestClient client{providerId, replyReceivedCbk.asCommand(), clientConfiguration};
    ASSERT_EQ(client.samplePool_.stride_, clientConfiguration.sampleSize);
    ASSERT_EQ(client.samplePool_.sampleSlots_, clientConfiguration.sampleSlots);
    ASSERT_EQ(client.getAppLayer().getCreditor().loanSlots_, 10U);
}

} // namespace rpc_ct
} // namespace test
