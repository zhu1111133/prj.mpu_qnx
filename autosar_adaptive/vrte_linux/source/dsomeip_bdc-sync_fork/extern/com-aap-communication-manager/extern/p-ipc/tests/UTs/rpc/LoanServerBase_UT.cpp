/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins etc.
#include "mockins/pipc/loan/Debitor.hpp"
#include "mockins/pipc/network/Socket.hpp"
// HINT: Need to fake ProviderPtmpLayer to get rid of the move assignment
// affecting the mocked-in Debitor in LoanPublisherPtpLayer
#include "fakes/pipc/session/ProviderPtmpLayer.hpp"

// Mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/LoanServerBase.hpp"
#undef private
#undef protected

// Regular includes
#include "MockFunctionWrapper.hpp"
#include "pipc/utils/Optional.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte::mock;
using namespace protocol;
using namespace rpc;
using namespace loan;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rpc_ut
{
class LoanServerBase_UT : public ::testing::Test
{
public:
    using TestServer = LoanServerBase<>;

    LoanServerBase_UT()
    {
        testServer.getTransportLayer().setSrcPort(42);
        testServer.init(true);

        protocol::EndpointId idx = 0;
        auto ptpEndpoint         = testServer.endpoint_.allocate(idx);
        ptpEndpoint->init(socket, 42, 42);
    }

    /** @brief The mocked MsgDispatcher. */
    transport::MsgDispatcher dispatcher;

    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The stubbed socket. */
    network::Socket socket;

    /** @brief Unit under Test. */
    LoanServerBase<> testServer{MyProviderId, runtime, 16, 8};
};

/** @test Calls to getNextPendingRequest. */
TEST_F(LoanServerBase_UT, getNextPendingRequest)
{
    std::pair<uint64_t*, uint64_t*> dataPtrs;
    uint64_t data[2];
    utils::Placeholder& placeholder = *reinterpret_cast<utils::Placeholder*>(data);
    TestServer::RpcRequest request;

    // Pop from empty queue
    EXPECT_EQ(testServer.getNextPendingRequest(request, dataPtrs, utils::NoLock{}), ReturnCode::kQueueEmpty);

    // Get a request
    request.requestId = 0U;
    request.data      = 0U;
    request.sessionId = 0U;
    testServer.pendingRequests_.try_emplace(request);
    auto& debitor = testServer.endpoint_.get(0U)->getLayer<protocol::kApp>().getDebitor();
    EXPECT_CALL(debitor, getRawPtr).WillOnce(Return(&placeholder));
    EXPECT_EQ(testServer.getNextPendingRequest(request, dataPtrs, utils::NoLock{}), ReturnCode::kOk);
    EXPECT_EQ(dataPtrs.first, &data[0]);
    EXPECT_EQ(dataPtrs.second, &data[1]);
}

/** @test Calls to invalidatePendingRequests. */
TEST_F(LoanServerBase_UT, invalidatePendingRequests)
{
    testServer.invalidatePendingRequests(1U, utils::NoLock{});
}

/** @test Calls to reply. */
TEST_F(LoanServerBase_UT, reply)
{
    TestServer::RpcRequest request;
    request.requestId = 0U;
    request.data      = 0U;
    request.sessionId = 0U;

    EXPECT_CALL(socket, trySend_);
    testServer.reply(request, true);
}

/** @test Calls to ReceiveRequest. */
TEST_F(LoanServerBase_UT, ReceiveRequest)
{
    TestServer::RequestDatagram msg;
    utils::Placeholder placeholder;
    network::Socket invalidSocket;

    // Not offering
    EXPECT_CALL(runtime, stopOffer);
    testServer.stopOffer();
    TestServer::ReceiveRequest(testServer, socket, &msg);

    // Offering from here on
    EXPECT_CALL(runtime, startOffer);
    testServer.startOffer();
    {
        protocol::EndpointId idx = 0;
        auto ptpEndpoint         = testServer.endpoint_.allocate(idx);
        ptpEndpoint->init(socket, 42, 42);
    }

    // Invalid session id
    msg.payload().sessionId = 1U;
    testServer.receiveRequest(socket, msg);

    // Invalid socket
    msg.payload().sessionId = 0U;
    testServer.receiveRequest(invalidSocket, msg);

    // Invalid loan
    auto& debitor = testServer.endpoint_.get(0U)->getLayer<protocol::kApp>().getDebitor();
    EXPECT_CALL(debitor, getRawPtr).WillOnce(Return(nullptr));
    EXPECT_CALL(socket, trySend_);
    testServer.receiveRequest(socket, msg);

    // Only valid loans from here on
    EXPECT_CALL(debitor, getRawPtr).WillRepeatedly(Return(&placeholder));

    // Pending requests queue is full
    for (size_t i = 0; i < testServer.pendingRequests_.capacity(); i++)
    {
        EXPECT_EQ(testServer.pendingRequests_.try_push({}), ReturnCode::kOk);
    }
    EXPECT_CALL(socket, trySend_);
    testServer.receiveRequest(socket, msg);
    {
        TestServer::RpcRequest request;
        for (size_t i = 0; i < testServer.pendingRequests_.capacity(); i++)
        {
            EXPECT_EQ(testServer.pendingRequests_.try_pop(request), ReturnCode::kOk);
        }
    }

    // Valid request without request received callback
    testServer.receiveRequest(socket, msg);
    EXPECT_FALSE(testServer.pendingRequests_.empty());

    // Valid request with request received callback
    MockFunctionWrapper<void()> requestReceivedCbk;
    testServer.requestReceivedCbk_ = requestReceivedCbk.AsStdFunction();
    EXPECT_CALL(requestReceivedCbk, Call);
    testServer.receiveRequest(socket, msg);
}

} // namespace rpc_ut
} // namespace test
