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
    /** @brief mocked function for Executor. */
    MockFunctionWrapper<void(const Req_T&)> mockedExecutorRetFunc;
    /** @brief Mocked requestReceivedCbk. */
    MockFunctionWrapper<void()> requestReceivedCbk;
    /** @brief Unit under Test. */
    utils::Optional<rte::App<ServerFireAndForget<Req_T>>> serverFF;
};

/** @test Calls to startOffer. */
TEST_F(ServerFireAndForget_UT, startOffer)
{
    serverFF.emplace(MyProviderId, runtime);

    // Call without executor
    EXPECT_EQ(serverFF->startOffer(), ReturnCode::kNoExecutorRegistered);

    // Call with executor
    serverFF->registerExecutor(mockedExecutorRetFunc.AsStdFunction());
    EXPECT_EQ(serverFF->startOffer(), ReturnCode::kPermissionDenied);
}

/** @test Calls to processNextRequest. */
TEST_F(ServerFireAndForget_UT, processNextRequest)
{
    serverFF.emplace(MyProviderId, runtime);
    serverFF->registerExecutor(mockedExecutorRetFunc.AsStdFunction());

    // Call with empty queue
    EXPECT_FALSE(serverFF->processNextRequest());

    // Allocate a client for the next tests
    EndpointId sessionId;
    serverFF->endpoint_.allocate(sessionId)->init(socket, port);

    // Call with one request
    EXPECT_EQ(serverFF->pendingRequests_.try_push(RequestMsg<Req_T>{0, sessionId, 0}), ReturnCode::kOk);
    EXPECT_CALL(mockedExecutorRetFunc, Call).Times(1);
    EXPECT_FALSE(serverFF->processNextRequest());
}

/** @test Calls to processNextRequest, NoLock variant. */
TEST_F(ServerFireAndForget_UT, processNextRequest_NoLock)
{
    serverFF.emplace(MyProviderId, runtime);
    serverFF->registerExecutor(mockedExecutorRetFunc.AsStdFunction());

    // Call with empty queue
    EXPECT_FALSE(serverFF->processNextRequest(utils::NoLock{}));

    // Allocate a client for the next tests
    EndpointId sessionId;
    serverFF->endpoint_.allocate(sessionId)->init(socket, port);

    // Call with one request
    EXPECT_EQ(serverFF->pendingRequests_.try_push(RequestMsg<Req_T>{0, sessionId, 0}), ReturnCode::kOk);
    EXPECT_CALL(mockedExecutorRetFunc, Call).Times(1);
    EXPECT_FALSE(serverFF->processNextRequest(utils::NoLock{}));
}

TEST_F(ServerFireAndForget_UT, FullScenario_ProcessNextRequest)
{
    protocol::EndpointId idx;
    rpc::ServerFireAndForget<Req_T>::RequestDatagram msg;

    serverFF.emplace(MyProviderId, runtime);
    // testing Executor registration and startOffer()
    EXPECT_EQ(serverFF->startOffer(), ReturnCode::kNoExecutorRegistered);
    serverFF->registerExecutor(mockedExecutorRetFunc.AsStdFunction());
    EXPECT_NE(serverFF->startOffer(), ReturnCode::kNoExecutorRegistered);
    // calling ProcessNextRequest while no requests are pending
    EXPECT_TRUE(serverFF->pendingRequests_.empty());
    EXPECT_FALSE(serverFF->processNextRequest());
    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverFF->endpoint_.allocate(idx);
    ptpEndpoint->init(socket, port);
    // wrong session id, no client Endpoint will be found, no request will be registered
    msg.payload().sessionId = static_cast<session::SessionId>(idx + 1u);
    serverFF->ReceiveRequest(*serverFF, socket, &msg);
    EXPECT_TRUE(serverFF->pendingRequests_.empty());
    // correct session id, passing not matching socket, no request will be registered
    msg.payload().sessionId = idx;
    network::Socket otherSocket;
    serverFF->ReceiveRequest(*serverFF, otherSocket, &msg);
    EXPECT_TRUE(serverFF->pendingRequests_.empty());
    // correct session id, matching socket, but layer state is invalid, no request will be registered
    serverFF->ReceiveRequest(*serverFF, socket, &msg);
    EXPECT_TRUE(serverFF->pendingRequests_.empty());
    // correct session id, matching socket, layer state is valid, request will be registered
    // No ReqRcvdCbk is registered
    serverFF->getSessionLayer().state_ = protocol::LayerState::kValid;
    serverFF->ReceiveRequest(*serverFF, socket, &msg);
    EXPECT_FALSE(serverFF->pendingRequests_.empty());
    // processNextRequest , Executor shall be called
    EXPECT_CALL(mockedExecutorRetFunc, Call).Times(1);
    serverFF->processNextRequest();
    // as there was only one request registered, calling processNextRequest() again will not call executor
    serverFF->processNextRequest();
}

TEST_F(ServerFireAndForget_UT, FullScenario_ProcessNextCmd_withRequestData)
{
    protocol::EndpointId idx;
    rpc::ServerFireAndForget<Req_T>::RequestDatagram msg;

    serverFF.emplace(MyProviderId, runtime);
    // testing Executor registration and startOffer()
    serverFF->registerExecutor(mockedExecutorRetFunc.AsStdFunction());
    EXPECT_NE(serverFF->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverFF->endpoint_.allocate(idx);
    ptpEndpoint->init(socket, port);
    // correct session id, matching socket, layer state is valid, request will be registered
    // ReqRcvdCbk is registered
    msg.payload().sessionId            = idx;
    serverFF->getSessionLayer().state_ = protocol::LayerState::kValid;
    EXPECT_EQ(serverFF->registerRequestReceivedCbk(requestReceivedCbk.AsStdFunction()), ReturnCode::kOk);
    EXPECT_CALL(requestReceivedCbk, Call).Times(1);
    serverFF->ReceiveRequest(*serverFF, socket, &msg);
    EXPECT_FALSE(serverFF->pendingRequests_.empty());
    EXPECT_CALL(mockedExecutorRetFunc, Call).Times(1);
    EXPECT_FALSE(serverFF->processNextRequest());
}

TEST_F(ServerFireAndForget_UT, FullScenario_ProcessNextCmd_voidRequestData)
{
    protocol::EndpointId idx;
    rpc::ServerFireAndForget<void>::RequestDatagram msg;
    utils::Optional<rte::App<ServerFireAndForget<void>>> serverFFNoReqData;
    /** @brief mocked function for Executor. */
    MockFunctionWrapper<void(void)> mockedExecutorVoidRequest;

    serverFFNoReqData.emplace(MyProviderId, runtime);
    // testing Executor registration and startOffer()
    serverFFNoReqData->registerExecutor(mockedExecutorVoidRequest.AsStdFunction());
    EXPECT_NE(serverFFNoReqData->startOffer(), ReturnCode::kNoExecutorRegistered);

    // calling ProcessNextRequest while no requests are pending
    EXPECT_TRUE(serverFFNoReqData->pendingRequests_.empty());
    EXPECT_FALSE(serverFFNoReqData->processNextRequest());

    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverFFNoReqData->endpoint_.allocate(idx);
    ptpEndpoint->init(socket, port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg.payload().sessionId                     = idx;
    serverFFNoReqData->getSessionLayer().state_ = protocol::LayerState::kValid;
    serverFFNoReqData->ReceiveRequest(*serverFFNoReqData, socket, &msg);
    EXPECT_FALSE(serverFFNoReqData->pendingRequests_.empty());
    // receive and queue another request
    serverFFNoReqData->ReceiveRequest(*serverFFNoReqData, socket, &msg);
    // Expecting registered executor to be called in processNextRequest()
    EXPECT_CALL(mockedExecutorVoidRequest, Call).Times(2);
    // Expecting "true" return from processNextRequest() - as there's still another queued request
    EXPECT_TRUE(serverFFNoReqData->processNextRequest());
    // Expecting "false" return from processNextRequest() - as there's no more queued requests
    EXPECT_FALSE(serverFFNoReqData->processNextRequest());
}

/** @brief testing the ServerBase registerRequestReceivedCbk() */
TEST_F(ServerFireAndForget_UT, registerRequestReceivedCbk)
{
    serverFF.emplace(MyProviderId, runtime);
    EXPECT_EQ(serverFF->registerRequestReceivedCbk(requestReceivedCbk.AsStdFunction()), ReturnCode::kOk);
    EXPECT_EQ(serverFF->registerRequestReceivedCbk(requestReceivedCbk.AsStdFunction()),
              ReturnCode::kCallbackAlreadyRegistered);
}

/** @brief testing the Server registerExecutor() */
TEST_F(ServerFireAndForget_UT, registerExecutor)
{
    serverFF.emplace(MyProviderId, runtime);
    EXPECT_EQ(serverFF->registerExecutor(mockedExecutorRetFunc.AsStdFunction()), ReturnCode::kOk);
    EXPECT_EQ(serverFF->registerExecutor(mockedExecutorRetFunc.AsStdFunction()), ReturnCode::kExecutorAlreadyRegistered);
}

/** @brief testing invalidating disconnected clients */
TEST_F(ServerFireAndForget_UT, invalidateDisconnectedClientsRequests)
{
    protocol::EndpointId idx;
    rpc::ServerFireAndForget<Req_T>::RequestDatagram msg;

    serverFF.emplace(MyProviderId, runtime);

    // registration and startOffer()
    serverFF->registerExecutor(mockedExecutorRetFunc.AsStdFunction());
    EXPECT_NE(serverFF->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest one
    PtpEndpoint* ptpEndpoint = serverFF->endpoint_.allocate(idx);
    ptpEndpoint->init(socket, port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg.payload().sessionId            = idx;
    serverFF->getSessionLayer().state_ = protocol::LayerState::kValid;
    serverFF->ReceiveRequest(*serverFF, socket, &msg);
    EXPECT_FALSE(serverFF->pendingRequests_.empty());

    // allocate and ReceiveRequest two
    protocol::EndpointId idx_2;
    rpc::ServerFireAndForget<Req_T>::RequestDatagram msg_2;
    PtpEndpoint* ptpEndpoint_2 = serverFF->endpoint_.allocate(idx_2);
    ptpEndpoint_2->init(socket, port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg_2.payload().sessionId          = idx_2;
    serverFF->getSessionLayer().state_ = protocol::LayerState::kValid;
    serverFF->ReceiveRequest(*serverFF, socket, &msg_2);
    EXPECT_FALSE(serverFF->pendingRequests_.empty());

    // invalidate one disconnected client's pending Requests
    serverFF->InvalidatePendingRequests(&(*serverFF), msg.payload().sessionId);
    EXPECT_FALSE(serverFF->pendingRequests_.empty());
    // invalidate second disconnected client's pending Requests
    serverFF->InvalidatePendingRequests(&(*serverFF), msg_2.payload().sessionId);
    EXPECT_TRUE(serverFF->pendingRequests_.empty());
}

/** @brief testing full queue dropping requests */
TEST_F(ServerFireAndForget_UT, QueueFull_DropRequest)
{
    protocol::EndpointId idx;
    rpc::ServerFireAndForget<void>::RequestDatagram msg;
    // create a server with a queue size of two pending requests
    utils::Optional<rte::App<ServerFireAndForget<void, 2u>>> serverFFSmallQueue;

    /** @brief mocked function for Executor. */
    MockFunctionWrapper<void(void)> mockedExecutorVoidRequest;

    serverFFSmallQueue.emplace(MyProviderId, runtime);

    // Registering a mocked callback to expect how many times it is called
    EXPECT_EQ(serverFFSmallQueue->registerRequestReceivedCbk(requestReceivedCbk.AsStdFunction()), ReturnCode::kOk);
    // testing Executor registration and startOffer()
    serverFFSmallQueue->registerExecutor(mockedExecutorVoidRequest.AsStdFunction());
    EXPECT_NE(serverFFSmallQueue->startOffer(), ReturnCode::kNoExecutorRegistered);
    // allocate and ReceiveRequest
    PtpEndpoint* ptpEndpoint = serverFFSmallQueue->endpoint_.allocate(idx);
    ptpEndpoint->init(socket, port);
    // correct session id, matching socket, layer state is valid, request will be registered
    msg.payload().sessionId                      = idx;
    serverFFSmallQueue->getSessionLayer().state_ = protocol::LayerState::kValid;

    // expect only two calls to the registered ReqRcvdCbk (third request is supposed to be dropped)
    EXPECT_CALL(requestReceivedCbk, Call).Times(2);
    // Expecting that sendDatagram will not be called (FireAndForget: no reply)
    EXPECT_CALL(socket, trySend_).Times(0);
    // receive two requests
    serverFFSmallQueue->ReceiveRequest(*serverFFSmallQueue, socket, &msg);
    serverFFSmallQueue->ReceiveRequest(*serverFFSmallQueue, socket, &msg);
    // receive a third request (without processing previous requests)
    serverFFSmallQueue->ReceiveRequest(*serverFFSmallQueue, socket, &msg);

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

} // namespace rpc_ut
} // namespace test
