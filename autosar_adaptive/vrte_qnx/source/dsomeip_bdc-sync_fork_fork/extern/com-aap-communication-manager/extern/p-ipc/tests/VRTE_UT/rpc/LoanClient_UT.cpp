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
/// @defgroup LoanClient_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanClient_UT
///     :id: TS_UT_LoanClient
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the rpc LoanClient class. It tests a series of operations, namely:
///
///         - the allocation of a loan sample
///         - sending a request
///             - containing size\_t data
///             - containing a sample
///                 - both standard and NoLock variants of the method are tested
///
///             - containing void data
///
///         - checking the constructor of the class under different scenarios
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the rpc LoanClient class. See extended rationale for more details.
///         - **boundary testing**: applicable. Several methods of the class are tested under certain limits.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the rpc LoanClient class are asserted.
///
///     *Extended test techniques rationale*
///
///     - pipc::ReturnCode pipc::rpc::LoanClient<...>::sendRequest(const T \&request, pipc::rpc::RequestId \&requestId)
///         - equi class testing: applicable. Identified equi classes:
///             - sending a request
///                 - containing size\_t data
///                 - containing a sample
///                     - both standard and NoLock variants of the method are tested
///
///                 - containing void data
///
///             - sending a request (failing)
///                 - invalid request or request ID
///
///
///           In this UT, the first equi class with all its sub cases is being tested.
///         - boundary testing: not applicable. The method does not use any numeric values that are not allowed as input.
///         - interface testing: applicable. The return code of the method is being asserted.
///
///         - pipc::loan::SamplePtr<TRequest> pipc::rpc::LoanClient<TReply, TRequest, MaxLoans>::allocate()
///             - equi class testing: applicable. Identified equi classes:
///                 - allocation succeeds
///                 - allocation fails (due to internal error)
///
///               In this UT, only the first equi class is tested.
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
///     - pipc::rpc::LoanClient<...>::LoanClient(const pipc::session::ProviderId \&providerId, const pipc::rpc::LoanClient<...>::ReplyReceivedCbk \&replyReceivedCbk, pipc::rte::IRuntime \&runtime = rte::StandaloneRuntime::GetInstance())
///         - equi class testing: applicable. Identified equi classes:
///             - use an allowed value for the max slots (between 0 and *PIPC\_MAX\_CONCURRENT\_CLIENT\_REQUESTS*)
///             - use a value bigger than maximum allowed for the max slots (above *PIPC\_MAX\_CONCURRENT\_CLIENT\_REQUESTS*) 
///
///           In this UT, both equi classes are being tested. The case when the value is less than 0 is not possible, because the data type is size\_t, which allows only positive values.
///         - boundary testing: applicable. In the second equi class, a value bigger than maximum allowed is used (thus, the max slots value will be set to the maximum allowed value, that is *PIPC\_MAX\_CONCURRENT\_CLIENT\_REQUESTS*)
///         - interface testing: not applicable. It is the constructor of the class, which does not return anything.
///
///     .. doxygengroup:: LoanClient_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class LoanClient_UT : public ::testing::Test
{
public:
    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The stubbed socket. */
    network::Socket socket;
};

/// @addtogroup LoanClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Allocate a loan sample for the client.**
///
/// **Test Steps**
///     #. Initialise the client with its provider ID and its callback.
///     #. Allocate a loan sample for the client.
///
/// **Expected Result**
///     #. The allocation of the sample works accordingly for a valid client.
///
/// @endverbatim
TEST_F(LoanClient_UT, allocate)
{
    MockFunctionWrapper<void(SamplePtr<size_t>&&, RequestId, bool)> replyReceivedCbk;
    rte::App<LoanClient<size_t, size_t>> testClient{MyProviderId, replyReceivedCbk.asCommand()};
    loan::SamplePtr<size_t> sample = testClient.allocate();
    ASSERT_TRUE(sample);
}

/// @addtogroup LoanClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send a request with size_t input data.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID and callback.
///     #. Set the client's session layer's state to valid.
///     #. Initialise the socket on the network layer of the client.
///     #. Construct the message: set its request ID to 42.
///     #. Try to send the request.
///     #. Send one more request.
///
/// **Expected Result**
///     #. The first request will be sent, as the max sample count is not reached yet.
///     #. Second request shall fail at allocation (the max sample count is now reached).
///     #. Disconnect notification will be sent upon destruction of the object.
///
/// @endverbatim
TEST_F(LoanClient_UT, sendRequest_Size_t)
{
    MockFunctionWrapper<void(const utils::Optional<void>&, RequestId, bool)> replyReceivedCbk;
    rte::App<LoanClient<void, size_t, 1UL>> testClient{MyProviderId, replyReceivedCbk.asCommand()};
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

/// @addtogroup LoanClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Forward call to sendRequest with sample ptr.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID and callback.
///     #. Initialise the socket on the network layer of the client.
///     #. Set the client's session layer's state to valid.
///     #. Construct the message.
///     #. Try to send the request.
///
/// **Expected Result**
///     #. Two messages will be sent: one for the request and the other one for disconnecting.
///
/// @endverbatim
TEST_F(LoanClient_UT, sendRequest_Sample)
{
    MockFunctionWrapper<void(SamplePtr<size_t>&&, RequestId, bool)> replyReceivedCbk;
    rte::App<LoanClient<size_t, size_t>> testClient{MyProviderId, replyReceivedCbk.asCommand()};
    testClient.getNetworkLayer().init(socket);
    testClient.getSessionLayer().state_ = LayerState::kValid;
    RequestId requestId;
    // Two messages sent:
    // One for sending the request, the other for disconnecting
    EXPECT_CALL(socket, trySend_).Times(2);
    ASSERT_EQ(testClient.sendRequest(testClient.allocate(), requestId), ReturnCode::kOk);
}

/// @addtogroup LoanClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Forward call to sendRequest with sample ptr (NoLock variant).**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID and callback.
///     #. Initialise the socket on the network layer of the client.
///     #. Set the client's session layer's state to valid.
///     #. Construct the message.
///     #. Try to send the request (using the NoLock variant of the method).
///
/// **Expected Result**
///     #. Two messages will be sent: one for the request and the other one for disconnecting.
///
/// @endverbatim
TEST_F(LoanClient_UT, sendRequest_Sample_NoLock)
{
    MockFunctionWrapper<void(SamplePtr<size_t>&&, RequestId, bool)> replyReceivedCbk;
    rte::App<LoanClient<size_t, size_t>> testClient{MyProviderId, replyReceivedCbk.asCommand()};
    testClient.getNetworkLayer().init(socket);
    testClient.getSessionLayer().state_ = LayerState::kValid;
    RequestId requestId;
    // Two messages sent:
    // One for sending the request, the other for disconnecting
    EXPECT_CALL(socket, trySend_).Times(2);
    ASSERT_EQ(testClient.sendRequest(testClient.allocate(), requestId, utils::NoLock{}), ReturnCode::kOk);
}

/// @addtogroup LoanClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send a request without input data.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID and callback.
///     #. Set the client's session layer's state to valid.
///     #. Initialise the socket on the network layer of the client.
///     #. Try to send the request.
///     #. Send one more request.
///
/// **Expected Result**
///     #. The first request will be sent, as the max sample count is not reached yet.
///     #. Second request shall fail at allocation (the max sample count is now reached).
///     #. Disconnect notification will be sent upon destruction of the object.
///
/// @endverbatim
TEST_F(LoanClient_UT, sendRequest_Void)
{
    MockFunctionWrapper<void(SamplePtr<size_t>&&, RequestId, bool)> replyReceivedCbk;
    rte::App<LoanClient<size_t, void, 1UL>> testClient{MyProviderId, replyReceivedCbk.asCommand()};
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

/// @addtogroup LoanClient_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Construction of the loan client with stride and no. of slots provided.**
///
/// **Test Steps**
///     #. Construct the first client: parameters are in normal ranges.
///     #. Construct the second client: use a configuration with number of slots bigger than maximum supported value (*PIPC\_MAX\_CONCURRENT\_CLIENT\_REQUESTS*).
///
/// **Expected Result**
///     #. The first object is initialised normally.
///     #. The second object will also be initialised but with its slots number limited to the maximum supported value (*PIPC\_MAX\_CONCURRENT\_CLIENT\_REQUESTS*).
///
/// @endverbatim
TEST_F(LoanClient_UT, Constructor_CustomSampleConfig)
{
    loan::ClientConfiguration clientConfig{4U, 10U};
    MockFunctionWrapper<void(SamplePtr<size_t>&&, RequestId, bool)> replyReceivedCbk;
    rte::App<LoanClient<size_t, size_t>> testClient{MyProviderId, replyReceivedCbk.asCommand(), clientConfig};

    // check a configuration with no. of slots bigger than max supported
    loan::ClientConfiguration clientConfig2{4U, PIPC_MAX_CONCURRENT_CLIENT_REQUESTS + 1};
    rte::App<LoanClient<size_t, size_t>> testClient2{MyProviderId, replyReceivedCbk.asCommand(), clientConfig2};
}

} // namespace rpc_ut
} // namespace test
