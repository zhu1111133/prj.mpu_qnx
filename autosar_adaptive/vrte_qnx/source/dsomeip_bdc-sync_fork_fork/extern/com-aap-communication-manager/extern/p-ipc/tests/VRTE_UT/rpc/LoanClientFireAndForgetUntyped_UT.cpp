//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024  ETAS GmbH & DENSO Corporation. All rights reserved.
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
#include "pipc/rpc/LoanClientFireAndForgetUntyped.hpp"
#undef private
#undef protected

// Regular includes
#include "RpcUtils.hpp"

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
// clang-format off
/// @defgroup LoanClientFireAndForgetUntyped_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanClientFireAndForgetUntyped_UT
///     :id: TS_UT_LoanClientFireAndForgetUntyped
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the rpc LoanClientFireAndForgetUntyped class. It tests a series of operations, namely:
///
///         - performing registration of the client
///         - sending a request with different forwarded loan samples
///             - with rvalue reference
///             - with rvalue reference and NoLock enabled
///             - with lvalue reference
///
///         - receive reply if:
///             - not connected
///             - socket is invalid (use an invalid socket, that is not initialised nor connected)
///             - receive successful (set for this step the loan ID to the current sequence count)
///             - invalid loan ID (this is reproduced by the previous case when the current sequence count is the maximum allowed value for the loan ID)
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the rpc ClientFireAndForget class. See extended rationale for more details.
///         - **boundary testing**: applicable. The superior limit is reached in the case when the reply that is received contains an invalid loan ID. See extended rationale for more details.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the rpc ClientFireAndForget class are asserted.
///
///     *Extended test techniques rationale*
///
///     - pipc::ReturnCode pipc::rpc::LoanClientFireAndForgetUntyped<MaxLoans>::sendRequest(pipc::loan::SamplePtr<pipc::utils::Placeholder> \&\&sample, pipc::utils::NoLock)
///         - equi class testing: applicable. Identified equi classes:
///             - sending a request with different forwarded loan samples
///                 - with rvalue reference
///                 - with rvalue reference and NoLock enabled
///                 - with lvalue reference
///
///             - request{nullptr} or invalid: the sending will fail in this case
///             - requestId{nullptr} or invalid: the sending will fail in this case
///
///         In this UT, the first equi class with all its sub cases is being tested.
///
///         - boundary testing: not applicable. The method does not involve any numeric values that are not allowed.
///         - interface testing: applicable. The return code of the method is being asserted.
///
///         - void pipc::rpc::Client<TReply, TRequest>::ReceiveReply(pipc::rpc::Client<TReply, TRequest> &obj, pipc::network::mockin::Socket \&socket, pipc::transport::Datagram<pipc::rpc::ReplyMsg<TReply>> \&msg)
///             - equi class testing: applicable. Identified equi classes:
///                 - receive reply if:
///                     - not connected
///                     - socket is invalid (use an invalid socket, that is not initialised nor connected)
///                     - receive successful (set for this step the loan ID to the current sequence count)
///                     - invalid loan ID (this is reproduced by the previous case when the current sequence count is the maximum allowed value for the loan ID)
///
///
///             In this UT, all equi classes above are tested.
///             - boundary testing: the superior limit is reached in the last sub class (when the current sequence count is the maximum allowed value for the loan ID)
///             - interface testing: not applicable. The method is not returning anything (being void method).
///
///         - pipc::loan::mockin::SamplePtr<pipc::utils::Placeholder> pipc::rpc::mock::Mock\_LoanClientFireAndForgetUntyped<12UL>::allocate()
///             - equi class testing: applicable. Identified equi classes:
///                 - the allocation of a loan sample
///                     - in standalone mode: it assumes that the sample pool is already created and initialised
///                     - in non standalone mode: the sample pool needs to be initialised if not yet initialised
///
///                 - if sample pool is not initialised and created: allocation fails
///                 - if sample pool is initialised: allocation succeeds
///
///             In this UT, the client is initialised in standalone mode for all tests, thus only the first subclass is being tested.
///             - boundary testing: not applicable. The method does not accept any numeric input.
///             - interface testing: applicable. The return code of the method is being asserted.
///
///     - TTransportLayer \&pipc::protocol::EndpointBase<...>::getSessionLayer()
///         - equi class testing: not applicable. the method just fetches the current session layer.
///         - boundary testing: not applicable. It is a getter method.
///         - interface testing: not applicable. The method gives access to some specific methods and fields (for example, for this test, its state field)
///
///     - pipc::rte::UserEndpoint<TAppLayer>::NetworkLayer \&pipc::rte::User<TAppLayer>::getNetworkLayer()
///         - equi class testing: not applicable. the method just fetches the current network layer.
///         - boundary testing: not applicable. It is a getter method.
///         - interface testing: not applicable. The method gives access to some specific methods and fields (for example, for this test, its init method)
///
///     .. doxygengroup:: LoanClientFireAndForgetUntyped_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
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

/// @addtogroup LoanClientFireAndForgetUntyped_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call doRegistration.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID, callback and runtime.
///     #. Expect that the client has a dispatcher and its dispatcher has a callback.
///     #. Perform the registration for the client.
///
/// **Expected Result**
///     #. Client is successfully registered after correct initialisation.
///
/// @endverbatim
TEST_F(LoanClientFireAndForgetUntyped_UT, doRegistration)
{
    EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
    EXPECT_CALL(dispatcher, registerCbk).WillRepeatedly(Return(42));
    EXPECT_CALL(runtime, registerUser);
    testClient.doRegistration();
}

/// @addtogroup LoanClientFireAndForgetUntyped_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call sendRequest with different forwarded sample pointers.**
///
/// **Test Steps**
///     #. Allocate a loan sample from the client.
///     #. Send some requests:
///         #. The first one: by moving the reference (object is destructed after passed as parameter; rvalue reference)
///         #. The second one: with the respect to the first one, but in addition, with the NoLock as second parameter
///         #. The last one: normally (with lvalue reference)
///
/// **Expected Result**
///     #. Allocation of the sample ptr succeeds and sending the requests works fine in all the 3 cases above.
///
/// @endverbatim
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

/// @addtogroup LoanClientFireAndForgetUntyped_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Wrapper for ReceiveReply. Just for coverage.**
///
/// **Test Steps**
///     #. Create and initialise the object for storing the message.
///     #. Call ReceiveReply on the current client with its socket and the object above.
///
/// **Expected Result**
///     #. Reply is received for a correct message and a properly initialised client object.
///
/// @endverbatim
TEST_F(LoanClientFireAndForgetUntyped_UT, ReceiveReply)
{
    transport::Datagram<ReplyMsg<LoanId>> msg;

    LoanClientFireAndForgetUntyped<>::ReceiveReply(testClient, socket, msg);
}

// clang-format off
/// @addtogroup LoanClientFireAndForgetUntyped_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive reply under different cases.**
///
/// **Test Steps**
///     #. Initialise the socket on the network layer of the client.
///     #. Receive reply if:
///         #. Not connected
///         #. Socket is invalid (use an invalid socket, that is not initialised nor connected)
///         #. Receive successful (set for this step the loan ID to the current sequence count)
///         #. Invalid loan ID (this is reproduced by the previous case when the current sequence count is the maximum allowed value for the loan ID)
///
///     #. For all the cases above, initialise the objects that are used, namely:
///         #. the reply message, which will store the reply (if the receive of the reply is successful)
///         #. the invalid socket (only in the second sub case)
///
///
/// **Expected Result**
///     #. Reply is received only in the third case. In the rest of the cases, due to invalid parameters and no connection, the reply won't be received.
///
/// @endverbatim
// clang-format on
TEST_F(LoanClientFireAndForgetUntyped_UT, receiveReply)
{
    testClient.getNetworkLayer().init(socket);

    {
        PIPC_LOG_DEBUG() << "Test case: Not connected";
        LoanClientFireAndForgetUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data = 42;
        testClient.receiveReply(socket, replyMsg);
    }

    testClient.getSessionLayer().state_ = LayerState::kValid;

    {
        PIPC_LOG_DEBUG() << "Test case: Invalid socket";
        LoanClientFireAndForgetUntyped<>::ReplyDatagram replyMsg;
        network::Socket invalidSocket;
        testClient.receiveReply(invalidSocket, replyMsg);
    }

    {
        PIPC_LOG_DEBUG() << "Test case: Receive successful";
        loan::LoanId sentLoanId = sendRequestSample();

        LoanClientFireAndForgetUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().requestId = sentLoanId.getSeqCnt();
        replyMsg.payload().data      = sentLoanId;

        testClient.receiveReply(socket, replyMsg);
    }

    {
        PIPC_LOG_DEBUG() << "Test case: Invalid loan id";
        LoanClientFireAndForgetUntyped<>::ReplyDatagram replyMsg;
        replyMsg.payload().data = 42;
        testClient.receiveReply(socket, replyMsg);
    }
}

} // namespace rpc_ut
} // namespace test
