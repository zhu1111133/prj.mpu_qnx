/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Stubs
#include "mockins/pipc/network/Socket.hpp"

// Mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/LoanClientBase.hpp"
#undef private
#undef protected

// Regular includes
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
class LoanClientBase_UT : public ::testing::Test
{
public:
    using SamplePtr  = loan::SamplePtr<utils::Placeholder>;
    using TestClient = LoanClientBase<>;

    LoanClientBase_UT()
    {
        testClient.getTransportLayer().setSrcPort(42);
    }

    /** @brief Construct the test client with or without standalone flag. */
    void initTestClient(bool standalone = true)
    {
        EXPECT_CALL(runtime, getNodeId).WillOnce(Return(42));
        testClient.init(standalone);
    }

    /** @brief Send a request and retrieve the used loanId & requestId. */
    void sendRequest(LoanClientBase<>& loanClientBase, LoanId& loanId, RequestId& requestId)
    {
        auto samplePtr = loanClientBase.allocate();
        auto sampleId  = samplePtr.getSampleId();
        EXPECT_CALL(socket, trySend_);
        EXPECT_EQ(loanClientBase.sendRequest(samplePtr, requestId), ReturnCode::kOk);
        // Reverse-engineer the sent out loanId
        // TODO: Would be nice to capture it from the datagram in the socket's send_ call.
        loanId = loanClientBase.getAppLayer().getCreditor().loans_[sampleId].baseId_.get(0U);
    }

    /** @brief The mocked MsgDispatcher. */
    transport::MsgDispatcher dispatcher;

    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The stubbed socket. */
    network::Socket socket;

    /** @brief Unit under Test. */
    utils::Optional<TestClient> testClientOptional;
    // TestClient& testClient = *testClientOptional;
    TestClient testClient{MyProviderId, runtime, 84};
};

/** @test Call init with standalone set to true. */
TEST_F(LoanClientBase_UT, init_Standalone)
{
    initTestClient(true);
    // Test whether the SamplePool is successfully created
    auto sample = testClient.allocate();
    EXPECT_TRUE(sample);
}

/** @test Construct LoanClientBase with a non-standalone initialization. */
TEST_F(LoanClientBase_UT, init_NotStandalone)
{
    auto path = MyProviderId.toString(42, 42);
    shmem::Mapping sampleStorage{path};

    initTestClient(false);
    // Test whether the SamplePool is successfully opened
    auto sample = testClient.allocate();
    ASSERT_TRUE(sample);
}

/** @test Forward allocate call. */
TEST_F(LoanClientBase_UT, allocate_Err_NotInitialized)
{
    auto sample = testClient.allocate();
    ASSERT_FALSE(sample);
}

/** @test Forward allocate call. */
TEST_F(LoanClientBase_UT, getSegmentSize)
{
    ASSERT_EQ(testClient.getSegmentSize(), 84 * TestClient::MaxSamples());

    TestClient testClientBig{MyProviderId, runtime, 0x1FFFFFFFFUL};
    ASSERT_EQ(testClientBig.getSegmentSize(), 0x1FFFFFFFFUL * TestClient::MaxSamples());
}

/** @test Send a request sample. */
TEST_F(LoanClientBase_UT, sendRequest_Sample_Ok)
{
    initTestClient(true);
    auto sample = testClient.allocate();
    ASSERT_TRUE(sample);
    testClient.getSessionLayer().state_ = LayerState::kValid;
    testClient.getNetworkLayer().init(socket);
    RequestId requestId;
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(testClient.sendRequest(sample, requestId), ReturnCode::kOk);
}

/** @test Send a request sample with error due to not connected. */
TEST_F(LoanClientBase_UT, sendRequest_Sample_Err_NotConnected)
{
    initTestClient(true);
    auto sample = testClient.allocate();
    ASSERT_TRUE(sample);
    RequestId requestId;
    ASSERT_EQ(testClient.sendRequest(sample, requestId), ReturnCode::kNotConnected);
}

/** @test Send a request sample with error on socket send. */
TEST_F(LoanClientBase_UT, sendRequest_Sample_Err_SocketSend)
{
    initTestClient(true);
    auto sample = testClient.allocate();
    ASSERT_TRUE(sample);
    testClient.getSessionLayer().state_ = LayerState::kValid;
    testClient.getNetworkLayer().init(socket);
    RequestId requestId;
    EXPECT_CALL(socket, trySend_).WillOnce(Return(ReturnCode::kGeneralError));
    ASSERT_EQ(testClient.sendRequest(sample, requestId), ReturnCode::kNetworkError);
}

} // namespace rpc_ut
} // namespace test
