/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Stubs
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"

// Mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/LoanClientUntyped.hpp"
#undef private
#undef protected

// Regular includes
#include "Messages.hpp"
#include "MockFunctionWrapper.hpp"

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
class LoanClientUntyped_UT : public ::testing::Test
{
public:
    using SamplePtr = loan::SamplePtr<utils::Placeholder>;

    LoanClientUntyped_UT()
    {
        // We create standalone RPC Clients for all tests
        EXPECT_CALL(runtime, getNodeId).WillRepeatedly(Return(42));

        testClient.getTransportLayer().setSrcPort(42);
        testClient.init(true);
        testClientVoid.getTransportLayer().setSrcPort(43);
        testClientVoid.init(true);
    }

    /** @brief Send out a successful request sample and return the sent loan id. */
    template<typename TClient>
    LoanId sendRequestSample(TClient& client, RequestId& requestId)
    {
        loan::LoanId sentLoanId;
        EXPECT_CALL(socket, trySend_).WillOnce([&sentLoanId](const void* msg) {
            sentLoanId = GetLoanIdFromRequestDatagram(msg);
            return ReturnCode::kOk;
        });
        EXPECT_EQ(client.sendRequest(client.allocate(), requestId), ReturnCode::kOk);
        return sentLoanId;
    }

    /** @brief The mocked MsgDispatcher. */
    Mock_MsgDispatcher dispatcher;

    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The stubbed socket. */
    network::Socket socket;

    /** @brief Units under Test. */
    MockFunctionWrapper<void(SamplePtr&&, RequestId)> replyReceivedCbk;
    LoanClientUntyped<> testClient{MyProviderId, replyReceivedCbk.AsStdFunction(), runtime, 84U, 42U};
    MockFunctionWrapper<void(const utils::Optional<void>&, RequestId)> replyReceivedCallbackVoid;
    LoanClientUntyped<true> testClientVoid{MyProviderId, replyReceivedCallbackVoid.AsStdFunction(), runtime, 84U, 42U};
};

/** @test Forward sendRequest with a sample pointer. */
TEST_F(LoanClientUntyped_UT, sendRequest_SamplePtr)
{
    RequestId requestId;

    auto samplePtr = SamplePtr();

    // Call to the public method with rvalue reference
    testClient.sendRequest(std::move(samplePtr), requestId);

    // Call to the protected method with lvalue reference
    testClient.sendRequest(samplePtr, requestId);
}

/** @test Call doRegistration. */
TEST_F(LoanClientUntyped_UT, doRegistration)
{
    EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
    EXPECT_CALL(dispatcher, registerCbk).WillRepeatedly(Return(42));
    EXPECT_CALL(runtime, registerUser);
    testClient.doRegistration();
}

/** @test Forward ReceiveReply. */
TEST_F(LoanClientUntyped_UT, ReceiveReply)
{
    LoanClientUntyped<>::ReceiveReply(testClient, socket, nullptr);
}

/** @test Receive a reply sample. */
TEST_F(LoanClientUntyped_UT, receiveReply_SamplePtr)
{
    testClient.getNetworkLayer().init(socket);

    {
        PIPC_LOG_DEBUG() << "Test case: Not connected" << std::endl;
        EXPECT_CALL(replyReceivedCbk, Call).Times(0);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data = 42;
        testClient.receiveReply(socket, replyMsg);
    }

    testClient.getSessionLayer().state_ = LayerState::kValid;

    {
        PIPC_LOG_DEBUG() << "Test case: Invalid socket" << std::endl;
        EXPECT_CALL(replyReceivedCbk, Call).Times(0);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        network::Socket invalidSocket;
        testClient.receiveReply(invalidSocket, replyMsg);
    }

    {
        PIPC_LOG_DEBUG() << "Test case: Empty reply & invalid loan id" << std::endl;
        EXPECT_CALL(replyReceivedCbk, Call).Times(1);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data          = 42U;
        replyMsg.payload().hasValidReply = false;
        testClient.receiveReply(socket, replyMsg);
    }

    {
        PIPC_LOG_DEBUG() << "Test case: Empty reply & valid loan id" << std::endl;
        RequestId requestId;
        loan::LoanId sentLoanId = sendRequestSample(testClient, requestId);

        EXPECT_CALL(replyReceivedCbk, Call);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().requestId     = requestId;
        replyMsg.payload().data          = sentLoanId;
        replyMsg.payload().hasValidReply = false;

        testClient.receiveReply(socket, replyMsg);
    }

    {
        PIPC_LOG_DEBUG() << "Test case: Valid reply & invalid loan id" << std::endl;
        EXPECT_CALL(replyReceivedCbk, Call);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data          = 42U;
        replyMsg.payload().hasValidReply = true;

        testClient.receiveReply(socket, replyMsg);
    }

    {
        PIPC_LOG_DEBUG() << "Test case: Valid reply & valid loan id" << std::endl;
        RequestId requestId;
        loan::LoanId sentLoanId = sendRequestSample(testClient, requestId);

        EXPECT_CALL(replyReceivedCbk, Call);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().requestId     = requestId;
        replyMsg.payload().data          = sentLoanId;
        replyMsg.payload().hasValidReply = true;

        testClient.receiveReply(socket, replyMsg);
    }
}

/** @test Receive a void reply. */
TEST_F(LoanClientUntyped_UT, receiveReply_Void)
{
    testClientVoid.getNetworkLayer().init(socket);

    {
        PIPC_LOG_DEBUG() << "Test case: Not connected" << std::endl;
        EXPECT_CALL(replyReceivedCallbackVoid, Call).Times(0);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data = 42;
        testClientVoid.receiveReply(socket, replyMsg);
    }

    testClientVoid.getSessionLayer().state_ = LayerState::kValid;

    {
        PIPC_LOG_DEBUG() << "Test case: Invalid socket" << std::endl;
        EXPECT_CALL(replyReceivedCallbackVoid, Call).Times(0);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        network::Socket invalidSocket;
        testClientVoid.receiveReply(invalidSocket, replyMsg);
    }

    {
        PIPC_LOG_DEBUG() << "Test case: Invalid reply & invalid loan id" << std::endl;
        EXPECT_CALL(replyReceivedCallbackVoid, Call).Times(1);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data          = 42U;
        replyMsg.payload().hasValidReply = false;
        testClientVoid.receiveReply(socket, replyMsg);
    }

    {
        PIPC_LOG_DEBUG() << "Test case: Invalid reply & valid loan id" << std::endl;
        RequestId requestId;
        loan::LoanId sentLoanId = sendRequestSample(testClientVoid, requestId);

        EXPECT_CALL(replyReceivedCallbackVoid, Call);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().requestId     = requestId;
        replyMsg.payload().data          = sentLoanId;
        replyMsg.payload().hasValidReply = false;

        testClientVoid.receiveReply(socket, replyMsg);
    }

    {
        PIPC_LOG_DEBUG() << "Test case: Valid reply & invalid loan id" << std::endl;
        EXPECT_CALL(replyReceivedCallbackVoid, Call);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data          = 42U;
        replyMsg.payload().hasValidReply = true;

        testClientVoid.receiveReply(socket, replyMsg);
    }

    {
        PIPC_LOG_DEBUG() << "Test case: Valid reply & valid loan id" << std::endl;
        RequestId requestId;
        loan::LoanId sentLoanId = sendRequestSample(testClientVoid, requestId);

        EXPECT_CALL(replyReceivedCallbackVoid, Call);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().requestId     = requestId;
        replyMsg.payload().data          = sentLoanId;
        replyMsg.payload().hasValidReply = true;

        testClientVoid.receiveReply(socket, replyMsg);
    }
}

} // namespace rpc_ut
} // namespace test
