/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Stubs
#include "mockins/pipc/network/Socket.hpp"

// Mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"
#include "mocks/pipc/transport/Mock_MsgDispatcher.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/LoanClientFireAndForget.hpp"
#undef private
#undef protected

// Regular includes
#include "pipc/rte/App.hpp"
#include "pipc/utils/Optional.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte::mock;
using namespace loan;
using namespace protocol;
using namespace rpc;
using namespace transport::mock;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rpc_ut
{
class LoanClientFireAndForget_UT : public ::testing::Test
{
public:
    template<typename TClient>
    void initTestClient(TClient& client)
    {
        EXPECT_CALL(runtime, getNodeId).WillOnce(Return(42));
        client.init(true);
        client.getTransportLayer().setSrcPort(42);
    }

    /** @brief The mocked MsgDispatcher. */
    Mock_MsgDispatcher dispatcher;

    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The stubbed socket. */
    network::Socket socket;
};

/** @test Allocate a sample for a RPC request. */
TEST_F(LoanClientFireAndForget_UT, allocate)
{
    LoanClientFireAndForget<size_t> testClient{MyProviderId, runtime};
    initTestClient(testClient);
    loan::SamplePtr<size_t> sample = testClient.allocate();
    ASSERT_TRUE(sample);
}

/** @test Send a request with size_t input data. */
TEST_F(LoanClientFireAndForget_UT, sendRequest_Size_t)
{
    LoanClientFireAndForget<size_t, 1UL> testClient{MyProviderId, runtime};
    initTestClient(testClient);
    testClient.getSessionLayer().state_ = LayerState::kValid;
    testClient.getNetworkLayer().init(socket);

    // First request shall succeed in sending
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(testClient.sendRequest(42U), ReturnCode::kOk);

    // Second request shall fail at allocation
    ASSERT_EQ(testClient.sendRequest(42U), ReturnCode::kMaxSamplesReached);
}

/** @test Forward call to sendRequest with sample ptr. */
TEST_F(LoanClientFireAndForget_UT, sendRequest_Sample)
{
    LoanClientFireAndForget<size_t> testClient{MyProviderId, runtime};
    initTestClient(testClient);
    testClient.getNetworkLayer().init(socket);
    testClient.getSessionLayer().state_ = LayerState::kValid;

    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(testClient.sendRequest(testClient.allocate()), ReturnCode::kOk);
}

} // namespace rpc_ut
} // namespace test
