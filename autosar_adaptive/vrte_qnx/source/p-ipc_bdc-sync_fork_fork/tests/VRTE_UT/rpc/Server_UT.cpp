//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// mockins
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"

// mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"
#include "mocks/pipc/transport/Mock_MsgDispatcher.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/rpc/Server.hpp"
#undef private
#undef protected

// Regular Includes
#include "MockFunctionWrapper.hpp"
#include "pipc/rte/App.hpp"

#include <cstdint>
#include <gtest/gtest.h>
#include <iostream>

using namespace pipc;
using namespace rpc;
using namespace rte::mock;
using namespace transport::mock;
using namespace ::testing;
using EndpointId = protocol::EndpointId;

using PtpEndpoint
    = protocol::PtpEndpoint<network::PtpLayer, transport::PtpLayer, session::ProviderPtpLayer, protocol::DefaultLayer>;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rpc_ut
{
/**
 * @brief Tests of Server_UT.
 *
 * @todo
 * Old gtest version with some issues running in VRTE,
 * we have to use wrong function signatures in the MockFunctions (values instead of refs for TReply).
 */
/// @defgroup Rpc_Server_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Rpc_Server_UT
///     :id: TS_UT_Rpc_Server
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_interface, test_boundary
///
///     **Test Design**
///
///          The main scope of this test is to check Server's public class functions.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable. The function that is being tested, different classes are identified. See extended rationale.
///         - **boundary testing**: is applicable. There are involved, for one of the methods that are being tested, bigger values than maximum allowed. See extended rationale.
///         - **requirement based testing** is not applicable, the requirements are tested in COM.
///         - **interface testing** is applicable, the behavior of the public class functions is verified. See extended rationale.
/// 
///     *Extended test techniques rationale*
///
///     - pipc::ReturnCode pipc::rpc::Server<test::rpc_ut::Server_UT::Reply_T, test::rpc_ut::Server_UT::Req_T>::startOffer()
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Call startOffer without registered Executor.
///             - Call startOffer with registered Executor.
///
///         - boundary testing: not applicable, no superior nor inferior limits are involved.
///         - interface testing: applicable, *startOffer* is a public method of the Server class and its return value is being tested.
///
///     - pipc::ReturnCode pipc::rpc::Server<...>::registerExecutor(pipc::utils::Command<...> executor)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Called registerExecutor without an already executor registered, return code is kExecutorAlreadyRegistered.
///             - Called registerExecutor with an already executor registered, return code is kOk.
///
///         - boundary testing: not applicable, no superior nor inferior limits are involved.
///         - interface testing: applicable, *registerExecutor* is a public method of the Server class and its return value is being tested.
///
///     - bool pipc::rpc::Server<test::rpc_ut::Server_UT::Reply_T, test::rpc_ut::Server_UT::Req_T>::processNextRequest()
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Call processNextRequest when the queue is empty, return value is false.
///             - Call processNextRequest when the endpoint is valid, return value is false.
///             - Call processNextRequest when the endpoint is invalid, return value is false.
///             - Call processNextRequest in positive case, return value is true.
///
///         - boundary testing: not applicable, no superior nor inferior limits are involved.
///         - interface testing: applicable, *registerExecutor* is a public method of the Server class and its return value is being tested.
///
///     - void pipc::rpc::Server<...>::ReceiveRequest(pipc::rpc::Server<...> &obj, pipc::network::mockin::Socket &socket, pipc::transport::Datagram<...> &msg)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Call ReceiveRequest without offering.
///             - Call ReceiveRequest with invalid session id.
///             - Call ReceiveRequest with invalid socket.
///             - Call ReceiveRequest with valid parameters but with server's layer set to invalid.
///             - Call ReceiveRequest when the queue of pending request messages is full.
///             - Call ReceiveRequest successfully.
///
///         - boundary testing: applicable, try to call ReceiveRequest when the queue of pending request messages is full.
///         - interface testing: applicable, *ReceiveRequest* is a public method of the Server class and its behaviour is tested. We check that the *pendingRequests_* queue is updated after calling *ReceiveRequest*.
///
///     - void pipc::rpc::Server<...>::InvalidatePendingRequests(pipc::rpc::Server<...> \*obj, pipc::session::SessionId sessionId)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Call to InvalidatePendingRequests with invalid arguments. 
///             - Call to InvalidatePendingRequests successfully.
///
///         - boundary testing: not applicable, no superior nor inferior limits are involved.
///         - interface testing: applicable, *InvalidatePendingRequests* is a public method of the Server class and its behaviour is tested. We check that the *validRequestCnt_* will become *invalidRequestCnt_* after a call of *InvalidatePendingRequests*.
///
///     - void pipc::rpc::Server<...>::execute<...>(pipc::rpc::RequestMsg<...> &request, pipc::rpc::ReplyMsg<...> &reply)
///         - equivalence class testing: not applicable, the method just calls the executor.
///         - boundary testing: not applicable, no superior nor inferior limits are involved.
///         - interface testing: applicable, *execute* is a public method of the Server class and its behaviour is tested. Expect that the executor is called after calling *execute*.
///
///     .. doxygengroup:: Rpc_Server_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim

class Server_UT : public ::testing::Test
{
public:
    /** @brief Definition of types to be used as TRequest & TReply for the whole test. */
    using Req_T   = uint8_t;
    using Reply_T = uint16_t;

    Server_UT()
    {
        EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(dispatcher, registerCbk).WillRepeatedly(Return(42));
        EXPECT_CALL(runtime, registerProvider);
        EXPECT_CALL(runtime, unregisterProvider);
        EXPECT_CALL(dispatcher, unregisterCbk);
    }

    void SetUp()
    {
        // clearing and resetting expectations for the next test
        Mock::VerifyAndClearExpectations(&mockedExecutorRetFunc);
    }

    /** @brief The mocked MsgDispatcher. */
    Mock_MsgDispatcher dispatcher;
    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;
    /** @brief The stubbed socket. */
    network::Socket socket;
    /** @brief port. */
    transport::Port port;
    /** @brief Mocked function for Executor. */
    MockFunctionWrapper<void(Reply_T&, const Req_T&)> mockedExecutorRetFunc;
    /** @brief Mocked requestReceivedCbk. */
    MockFunctionWrapper<void()> requestReceivedCbk;
    /** @brief Unit under Test. */
    utils::Optional<rte::App<Server<Reply_T, Req_T>>> server;
};

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to startOffer.**
///
/// **Test Steps**
///     #. Call startOffer without executor.
///     #. Call registerExecutor.
///     #. Call startOffer with executor.
///
/// **Expected Result**
///     #. Called startOffer and returns ReturnCode::kNoExecutorRegistered.
///     #. Called startOffer and returns ReturnCode::kPermissionDenied.
///
/// @endverbatim
TEST_F(Server_UT, startOffer)
{
    server.emplace(MyProviderId, runtime);

    // Call without executor
    EXPECT_EQ(server->startOffer(), ReturnCode::kNoExecutorRegistered);

    // Call with executor
    server->registerExecutor(mockedExecutorRetFunc.asCommand());
    EXPECT_EQ(server->startOffer(), ReturnCode::kPermissionDenied);
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to processNextRequest.**
///
/// **Test Steps**
///     #. Call with empty queue.
///     #. Allocate a client for the next tests.
///     #. Call with one request, client endpoint is valid.
///     #. Call with one request, client endpoint is invalid.
///
/// **Expected Result**
///     #. Called processNextRequest if queue is empty and returns false.
///     #. Called try_push and returns ReturnCode::kOk.
///     #. Called processNextRequest if endpoint is valid and returns false.
///     #. Called try_push and returns ReturnCode::kOk.
///     #. Called processNextRequest if endpoint is invalid and returns false.
///
/// @endverbatim
TEST_F(Server_UT, processNextRequest)
{
    server.emplace(MyProviderId, runtime);
    server->registerExecutor(mockedExecutorRetFunc.asCommand());

    // Call with empty queue
    EXPECT_FALSE(server->processNextRequest());

    // Allocate a client for the next tests
    EndpointId sessionId{};
    auto endpoint = server->endpoint_.allocate(sessionId);
    endpoint->getNetworkLayer().init(socket);
    endpoint->getTransportLayer().init(port, 0);

    // Call with one request, client endpoint is valid
    EXPECT_EQ(server->pendingRequests_.try_push(RequestMsg<Req_T>{0, sessionId, 0}), ReturnCode::kOk);
    EXPECT_CALL(mockedExecutorRetFunc, Call).Times(1);
    EXPECT_CALL(socket, trySend_).Times(1);
    EXPECT_FALSE(server->processNextRequest());

    // Call with one request, client endpoint is invalid
    server->endpoint_.getEndpointEntries()[sessionId].invalidate();
    EXPECT_EQ(server->pendingRequests_.try_push(RequestMsg<Req_T>{0, sessionId, 0}), ReturnCode::kOk);
    EXPECT_CALL(mockedExecutorRetFunc, Call).Times(1);
    EXPECT_CALL(socket, trySend_).Times(0);
    EXPECT_FALSE(server->processNextRequest());
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to processNextRequest, NoLock variant.**
///
/// **Test Steps**
///     #. Call with empty queue.
///     #. Allocate a client for the next tests.
///     #. Call with one request.
///
/// **Expected Result**
///     #. Called processNextRequest if queue is empty and returns false.
///     #. Called try_push and returns ReturnCode::kOk.
///     #. Called processNextRequest and returns false.
///
/// @endverbatim
TEST_F(Server_UT, processNextRequest_NoLock)
{
    server.emplace(MyProviderId, runtime);
    server->registerExecutor(mockedExecutorRetFunc.asCommand());

    // Call with empty queue
    EXPECT_FALSE(server->processNextRequest(utils::NoLock{}));

    // Allocate a client for the next tests
    EndpointId sessionId{};
    auto endpoint = server->endpoint_.allocate(sessionId);
    endpoint->getNetworkLayer().init(socket);
    endpoint->getTransportLayer().init(port, 0);

    // Call with one request
    EXPECT_EQ(server->pendingRequests_.try_push(RequestMsg<Req_T>{0, sessionId, 0}), ReturnCode::kOk);
    EXPECT_CALL(mockedExecutorRetFunc, Call).Times(1);
    EXPECT_CALL(socket, trySend_).Times(1);
    EXPECT_FALSE(server->processNextRequest(utils::NoLock{}));
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to ReceiveRequest.**
///
/// **Test Steps**
///     #. Call ReceiveRequest without offering.
///     #. Call ReceiveRequest with invalid session id.
///     #. Call ReceiveRequest with invalid socket.
///     #. Call ReceiveRequest with valid parameters.
///
/// **Expected Result**
///     #. No request pending, thus the empty method of the queue returns true
///     #. No request pending, thus the empty method of the queue returns true
///     #. No request pending, thus the empty method of the queue returns true
///     #. There is a pending request and empty returns false.
///
/// @endverbatim
TEST_F(Server_UT, ReceiveRequest)
{
    server.emplace(MyProviderId, runtime);
    EndpointId sessionId{};
    auto endpoint = server->endpoint_.allocate(sessionId);
    endpoint->getNetworkLayer().init(socket);
    endpoint->getTransportLayer().init(port, 0);

    rpc::Server<Reply_T, Req_T>::RequestDatagram msg;

    // Not offering
    {
        server->ReceiveRequest(*server, socket, msg);
        EXPECT_TRUE(server->pendingRequests_.empty());
    }

    server->getSessionLayer().state_ = protocol::LayerState::kValid;

    // Invalid session id
    msg.payload().sessionId = static_cast<session::SessionId>(sessionId + 1U);
    {
        server->receiveRequest(socket, msg);
        EXPECT_TRUE(server->pendingRequests_.empty());
    }

    msg.payload().sessionId = sessionId;

    // Invalid socket
    network::Socket otherSocket;
    {
        server->receiveRequest(otherSocket, msg);
        EXPECT_TRUE(server->pendingRequests_.empty());
    }

    // Everything okay, no request received callback
    {
        server->receiveRequest(socket, msg);
        EXPECT_FALSE(server->pendingRequests_.empty());
    }
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call InvalidatePendingRequests for coverage.**
///
/// **Test Steps**
///     #. Call to InvalidatePendingRequests.
///
/// **Expected Result**
///     #. It completes without error.
///
/// @endverbatim
TEST_F(Server_UT, InvalidatePendingRequests)
{
    server.emplace(MyProviderId, runtime);
    server->InvalidatePendingRequests(*server, 1U);
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to registerRequestReceivedCbk.**
///
/// **Test Steps**
///     #. Call to registerRequestReceivedCbk.
///
/// **Expected Result**
///     #. Called registerRequestReceivedCbk and returns ReturnCode::kOk.
///     #. Called registerRequestReceivedCbk and returns ReturnCode::kCallbackAlreadyRegistered.
///
/// @endverbatim
TEST_F(Server_UT, registerRequestReceivedCbk)
{
    server.emplace(MyProviderId, runtime);
    EXPECT_EQ(server->registerRequestReceivedCbk(requestReceivedCbk.asCommand()), ReturnCode::kOk);
    EXPECT_EQ(server->registerRequestReceivedCbk(requestReceivedCbk.asCommand()),
              ReturnCode::kCallbackAlreadyRegistered);
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to registerExecutor.**
///
/// **Test Steps**
///     #. Call to registerExecutor.
///
/// **Expected Result**
///     #. Called registerExecutor and returns ReturnCode::kOk.
///     #. Called registerExecutor and returns ReturnCode::kExecutorAlreadyRegistered.
///
/// @endverbatim
TEST_F(Server_UT, registerExecutor)
{
    server.emplace(MyProviderId, runtime);
    EXPECT_EQ(server->registerExecutor(mockedExecutorRetFunc.asCommand()), ReturnCode::kOk);
    EXPECT_EQ(server->registerExecutor(mockedExecutorRetFunc.asCommand()), ReturnCode::kExecutorAlreadyRegistered);
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invalidating disconnected clients.**
///
/// **Test Steps**
///     #. Allocate the first endpoint and construct the request.
///     #. Call ReceiveRequest.
///     #. Allocate endpoint two and construct the request.
///     #. Call ReceiveRequest.
///     #. Call onNotification to change the state from kValid in kValid for endpoint one, the call is ignored.
///     #. Call onNotification to change the state from kValid in kInvalid for endpoint one, the call invalidates the pending requests of a disconnected client.
///     #. Check that the *pendingRequests_* is not empty.
///     #. Call onNotification to change the state from kValid in kInvalid for endpoint two.
///     #. Check pending Requests is empty.
///
/// **Expected Result**
///     #. Called startOffer and not returns ReturnCode::kNoExecutorRegistered.
///     #. There is a pending request and empty returns false.
///     #. There is a pending request and empty returns false.
///     #. There is a pending request and empty returns false.
///     #. No request pending, thus the empty method of the queue returns true
///
/// @endverbatim
TEST_F(Server_UT, invalidateDisconnectedClientsRequests)
{
    protocol::EndpointId idx_1{};
    rpc::Server<Reply_T, Req_T>::RequestDatagram msg_1;

    server.emplace(MyProviderId, runtime);

    // registration and startOffer()
    server->registerExecutor(mockedExecutorRetFunc.asCommand());
    EXPECT_NE(server->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest one
    PtpEndpoint* ptpEndpoint_1 = server->endpoint_.allocate(idx_1);
    ptpEndpoint_1->getNetworkLayer().init(socket);
    ptpEndpoint_1->getTransportLayer().init(port, 0);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg_1.payload().sessionId        = idx_1;
    server->getSessionLayer().state_ = protocol::LayerState::kValid;
    server->ReceiveRequest(*server, socket, msg_1);
    EXPECT_FALSE(server->pendingRequests_.empty());

    // allocate and ReceiveRequest two
    protocol::EndpointId idx_2{};
    rpc::Server<Reply_T, Req_T>::RequestDatagram msg_2;
    PtpEndpoint* ptpEndpoint_2 = server->endpoint_.allocate(idx_2);
    ptpEndpoint_2->getNetworkLayer().init(socket);
    ptpEndpoint_2->getTransportLayer().init(port, 0);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg_2.payload().sessionId        = idx_2;
    server->getSessionLayer().state_ = protocol::LayerState::kValid;
    server->ReceiveRequest(*server, socket, msg_2);
    EXPECT_FALSE(server->pendingRequests_.empty());

    // call process notification with state change kValid (should do nothing)
    server->getAppLayer()
        .onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(server->endpoint_,
                                                                        protocol::LayerStateChange::kValid,
                                                                        *ptpEndpoint_1);

    // invalidate one disconnected client's pending Requests
    server->getAppLayer()
        .onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(server->endpoint_,
                                                                        protocol::LayerStateChange::kInvalid,
                                                                        *ptpEndpoint_1);
    // remaining one request
    EXPECT_FALSE(server->pendingRequests_.empty());
    // invalidate second disconnected client's pending Requests
    server->getAppLayer()
        .onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(server->endpoint_,
                                                                        protocol::LayerStateChange::kInvalid,
                                                                        *ptpEndpoint_2);
    // there should be no more pending requests
    EXPECT_TRUE(server->pendingRequests_.empty());
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to constexpr onNotification for coverage purposes**
///
/// **Test Steps**
///     #. Call to constexpr onNotification.
///
/// **Expected Result**
///     #. It completes without error (it changes the layer's state to Invalid).
///
/// @endverbatim
TEST_F(Server_UT, onNotification)
{
    server.emplace(MyProviderId, runtime);
    server->getAppLayer()
        .onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(server->endpoint_,
                                                                        protocol::LayerStateChange::kInvalid);
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test RequestMsg equal operator**
///
/// **Test Steps**
///     #. Create 2 different RequestMsg objects, having the same values for their fields.
///     #. Check RequestMsg struct's equal operator.
///     #. Create 2 different RequestMsg objects, having the different values for their fields.
///     #. Check RequestMsg struct's equal operator.
///
/// **Expected Result**
///     #. The equality operator returns true when requests' fields values are equal.
///     #. The equality operator returns false when at least a pair of the requests' fields values are not equal.
///
/// @endverbatim
TEST_F(Server_UT, RequestMsg_equal_operator)
{
    server.emplace(MyProviderId, runtime);
    struct RequestMsg<int> req_1;
    struct RequestMsg<int> req_2;
    req_1.requestId = 1;
    req_2.requestId = 1;
    req_1.sessionId = 2;
    req_2.sessionId = 2;
    req_1.data      = 3;
    req_2.data      = 3;
    EXPECT_TRUE((req_1 == req_2));
    req_1.data = 0;
    EXPECT_FALSE((req_1 == req_2));
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test RequestMsg equal operator without RequestMsg data**
///
/// **Test Steps**
///     #. Create 2 different RequestMsg objects, having the same values for their fields.
///     #. Check RequestMsg struct's equal operator.
///     #. Create 2 different RequestMsg objects, having the different values for their fields.
///     #. Check RequestMsg struct's equal operator.
///
/// **Expected Result**
///     #. The equality operator returns true when requests' fields values are equal.
///     #. The equality operator returns false when at least a pair of the requests' fields values are not equal.
///
/// @endverbatim
TEST_F(Server_UT, RequestMsg_equal_operator_without_data)
{
    server.emplace(MyProviderId, runtime);
    struct RequestMsg<void> req_1;
    struct RequestMsg<void> req_2;
    req_1.requestId = 1;
    req_2.requestId = 1;
    req_1.sessionId = 2;
    req_2.sessionId = 2;
    EXPECT_TRUE((req_1 == req_2));
    req_1.requestId = 0;
    EXPECT_FALSE((req_1 == req_2));
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Full queue dropping requests.**
///
/// **Test Steps**
///     #. Create a server with a queue size of two pending requests.
///     #. Allocate endpoint and construct the request.
///     #. Receive three requests.
///     #. Process the first request.
///     #. Process the the second request.
///     #. Process third request.
///
/// **Expected Result**
///     #. Called registerRequestReceivedCbk and returns ReturnCode::kOk.
///     #. Called startOffer and not returns ReturnCode::kNoExecutorRegistered.
///     #. Processing the first pending request returns true (as the pending requests queue is not empty).
///     #. Processing the second pending request returns false (as the pending requests queue is empty).
///     #. No request pending, thus the empty method of the queue returns true
///     #. Processing the third pending request returns false (as the pending requests queue is empty).
///
/// @endverbatim
TEST_F(Server_UT, QueueFull_DropRequest)
{
    protocol::EndpointId idx{};
    rpc::Server<Reply_T, void>::RequestDatagram msg;
    // create a server with a queue size of two pending requests
    utils::Optional<rte::App<Server<Reply_T, void, 2u>>> serverSmallQueue;

    /** @brief mocked function for Executor. */
    MockFunctionWrapper<void(Reply_T&)> mockedExecutorVoidRequest;

    serverSmallQueue.emplace(MyProviderId, runtime);

    // Registering a mocked callback to expect how many times it is called
    EXPECT_EQ(serverSmallQueue->registerRequestReceivedCbk(requestReceivedCbk.asCommand()), ReturnCode::kOk);
    // testing Executor registration and startOffer()
    serverSmallQueue->registerExecutor(mockedExecutorVoidRequest.asCommand());
    EXPECT_NE(serverSmallQueue->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverSmallQueue->endpoint_.allocate(idx);
    ptpEndpoint->getNetworkLayer().init(socket);
    ptpEndpoint->getTransportLayer().init(port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg.payload().sessionId                    = idx;
    serverSmallQueue->getSessionLayer().state_ = protocol::LayerState::kValid;

    // expect only two calls to the registered ReqRcvdCbk (third request is supposed to be dropped)
    EXPECT_CALL(requestReceivedCbk, Call).Times(2);
    // Expecting that sendDatagram will be called 3 times (even for the dropped request)
    EXPECT_CALL(socket, trySend_).Times(3);
    // receive two requests
    serverSmallQueue->ReceiveRequest(*serverSmallQueue, socket, msg);
    serverSmallQueue->ReceiveRequest(*serverSmallQueue, socket, msg);
    // receive a third request (without processing previous requests)
    serverSmallQueue->ReceiveRequest(*serverSmallQueue, socket, msg);

    // Expecting that executor will be called only 2 times
    EXPECT_CALL(mockedExecutorVoidRequest, Call).Times(2);
    // process first request
    EXPECT_TRUE(serverSmallQueue->processNextRequest());
    // process second request (return false represents no more pending requests)
    EXPECT_FALSE(serverSmallQueue->processNextRequest());
    EXPECT_TRUE(serverSmallQueue->pendingRequests_.empty());
    // call processNextRequest() again to ensure no more calls to executor will be done (only 2 times call)
    EXPECT_FALSE(serverSmallQueue->processNextRequest());
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Internal execute function for executor forwarding with Server having Reply_T and Req_T as parameters.**
///
/// **Test Steps**
///     #. Mock the server's executor that represent a function that takes a *Reply_T* reference and a const reference *Req_T* as parameters and has the return type void.
///     #. Call registerExecutor.
///     #. Call execute.
///
/// **Expected Result**
///     #. Calling registerExecutor, in this case, returns ReturnCode::kOk.
///
/// @endverbatim
TEST_F(Server_UT, execute_NonVoidReply_NonVoidRequest)
{
    using TestServer = rte::App<Server<Reply_T, Req_T>>;
    MockFunctionWrapper<void(Reply_T&, const Req_T&)> executor;
    TestServer server{MyProviderId, runtime};
    EXPECT_EQ(server.registerExecutor(executor.asCommand()), ReturnCode::kOk);

    TestServer::RpcRequest request;
    TestServer::RpcReply reply;
    EXPECT_CALL(executor, Call);
    server.execute(request, reply);
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Internal execute function for executor forwarding with Server having *Reply_T* as parameter and has the return type void.**
///
/// **Test Steps**
///     #. Mock the server's executor that represent a function that takes a *Reply_T* reference as parameter and has the return type void.
///     #. Call registerExecutor.
///     #. Call execute.
///
/// **Expected Result**
///     #. Calling registerExecutor, in this case, returns ReturnCode::kOk.
///
/// @endverbatim
TEST_F(Server_UT, execute_NonVoidReply_VoidRequest)
{
    using TestServer = rte::App<Server<Reply_T, void>>;
    MockFunctionWrapper<void(Reply_T&)> executor;
    TestServer server{MyProviderId, runtime};
    EXPECT_EQ(server.registerExecutor(executor.asCommand()), ReturnCode::kOk);

    TestServer::RpcRequest request;
    TestServer::RpcReply reply;
    EXPECT_CALL(executor, Call);
    server.execute(request, reply);
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Internal execute function for executor forwarding with Server having *Req_T* as parameter and has the return type void.**
///
/// **Test Steps**
///     #. Mock the server's executor that represent a function that takes a const reference *Req_T* as parameter and has the return type void.
///     #. Call execute.
///
/// **Expected Result**
///     #. Calling registerExecutor, in this case, returns ReturnCode::kOk.
///
/// @endverbatim
TEST_F(Server_UT, execute_VoidReply_NonVoidRequest)
{
    using TestServer = rte::App<Server<void, Req_T>>;
    MockFunctionWrapper<void(const Req_T&)> executor;
    TestServer server{MyProviderId, runtime};
    EXPECT_EQ(server.registerExecutor(executor.asCommand()), ReturnCode::kOk);

    TestServer::RpcRequest request;
    TestServer::RpcReply reply;
    EXPECT_CALL(executor, Call);
    server.execute(request, reply);
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Internal execute function for executor forwarding with Server having no parameters and return type void.**
///
/// **Test Steps**
///     #. Mock the server's executor that represent a function with no parameters and has the return type void.
///     #. Call execute.
///
/// **Expected Result**
///     #.  Calling registerExecutor, in this case, returns ReturnCode::kOk.
///
/// @endverbatim
TEST_F(Server_UT, execute_VoidReply_VoidRequest)
{
    using TestServer = rte::App<Server<void, void>>;
    MockFunctionWrapper<void()> executor;
    TestServer server{MyProviderId, runtime};
    EXPECT_EQ(server.registerExecutor(executor.asCommand()), ReturnCode::kOk);

    TestServer::RpcRequest request;
    TestServer::RpcReply reply;
    EXPECT_CALL(executor, Call);
    server.execute(request, reply);
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Checking class invariants.**
///
/// **Test Steps**
///     #. Create a server and register executor and callback.
///     #. Simulate a basic receive scenario.
///     #. Simulate a pendingRequests overflow scenario.
///     #. Simulate an user disconnection.
///
/// **Expected Result**
///     #. Call registerExecutor and registerRequestReceivedCbk and the returned code is ReturnCode::kOk.
///     #. Call receiveRequest and counter is updated.
///     #. Call receiveRequest *PIPC_MAX_PENDING_REQUESTS* times and do not allow any more requests.
///     #. Call invalidatePendingRequests and expect that the counters are updated.
///
/// @endverbatim
TEST_F(Server_UT, checkCounters)
{
    protocol::EndpointId idx{};
    rpc::Server<Reply_T, void>::RequestDatagram msg;

    utils::Optional<rte::App<Server<Reply_T, void, 64U>>> serverCnt;
    MockFunctionWrapper<void(Reply_T&)> mockedExecutorVoidRequest;
    serverCnt.emplace(MyProviderId, runtime);

    EXPECT_EQ(serverCnt->registerRequestReceivedCbk(requestReceivedCbk.asCommand()), ReturnCode::kOk);
    serverCnt->registerExecutor(mockedExecutorVoidRequest.asCommand());
    EXPECT_NE(serverCnt->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverCnt->endpoint_.allocate(idx);
    ptpEndpoint->getNetworkLayer().init(socket);
    ptpEndpoint->getTransportLayer().init(port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg.payload().sessionId             = idx;
    serverCnt->getSessionLayer().state_ = protocol::LayerState::kValid;

    // Receive sequence
    {
        EXPECT_EQ(serverCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverCnt->invalidRequestCnt_, 0U);
        EXPECT_CALL(requestReceivedCbk, Call);
        serverCnt->ReceiveRequest(*serverCnt, socket, msg);
        EXPECT_EQ(serverCnt->validRequestCnt_, 1U);
        EXPECT_EQ(serverCnt->invalidRequestCnt_, 0U);
        EXPECT_CALL(mockedExecutorVoidRequest, Call);
        EXPECT_FALSE(serverCnt->processNextRequest());
        EXPECT_EQ(serverCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverCnt->invalidRequestCnt_, 0U);
    }

    // Receive overflow and disconnection
    {
        EXPECT_CALL(requestReceivedCbk, Call).Times(64);
        for (auto i = 0U; i <= PIPC_MAX_PENDING_RPC_REQUESTS; i++)
        {
            serverCnt->ReceiveRequest(*serverCnt, socket, msg);
        }
        EXPECT_EQ(serverCnt->validRequestCnt_, 64U);
        EXPECT_EQ(serverCnt->invalidRequestCnt_, 0U);
        EXPECT_CALL(socket, trySend_);
        serverCnt->ReceiveRequest(*serverCnt, socket, msg);

        // Client disconnection
        serverCnt->invalidatePendingRequests(msg.payload().sessionId, utils::NoLock{});
        EXPECT_EQ(serverCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverCnt->invalidRequestCnt_, 64U);
        EXPECT_TRUE(serverCnt->pendingRequests_.empty());

        // Try to do a receiveRequest, but fail because of invalidRequestCnt_+ validRequestCnt_ == PIPC_MAX_PENDING_RPC_REQUESTS
        EXPECT_CALL(socket, trySend_);
        serverCnt->ReceiveRequest(*serverCnt, socket, msg);

        // Method queue hitting an empty local queue.
        EXPECT_FALSE(serverCnt->processNextRequest());
        EXPECT_EQ(serverCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverCnt->invalidRequestCnt_, 63U);
    }
}

/// @addtogroup Rpc_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Checking class invariants with NoLock variant.**
///
/// **Test Steps**
///     #. Create a server and register its executor and callback.
///     #. Simulate a basic receive scenario.
///     #. Simulate a pending requests overflow scenario (fill the queue at its maximum capacity and attempt to add another pending request).
///     #. Simulate an user disconnection.
///
/// **Expected Result**
///     #. Call registerExecutor and registerRequestReceivedCbk and the returned code is ReturnCode::kOk.
///     #. Call receiveRequest and counter is updated.
///     #. Call receiveRequest *PIPC_MAX_PENDING_REQUESTS* times and allow no more.
///     #. Call invalidatePendingRequests and the counters are updated.
///
/// @endverbatim
TEST_F(Server_UT, checkCounters_NoLock)
{
    protocol::EndpointId idx{};
    rpc::Server<Reply_T, void>::RequestDatagram msg;

    utils::Optional<rte::App<Server<Reply_T, void, 64U>>> serverCnt;
    MockFunctionWrapper<void(Reply_T&)> mockedExecutorVoidRequest;
    serverCnt.emplace(MyProviderId, runtime);

    EXPECT_EQ(serverCnt->registerRequestReceivedCbk(requestReceivedCbk.asCommand()), ReturnCode::kOk);
    serverCnt->registerExecutor(mockedExecutorVoidRequest.asCommand());
    EXPECT_NE(serverCnt->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverCnt->endpoint_.allocate(idx);
    ptpEndpoint->getNetworkLayer().init(socket);
    ptpEndpoint->getTransportLayer().init(port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg.payload().sessionId             = idx;
    serverCnt->getSessionLayer().state_ = protocol::LayerState::kValid;

    // Receive sequence
    {
        EXPECT_EQ(serverCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverCnt->invalidRequestCnt_, 0U);
        EXPECT_CALL(requestReceivedCbk, Call);
        serverCnt->ReceiveRequest(*serverCnt, socket, msg);
        EXPECT_EQ(serverCnt->validRequestCnt_, 1U);
        EXPECT_EQ(serverCnt->invalidRequestCnt_, 0U);
        EXPECT_CALL(mockedExecutorVoidRequest, Call);
        EXPECT_FALSE(serverCnt->processNextRequest(utils::NoLock{}));
        EXPECT_EQ(serverCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverCnt->invalidRequestCnt_, 0U);
    }

    // Receive overflow and disconnection
    {
        EXPECT_CALL(requestReceivedCbk, Call).Times(64);
        for (auto i = 0U; i <= PIPC_MAX_PENDING_RPC_REQUESTS; i++)
        {
            serverCnt->ReceiveRequest(*serverCnt, socket, msg);
        }
        EXPECT_EQ(serverCnt->validRequestCnt_, 64U);
        EXPECT_EQ(serverCnt->invalidRequestCnt_, 0U);
        EXPECT_CALL(socket, trySend_);
        serverCnt->ReceiveRequest(*serverCnt, socket, msg);

        // Client disconnection
        serverCnt->invalidatePendingRequests(msg.payload().sessionId, utils::NoLock{});
        EXPECT_EQ(serverCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverCnt->invalidRequestCnt_, 64U);
        EXPECT_TRUE(serverCnt->pendingRequests_.empty());

        // Try to do a receiveRequest, but fail because of invalidRequestCnt_+ validRequestCnt_ == PIPC_MAX_PENDING_RPC_REQUESTS
        EXPECT_CALL(socket, trySend_);
        serverCnt->ReceiveRequest(*serverCnt, socket, msg);

        // Method queue hitting an empty local queue.
        EXPECT_FALSE(serverCnt->processNextRequest(utils::NoLock{}));
        EXPECT_EQ(serverCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverCnt->invalidRequestCnt_, 63U);
    }
}

} // namespace rpc_ut
} // namespace test
