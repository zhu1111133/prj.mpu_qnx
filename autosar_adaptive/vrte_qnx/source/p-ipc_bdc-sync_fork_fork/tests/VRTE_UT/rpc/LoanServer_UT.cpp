//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// mockins
#include "mockins/pipc/network/Socket.hpp"

// mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"
#include "mocks/pipc/transport/Mock_MsgDispatcher.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/rpc/LoanServer.hpp"
#undef private
#undef protected

// Other includes
#include "MockFunctionWrapper.hpp"
#include "pipc/loan/SamplePool.hpp"

#include <gtest/gtest.h>

using namespace pipc;
using namespace rpc;
using namespace loan;
using namespace rte::mock;
using namespace transport::mock;
using namespace ::testing;
using EndpointId = protocol::EndpointId;

using PtpEndpoint
    = protocol::PtpEndpoint<network::PtpLayer, transport::PtpLayer, session::ProviderPtpLayer, LoanServerPtpLayer<>>;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rpc_ut
{
/**
 * @brief Tests of LoanServer_UT.
 *
 * @todo
 * Old gtest version with some issues running in VRTE,
 * we have to use wrong function signatures in the MockFunctions (values instead of refs for TReply).
 */
/// @defgroup LoanServer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanServer_UT
///     :id: TS_UT_LoanServer
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the rpc LoanServer class. It tests a series of operations, namely:
///
///         - start offering
///         - process the next request at the server level
///             - the standard method
///             - the NoLock variant of the method
///
///         - the server's executor
///         - the class constructor of the LoanServer
///             - with allowed value for the max slots
///             - with a value that exceeds the maximum allowed value for the max slots
///
///         - registering an executor if it's already registered
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the rpc LoanServer class. See extended rationale for more details.
///         - **boundary testing**: applicable. Different superior or inferior limits are involved in testing several public methods of the class.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the rpc LoanServer class are asserted.
///
///     *Extended test techniques rationale*
///
///         - pipc::ReturnCode pipc::rpc::LoanServerUntyped<VoidReply, VoidRequest, RpcRequestsQueueSize>::startOffer()
///             - equi class testing: applicable. Identified equi classes:
///                 - offering if
///                     - the server's executor is registered (returns kOk)
///                     - the server's executor is not registered (returns kNotRegistered)
///
///
///               In this UT, all the equi classes are being tested.
///             - boundary testing: not applicable. The method does not involve any numeric values that are not allowed.
///             - interface testing: applicable. The return code of the method is being asserted.
///
///             - pipc::ReturnCode pipc::queue::SpScQueue<pipc::rpc::RequestMsg<pipc::loan::LoanId>, 64UL>::try\_emplace<pipc::rpc::RequestMsg<pipc::loan::LoanId> \&>(pipc::rpc::RequestMsg<pipc::loan::LoanId> \&args)
///                 - equi class testing: applicable. Identified equi classes:
///                     - emplacing a request into the queue if
///                         - the queue is not full (returns kOk code in this case)
///                         - the queue is full (returns kQueueFull code in this case)
///
///
///                   In this UT, only the first equi class is being tested. The other one is tested in the SpScQueue UT.
///                 - boundary testing: not applicable for the current test. The additional emplace when the queue is full is not tested here, being tested in the SpScQueue UT.
///                 - interface testing: applicable. The return code of the method is being asserted.
///
///         - bool pipc::rpc::LoanServerUntyped<false, false, 64UL>::processNextRequest()
///             - equi class testing: applicable. Identified equi classes:
///                 - process the next request if the queue is empty (will return false)
///                 - process the next request if the queue contains at least one request (will return true)
///
///               In this UT, both equi classes are being tested.
///             - boundary testing: applicable. The first equi class reaches the inferior limit of the queue (when it has no more elements stored in it).
///             - interface testing: applicable. The return value of the method is being asserted.
///
///         - bool pipc::rpc::LoanServerUntyped<false, false, 64UL>::processNextRequest(pipc::utils::NoLock)
///             - equi class testing: applicable. Identified equi classes:
///                 - process the next request if the queue is empty (will return false)
///                 - process the next request if the queue contains at least one request (will return true)
///
///               In this UT, only the first equi class is being tested.
///             - boundary testing: applicable. The first equi class reaches the inferior limit of the queue (when it has no more elements stored in it)
///             - interface testing: applicable. The return value of the method is being asserted.
///
///         - void pipc::rpc::LoanServerUntyped<false, false, 64UL>::execute<false, false>(std::pair<pipc::utils::Placeholder \*, pipc::utils::Placeholder \*> \&dataPtrs)
///             - equi class testing: applicable. Identified equi classes:
///                 - executing with
///                     - non-void request and non-void reply
///                     - void request and non-void reply
///                     - non-void request and void reply
///
///
///               In this UT, all the equi classes above are being tested.
///             - boundary testing: not applicable. The method does not involve any numeric values that are not allowed.
///             - interface testing: not applicable. It is a void method, it does not have a return value.
///
///         - pipc::rpc::LoanServer<...>::LoanServer(const session::ProviderId\& providerId, loan::ServerConfiguration serverConfiguration, rte::IRuntime\& runtime = rte::StandaloneRuntime::GetInstance())
///             - equi class testing: applicable. Identified equi classes:
///                 - constructing the server with an allowed value for the number of slots
///                 - constructing the server with a value that exceeds the maximum allowed slots (that is *PIPC\_MAX\_CONCURRENT\_CLIENT\_REQUESTS*) : in this case, the value for the max slots will be limited to the maximum allowed value.
///
///               In this UT, all the equi classes above are tested.
///             - boundary testing: applicable. In the case of the second equi class above, a bigger value than maximum allowed is given for the max slots
///             - interface testing: not applicable. It is the constructor of the class which does not have a return value.
///
///         - pipc::ReturnCode pipc::rpc::LoanServer<...>::registerExecutor(pipc::utils::Command<...> executor)
///             - equi class testing: applicable. Identified equi classes:
///                 - registering if the server's executor is registered (returns kExecutorAlreadyRegistered)
///                 - registering if the server's executor is not registered (registers the executor in this case and returns the kOk code)
///
///               In this UT, all the equi classes above are tested.
///             - boundary testing: not applicable. The method does not involve any numeric values that are not allowed.
///             - interface testing: applicable. The return code of the method is being asserted.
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
///     .. doxygengroup:: LoanServer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class LoanServer_UT : public ::testing::Test
{
public:
    template<typename T>
    using Optional = utils::Optional<T>;

    /** @brief definition of types to be used as TRequest & TReply for the whole test. */
    using Request_T = uint16_t;
    using Reply_T   = uint32_t;

    LoanServer_UT()
    {
        samplePool.create(0600);
    }

    // Set up a standalone RPC server with a client connected at idx 0
    template<typename TServer>
    void initTestServer(TServer& server)
    {
        server.getTransportLayer().setSrcPort(42);
        server.init(true);

        protocol::EndpointId idx = 0;
        PtpEndpoint* ptpEndpoint = server.endpoint_.allocate(idx);
        ptpEndpoint->getNetworkLayer().init(clientSocket);
        ptpEndpoint->getTransportLayer().init(clientPort, serverPort);
        EXPECT_CALL(clientSocket, getNodeId).WillOnce(Return(clientNodeId));
        // Call process notification with state change kValid (this is needed to open sampleStorage)
        server.getAppLayer()
            .template onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(server.endpoint_,
                                                                                     protocol::LayerStateChange::kValid,
                                                                                     *ptpEndpoint);
    }

    void SetUp()
    {
        // clearing and resetting expectations for the next test
        Mock::VerifyAndClearExpectations(&mockedExecutorRetFunc);
    }

    /** @brief The mocked MsgDispatcher. */
    Mock_MsgDispatcher dispatcher;

    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;
    /** @brief The stubbed socket to the client. */
    network::Socket clientSocket;
    /** @brief The port of the client. */
    transport::Port clientPort = 1;
    /** @brief The node id of the client. */
    network::NodeId clientNodeId = 2;
    /** @brief The port of the server. */
    transport::Port serverPort = 42;
    /** @brief SamplePool (shared memory) for client & server of MyProviderId. */
    loan::SamplePool<Sample<Request_T, Reply_T>, PIPC_MAX_PENDING_RPC_REQUESTS>
        samplePool{static_cast<utils::StringView>(MyProviderId.toString(clientNodeId, clientPort)), PIPC_MAX_PENDING_RPC_REQUESTS};
    /** @brief The creditor. */
    // Creditor<PIPC_MAX_PENDING_RPC_REQUESTS> creditor;
    /** @brief mocked function for Executor. */
    MockFunctionWrapper<void(Reply_T&, const Request_T&)> mockedExecutorRetFunc;
    /** @brief Unit under Test. */
    LoanServer<Reply_T, Request_T> server{MyProviderId, runtime};
};

/// @addtogroup LoanServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to startOffer.**
///
/// **Test Steps**
///     #. Initialise the server.
///     #. Expect that if offering is enabled at this step, the operation fails because no executor is registered on the server.
///     #. Expect that the server's session layer is in valid state.
///     #. Register the server's executor.
///     #. Expect that offering works in this case.
///     #. Expect that the server's session layer is in valid state.
///
/// **Expected Result**
///     #. Expectation is:
///         #. If the server's executor is not registered, then offering is not possible.
///         #. If the server's executor is registered, then offering works.
///
/// @endverbatim
TEST_F(LoanServer_UT, startOffer)
{
    initTestServer(server);
    EXPECT_EQ(server.startOffer(), ReturnCode::kNoExecutorRegistered);
    EXPECT_NE(server.getSessionLayer().getState(), protocol::LayerState::kValid);

    server.registerExecutor(mockedExecutorRetFunc.asCommand());
    EXPECT_CALL(runtime, startOffer);
    EXPECT_EQ(server.startOffer(), ReturnCode::kOk);
    EXPECT_EQ(server.getSessionLayer().getState(), protocol::LayerState::kValid);
}

/// @addtogroup LoanServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to processNextRequest.**
///
/// **Test Steps**
///     #. Initialise the server and register its executor.
///     #. Prepare the pending requests queue for all cases
///         #. Construct the request:
///             #. Set its request id to 0
///             #. Set its data to 0
///             #. Set its session id to 0
///
///         #. Expect that emplacing an element in the queue works (ends in kOk code)
///
///     #. Case 1: the endpoint is valid
///         #. Expect that the request is being sent and the executor is being called.
///         #. Expect that no more requests are available.
///
///     #. Case 2: the queue is empty
///         #. Expect that no more requests are available.
///
/// **Expected Result**
///     #. In each case listed above, the server executor and the processNextRequest method works as intended.
///
/// @endverbatim
TEST_F(LoanServer_UT, processNextRequest)
{
    initTestServer(server);
    server.registerExecutor(mockedExecutorRetFunc.asCommand());

    // Prepare the pending requests queue for all cases
    {
        rpc::LoanServer<Reply_T, Request_T>::RpcRequest request;
        request.requestId = 0U;
        request.data      = 0U;

        // Valid endpoint
        request.sessionId = 0U;
        ASSERT_EQ(server.pendingRequests_.try_emplace(request), ReturnCode::kOk);
    }

    // 1: Valid endpoint
    EXPECT_CALL(mockedExecutorRetFunc, Call);
    EXPECT_CALL(clientSocket, trySend_);
    EXPECT_FALSE(server.processNextRequest());
    // 2: Empty queue
    EXPECT_FALSE(server.processNextRequest());
}

/// @addtogroup LoanServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to processNextRequest, NoLock variant.**
///
/// **Test Steps**
///     #. Initialise the server and register its executor.
///     #. Prepare the pending requests queue for all cases
///         #. Construct the request:
///             #. Set its request id to 0
///             #. Set its data to 0
///             #. Set its session id to 0
///
///
///     #. Case 2: void request and non-void reply
///         #. Repeat the steps above once again, but with a difference. The executor is called only with the second test data element (stored in the initial test array), since the request type is void.
///
///     #. Case 3: non-void request and void reply
///         #. Repeat the steps above once again, but with a difference. The executor is called only with the first test data element (stored in the initial test array), since the reply type is void.
///
///
/// **Expected Result**
///     #. In each case listed above, the server executor and the processNextRequest (NoLock variant) method works as intended.
///
/// @endverbatim
TEST_F(LoanServer_UT, processNextRequest_NoLock)
{
    initTestServer(server);
    server.registerExecutor(mockedExecutorRetFunc.asCommand());

    // Prepare the pending requests queue for all cases
    {
        rpc::LoanServer<Reply_T, Request_T>::RpcRequest request;
        request.requestId = 0U;
        request.data      = 0U;

        // Valid endpoint
        request.sessionId = 0U;
        ASSERT_EQ(server.pendingRequests_.try_emplace(request), ReturnCode::kOk);
    }

    // 1: Valid endpoint
    EXPECT_CALL(mockedExecutorRetFunc, Call);
    EXPECT_CALL(clientSocket, trySend_);
    EXPECT_FALSE(server.processNextRequest(utils::NoLock{}));
    // 2: Empty queue
    EXPECT_FALSE(server.processNextRequest(utils::NoLock{}));
}

/// @addtogroup LoanServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call execute under different scenarios.**
///
/// **Test Steps**
///     #. Initialise the data pointers. Set them to the values that are stored in the initial test array.
///     #. Case 1: non-void request and non-void reply
///         #. Register the executor at the server level.
///         #. Expect that the executor is called with both test data elements (stored in the initial test array).
///         #. Call execute at the server level with the data pointers.
///
///     #. Case 2: void request and non-void reply
///         #. Repeat the steps above once again, but with a difference. The executor is called only with the second test data element (stored in the initial test array), since the request type is void.
///
///     #. Case 3: non-void request and void reply
///         #. Repeat the steps above once again, but with a difference. The executor is called only with the first test data element (stored in the initial test array), since the reply type is void.
///
///
/// **Expected Result**
///     #. In each case listed above, the server executor works as intended.
///
/// @endverbatim
TEST_F(LoanServer_UT, execute)
{
    uint8_t testData[2]{1, 2};
    std::pair<utils::Placeholder*, utils::Placeholder*> dataPtrs;
    dataPtrs.first  = reinterpret_cast<utils::Placeholder*>(&testData[0]);
    dataPtrs.second = reinterpret_cast<utils::Placeholder*>(&testData[1]);

    // Non-void request & non-void reply
    {
        LoanServer<uint8_t, uint8_t> testServer{MyProviderId, runtime};
        MockFunctionWrapper<void(uint8_t&, const uint8_t&)> executor;
        testServer.registerExecutor(executor.asCommand());
        EXPECT_CALL(executor, Call(testData[1], testData[0]));
        testServer.execute(dataPtrs);
    }

    // Void request & non-void reply
    {
        LoanServer<uint8_t, void> testServer{MyProviderId, runtime};
        MockFunctionWrapper<void(uint8_t&)> executor;
        testServer.registerExecutor(executor.asCommand());
        EXPECT_CALL(executor, Call(testData[1]));
        testServer.execute(dataPtrs);
    }

    // Non-void request & void reply
    {
        LoanServer<void, uint8_t> testServer{MyProviderId, runtime};
        MockFunctionWrapper<void(const uint8_t&)> executor;
        testServer.registerExecutor(executor.asCommand());
        EXPECT_CALL(executor, Call(testData[0]));
        testServer.execute(dataPtrs);
    }
}

/// @addtogroup LoanServer_UT_Test_Cases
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
///     #. The client is successfully created and initialised. For the first case, the value for the max slots is being set, while in the second case, it is limited to the maximum allowed value.
///
/// @endverbatim
TEST_F(LoanServer_UT, Constructor_CustomSampleConfig)
{
    loan::ServerConfiguration serverConfig{4U, 10U};
    LoanServer<uint8_t, uint8_t> testServer{MyProviderId, serverConfig, runtime};

    // check a configuration with no. of slots bigger than max supported
    loan::ServerConfiguration serverConfig2{4U, PIPC_MAX_CONCURRENT_CLIENT_REQUESTS + 1};
    LoanServer<uint8_t, uint8_t> testServer2{MyProviderId, serverConfig2, runtime};
}

/// @addtogroup LoanServer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: registerExecutor returns AlreadyRegistered.**
///
/// **Test Steps**
///     #. Call startOffer while no executor is registered.
///     #. Call registerExecutor.
///
/// **Expected Result**
///     #. startOffer returns kNoExecutorRegistered if no executor is registered for the server.
///     #. registerExecutor returns kExecutorAlreadyRegistered if the executor is already registered for the server.
///
/// @endverbatim
TEST_F(LoanServer_UT, registerExecutor_AlreadyRegistered)
{
    initTestServer(server);
    EXPECT_EQ(server.startOffer(), ReturnCode::kNoExecutorRegistered);
    EXPECT_NE(server.getSessionLayer().getState(), protocol::LayerState::kValid);

    server.registerExecutor(mockedExecutorRetFunc.asCommand());
    EXPECT_EQ(server.registerExecutor(mockedExecutorRetFunc.asCommand()), ReturnCode::kExecutorAlreadyRegistered);
}

} // namespace rpc_ut
} // namespace test
