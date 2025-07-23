/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Stubs
#include "mockins/pipc/network/Socket.hpp"

// Mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/LoanClient.hpp"
#undef private
#undef protected

// Regular includes
#include "MockFunctionWrapper.hpp"
#include "pipc/rte/App.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte::mock;
using namespace loan;
using namespace protocol;
using namespace rpc;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rpc_ut
{
/**
 * @brief Unit tests for the LoanClient class.
 *
 * The standalone runtime is used for these UTs to have a self-contained sample pool.
 */
class LoanClient_UT : public ::testing::Test
{
public:
    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The stubbed socket. */
    network::Socket socket;
};

/** @test Allocate a sample for a RPC request. */
TEST_F(LoanClient_UT, allocate)
{
    MockFunctionWrapper<void(SamplePtr<size_t>&&, RequestId)> replyReceivedCbk;
    rte::App<LoanClient<size_t, size_t>> testClient{MyProviderId, replyReceivedCbk.AsStdFunction()};
    loan::SamplePtr<size_t> sample = testClient.allocate();
    ASSERT_TRUE(sample);
}

/** @test Send a request with size_t input data. */
TEST_F(LoanClient_UT, sendRequest_Size_t)
{
    MockFunctionWrapper<void(const utils::Optional<void>&, RequestId)> replyReceivedCbk;
    rte::App<LoanClient<void, size_t, 1UL>> testClient{MyProviderId, replyReceivedCbk.AsStdFunction()};
    testClient.getSessionLayer().state_ = LayerState::kValid;
    testClient.getNetworkLayer().init(socket);
    RequestId requestId;

    // First request shall succeed in sending
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(testClient.sendRequest(42U, requestId), ReturnCode::kOk);

    // Second request shall fail at allocation
    ASSERT_EQ(testClient.sendRequest(42U, requestId), ReturnCode::kMaxSamplesReached);

    // Disconnect notification will be sent upon destruction
    EXPECT_CALL(socket, trySend_);
}

/** @test Forward call to sendRequest with sample ptr. */
TEST_F(LoanClient_UT, sendRequest_Sample)
{
    MockFunctionWrapper<void(SamplePtr<size_t>&&, RequestId)> replyReceivedCbk;
    rte::App<LoanClient<size_t, size_t>> testClient{MyProviderId, replyReceivedCbk.AsStdFunction()};
    testClient.getNetworkLayer().init(socket);
    testClient.getSessionLayer().state_ = LayerState::kValid;
    RequestId requestId;
    // Two messages sent:
    // One for sending the request, the other for disconnecting
    EXPECT_CALL(socket, trySend_).Times(2);
    ASSERT_EQ(testClient.sendRequest(testClient.allocate(), requestId), ReturnCode::kOk);
}

/** @test Forward call to sendRequest with sample ptr, NoLock variant. */
TEST_F(LoanClient_UT, sendRequest_Sample_NoLock)
{
    MockFunctionWrapper<void(SamplePtr<size_t>&&, RequestId)> replyReceivedCbk;
    rte::App<LoanClient<size_t, size_t>> testClient{MyProviderId, replyReceivedCbk.AsStdFunction()};
    testClient.getNetworkLayer().init(socket);
    testClient.getSessionLayer().state_ = LayerState::kValid;
    RequestId requestId;
    // Two messages sent:
    // One for sending the request, the other for disconnecting
    EXPECT_CALL(socket, trySend_).Times(2);
    ASSERT_EQ(testClient.sendRequest(testClient.allocate(), requestId, utils::NoLock{}), ReturnCode::kOk);
}

/** @brief Call to sendRequest without input data. */
TEST_F(LoanClient_UT, sendRequest_Void)
{
    MockFunctionWrapper<void(SamplePtr<size_t>&&, RequestId)> replyReceivedCbk;
    rte::App<LoanClient<size_t, void, 1UL>> testClient{MyProviderId, replyReceivedCbk.AsStdFunction()};
    testClient.getSessionLayer().state_ = LayerState::kValid;
    testClient.getNetworkLayer().init(socket);
    RequestId requestId;

    // First request shall succeed in sending
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(testClient.sendRequest(requestId), ReturnCode::kOk);

    // Second request shall fail at allocation
    ASSERT_EQ(testClient.sendRequest(requestId), ReturnCode::kMaxSamplesReached);

    // Disconnect notification will be sent upon destruction
    EXPECT_CALL(socket, trySend_);
}

} // namespace rpc_ut
} // namespace test
