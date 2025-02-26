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
#include "pipc/rpc/ServerFireAndForget.hpp"
#undef private
#undef protected

// Regular Includes
#include "MockFunctionWrapper.hpp"
#include "pipc/rte/App.hpp"
#include "pipc/utils/Optional.hpp"

#include <cstdint>
#include <gtest/gtest.h>
#include <iostream>

using namespace pipc;
using namespace rpc;
using namespace rte::mock;
using namespace transport::mock;
using namespace ::testing;
template<typename T>
using Optional   = utils::Optional<T>;
using EndpointId = protocol::EndpointId;

using PtpEndpoint
    = protocol::PtpEndpoint<network::PtpLayer, transport::PtpLayer, session::ProviderPtpLayer, protocol::DefaultLayer>;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rpc_ut
{
/// @defgroup ServerFireAndForget_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ServerFireAndForget_UT
///     :id: TS_UT_ServerFireAndForget
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_interface, test_boundary
///
///     **Test Design**
///
///         The main scope of this test is to check the public methods of the ServerFireAndForget class.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable. For some of the methods that are being tested, different classes are identified. See extended rationale.
///         - **boundary testing**: is applicable. There are involved, for one of the methods that is being tested, bigger values than maximum allowed. See extended rationale.
///         - **requirement based testing** is not applicable, the requirements are tested in COM.
///         - **interface testing** is applicable, the behavior of the public class functions is verified. See extended rationale.
/// 
///     *Extended test techniques rationale*
///
///     - pipc::ReturnCode pipc::rpc::ServerFireAndForget<TRequest, RpcRequestsQueueSize>::startOffer()
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Call startOffer without  registered server's executor.
///             - Call startOffer with  registered server's executor.
///
///         - boundary testing: not applicable, no superior nor inferior limits are involved.
///         - interface testing: applicable, *startOffer* is a public method of ServerFireAndForget class and and its return code is being tested.
///
///     - pipc::ReturnCode pipc::rpc::ServerFireAndForget<TRequest, RpcRequestsQueueSize>::registerExecutor(pipc::rpc::ServerFireAndForget<TRequest, RpcRequestsQueueSize>::Executor executor)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Call registerExecutor without an already  registered server's executor, return code is kOk.
///             - Call registerExecutor with an already  registered server's executor, return code is kExecutorAlreadyRegistered.
///
///         - boundary testing: not applicable, no superior nor inferior limits are involved.
///         - interface testing: applicable, *registerExecutor* is a public method of ServerFireAndForget class and its return value is being tested.
///
///     - bool pipc::rpc::ServerFireAndForget<TRequest, RpcRequestsQueueSize>::processNextRequest()
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Call processNextRequest when the queue of pending request messages is empty.
///             - Call processNextRequest when the queue of pending request messages is not empty.
///
///         - boundary testing: not applicable, no superior nor inferior limits are involved.
///         - interface testing: applicable, *processNextRequest* is a public method of ServerFireAndForget class and its return value is being tested.
///
///     - void pipc::rpc::ServerFireAndForget<...>::receiveRequest(pipc::rte::IApp::Socket &socket, const pipc::transport::Datagram<...> &msg)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Call ReceiveRequest without offering.
///             - Call ReceiveRequest with invalid session id.
///             - Call ReceiveRequest with invalid socket.
///             - Call ReceiveRequest with valid parameters but with server's layer set to invalid.
///             - Call ReceiveRequest when the queue of pending request messages is full.
///             - Call ReceiveRequest successfully.
///
///         - boundary testing: applicable, try to call ReceiveRequest when the queue of pending request messages is full.
///         - interface testing: applicable, *ReceiveRequest* is a public method of ServerFireAndForget class and its return value is being tested.
///
///     - void pipc::rpc::ServerFireAndForget<TRequest, RpcRequestsQueueSize>::invalidatePendingRequests(pipc::session::SessionId sessionId, pipc::utils::NoLock)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Call to InvalidatePendingRequests with nullptr argument for ServerFireAndForget\* obj. 
///             - Call to InvalidatePendingRequests with correct arguments.
///
///         - boundary testing: not applicable, no superior nor inferior limits are involved.
///         - interface testing: applicable, *InvalidatePendingRequests* is a public method of ServerFireAndForget class and it is tested.
///
///     .. doxygengroup:: ServerFireAndForget_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class ServerFireAndForget_UT : public ::testing::Test
{
public:
    ServerFireAndForget_UT()
    {
        EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(42));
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
    /** @brief definition of type to be used as TRequest for the whole test. */
    typedef uint8_t Req_T;
    /** @brief mocked function for executor. */
    MockFunctionWrapper<void(const Req_T&)> mockedExecutorRetFunc;
    /** @brief Mocked requestReceivedCbk. */
    MockFunctionWrapper<void()> requestReceivedCbk;
    /** @brief Unit under Test. */
    utils::Optional<rte::App<ServerFireAndForget<Req_T>>> serverFF;
};

/// @addtogroup ServerFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to startOffer.**
///
/// **Test Steps**
///     #. Call startOffer without executor registered to server.
///     #. Check that the return code for startOffer is kNoExecutorRegistered.
///     #. Register executor to server.
///     #. Call startOffer.
///     #. Check that the return code for startOffer is kPermissionDenied.
///
/// **Expected Result**
///     #. Calling the startOffer method without a  registered server's executor, the return code is kNoExecutorRegistered.
///     #. Calling the startOffer method with a  registered server's executor, the return code is kPermissionDenied.
///
/// @endverbatim
TEST_F(ServerFireAndForget_UT, startOffer)
{
    serverFF.emplace(MyProviderId, runtime);

    // Call without executor
    EXPECT_EQ(serverFF->startOffer(), ReturnCode::kNoExecutorRegistered);

    // Call with executor
    serverFF->registerExecutor(mockedExecutorRetFunc.asCommand());
    EXPECT_EQ(serverFF->startOffer(), ReturnCode::kPermissionDenied);
}

/// @addtogroup ServerFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to processNextRequest.**
///
/// **Test Steps**
///     #. Register executor to server.
///     #. Call processNextRequest method on an empty queue.
///     #. Allocate a client for the next tests.
///     #. Call processNextRequest method on the queue containing a request.
///
/// **Expected Result**
///     #. Called processNextRequest if queue is empty and returns false.
///     #. Called try_push and returns ReturnCode::kOk.
///     #. Called processNextRequest and returns false.
///
/// @endverbatim
TEST_F(ServerFireAndForget_UT, processNextRequest)
{
    serverFF.emplace(MyProviderId, runtime);
    serverFF->registerExecutor(mockedExecutorRetFunc.asCommand());

    // Call with empty queue
    EXPECT_FALSE(serverFF->processNextRequest());

    // Allocate a client for the next tests
    EndpointId sessionId{};
    auto endpoint = serverFF->endpoint_.allocate(sessionId);
    endpoint->getNetworkLayer().init(socket);
    endpoint->getTransportLayer().init(port, 0);

    // Call with one request
    EXPECT_EQ(serverFF->pendingRequests_.try_push(RequestMsg<Req_T>{0, sessionId, 0}), ReturnCode::kOk);
    EXPECT_CALL(mockedExecutorRetFunc, Call).Times(1);
    EXPECT_FALSE(serverFF->processNextRequest());
}

/// @addtogroup ServerFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  Calls to processNextRequest, NoLock variant.**
///
/// **Test Steps**
///     #. Register executor to server.
///     #. Call the NoLock variant of the processNextRequest method on an empty queue.
///     #. Allocate a client for the next tests.
///     #. Call processNextRequest method with NoLock and one request.
///
/// **Expected Result**
///     #. Called processNextRequest with NoLock variant set and an empty queue, the return code is false.
///     #. Called try_push and returns ReturnCode::kOk.
///     #. Called processNextRequest with NoLock variant set, the return code is false.
///
/// @endverbatim
TEST_F(ServerFireAndForget_UT, processNextRequest_NoLock)
{
    serverFF.emplace(MyProviderId, runtime);
    serverFF->registerExecutor(mockedExecutorRetFunc.asCommand());

    // Call with empty queue
    EXPECT_FALSE(serverFF->processNextRequest(utils::NoLock{}));

    // Allocate a client for the next tests
    EndpointId sessionId{};
    auto endpoint = serverFF->endpoint_.allocate(sessionId);
    endpoint->getNetworkLayer().init(socket);
    endpoint->getTransportLayer().init(port, 0);

    // Call with one request
    EXPECT_EQ(serverFF->pendingRequests_.try_push(RequestMsg<Req_T>{0, sessionId, 0}), ReturnCode::kOk);
    EXPECT_CALL(mockedExecutorRetFunc, Call).Times(1);
    EXPECT_FALSE(serverFF->processNextRequest(utils::NoLock{}));
}

/// @addtogroup ServerFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  Test full scenario processNextRequest.**
///
/// **Test Steps**
///     #. Check that the server's executor is not registered.
///     #. Register the executor.
///     #. Check that the server's executor is registered.
///     #. Check that the pending request messages queue is empty.
///     #. Call processNextRequest on an empty request messages queue.
///     #. Check that the return code for processNextRequest is false.
///     #. Allocate a request and set an invalid value for its session ID.
///     #. Call ReceiveRequest.
///     #. Check that the pending request messages queue is empty.
///     #. Set a correct session id for request.
///     #. Call ReceiveRequest with an invalid socket.
///     #. Check that the pending request messages queue is empty.
///     #. Call ReceiveRequest with the correct socket.
///     #. Check that the pending request messages queue is empty, due to the fact that an incorrect state is set for the server's layer.
///     #. Set the server's layer's state to kValid.
///     #. Call ReceiveRequest.
///     #. Check that the pending request messages queue is not empty.
///     #. Call processNextRequest.
///     #. Check that the server's executor is called.
///     #. Call processNextRequest again. 
///     #. Check that the server's executor is not called.
///
/// **Expected Result**
///     #. Call processNextRequest on an empty request messages queue, the return code is false.
///     #. Call ReceiveRequest with a request for which the session ID is invalid, the pending request messages queue is empty.
///     #. Call ReceiveRequest with invalid socket, the pending request messages queue is empty.
///     #. Call ReceiveRequest with the server's layer being in incorrect state, the pending request messages queue is empty.
///     #. Call ReceiveRequest with correct request, on correct socket and server layer set to kValid: in this case, the pending request messages queue is not empty.
///     #. Call processNextRequest on a non-empty pending request messages queue, the server's executor is called.
///     #. Call processNextRequest on an empty pending request messages queue,  the server's executor is not called.
///
/// @endverbatim
TEST_F(ServerFireAndForget_UT, FullScenario_ProcessNextRequest)
{
    protocol::EndpointId idx{};
    rpc::ServerFireAndForget<Req_T>::RequestDatagram msg;

    serverFF.emplace(MyProviderId, runtime);
    // testing executor registration and startOffer()
    EXPECT_EQ(serverFF->startOffer(), ReturnCode::kNoExecutorRegistered);
    serverFF->registerExecutor(mockedExecutorRetFunc.asCommand());
    EXPECT_NE(serverFF->startOffer(), ReturnCode::kNoExecutorRegistered);
    // calling ProcessNextRequest while no requests are pending
    EXPECT_TRUE(serverFF->pendingRequests_.empty());
    EXPECT_FALSE(serverFF->processNextRequest());
    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverFF->endpoint_.allocate(idx);
    ptpEndpoint->getNetworkLayer().init(socket);
    ptpEndpoint->getTransportLayer().init(port);
    // wrong session id, no client Endpoint will be found, no request will be registered
    msg.payload().sessionId = static_cast<session::SessionId>(idx + 1u);
    serverFF->ReceiveRequest(*serverFF, socket, msg);
    EXPECT_TRUE(serverFF->pendingRequests_.empty());
    // correct session id, passing not matching socket, no request will be registered
    msg.payload().sessionId = idx;
    network::Socket otherSocket;
    serverFF->ReceiveRequest(*serverFF, otherSocket, msg);
    EXPECT_TRUE(serverFF->pendingRequests_.empty());
    // correct session id, matching socket, but layer state is invalid, no request will be registered
    serverFF->ReceiveRequest(*serverFF, socket, msg);
    EXPECT_TRUE(serverFF->pendingRequests_.empty());
    // correct session id, matching socket, layer state is valid, request will be registered
    // No ReqRcvdCbk is registered
    serverFF->getSessionLayer().state_ = protocol::LayerState::kValid;
    serverFF->ReceiveRequest(*serverFF, socket, msg);
    EXPECT_FALSE(serverFF->pendingRequests_.empty());
    // processNextRequest , executor shall be called
    EXPECT_CALL(mockedExecutorRetFunc, Call).Times(1);
    serverFF->processNextRequest();
    // as there was only one request registered, calling processNextRequest() again will not call executor
    serverFF->processNextRequest();
}

/// @addtogroup ServerFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test full scenario processNextCmd with RequestData.**
///
/// **Test Steps**
///     #. Check that the server's executor is not registered.
///     #. Register the executor.
///     #. Check that the server's executor is registered.
///     #. Allocate a request with a correct session id.
///     #. Register requestReceivedCbk.
///     #. Call ReceiveRequest with the correct socket and server's layer's state set to kValid.
///     #. Check that the requestReceivedCbk is called.
///     #. Check that the pending request messages queue is not empty.
///     #. Call processNextRequest.
///     #. Check that the return code for processNextRequest is false.
///     #. Check that the server's executor is called.
///
/// **Expected Result**
///     #. Call ReceiveRequest with a correct request, with the correct socket and server's layer's state set to kValid, the pending request messages queue is not empty.
///     #. The requestReceivedCbk is called when ReceiveRequest is executed, if requestReceivedCbk is registered.
///     #. Call processNextRequest, return code is false.
///     #. The server's executor is called.
///
/// @endverbatim
TEST_F(ServerFireAndForget_UT, FullScenario_ProcessNextCmd_withRequestData)
{
    protocol::EndpointId idx{};
    rpc::ServerFireAndForget<Req_T>::RequestDatagram msg;

    serverFF.emplace(MyProviderId, runtime);
    // testing Executor registration and startOffer()
    serverFF->registerExecutor(mockedExecutorRetFunc.asCommand());
    EXPECT_NE(serverFF->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverFF->endpoint_.allocate(idx);
    ptpEndpoint->getNetworkLayer().init(socket);
    ptpEndpoint->getTransportLayer().init(port);
    // correct session id, matching socket, layer state is valid, request will be registered
    // ReqRcvdCbk is registered
    msg.payload().sessionId            = idx;
    serverFF->getSessionLayer().state_ = protocol::LayerState::kValid;
    EXPECT_EQ(serverFF->registerRequestReceivedCbk(requestReceivedCbk.asCommand()), ReturnCode::kOk);
    EXPECT_CALL(requestReceivedCbk, Call).Times(1);
    serverFF->ReceiveRequest(*serverFF, socket, msg);
    EXPECT_FALSE(serverFF->pendingRequests_.empty());
    EXPECT_CALL(mockedExecutorRetFunc, Call).Times(1);
    EXPECT_FALSE(serverFF->processNextRequest());
}

/// @addtogroup ServerFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test requestReceivedCbk.**
///
/// **Test Steps**
///     #. Register the executor.
///     #. Check that executor is registered.
///     #. Check that the pending request messages queue is empty.
///     #. Call processNextRequest, check that the return code is false.
///     #. Allocate a request.
///     #. Call ReceiveRequest with a correct request, with the correct socket and server's layer's state set to kValid.
///     #. Check that the pending request messages queue is not empty.
///     #. Call ReceiveRequest again.
///     #. Call processNextRequest, return code is true.
///     #. Call processNextRequest again, return code is false because there's no more queued requests.
///     #. Expected that the registered executor is called twice.
///
/// **Expected Result**
///     #. Call ReceiveRequest twice, with a correct requests, with the correct socket and server's layer's state set to kValid, the pending request messages queue is not empty.
///     #. Call processNextRequest twice, only first call return true.
///     #. The  registered server's executor is called twice.
///
/// @endverbatim
TEST_F(ServerFireAndForget_UT, FullScenario_ProcessNextCmd_voidRequestData)
{
    protocol::EndpointId idx{};
    rpc::ServerFireAndForget<void>::RequestDatagram msg;
    utils::Optional<rte::App<ServerFireAndForget<void>>> serverFFNoReqData;
    /** @brief mocked function for executor. */
    MockFunctionWrapper<void(void)> mockedExecutorVoidRequest;

    serverFFNoReqData.emplace(MyProviderId, runtime);
    // testing Executor registration and startOffer()
    serverFFNoReqData->registerExecutor(mockedExecutorVoidRequest.asCommand());
    EXPECT_NE(serverFFNoReqData->startOffer(), ReturnCode::kNoExecutorRegistered);

    // calling ProcessNextRequest while no requests are pending
    EXPECT_TRUE(serverFFNoReqData->pendingRequests_.empty());
    EXPECT_FALSE(serverFFNoReqData->processNextRequest());

    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverFFNoReqData->endpoint_.allocate(idx);
    ptpEndpoint->getNetworkLayer().init(socket);
    ptpEndpoint->getTransportLayer().init(port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg.payload().sessionId                     = idx;
    serverFFNoReqData->getSessionLayer().state_ = protocol::LayerState::kValid;
    serverFFNoReqData->ReceiveRequest(*serverFFNoReqData, socket, msg);
    EXPECT_FALSE(serverFFNoReqData->pendingRequests_.empty());
    // receive and queue another request
    serverFFNoReqData->ReceiveRequest(*serverFFNoReqData, socket, msg);
    // Expecting registered executor to be called in processNextRequest()
    EXPECT_CALL(mockedExecutorVoidRequest, Call).Times(2);
    // Expecting "true" return from processNextRequest() - as there's still another queued request
    EXPECT_TRUE(serverFFNoReqData->processNextRequest());
    // Expecting "false" return from processNextRequest() - as there's no more queued requests
    EXPECT_FALSE(serverFFNoReqData->processNextRequest());
}

/// @addtogroup ServerFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  Testing the ServerBase registerRequestReceivedCbk.**
///
/// **Test Steps**
///     #. Register the requestReceivedCbk, return code is kOk.
///     #. Register requestReceivedCbk again, return code is kCallbackAlreadyRegistered.
///
/// **Expected Result**
///     #. Expect that if the requestReceivedCbk is already registered, then the return code for the registerRequestReceivedCbk is kCallbackAlreadyRegistered.
///
/// @endverbatim
TEST_F(ServerFireAndForget_UT, registerRequestReceivedCbk)
{
    serverFF.emplace(MyProviderId, runtime);
    EXPECT_EQ(serverFF->registerRequestReceivedCbk(requestReceivedCbk.asCommand()), ReturnCode::kOk);
    EXPECT_EQ(serverFF->registerRequestReceivedCbk(requestReceivedCbk.asCommand()),
              ReturnCode::kCallbackAlreadyRegistered);
}

/// @addtogroup ServerFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Testing the Server registerExecutor().**
///
/// **Test Steps**
///     #. Register executor, return code is kOk.
///     #. Register executor again, return code is kExecutorAlreadyRegistered.
///
/// **Expected Result**
///     #. Expect that if the server's executor is already registered, then the return code for registerExecutor is kExecutorAlreadyRegistered.
///
/// @endverbatim
TEST_F(ServerFireAndForget_UT, registerExecutor)
{
    serverFF.emplace(MyProviderId, runtime);
    EXPECT_EQ(serverFF->registerExecutor(mockedExecutorRetFunc.asCommand()), ReturnCode::kOk);
    EXPECT_EQ(serverFF->registerExecutor(mockedExecutorRetFunc.asCommand()), ReturnCode::kExecutorAlreadyRegistered);
}

/// @addtogroup ServerFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: testing invalidating disconnected clients.**
///
/// **Test Steps**
///     #. Register the executor.
///     #. Call startOffer in order to check that the server's executor is registered.
///     #. Allocate a request.
///     #. Call ReceiveRequest with a correct request, with the correct socket and server's layer's state set to kValid.
///     #. Allocate the second request.
///     #. Call ReceiveRequest with a second correct request, with the correct socket and server's layer's state set to kValid.
///     #. Check that the pending request messages queue is not empty.
///     #. Call InvalidatePendingRequests with invalid arguments.
///     #. Call InvalidatePendingRequests for the first client's pending requests.
///     #. Check that the pending request messages queue is not empty.
///     #. Call InvalidatePendingRequests for the second client's pending requests.
///     #. Check that the pending request messages queue is empty.
///
/// **Expected Result**
///     #. Expect that the InvalidatePendingRequests to invalidate the client requests correctly.
///
/// @endverbatim
TEST_F(ServerFireAndForget_UT, invalidateDisconnectedClientsRequests)
{
    protocol::EndpointId idx{};
    rpc::ServerFireAndForget<Req_T>::RequestDatagram msg;

    serverFF.emplace(MyProviderId, runtime);

    // registration and startOffer()
    serverFF->registerExecutor(mockedExecutorRetFunc.asCommand());
    EXPECT_NE(serverFF->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest one
    PtpEndpoint* ptpEndpoint = serverFF->endpoint_.allocate(idx);
    ptpEndpoint->getNetworkLayer().init(socket);
    ptpEndpoint->getTransportLayer().init(port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg.payload().sessionId            = idx;
    serverFF->getSessionLayer().state_ = protocol::LayerState::kValid;
    serverFF->ReceiveRequest(*serverFF, socket, msg);
    EXPECT_FALSE(serverFF->pendingRequests_.empty());

    // allocate and ReceiveRequest two
    protocol::EndpointId idx_2{};
    rpc::ServerFireAndForget<Req_T>::RequestDatagram msg_2;
    PtpEndpoint* ptpEndpoint_2 = serverFF->endpoint_.allocate(idx_2);
    ptpEndpoint_2->getNetworkLayer().init(socket);
    ptpEndpoint_2->getTransportLayer().init(port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg_2.payload().sessionId          = idx_2;
    serverFF->getSessionLayer().state_ = protocol::LayerState::kValid;
    serverFF->ReceiveRequest(*serverFF, socket, msg_2);
    EXPECT_FALSE(serverFF->pendingRequests_.empty());

    // invalidate one disconnected client's pending Requests
    serverFF->InvalidatePendingRequests(*serverFF, msg.payload().sessionId);
    EXPECT_FALSE(serverFF->pendingRequests_.empty());
    // invalidate second disconnected client's pending Requests
    serverFF->InvalidatePendingRequests(*serverFF, msg_2.payload().sessionId);
    EXPECT_TRUE(serverFF->pendingRequests_.empty());
}

/// @addtogroup ServerFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Testing full queue dropping requests.**
///
/// **Test Steps**
///     #. Create a server with a queue size of two pending requests.
///     #. Mock the server's executor.
///     #. Mock the callback and check how many times it's called.
///     #. Register the executor.
///     #. Call startOffer in order to check that the server's executor is registered.
///     #. Allocate a request.
///     #. Call ReceiveRequest three times with the correct request, with the correct socket, and with the server's layer's state set to kValid.
///     #. Check that the requestReceivedCbk is called 2 times.
///     #. Call processNextRequest, the return code is true.
///     #. Call processNextRequest two more times, check that the return code is false because there are no more pending requests.
///     #. Check that the pending request messages queue is empty.
///
/// **Expected Result**
///     #. Expect that the server's queue of pending requests is managed properly and that the server cannot receive more requests than the size of the queue's pending requests.
///
/// @endverbatim
TEST_F(ServerFireAndForget_UT, QueueFull_DropRequest)
{
    protocol::EndpointId idx{};
    rpc::ServerFireAndForget<void>::RequestDatagram msg;
    // create a server with a queue size of two pending requests
    utils::Optional<rte::App<ServerFireAndForget<void, 2u>>> serverFFSmallQueue;

    /** @brief mocked function for executor. */
    MockFunctionWrapper<void(void)> mockedExecutorVoidRequest;

    serverFFSmallQueue.emplace(MyProviderId, runtime);

    // Registering a mocked callback to expect how many times it is called
    EXPECT_EQ(serverFFSmallQueue->registerRequestReceivedCbk(requestReceivedCbk.asCommand()), ReturnCode::kOk);
    // testing Executor registration and startOffer()
    serverFFSmallQueue->registerExecutor(mockedExecutorVoidRequest.asCommand());
    EXPECT_NE(serverFFSmallQueue->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverFFSmallQueue->endpoint_.allocate(idx);
    ptpEndpoint->getNetworkLayer().init(socket);
    ptpEndpoint->getTransportLayer().init(port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg.payload().sessionId                      = idx;
    serverFFSmallQueue->getSessionLayer().state_ = protocol::LayerState::kValid;

    // expect only two calls to the registered ReqRcvdCbk (third request is supposed to be dropped)
    EXPECT_CALL(requestReceivedCbk, Call).Times(2);
    // Expecting that sendDatagram will not be called (FireAndForget: no reply)
    EXPECT_CALL(socket, trySend_).Times(0);
    // receive two requests
    serverFFSmallQueue->ReceiveRequest(*serverFFSmallQueue, socket, msg);
    serverFFSmallQueue->ReceiveRequest(*serverFFSmallQueue, socket, msg);
    // receive a third request (without processing previous requests)
    serverFFSmallQueue->ReceiveRequest(*serverFFSmallQueue, socket, msg);

    // Expecting that executor will be called only 2 times
    EXPECT_CALL(mockedExecutorVoidRequest, Call).Times(2);
    // process first request
    EXPECT_TRUE(serverFFSmallQueue->processNextRequest());
    // process second request (return false represents no more pending requests)
    EXPECT_FALSE(serverFFSmallQueue->processNextRequest());
    EXPECT_TRUE(serverFFSmallQueue->pendingRequests_.empty());
    // call processNextRequest() again to ensure no more calls to executor will be done (only 2 times call)
    EXPECT_FALSE(serverFFSmallQueue->processNextRequest());
}

/// @addtogroup ServerFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls sequences to check the counters.**
///
/// **Test Steps**
///     #. Create a server with a queue size of *PIPC_MAX_PENDING_REQUESTS* pending requests.
///     #. Mock the server's executor.
///     #. Mock the callback and check how many times it's called.
///     #. Call startOffer in order to check that the server's executor is registered.
///     #. Allocate a request.
///     #. Check that the server has *validRequestCnt_* equal to 0 (the counter for all the method calls is 0).
///     #. Check that the server has *invalidRequestCnt_* equal to 0 (counter for the invalid method call requests in the method queue is 0).
///     #. Call ReceiveRequest with the correct request, with the correct socket, and with the server's layer's state set to kValid.
///     #. Check that the requestReceivedCbk is called.
///     #. Check that the server has *validRequestCnt_* equal to 1 (the counter for all the method calls is 1).
///     #. Check that the server has *invalidRequestCnt_* equal to 0 (counter for the invalid method call requests in the method queue is 0).
///     #. Call processNextRequest, the return code is false.
///     #. Expect that the server's executor is called.
///     #. Check that the server has *validRequestCnt_* equal to 0 (the counter for all the method calls is 0).
///     #. Check that the server has *invalidRequestCnt_* equal to 0 (counter for the invalid method call requests in the method queue is 0).
///     #. Receive the maximum number of requests (*PIPC_MAX_PENDING_REQUESTS*).
///     #. Expect that the requestReceivedCbk is called *PIPC_MAX_PENDING_REQUESTS* times.
///     #. Check that the server has *validRequestCnt_* equal to *PIPC_MAX_PENDING_REQUESTS* (the counter for all the method calls is 64).
///     #. Check that the server has *invalidRequestCnt_* equal to 0 (counter for the invalid method call requests in the method queue is 0).
///     #. Call invalidatePendingRequests, invalidate the client's pending request.
///     #. Check that the server has *validRequestCnt_* equal to 0 (the counter for all the method calls is 0).
///     #. Check that the server has *invalidRequestCnt_* equal to *PIPC_MAX_PENDING_REQUESTS* (counter for the invalid method call requests in the method queue is 64).
///     #. Check that the pending request messages queue is not empty.
///     #. Try to receive one more request: this will fail because of *invalidRequestCnt_* + *validRequestCnt_* = *PIPC_MAX_PENDING_RPC_REQUESTS*
///     #. Call processNextRequest, the return code is false.
///     #. Check that the server has *validRequestCnt_* equal to 0 (the counter for all the method calls is 0).
///     #. Check that the server has *invalidRequestCnt_* equal to *PIPC_MAX_PENDING_REQUESTS* (counter for the invalid method call requests in the method queue is 64).
///     
/// **Expected Result**
///     #. Expect that the *validRequestCnt_* and *invalidRequestCnt_* to increment and decrement correctly according to the above scenarios.
///
/// @endverbatim
TEST_F(ServerFireAndForget_UT, checkCounters)
{
    protocol::EndpointId idx{};
    rpc::ServerFireAndForget<void>::RequestDatagram msg;

    utils::Optional<rte::App<ServerFireAndForget<void, 64u>>> serverFFCnt;
    MockFunctionWrapper<void(void)> mockedExecutorVoidRequest;
    serverFFCnt->registerExecutor(mockedExecutorVoidRequest.asCommand());
    serverFFCnt.emplace(MyProviderId, runtime);
    EXPECT_EQ(serverFFCnt->registerRequestReceivedCbk(requestReceivedCbk.asCommand()), ReturnCode::kOk);
    serverFFCnt->registerExecutor(mockedExecutorVoidRequest.asCommand());

    EXPECT_NE(serverFFCnt->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverFFCnt->endpoint_.allocate(idx);
    ptpEndpoint->getNetworkLayer().init(socket);
    ptpEndpoint->getTransportLayer().init(port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg.payload().sessionId               = idx;
    serverFFCnt->getSessionLayer().state_ = protocol::LayerState::kValid;

    // Receive sequence
    {
        EXPECT_EQ(serverFFCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverFFCnt->invalidRequestCnt_, 0U);
        EXPECT_CALL(requestReceivedCbk, Call);
        serverFFCnt->ReceiveRequest(*serverFFCnt, socket, msg);
        EXPECT_EQ(serverFFCnt->validRequestCnt_, 1U);
        EXPECT_EQ(serverFFCnt->invalidRequestCnt_, 0U);
        EXPECT_CALL(mockedExecutorVoidRequest, Call);
        EXPECT_FALSE(serverFFCnt->processNextRequest());
        EXPECT_EQ(serverFFCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverFFCnt->invalidRequestCnt_, 0U);
    }

    // Receive overflow and disconnection
    {
        EXPECT_CALL(requestReceivedCbk, Call).Times(64);
        for (auto i = 0U; i <= PIPC_MAX_PENDING_RPC_REQUESTS; i++)
        {
            serverFFCnt->ReceiveRequest(*serverFFCnt, socket, msg);
        }
        EXPECT_EQ(serverFFCnt->validRequestCnt_, 64U);
        EXPECT_EQ(serverFFCnt->invalidRequestCnt_, 0U);
        serverFFCnt->ReceiveRequest(*serverFFCnt, socket, msg);

        // Client disconnection
        serverFFCnt->invalidatePendingRequests(msg.payload().sessionId, utils::NoLock{});
        EXPECT_EQ(serverFFCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverFFCnt->invalidRequestCnt_, 64U);
        EXPECT_TRUE(serverFFCnt->pendingRequests_.empty());

        // Try to do a receiveRequest, but fail because of invalidRequestCnt_+ validRequestCnt_ == PIPC_MAX_PENDING_RPC_REQUESTS
        serverFFCnt->ReceiveRequest(*serverFFCnt, socket, msg);

        // Method queue hitting an empty local queue.
        EXPECT_FALSE(serverFFCnt->processNextRequest());
        EXPECT_EQ(serverFFCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverFFCnt->invalidRequestCnt_, 63U);
    }
}
/// @addtogroup ServerFireAndForget_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls sequences to check the counters with NoLock variant.**
///
/// **Test Steps**
///     #. Create a server with a queue size of 64 pending requests.
///     #. Mock the server's executor.
///     #. Mock the callback and check how many times it's called.
///     #. Call startOffer in order to check that the server's executor is registered.
///     #. Allocate a request.
///     #. Check that the server has *validRequestCnt_* equal to 0 (the counter for all the method calls is 0).
///     #. Check that the server has *invalidRequestCnt_* equal to 0 (counter for the invalid method call requests in the method queue is 0).
///     #. Call ReceiveRequest with the correct request, with the correct socket,  and with the server's layer's state set to kValid.
///     #. Check that the requestReceivedCbk is called.
///     #. Check that the server has *validRequestCnt_* equal to 1 (the counter for all the method calls is 1).
///     #. Check that the server has *invalidRequestCnt_* equal to 0 (counter for the invalid method call requests in the method queue is 0).
///     #. Call the NoLock variant of the processNextRequest method, the return code is false.
///     #. Expect that the server's executor is called.
///     #. Check that the server has *validRequestCnt_* equal to 0 (the counter for all the method calls is 0).
///     #. Check that the server has *invalidRequestCnt_* equal to 0 (counter for the invalid method call requests in the method queue is 0).
///     #. Receive the maximum number of requests (*PIPC_MAX_PENDING_REQUESTS*).
///     #. Expect that the requestReceivedCbk is called 64 times.
///     #. Check that the server has *validRequestCnt_* equal to 64 (the counter for all the method calls is 64).
///     #. Check that the server has *invalidRequestCnt_* equal to 0 (counter for the invalid method call requests in the method queue is 0).
///     #. Call invalidatePendingRequests with NoLock variant, disconnect client's pending request.
///     #. Check that the server has *validRequestCnt_* equal to 0 (the counter for all the method calls is 0).
///     #. Check that the server has *invalidRequestCnt_* equal to 64 (counter for the invalid method call requests in the method queue is 64).
///     #. Check that the pending request messages queue is not empty.
///     #. Try to receive one more request: this will fail because of *invalidRequestCnt_* + *validRequestCnt_* = *PIPC_MAX_PENDING_RPC_REQUESTS*
///     #. Call processNextRequest  with NoLock variant, the return code is false.
///     #. Check that the server has *validRequestCnt_* equal to 0 (the counter for all the method calls is 0).
///     #. Check that the server has *invalidRequestCnt_* equal to 64 (counter for the invalid method call requests in the method queue is 64).
///     
/// **Expected Result**
///     #. Expected that the *validRequestCnt_* and *invalidRequestCnt_*, with NoLock variant, to increment and decrement correctly according to the above scenarios.
///
/// @endverbatim
TEST_F(ServerFireAndForget_UT, checkCounters_NoLock)
{
    protocol::EndpointId idx{};
    rpc::ServerFireAndForget<void>::RequestDatagram msg;

    utils::Optional<rte::App<ServerFireAndForget<void, 64u>>> serverFFCnt;
    MockFunctionWrapper<void(void)> mockedExecutorVoidRequest;
    serverFFCnt->registerExecutor(mockedExecutorVoidRequest.asCommand());
    serverFFCnt.emplace(MyProviderId, runtime);
    EXPECT_EQ(serverFFCnt->registerRequestReceivedCbk(requestReceivedCbk.asCommand()), ReturnCode::kOk);
    serverFFCnt->registerExecutor(mockedExecutorVoidRequest.asCommand());

    EXPECT_NE(serverFFCnt->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverFFCnt->endpoint_.allocate(idx);
    ptpEndpoint->getNetworkLayer().init(socket);
    ptpEndpoint->getTransportLayer().init(port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg.payload().sessionId               = idx;
    serverFFCnt->getSessionLayer().state_ = protocol::LayerState::kValid;

    // Receive sequence
    {
        EXPECT_EQ(serverFFCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverFFCnt->invalidRequestCnt_, 0U);
        EXPECT_CALL(requestReceivedCbk, Call);
        serverFFCnt->ReceiveRequest(*serverFFCnt, socket, msg);
        EXPECT_EQ(serverFFCnt->validRequestCnt_, 1U);
        EXPECT_EQ(serverFFCnt->invalidRequestCnt_, 0U);
        EXPECT_CALL(mockedExecutorVoidRequest, Call);
        EXPECT_FALSE(serverFFCnt->processNextRequest(utils::NoLock{}));
        EXPECT_EQ(serverFFCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverFFCnt->invalidRequestCnt_, 0U);
    }

    // Receive overflow and disconnection
    {
        EXPECT_CALL(requestReceivedCbk, Call).Times(64);
        for (auto i = 0U; i <= PIPC_MAX_PENDING_RPC_REQUESTS; i++)
        {
            serverFFCnt->ReceiveRequest(*serverFFCnt, socket, msg);
        }
        EXPECT_EQ(serverFFCnt->validRequestCnt_, 64U);
        EXPECT_EQ(serverFFCnt->invalidRequestCnt_, 0U);
        serverFFCnt->ReceiveRequest(*serverFFCnt, socket, msg);

        // Client disconnection
        serverFFCnt->invalidatePendingRequests(msg.payload().sessionId, utils::NoLock{});
        EXPECT_EQ(serverFFCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverFFCnt->invalidRequestCnt_, 64U);
        EXPECT_TRUE(serverFFCnt->pendingRequests_.empty());

        // Try to do a receiveRequest, but fail because of invalidRequestCnt_+ validRequestCnt_ == PIPC_MAX_PENDING_RPC_REQUESTS
        serverFFCnt->ReceiveRequest(*serverFFCnt, socket, msg);

        // Method queue hitting an empty local queue.
        EXPECT_FALSE(serverFFCnt->processNextRequest(utils::NoLock{}));
        EXPECT_EQ(serverFFCnt->validRequestCnt_, 0U);
        EXPECT_EQ(serverFFCnt->invalidRequestCnt_, 63U);
    }
}
} // namespace rpc_ut
} // namespace test
