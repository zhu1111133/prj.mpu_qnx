/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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

/** @test Calls to startOffer. */
TEST_F(Server_UT, startOffer)
{
    server.emplace(MyProviderId, runtime);

    // Call without executor
    EXPECT_EQ(server->startOffer(), ReturnCode::kNoExecutorRegistered);

    // Call with executor
    server->registerExecutor(mockedExecutorRetFunc.AsStdFunction());
    EXPECT_EQ(server->startOffer(), ReturnCode::kPermissionDenied);
}

/** @test Calls to processNextRequest. */
TEST_F(Server_UT, processNextRequest)
{
    server.emplace(MyProviderId, runtime);
    server->registerExecutor(mockedExecutorRetFunc.AsStdFunction());

    // Call with empty queue
    EXPECT_FALSE(server->processNextRequest());

    // Allocate a client for the next tests
    EndpointId sessionId;
    server->endpoint_.allocate(sessionId)->init(socket, port);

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

/** @test Calls to processNextRequest, NoLock variant. */
TEST_F(Server_UT, processNextRequest_NoLock)
{
    server.emplace(MyProviderId, runtime);
    server->registerExecutor(mockedExecutorRetFunc.AsStdFunction());

    // Call with empty queue
    EXPECT_FALSE(server->processNextRequest(utils::NoLock{}));

    // Allocate a client for the next tests
    EndpointId sessionId;
    server->endpoint_.allocate(sessionId)->init(socket, port);

    // Call with one request
    EXPECT_EQ(server->pendingRequests_.try_push(RequestMsg<Req_T>{0, sessionId, 0}), ReturnCode::kOk);
    EXPECT_CALL(mockedExecutorRetFunc, Call).Times(1);
    EXPECT_CALL(socket, trySend_).Times(1);
    EXPECT_FALSE(server->processNextRequest(utils::NoLock{}));
}

/** @test Calls to ReceiveRequest. */
TEST_F(Server_UT, ReceiveRequest)
{
    server.emplace(MyProviderId, runtime);
    EndpointId sessionId;
    server->endpoint_.allocate(sessionId)->init(socket, port);

    rpc::Server<Reply_T, Req_T>::RequestDatagram msg;

    // Not offering
    {
        server->ReceiveRequest(*server, socket, &msg);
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

/** @brief testing the ServerBase registerRequestReceivedCbk() */
TEST_F(Server_UT, registerRequestReceivedCbk)
{
    server.emplace(MyProviderId, runtime);
    EXPECT_EQ(server->registerRequestReceivedCbk(requestReceivedCbk.AsStdFunction()), ReturnCode::kOk);
    EXPECT_EQ(server->registerRequestReceivedCbk(requestReceivedCbk.AsStdFunction()),
              ReturnCode::kCallbackAlreadyRegistered);
}

/** @brief testing the Server registerExecutor() */
TEST_F(Server_UT, registerExecutor)
{
    server.emplace(MyProviderId, runtime);
    EXPECT_EQ(server->registerExecutor(mockedExecutorRetFunc.AsStdFunction()), ReturnCode::kOk);
    EXPECT_EQ(server->registerExecutor(mockedExecutorRetFunc.AsStdFunction()), ReturnCode::kExecutorAlreadyRegistered);
}

/** @brief testing invalidating disconnected clients */
TEST_F(Server_UT, invalidateDisconnectedClientsRequests)
{
    protocol::EndpointId idx_1;
    rpc::Server<Reply_T, Req_T>::RequestDatagram msg_1;

    server.emplace(MyProviderId, runtime);

    // registration and startOffer()
    server->registerExecutor(mockedExecutorRetFunc.AsStdFunction());
    EXPECT_NE(server->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest one
    PtpEndpoint* ptpEndpoint_1 = server->endpoint_.allocate(idx_1);
    ptpEndpoint_1->init(socket, port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg_1.payload().sessionId        = idx_1;
    server->getSessionLayer().state_ = protocol::LayerState::kValid;
    server->ReceiveRequest(*server, socket, &msg_1);
    EXPECT_FALSE(server->pendingRequests_.empty());

    // allocate and ReceiveRequest two
    protocol::EndpointId idx_2;
    rpc::Server<Reply_T, Req_T>::RequestDatagram msg_2;
    PtpEndpoint* ptpEndpoint_2 = server->endpoint_.allocate(idx_2);
    ptpEndpoint_2->init(socket, port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg_2.payload().sessionId        = idx_2;
    server->getSessionLayer().state_ = protocol::LayerState::kValid;
    server->ReceiveRequest(*server, socket, &msg_2);
    EXPECT_FALSE(server->pendingRequests_.empty());

    // call process notification with state change kValid (should do nothing)
    server->getAppLayer().onNotification<protocol::LayerType::kApp>(server->endpoint_,
                                                                    protocol::LayerStateChange::kValid,
                                                                    *ptpEndpoint_1);

    // invalidate one disconnected client's pending Requests
    server->getAppLayer().onNotification<protocol::LayerType::kApp>(server->endpoint_,
                                                                    protocol::LayerStateChange::kInvalid,
                                                                    *ptpEndpoint_1);
    // remaining one request
    EXPECT_FALSE(server->pendingRequests_.empty());
    // invalidate second disconnected client's pending Requests
    server->getAppLayer().onNotification<protocol::LayerType::kApp>(server->endpoint_,
                                                                    protocol::LayerStateChange::kInvalid,
                                                                    *ptpEndpoint_2);
    // there should be no more pending requests
    EXPECT_TRUE(server->pendingRequests_.empty());
}

/** @brief testing full queue dropping requests */
TEST_F(Server_UT, QueueFull_DropRequest)
{
    protocol::EndpointId idx;
    rpc::Server<Reply_T, void>::RequestDatagram msg;
    // create a server with a queue size of two pending requests
    utils::Optional<rte::App<Server<Reply_T, void, 2u>>> serverSmallQueue;

    /** @brief mocked function for Executor. */
    MockFunctionWrapper<void(Reply_T&)> mockedExecutorVoidRequest;

    serverSmallQueue.emplace(MyProviderId, runtime);

    // Registering a mocked callback to expect how many times it is called
    EXPECT_EQ(serverSmallQueue->registerRequestReceivedCbk(requestReceivedCbk.AsStdFunction()), ReturnCode::kOk);
    // testing Executor registration and startOffer()
    serverSmallQueue->registerExecutor(mockedExecutorVoidRequest.AsStdFunction());
    EXPECT_NE(serverSmallQueue->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverSmallQueue->endpoint_.allocate(idx);
    ptpEndpoint->init(socket, port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg.payload().sessionId                    = idx;
    serverSmallQueue->getSessionLayer().state_ = protocol::LayerState::kValid;

    // expect only two calls to the registered ReqRcvdCbk (third request is supposed to be dropped)
    EXPECT_CALL(requestReceivedCbk, Call).Times(2);
    // Expecting that sendDatagram will be called 3 times (even for the dropped request)
    EXPECT_CALL(socket, trySend_).Times(3);
    // receive two requests
    serverSmallQueue->ReceiveRequest(*serverSmallQueue, socket, &msg);
    serverSmallQueue->ReceiveRequest(*serverSmallQueue, socket, &msg);
    // receive a third request (without processing previous requests)
    serverSmallQueue->ReceiveRequest(*serverSmallQueue, socket, &msg);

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

/** @test Internal execute function for executor forwarding. */
TEST_F(Server_UT, execute_NonVoidReply_NonVoidRequest)
{
    using TestServer = rte::App<Server<Reply_T, Req_T>>;
    MockFunctionWrapper<void(Reply_T&, const Req_T&)> executor;
    TestServer server{MyProviderId, runtime};
    EXPECT_EQ(server.registerExecutor(executor.AsStdFunction()), ReturnCode::kOk);

    TestServer::RpcRequest request;
    TestServer::RpcReply reply;
    EXPECT_CALL(executor, Call);
    server.execute(request, reply);
}

/** @test Internal execute function for executor forwarding. */
TEST_F(Server_UT, execute_NonVoidReply_VoidRequest)
{
    using TestServer = rte::App<Server<Reply_T, void>>;
    MockFunctionWrapper<void(Reply_T&)> executor;
    TestServer server{MyProviderId, runtime};
    EXPECT_EQ(server.registerExecutor(executor.AsStdFunction()), ReturnCode::kOk);

    TestServer::RpcRequest request;
    TestServer::RpcReply reply;
    EXPECT_CALL(executor, Call);
    server.execute(request, reply);
}

/** @test Internal execute function for executor forwarding. */
TEST_F(Server_UT, execute_VoidReply_NonVoidRequest)
{
    using TestServer = rte::App<Server<void, Req_T>>;
    MockFunctionWrapper<void(const Req_T&)> executor;
    TestServer server{MyProviderId, runtime};
    EXPECT_EQ(server.registerExecutor(executor.AsStdFunction()), ReturnCode::kOk);

    TestServer::RpcRequest request;
    TestServer::RpcReply reply;
    EXPECT_CALL(executor, Call);
    server.execute(request, reply);
}

/** @test Internal execute function for executor forwarding. */
TEST_F(Server_UT, execute_VoidReply_VoidRequest)
{
    using TestServer = rte::App<Server<void, void>>;
    MockFunctionWrapper<void()> executor;
    TestServer server{MyProviderId, runtime};
    EXPECT_EQ(server.registerExecutor(executor.AsStdFunction()), ReturnCode::kOk);

    TestServer::RpcRequest request;
    TestServer::RpcReply reply;
    EXPECT_CALL(executor, Call);
    server.execute(request, reply);
}

} // namespace rpc_ut
} // namespace test
