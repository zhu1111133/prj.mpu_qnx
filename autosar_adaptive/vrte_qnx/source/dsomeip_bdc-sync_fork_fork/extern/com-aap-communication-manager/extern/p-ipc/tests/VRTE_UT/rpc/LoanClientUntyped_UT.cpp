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
#include "MockFunctionWrapper.hpp"
#include "RpcUtils.hpp"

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
// clang-format off
/// @defgroup LoanClientUntyped_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanClientUntyped_UT
///     :id: TS_UT_LoanClientUntyped
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the rpc LoanClientUntyped class. It tests a series of operations, namely:
///
///         - sending a request
///             - with loan sample
///             - by using the NoLock variant of the *sendRequest* method
///             - with different forwarded loan samples
///                 - with rvalue reference (calls the public method of the class)
///                 - with rvalue reference and NoLock enabled 
///                 - with lvalue reference (calls the protected method of the class)
///
///
///         - performing the registration of the client
///         - receive reply (different content under different scenario)
///             - containing loan sample, if
///                 - not connected
///                 - socket is invalid (use an invalid socket, that is not initialised nor connected)
///                 - reply is empty and loan ID is invalid
///                 - reply is empty and loan ID is valid
///                 - reply is valid and loan ID is invalid
///                 - both reply and loan ID are valid
///
///             - of void type
///                 - with all the sub cases above
///
///             - receive is happening successfully
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the rpc LoanClientUntyped class. See extended rationale for more details.
///         - **boundary testing**: not applicable. No superior nor inferior limits are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the rpc LoanClientUntyped class are asserted.
///
///     *Extended test techniques rationale*
///
///         - pipc::ReturnCode pipc::rpc::LoanClientUntyped<VoidReply, MaxLoans>::sendRequest(pipc::loan::SamplePtr<pipc::utils::Placeholder> \&\&sample, pipc::rpc::RequestId \&requestId)
///             - equi class testing: applicable. Identified equi classes:
///                 - sending a request
///                     - with loan sample
///                         - sample is valid
///                         - sample{nullptr}
///
///                     - by using the NoLock variant of the *sendRequest* method
///                         - same sub cases as above
///
///                     - with different forwarded loan samples
///                         - with rvalue reference
///                             - rvalue{nullptr}
///                             - rvalue{contained value is valid}
///                             - rvalue{contained value is invalid}
///
///                         - with rvalue reference and NoLock enabled
///                             - same sub cases as above
///
///                         - with lvalue reference
///                             - lvalue{nullptr}
///                             - lvalue{contained value is valid}
///                             - lvalue{contained value is invalid}
///
///
///
///
///               In this UT, all the equi classes are being tested (but without the sub cases when the sample or the reference is equal to nullptr).
///             - boundary testing: not applicable. The method does not involve any numeric values that are not allowed.
///             - interface testing: applicable. The return code of the method is being asserted.
///
///         - void pipc::rpc::LoanClientUntyped<...>::ReceiveReply(pipc::rpc::LoanClientUntyped<...> \&obj, pipc::network::mockin::Socket \&socket, pipc::transport::Datagram<...> \&msg)
///             - equi class testing: applicable. Identified equi classes:
///                 - receive reply (different content under different scenario)
///                     - containing loan sample, if
///                         - not connected
///                         - socket is invalid (use an invalid socket, that is not initialised nor connected)
///                         - reply is invalid and loan ID is invalid
///                         - reply is valid and loan ID is invalid
///                         - reply is invalid and loan ID is valid
///                         - both reply and loan ID are valid
///
///                     - of void type
///                         - with all the sub cases above
///
///                     - receive successful
///
///
///                   In this UT, all the equi classes above are being tested.
///                 - boundary testing: not applicable. The method does not accept any numeric input.
///                 - interface testing: applicable. The return code of the method is being asserted.
///
///         - std::enable\_if<...>::type pipc::rpc::LoanClientUntyped<...>::receiveReply(pipc::network::mockin::Socket \&socket, pipc::transport::Datagram<...> msg)
///             - equi class testing: applicable. Identified equi classes:
///                 - receive reply (different content under different scenario)
///                     - containing loan sample, if
///                         - not connected
///                         - socket is invalid (use an invalid socket, that is not initialised nor connected)
///                         - reply is invalid and loan ID is invalid
///                         - reply is valid and loan ID is invalid
///                         - reply is invalid and loan ID is valid
///                         - both reply and loan ID are valid
///
///                     - of void type
///                         - with all the sub cases above
///
///                     - receive is happening successfully
///
///
///
///               In this UT, all the equi classes above are being tested.
///             - boundary testing: not applicable. The method does not involve the usage of values that are not allowed (no superior nor inferior limits are tested).
///             - interface testing: not applicable. The method's return value is not being asserted. The method is just called.
///
///         - TTransportLayer \&pipc::protocol::EndpointBase<...>::getSessionLayer()
///             - equi class testing: not applicable. the method just fetches the current session layer.
///             - boundary testing: not applicable. It is a getter method.
///             - interface testing: not applicable. The method gives access to some specific methods and fields (for example, for this test, its state field)
///
///         - pipc::rte::UserEndpoint<TAppLayer>::NetworkLayer \&pipc::rte::User<TAppLayer>::getNetworkLayer()
///             - equi class testing: not applicable. the method just fetches the current network layer.
///             - boundary testing: not applicable. It is a getter method.
///             - interface testing: not applicable. The method gives access to some specific methods and fields (for example, for this test, its init method)
///
///     .. doxygengroup:: LoanClientUntyped_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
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
    MockFunctionWrapper<void(SamplePtr&&, RequestId, bool)> replyReceivedCbk;
    LoanClientUntyped<> testClient{MyProviderId, replyReceivedCbk.asCommand(), runtime, 84U, 42U};
    MockFunctionWrapper<void(utils::Optional<void>, RequestId, bool)> replyReceivedCallbackVoid;
    LoanClientUntyped<true> testClientVoid{MyProviderId, replyReceivedCallbackVoid.asCommand(), runtime, 84U, 42U};
};

/// @addtogroup LoanClientUntyped_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Forward sendRequest with a sample pointer.**
///
/// **Test Steps**
///     #. Call public sendRequest with a sample pointer.
///     #. Call protected sendRequest with a sample pointer.
///
/// **Expected Result**
///     #. sendRequest ends without error.
///     #. sendRequest ends without error.
///
/// @endverbatim
TEST_F(LoanClientUntyped_UT, sendRequest_SamplePtr)
{
    RequestId requestId;

    auto samplePtr = SamplePtr();

    // Call to the public method with rvalue reference
    testClient.sendRequest(std::move(samplePtr), requestId);

    // Call to the protected method with lvalue reference
    testClient.sendRequest(samplePtr, requestId);
}

/// @addtogroup LoanClientUntyped_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Forward sendRequest with NoLock.**
///
/// **Test Steps**
///     #. Call public sendRequest with NoLock.
///     #. Call protected sendRequest with NoLock.
///
/// **Expected Result**
///     #. sendRequest ends without error.
///     #. sendRequest ends without error.
///
/// @endverbatim
TEST_F(LoanClientUntyped_UT, sendRequest_with_NoLock)
{
    RequestId requestId;
    auto samplePtr1 = SamplePtr();
    auto samplePtr2 = SamplePtr();

    // Call to the public method with rvalue reference
    testClient.sendRequest(std::move(samplePtr1), requestId, utils::NoLock{});

    // Call to the protected method with lvalue reference
    testClient.sendRequest(samplePtr2, requestId, utils::NoLock{});
}

/// @addtogroup LoanClientUntyped_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call doRegistration.**
///
/// **Test Steps**
///     #. Expect that the runtime has a dispatcher and its dispatcher has a callback.
///     #. Perform the registration for the user.
///
/// **Expected Result**
///     #. User is successfully registered after the correct initialisation.
///
/// @endverbatim
TEST_F(LoanClientUntyped_UT, doRegistration)
{
    EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
    EXPECT_CALL(dispatcher, registerCbk).WillRepeatedly(Return(42));
    EXPECT_CALL(runtime, registerUser);
    testClient.doRegistration();
}

/// @addtogroup LoanClientUntyped_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Forward ReceiveReply.**
///
/// **Test Steps**
///     #. Call receiveReply on the client, its socket and the message (which will store the received reply).
///
/// **Expected Result**
///     #. The receiveReply method works as intended.
///
/// @endverbatim
TEST_F(LoanClientUntyped_UT, ReceiveReply)
{
    transport::Datagram<ReplyMsg<LoanId>> msg;

    LoanClientUntyped<>::ReceiveReply(testClient, socket, msg);
}

// clang-format off
/// @addtogroup LoanClientUntyped_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a reply sample.**
///
/// **Test Steps**
///     #. Initialise the client's socket on its network layer.
///     #. Receive a reply under different cases
///         #. Case 1: not connected
///             #. Expect that the callback is not called.
///             #. Construct the reply's payload, add the value 42 inside it.
///             #. Call receiveReply.
///
///         #. Case 2: invalid socket (and session layer in active state)
///             #. Repeat the steps from the previous case, but use an invalid socket object for the receiving the reply message.
///
///         #. Case 3: invalid reply and invalid loan ID
///             #. Repeat the steps from Case 1, but with some differences: the callback is called in this case, and hasValidReply field is set to false. This means that the reply is invalid. Set the payload's data to an invalid loan ID.
///
///         #. Case 4: invalid reply and valid loan ID
///             #. Repeat the steps from the previous case, but instead of the payload's data being sent to 42, use a valid loan ID (that is the request ID).
///
///         #. Case 5: valid reply and invalid loan ID
///             #. Repeat the steps from Case 3, but setting the hasValidReply field to true. This means that the reply is valid.
///
///         #. Case 6: valid reply and valid loan ID
///             #. Repeat the steps from Case 4, but setting the hasValidReply field to true. This means that the reply is valid.
///
/// **Expected Result**
///     #. Expectation is:
///         #. If the connection is active, then the callback is called (regardless of the reply or loan ID state).
///         #. Otherwise, the callback is not called.
///
/// @endverbatim
// clang-format on
TEST_F(LoanClientUntyped_UT, receiveReply_SamplePtr)
{
    testClient.getNetworkLayer().init(socket);

    // Case 1: not connected
    {
        PIPC_LOG_DEBUG() << "Test case: Not connected";
        EXPECT_CALL(replyReceivedCbk, Call).Times(0);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data = 42;
        testClient.receiveReply(socket, replyMsg);
    }

    testClient.getSessionLayer().state_ = LayerState::kValid;

    // Case 2: the socket is invalid
    {
        PIPC_LOG_DEBUG() << "Test case: Invalid socket";
        EXPECT_CALL(replyReceivedCbk, Call).Times(0);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        network::Socket invalidSocket;
        testClient.receiveReply(invalidSocket, replyMsg);
    }

    // Case 3: invalid reply and invalid loan ID
    {
        PIPC_LOG_DEBUG() << "Test case: Invalid reply & invalid loan id";
        EXPECT_CALL(replyReceivedCbk, Call).Times(1);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data          = 42U;
        replyMsg.payload().hasValidReply = false;
        testClient.receiveReply(socket, replyMsg);
    }

    // Case 4: invalid reply and valid loan ID
    {
        PIPC_LOG_DEBUG() << "Test case: Invalid reply & valid loan id";
        RequestId requestId;
        loan::LoanId sentLoanId = sendRequestSample(testClient, requestId);

        EXPECT_CALL(replyReceivedCbk, Call);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().requestId     = requestId;
        replyMsg.payload().data          = sentLoanId;
        replyMsg.payload().hasValidReply = false;

        testClient.receiveReply(socket, replyMsg);
    }

    // Case 5: valid reply and invalid loan ID
    {
        PIPC_LOG_DEBUG() << "Test case: Valid reply & invalid loan id";
        EXPECT_CALL(replyReceivedCbk, Call);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data          = 42U;
        replyMsg.payload().hasValidReply = true;

        testClient.receiveReply(socket, replyMsg);
    }

    // Case 6: both reply and loan ID are valid
    {
        PIPC_LOG_DEBUG() << "Test case: Valid reply & valid loan id";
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

// clang-format off
/// @addtogroup LoanClientUntyped_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a void reply.**
///
/// **Test Steps**
///     #. Initialise the client's socket on its network layer.
///     #. Receive a void reply under different cases
///         #. Case 1: not connected
///             #. Expect that the callback is not called.
///             #. Construct the reply's payload, add the value 42 inside it.
///             #. Call receiveReply.
///
///         #. Case 2: invalid socket (and session layer in active state)
///             #. Repeat the steps from the previous case, but use an invalid socket object for the receiving the reply message.
///
///         #. Case 3: invalid reply and invalid loan ID
///             #. Repeat the steps from Case 1, but with some differences: the callback is called in this case, and hasValidReply field is set to false. This means that the reply is invalid. Set the payload's data to an invalid loan ID.
///
///         #. Case 4: invalid reply and valid loan ID
///             #. Repeat the steps from the previous case, but instead of the payload's data being sent to 42, use a valid loan ID (that is the request ID).
///
///         #. Case 5: valid reply and invalid loan ID
///             #. Repeat the steps from Case 3, but setting the hasValidReply field to true. This means that the reply is valid.
///
///         #. Case 6: valid reply and valid loan ID
///             #. Repeat the steps from Case 4, but setting the hasValidReply field to true. This means that the reply is valid.
///
/// **Expected Result**
///     #. Expectation is:
///         #. If the connection is active, then the callback is called (regardless of the reply or loan ID state).
///         #. Otherwise, the callback is not called.
///
/// @endverbatim
// clang-format on
TEST_F(LoanClientUntyped_UT, receiveReply_Void)
{
    testClientVoid.getNetworkLayer().init(socket);

    // Case 1: not connected
    {
        PIPC_LOG_DEBUG() << "Test case: Not connected";
        EXPECT_CALL(replyReceivedCallbackVoid, Call).Times(0);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data = 42;
        testClientVoid.receiveReply(socket, replyMsg);
    }

    testClientVoid.getSessionLayer().state_ = LayerState::kValid;

    // Case 2: the socket is invalid
    {
        PIPC_LOG_DEBUG() << "Test case: Invalid socket";
        EXPECT_CALL(replyReceivedCallbackVoid, Call).Times(0);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        network::Socket invalidSocket;
        testClientVoid.receiveReply(invalidSocket, replyMsg);
    }

    // Case 3: both reply and loan ID are invalid
    {
        PIPC_LOG_DEBUG() << "Test case: Invalid reply & invalid loan id";
        EXPECT_CALL(replyReceivedCallbackVoid, Call).Times(1);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data          = 42U;
        replyMsg.payload().hasValidReply = false;
        testClientVoid.receiveReply(socket, replyMsg);
    }

    // Case 4: the reply is invalid and the loan ID is valid
    {
        PIPC_LOG_DEBUG() << "Test case: Invalid reply & valid loan id";
        RequestId requestId;
        loan::LoanId sentLoanId = sendRequestSample(testClientVoid, requestId);

        EXPECT_CALL(replyReceivedCallbackVoid, Call);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().requestId     = requestId;
        replyMsg.payload().data          = sentLoanId;
        replyMsg.payload().hasValidReply = false;

        testClientVoid.receiveReply(socket, replyMsg);
    }

    // Case 5: the reply is valid and the loan ID is invalid
    {
        PIPC_LOG_DEBUG() << "Test case: Valid reply & invalid loan id";
        EXPECT_CALL(replyReceivedCallbackVoid, Call);
        LoanClientUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data          = 42U;
        replyMsg.payload().hasValidReply = true;

        testClientVoid.receiveReply(socket, replyMsg);
    }

    // Case 6: both reply and loan ID are valid
    {
        PIPC_LOG_DEBUG() << "Test case: Valid reply & valid loan id";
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
