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
#include "pipc/ReturnCode.hpp"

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
/// @defgroup LoanClientBase_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanClientBase_UT
///     :id: TS_UT_LoanClientBase
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the rpc LoanClientBase class. It tests a series of operations, namely:
///
///         - the allocation of a loan sample
///             - in standalone mode: it assumes that the sample pool is already created and initialised
///             - in non standalone mode: the sample pool needs to be initialised if not yet initialised
///                 - if sample pool is not initialised and created: allocation fails
///                 - if sample pool is initialised: allocation succeeds
///
///
///         - the getter of the loan client's segment size
///         - sending a request
///             - successfully
///             - if not connected
///             - if sending the data on socket fails
///
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the rpc LoanClientBase class. See extended rationale for more details.
///         - **boundary testing**: applicable. Several methods of the class are tested under certain limits.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the rpc LoanClientBase class are asserted.
///
///     *Extended test techniques rationale*
///
///     - void test::rpc_ut::LoanClientBase_UT::sendRequest(test::rpc_ut::LoanClientBase_UT::TestClient \&loanClientBase, pipc::loan::LoanId \&loanId, pipc::rpc::RequestId \&requestId)
///         - equi class testing: applicable. Identified equi classes:
///             - sending a request
///                 - successfully
///                 - if not connected
///                 - if sending the data on socket fails
///
///
///           In this UT, all the equi classes above are being tested.
///         - boundary testing: not applicable. The method does not involve any numeric values that are not allowed.
///         - interface testing: applicable. The return code of the method is being asserted.
///
///         - pipc::loan::SamplePtr<T> pipc::rpc::LoanClientBase<MaxLoans>::allocate()
///             - equi class testing: applicable. Identified equi classes:
///                 - the allocation of a loan sample
///                     - in standalone mode: it assumes that the sample pool is already created and initialised
///                     - in non standalone mode: the sample pool needs to be initialised if not yet initialised
///
///                 - if sample pool is not initialised and created: allocation fails
///                 - if sample pool is initialised: allocation succeeds
///
///               In this UT, all equi classes are being tested.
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
///     - void pipc::rpc::LoanClientBase<MaxLoans>::init(bool standalone)
///         - equi class testing: applicable.  Identified equi classes:
///             - initialise in standalone mode
///             - initialise in non standalone mode
///
///         - boundary testing: not applicable. It is a getter method.
///         - interface testing: not applicable. The method's return type is void (therefore, it does not return any values).
///
///     - size_t pipc::rpc::LoanClientBase<MaxLoans>::getSegmentSize()
///         - equi class testing: applicable.  Identified equi classes:
///             - resulting value (after rounding up) to its closest multiple of 8, is bigger than the initial value 
///             - resulting value (after rounding up) to its closest multiple of 8, is less than the initial value 
///
///           In this UT, only the first equi class is being tested.
///         - boundary testing: applicable. The first equi class is being tested and thus, the superior limit.
///         - interface testing: applicable. The returned value of the method is being asserted.
///
///     .. doxygengroup:: LoanClientBase_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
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

/// @addtogroup LoanClientBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call init with standalone set to true.**
///
/// **Test Steps**
///     #. Initialise the client.
///     #. Test whether the SamplePool is successfully created by creating a loan sample.
///
/// **Expected Result**
///     #. Client is properly initialised.
///     #. The successful creation of a new loan sample confirms the proper creation of the sample pool. 
///
/// @endverbatim
TEST_F(LoanClientBase_UT, init_Standalone)
{
    initTestClient(true);
    // Test whether the SamplePool is successfully created
    auto sample = testClient.allocate();
    EXPECT_TRUE(sample);
}

/// @addtogroup LoanClientBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call init with a non standalone initialisation.**
///
/// **Test Steps**
///     #. Initialise the provider ID.
///     #. Create and initialise the sample pool:
///         #. Set its path
///         #. Create the sample pool with its permissions and size
///
///     #. Test whether the sample pool is successfully opened after creation.
///
/// **Expected Result**
///     #. Client is properly initialised.
///     #. The creation of the sample pool happens successfully.
///
/// @endverbatim
TEST_F(LoanClientBase_UT, init_NotStandalone)
{
    auto path = MyProviderId.toString(42, 42);
    shmem::Mapping sampleStorage{};
    EXPECT_EQ(sampleStorage.setName(path), pipc::ReturnCode::kOk);
    EXPECT_EQ(sampleStorage.create(O_RDWR, 0666U, 4096UL), pipc::ReturnCode::kOk);

    initTestClient(false);
    // Test whether the SamplePool is successfully opened
    auto sample = testClient.allocate();
    ASSERT_TRUE(sample);
}

/// @addtogroup LoanClientBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Allocating a sample fails.**
///
/// **Test Steps**
///     #. Allocate a loan sample.
///
/// **Expected Result**
///     #. Allocation of the sample fails since the initialization does not take place.
///
/// @endverbatim
TEST_F(LoanClientBase_UT, allocate_Err_NotInitialized)
{
    auto sample = testClient.allocate();
    ASSERT_FALSE(sample);
}

/// @addtogroup LoanClientBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calling getSegmentSize.**
///
/// **Test Steps**
///     #. Assert the current segment size of the client. sampleSize of the testClient is 84 which will be rounded up to 88 to be a multiple of eight.
///     #. Create another client with segment size of 0x1.FFFF.FFFFUL.
///     #. Assert the second client's segment size.
///
/// **Expected Result**
///     #. Expectation is that if the segment size is set not to be divisible by 8, then it'll be rounded up to the closest value that is a multiple of eight.
///
/// @endverbatim
TEST_F(LoanClientBase_UT, getSegmentSize)
{
    // sampleSize of the testClient is 84 which will be rounded up to 88 to be a multiple of eight.
    ASSERT_EQ(testClient.getSegmentSize(), 88 * TestClient::MaxSamples());

    // 0x1.FFFF.FFFFUL is 8.589.934.591 which is not a multiple of eight. This value will be rounded to 8.589.934.592 ==
    // 0x2.0000.0000. Thus the segmentSize is 171798691840 instead of 171798691820.
    TestClient testClientBig{MyProviderId, runtime, 0x1FFFFFFFFUL};
    ASSERT_EQ(testClientBig.getSegmentSize(), 0x200000000UL * TestClient::MaxSamples());
}

/// @addtogroup LoanClientBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send request sample successfully.**
///
/// **Test Steps**
///     #. Initialise the client in standalone mode.
///     #. Expect that the loan sample can be allocated.
///     #. Set the session layer's state to valid.
///     #. Initialise the socket on the network layer.
///     #. Try to send the request, containing the sample and the request ID.
///
/// **Expected Result**
///     #. Expectation is that sending the request works as intended in this case.
///
/// @endverbatim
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

/// @addtogroup LoanClientBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send request sample with error due to the fact that the client is not being connected.**
///
/// **Test Steps**
///     #. Initialise the client in standalone mode.
///     #. Expect that the loan sample can be allocated.
///     #. Do not mention anything about the session layer's current state. This means that no connection is available.
///     #. Initialise the socket on the network layer.
///     #. Try to send the request, containing the sample and the request ID.
///
/// **Expected Result**
///     #. Expectation is that sending the request fails in this case (ending with the kNotConnected code).
///
/// @endverbatim
TEST_F(LoanClientBase_UT, sendRequest_Sample_Err_NotConnected)
{
    initTestClient(true);
    auto sample = testClient.allocate();
    ASSERT_TRUE(sample);
    RequestId requestId;
    ASSERT_EQ(testClient.sendRequest(sample, requestId), ReturnCode::kNotConnected);
}

/// @addtogroup LoanClientBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send request sample with error on socket send.**
///
/// **Test Steps**
///     #. Initialise the client in standalone mode.
///     #. Expect that the loan sample can be allocated.
///     #. Set the session layer's state to valid.
///     #. Initialise the socket on the network layer.
///     #. State that sending will fail with kGeneralError code.
///     #. Try to send the request, containing the sample and the request ID.
///
/// **Expected Result**
///     #. Expectation is that sending the request fails in this case (ending with the kNetworkError code).
///
/// @endverbatim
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
