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
/// @defgroup LoanClientFireAndForget_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanClientFireAndForget_UT
///     :id: TS_UT_LoanClientFireAndForget
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the rpc LoanClientFireAndForget class. It tests a series of operations, namely:
///
///         - the allocation of a loan sample
///         - sending a request
///             - containing size\_t data
///             - containing a loan sample
///
///         - checking the constructor of the class under different scenarios
///
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the rpc ClientFireAndForget class. See extended rationale for more details.
///         - **boundary testing**: applicable. Several methods of the class are tested under certain limits.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the rpc ClientFireAndForget class are asserted.
///
///     *Extended test techniques rationale*
///
///     - pipc::ReturnCode pipc::rpc::LoanClientFireAndForget<TRequest, MaxLoans>::sendRequest(const TRequest \&request)
///         - equi class testing: applicable. Identified equi classes:
///             - sending a request (successfully)
///                 - containing size\_t data
///                 - containing a loan sample
///
///             - sending a request (failing)
///                 - invalid request or request ID
///
///
///           In this UT, the first equi class with all its subcases is being tested.
///         - boundary testing: not applicable. The method does not involve any numeric values that are not allowed.
///         - interface testing: applicable. The return code of the method is being asserted.
///
///         - pipc::loan::SamplePtr<TRequest> pipc::rpc::LoanClientFireAndForget<TRequest, MaxLoans>::allocate()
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
///     - pipc::rpc::LoanClientFireAndForget<TRequest, MaxLoans>::LoanClientFireAndForget(const pipc::session::ProviderId \&providerId, pipc::rte::IRuntime \&runtime = rte::StandaloneRuntime::GetInstance())
///         - equi class testing: applicable. Identified equi classes:
///             - use an allowed value for the max slots (between 0 and *PIPC\_MAX\_CONCURRENT\_CLIENT\_REQUESTS*)
///             - use a value bigger than maximum allowed for the max slots (above *PIPC\_MAX\_CONCURRENT\_CLIENT\_REQUESTS*) 
///
///           In this UT, both equi classes are being tested. The case when the value is less than 0 is not possible, because the data type is size\_t, which allows only positive values.
///         - boundary testing: applicable. In the second equi class, a value bigger than maximum allowed is used (thus, the max slots value will be set to the maximum allowed value, that is *PIPC\_MAX\_CONCURRENT\_CLIENT\_REQUESTS*)
///         - interface testing: not applicable. It is the constructor of the class, which does not return anything.
///
///     .. doxygengroup:: LoanClientFireAndForget_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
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

/// @addtogroup LoanClientFireAndForget_UT_Test_Cases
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
TEST_F(LoanClientFireAndForget_UT, allocate)
{
    LoanClientFireAndForget<size_t> testClient{MyProviderId, runtime};
    initTestClient(testClient);
    loan::SamplePtr<size_t> sample = testClient.allocate();
    ASSERT_TRUE(sample);
}

/** @test Send a request with size_t input data. */
/// @addtogroup LoanClientFireAndForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send request with size_t input data.**
///
/// **Test Steps**
///     #. Initialise the client.
///     #. Set the session layer's state to valid.
///     #. Initialise the socket on the network layer.
///     #. Try to send the first request, containing the sample and the request ID.
///     #. Try to send the second request, that is identic to the first one.
///
/// **Expected Result**
///     #. The first request will be sent, as the max sample count is not reached yet.
///     #. Second request shall fail at allocation (the max sample count is now reached).
///
/// @endverbatim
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

/// @addtogroup LoanClientFireAndForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Forward call to sendRequest with sample ptr.**
///
/// **Test Steps**
///     #. Initialise the client.
///     #. Initialise the socket on the network layer of the client.
///     #. Set the client's session layer's state to valid.
///     #. Try to send the request.
///
/// **Expected Result**
///     #. The request is sent successfully.
///
/// @endverbatim
TEST_F(LoanClientFireAndForget_UT, sendRequest_Sample)
{
    LoanClientFireAndForget<size_t> testClient{MyProviderId, runtime};
    initTestClient(testClient);
    testClient.getNetworkLayer().init(socket);
    testClient.getSessionLayer().state_ = LayerState::kValid;

    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(testClient.sendRequest(testClient.allocate()), ReturnCode::kOk);
}

/// @addtogroup LoanClientFireAndForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Constructor with stride and no. of slots provided. Just for coverage purposes.**
///
/// **Test Steps**
///     #. Initialise the client configuration.
///     #. Initialise the client with its provider ID, client configuration and runtime.
///     #. Repeat the steps above once again, but with a configuration that contains a bigger value than allowed for max slots.
///
/// **Expected Result**
///     #. The client is successfully created and initialised.
///
/// @endverbatim
TEST_F(LoanClientFireAndForget_UT, Constructor_CustomSampleConfig)
{
    loan::ClientConfiguration clientConfig{4U, 10U};
    LoanClientFireAndForget<size_t> testClient{MyProviderId, clientConfig, runtime};

    // use a value bigger than allowed for max slots
    loan::ClientConfiguration clientConfig2{4U, PIPC_MAX_CONCURRENT_CLIENT_REQUESTS + 5U};
    LoanClientFireAndForget<size_t> testClient2{MyProviderId, clientConfig2, runtime};

}

} // namespace rpc_ut
} // namespace test
