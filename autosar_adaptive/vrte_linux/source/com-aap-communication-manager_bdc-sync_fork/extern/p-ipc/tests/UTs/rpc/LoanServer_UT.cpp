/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// mockins
#include "mockins/pipc/network/Socket.hpp"

// mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"
#include "mocks/pipc/transport/Mock_MsgDispatcher.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/rpc/LoanServer.hpp"
#undef private
#undef protected

// Other includes
#include "MockFunctionWrapper.hpp"
#include "pipc/loan/SamplePool.hpp"

#include <gtest/gtest.h>

using namespace pipc;
using namespace rpc;
using namespace loan;
using namespace rte::mock;
using namespace transport::mock;
using namespace ::testing;
using EndpointId = protocol::EndpointId;

using PtpEndpoint
    = protocol::PtpEndpoint<network::PtpLayer, transport::PtpLayer, session::ProviderPtpLayer, LoanServerPtpLayer<>>;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rpc_ut
{
/**
 * @brief Tests of LoanServer_UT.
 *
 * @todo
 * Old gtest version with some issues running in VRTE,
 * we have to use wrong function signatures in the MockFunctions (values instead of refs for TReply).
 */
class LoanServer_UT : public ::testing::Test
{
public:
    template<typename T>
    using Optional = utils::Optional<T>;

    /** @brief definition of types to be used as TRequest & TReply for the whole test. */
    using Request_T = uint16_t;
    using Reply_T   = uint32_t;

    LoanServer_UT()
    {
        samplePool.create(0600);
    }

    // Set up a standalone RPC server with a client connected at idx 0
    template<typename TServer>
    void initTestServer(TServer& server)
    {
        server.getTransportLayer().setSrcPort(42);
        server.init(true);

        protocol::EndpointId idx = 0;
        PtpEndpoint* ptpEndpoint = server.endpoint_.allocate(idx);
        ptpEndpoint->init(clientSocket, clientPort, serverPort);
        EXPECT_CALL(clientSocket, getNodeId).WillOnce(Return(clientNodeId));
        // Call process notification with state change kValid (this is needed to open sampleStorage)
        server.getAppLayer().template onNotification<protocol::LayerType::kApp>(server.endpoint_,
                                                                                protocol::LayerStateChange::kValid,
                                                                                *ptpEndpoint);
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
    /** @brief The stubbed socket to the client. */
    network::Socket clientSocket;
    /** @brief The port of the client. */
    transport::Port clientPort = 1;
    /** @brief The node id of the client. */
    network::NodeId clientNodeId = 2;
    /** @brief The port of the server. */
    transport::Port serverPort = 42;
    /** @brief SamplePool (shared memory) for client & server of MyProviderId. */
    loan::SamplePool<Sample<Request_T, Reply_T>, PIPC_MAX_PENDING_RPC_REQUESTS> samplePool{
        MyProviderId.toString(clientNodeId, clientPort)};
    /** @brief The creditor. */
    // Creditor<PIPC_MAX_PENDING_RPC_REQUESTS> creditor;
    /** @brief mocked function for Executor. */
    MockFunctionWrapper<void(Reply_T&, const Request_T&)> mockedExecutorRetFunc;
    /** @brief Unit under Test. */
    LoanServer<Reply_T, Request_T> server{MyProviderId, runtime};
};

/** @test Calls to startOffer. */
TEST_F(LoanServer_UT, startOffer)
{
    initTestServer(server);
    EXPECT_EQ(server.startOffer(), ReturnCode::kNoExecutorRegistered);
    EXPECT_NE(server.getSessionLayer().getState(), protocol::LayerState::kValid);

    server.registerExecutor(mockedExecutorRetFunc.AsStdFunction());
    EXPECT_CALL(runtime, startOffer);
    EXPECT_EQ(server.startOffer(), ReturnCode::kOk);
    EXPECT_EQ(server.getSessionLayer().getState(), protocol::LayerState::kValid);
}

/** @test Calls to processNextRequest. */
TEST_F(LoanServer_UT, processNextRequest)
{
    initTestServer(server);
    server.registerExecutor(mockedExecutorRetFunc.AsStdFunction());

    // Prepare the pending requests queue for all cases
    {
        rpc::LoanServer<Reply_T, Request_T>::RpcRequest request;
        request.requestId = 0U;
        request.data      = 0U;

        // Valid endpoint
        request.sessionId = 0U;
        ASSERT_EQ(server.pendingRequests_.try_emplace(request), ReturnCode::kOk);
    }

    // 1: Valid endpoint
    EXPECT_CALL(mockedExecutorRetFunc, Call);
    EXPECT_CALL(clientSocket, trySend_);
    EXPECT_FALSE(server.processNextRequest());
    // 2: Empty queue
    EXPECT_FALSE(server.processNextRequest());
}

/** @test Calls to processNextRequest, NoLock variant. */
TEST_F(LoanServer_UT, processNextRequest_NoLock)
{
    initTestServer(server);
    server.registerExecutor(mockedExecutorRetFunc.AsStdFunction());

    // Prepare the pending requests queue for all cases
    {
        rpc::LoanServer<Reply_T, Request_T>::RpcRequest request;
        request.requestId = 0U;
        request.data      = 0U;

        // Valid endpoint
        request.sessionId = 0U;
        ASSERT_EQ(server.pendingRequests_.try_emplace(request), ReturnCode::kOk);
    }

    // 1: Valid endpoint
    EXPECT_CALL(mockedExecutorRetFunc, Call);
    EXPECT_CALL(clientSocket, trySend_);
    EXPECT_FALSE(server.processNextRequest(utils::NoLock{}));
    // 2: Empty queue
    EXPECT_FALSE(server.processNextRequest(utils::NoLock{}));
}

/** @test Calls to execute. */
TEST_F(LoanServer_UT, execute)
{
    uint8_t testData[2]{1, 2};
    std::pair<utils::Placeholder*, utils::Placeholder*> dataPtrs;
    dataPtrs.first  = reinterpret_cast<utils::Placeholder*>(&testData[0]);
    dataPtrs.second = reinterpret_cast<utils::Placeholder*>(&testData[1]);

    // Non-void request & non-void reply
    {
        LoanServer<uint8_t, uint8_t> testServer{MyProviderId, runtime};
        MockFunctionWrapper<void(uint8_t&, const uint8_t&)> executor;
        testServer.registerExecutor(executor.AsStdFunction());
        EXPECT_CALL(executor, Call(testData[1], testData[0]));
        testServer.execute(dataPtrs);
    }

    // Void request & non-void reply
    {
        LoanServer<uint8_t, void> testServer{MyProviderId, runtime};
        MockFunctionWrapper<void(uint8_t&)> executor;
        testServer.registerExecutor(executor.AsStdFunction());
        EXPECT_CALL(executor, Call(testData[1]));
        testServer.execute(dataPtrs);
    }

    // Non-void request & void reply
    {
        LoanServer<void, uint8_t> testServer{MyProviderId, runtime};
        MockFunctionWrapper<void(const uint8_t&)> executor;
        testServer.registerExecutor(executor.AsStdFunction());
        EXPECT_CALL(executor, Call(testData[0]));
        testServer.execute(dataPtrs);
    }
}

} // namespace rpc_ut
} // namespace test
