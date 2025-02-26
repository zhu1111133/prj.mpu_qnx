/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Stubs
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"

// Mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/LoanClientFireAndForgetUntyped.hpp"
#undef private
#undef protected

// Regular includes
#include "Messages.hpp"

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
static constexpr size_t MaxLoans = 1UL;

namespace test
{
namespace rpc_ut
{
class LoanClientFireAndForgetUntyped_UT : public ::testing::Test
{
public:
    using SamplePtr = loan::SamplePtr<utils::Placeholder>;

    LoanClientFireAndForgetUntyped_UT()
    {
        // We create a standalone RPC Client for all tests
        EXPECT_CALL(runtime, getNodeId).WillOnce(Return(42));
        testClient.init(true);
    }

    /** @brief Send out a successful request sample and return the sent loan id. */
    LoanId sendRequestSample()
    {
        loan::LoanId sentLoanId;
        EXPECT_CALL(socket, trySend_).WillOnce([&sentLoanId](const void* msg) {
            sentLoanId = GetLoanIdFromRequestDatagram(msg);
            return ReturnCode::kOk;
        });
        auto samplePtr = testClient.allocate();
        EXPECT_TRUE(samplePtr);
        EXPECT_EQ(testClient.sendRequest(std::move(samplePtr)), ReturnCode::kOk);
        return sentLoanId;
    }

    /** @brief The mocked MsgDispatcher. */
    Mock_MsgDispatcher dispatcher;

    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The stubbed socket. */
    network::Socket socket;

    /** @brief Unit under test. */
    LoanClientFireAndForgetUntyped<> testClient{MyProviderId, runtime, 84U};
};

/** @test Call doRegistration. */
TEST_F(LoanClientFireAndForgetUntyped_UT, doRegistration)
{
    EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
    EXPECT_CALL(dispatcher, registerCbk).WillRepeatedly(Return(42));
    EXPECT_CALL(runtime, registerUser);
    testClient.doRegistration();
}

/** @brief Forward sendRequest with a sample pointer. */
TEST_F(LoanClientFireAndForgetUntyped_UT, sendRequest_SamplePtr)
{
    auto samplePtr = testClient.allocate();
    ASSERT_TRUE(samplePtr);

    // Call to the public method with rvalue reference
    testClient.sendRequest(std::move(samplePtr));

    // Call to the public method with rvalue reference & NoLock variant
    testClient.sendRequest(std::move(samplePtr), utils::NoLock{});

    // Call to the protected method with lvalue reference
    testClient.sendRequest(samplePtr);
}

/** @brief Forward ReceiveReply. */
TEST_F(LoanClientFireAndForgetUntyped_UT, ReceiveReply)
{
    LoanClientFireAndForgetUntyped<>::ReceiveReply(testClient, socket, nullptr);
}

/** @test Receive a reply. */
TEST_F(LoanClientFireAndForgetUntyped_UT, receiveReply)
{
    testClient.getNetworkLayer().init(socket);

    {
        PIPC_LOG_DEBUG() << "Test case: Not connected" << std::endl;
        LoanClientFireAndForgetUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data = 42;
        testClient.receiveReply(socket, replyMsg);
    }

    testClient.getSessionLayer().state_ = LayerState::kValid;

    {
        PIPC_LOG_DEBUG() << "Test case: Invalid socket" << std::endl;
        LoanClientFireAndForgetUntyped<>::ReplyDatagram replyMsg;
        network::Socket invalidSocket;
        testClient.receiveReply(invalidSocket, replyMsg);
    }

    {
        PIPC_LOG_DEBUG() << "Test case: Receive successful" << std::endl;
        loan::LoanId sentLoanId = sendRequestSample();

        LoanClientFireAndForgetUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().requestId = sentLoanId.getSeqCnt();
        replyMsg.payload().data      = sentLoanId;

        testClient.receiveReply(socket, replyMsg);
    }

    {
        PIPC_LOG_DEBUG() << "Test case: Invalid loan id" << std::endl;
        LoanClientFireAndForgetUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data = 42;
        testClient.receiveReply(socket, replyMsg);
    }
}

} // namespace rpc_ut
} // namespace test
