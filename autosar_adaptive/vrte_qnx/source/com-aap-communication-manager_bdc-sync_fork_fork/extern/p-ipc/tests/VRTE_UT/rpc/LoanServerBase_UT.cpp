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

// Mockins etc.
#include "mockins/pipc/loan/Debitor.hpp"
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"
// HINT: Need to fake ProviderPtmpLayer to get rid of the move assignment
// affecting the mocked-in Debitor in LoanPublisherPtpLayer
#include "fakes/pipc/session/ProviderPtmpLayer.hpp"

// Mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"
#include "pipc/ReturnCode.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/LoanServerBase.hpp"
#undef private
#undef protected

// Regular includes
#include "MockFunctionWrapper.hpp"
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
/// @defgroup LoanServerBase_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanServerBase_UT
///     :id: TS_UT_LoanServerBase
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the rpc LoanServerBase class. It tests a series of operations, namely:
///
///         - getting the next pending request at the server level
///         - invalidate the pending requests at the server level
///         - checking the valid and invalid requests counter
///         - reply if
///             - the operation is ending successfully
///             - the sending of the message fails
///             - the endpoint is not valid
///
///         - receiving request
///         - performing registration 
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the rpc LoanServerBase class. See extended rationale for more details.
///         - **boundary testing**: applicable. Different superior or inferior limits are involved in testing several public methods of the class.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the rpc LoanServerBase class are asserted.
///
///     *Extended test techniques rationale*
///
///         - pipc::ReturnCode test::rpc\_ut::LoanServerBase\_UT::TestServer::getNextPendingRequest<uint64\_t, uint64\_t>(pipc::rpc::RequestMsg<pipc::loan::LoanId> \&request, std::pair<uint64_t \*, uint64_t \*> \&dataPtrs, pipc::utils::NoLock)
///             - equi class testing: applicable. Identified equi classes:
///                 - the requests queue is empty: popping will end with code kQueueEmpty
///                 - the requests queue is not empty: popping will succeed and the next pending request is fetched
///
///               In this UT, both equi classes are being tested.
///             - boundary testing: applicable. In the first equi class, the inferior limit is reached when trying to pop from an empty queue.
///             - interface testing: applicable. The method's return code is asserted.
///
///         - void test::rpc\_ut::LoanServerBase\_UT::TestServer::receiveRequest(pipc::rte::IApp::Socket \&socket, pipc::transport::Datagram<pipc::rpc::RequestMsg<pipc::loan::LoanId>> msg)
///             - equi class testing: applicable. Identified equi classes:
///                 - receiving if
///                     - the socket is invalid
///                     - the loan is invalid
///                     - the session ID is invalid
///                     - the total requests queue is full
///                     - the pending requests queue is full
///                     - not offering
///
///
///               In this UT, all the equi classes above are being tested.
///             - boundary testing: applicable. The pending requests queue is filled and after it's full, the attempt to add another pending request will end with the kQueueFull code.
///             - interface testing: applicable. Even if the method hasn't a return code or value, the counters that it internally manages are asserted.
///
///         - void test::rpc_ut::LoanServerBase_UT::TestServer::reply(pipc::rpc::RequestMsg<pipc::loan::LoanId> rpcRequest, bool valid, bool isApError)
///             - equi class testing: applicable. Identified equi classes:
///                 - reply if
///                     - request's endpoint is still valid (in this case, the reply is sent and the counter for the valid requests is decremented)
///                     - request's endpoint is not valid anymore (in this case, reply is not sent and the counter for the invalid requests is decremented)
///
///
///             - boundary testing: applicable. all the valid requests are consumed (are sent a reply) until the valid requests counter reaches its minimum value (that is 0).
///             - interface testing: applicable. Even if the method hasn't a return code or value, the counters that it internally manages are asserted.
///
///         - void test::rpc_ut::LoanServerBase_UT::TestServer::invalidatePendingRequests(pipc::session::SessionId sessionId, pipc::utils::NoLock)
///             - equi class testing: applicable. Identified equi classes:
///                 - invalidate the pending requests if
///                     - there are pending requests
///                         - the session ID of the disconnected client does not match the session ID of the request: then the request is preserved
///                         - the session ID of the disconnected client matches the session ID of the request, then:
///                             - the valid requests counter is decremented
///                             - the invalid requests counter is incremented
///
///
///                     - there are no more pending requests
///
///
///               In this UT, all the equi classes above are being tested.
///             - boundary testing: applicable. When there are no more pending requests to be invalidated:
///                 - the counter for the valid requests reaches its inferior limit (that is 0)
///                 - the counter for the invalid requests almost reaches its superior limit (that is *PIPC\_MAX\_PENDING\_RPC\_REQUESTS*)
///
///             - interface testing: applicable. Even though the return type of the method is void, the correct behavior of the method is asserted by checking the values of the counters.
///
///         - void test::rpc_ut::LoanServerBase_UT::TestServer::doRegistration()
///             - equi class testing: applicable. Identified equi classes:
///                 - perform registration if
///                     - the port is invalid
///                     - the port is valid
///                         - registration succeeds
///                         - registration fails due to internal error
///
///
///
///               In this UT, only the second sub case is being tested.
///             - boundary testing: not applicable. The port that is used has a valid value.
///             - interface testing: not applicable. The method does not return a value.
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
///     .. doxygengroup:: LoanServerBase_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class LoanServerBase_UT : public ::testing::Test
{
public:
    using TestServer = LoanServerBase<>;

    LoanServerBase_UT()
    {
        testServer.getTransportLayer().setSrcPort(42);
        testServer.init(true);

        protocol::EndpointId idx = 0;
        auto ptpEndpoint         = testServer.endpoint_.allocate(idx);
        ptpEndpoint->getNetworkLayer().init(socket);
        ptpEndpoint->getTransportLayer().init(42, 42);
    }

    /** @brief The mocked MsgDispatcher. */
    transport::MsgDispatcher dispatcher;

    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The stubbed socket. */
    network::Socket socket;

    /** @brief Unit under Test. */
    LoanServerBase<> testServer{MyProviderId, runtime, 16, 8};
};

/// @addtogroup LoanServerBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to getNextPendingRequest.**
///
/// **Test Steps**
///     #. Construct the data array. Get the placeholder.
///     #. Get the next pending request. This involves the popping from the empty queue (because there are no pending requests at the moment).
///        Thus, the return code of the operation is kQueueEmpty.
///     #. Construct the request:
///         #. Set its request id to 0
///         #. Set its data to 0
///         #. Set its session id to 0
///
///     #. Emplace the request in the queue.
///     #. Get the debitor from the current server endpoint's app layer.
///     #. State that the debitor will once restitute the loan, which is the placeholder.
///     #. Expect that by calling the method for getting the next pending request at this moment works fine (return code kOk is yielded).
///     #. Expect that the data that is being extracted from the request corresponds to the initial data.
///
/// **Expected result**
///     #. Expectation is that:
///         #. No pending request is available when the queue is empty (kQueueEmpty is returned)
///         #. Pending request is available and data extracted from the request is correctly created when the queue is not empty (kOk is returned)
///
/// @endverbatim
TEST_F(LoanServerBase_UT, getNextPendingRequest)
{
    std::pair<uint64_t*, uint64_t*> dataPtrs;
    uint64_t data[2];
    utils::Placeholder& placeholder = *reinterpret_cast<utils::Placeholder*>(data);
    TestServer::RpcRequest request;

    // Pop from empty queue
    EXPECT_EQ(testServer.getNextPendingRequest(request, dataPtrs, utils::NoLock{}), ReturnCode::kQueueEmpty);

    // Get a request
    request.requestId = 0U;
    request.data      = 0U;
    request.sessionId = 0U;
    testServer.pendingRequests_.try_emplace(request);
    auto& debitor = testServer.endpoint_.get(0U)->getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getDebitor();
    EXPECT_CALL(debitor, getRawPtr).WillOnce(Return(&placeholder));
    EXPECT_EQ(testServer.getNextPendingRequest(request, dataPtrs, utils::NoLock{}), ReturnCode::kOk);
    EXPECT_EQ(dataPtrs.first, &data[0]);
    EXPECT_EQ(dataPtrs.second, &data[1]);
}

/// @addtogroup LoanServerBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to invalidatePendingRequests (noLock variant, for coverage purposes).**
///
/// **Test Steps**
///     #. Call the method.
///
/// **Expected result**
///     #. Expectation is that the method works fine.
///
/// @endverbatim
TEST_F(LoanServerBase_UT, invalidatePendingRequests)
{
    testServer.invalidatePendingRequests(1U, utils::NoLock{});
}

/// @addtogroup LoanServerBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls sequences to check the counters.**
///
/// **Test Steps**
///     #. Construct the request:
///         #. Set its request id to 0
///         #. Set its data to 0
///         #. Set its session id to 0
///
///     #. State that the server is offering.
///     #. Allocate the endpoint for the server and then:
///         #. On its network layer, initialise the socket
///         #. On its transport layer, set both destination and source ports to 42
///
///     #. Set the session ID on the message's payload to 0.
///     #. Fetch the debitor from the server's endpoint's app layer.
///     #. Expect that the debitor restitutes the loan continuously.
///     #. Test some receive and reply sequences, as follows:
///         #. Case 1: receive a valid request and reply to it
///             #. Expect that both valid and invalid request counters are set to 0 at this moment.
///             #. Install the request received callback on the server level and expect that it is called.
///             #. Call receive request. Expect that the request is valid (thus, the valid request counter is incremented by 1 and the invalid request counter remains as it is at this step).
///             #. Process the next call sequence:
///                 #. Reply to the given request. State that it is valid and there is no app error.
///                 #. Now that the request is consumed and given a reply, the counters for both valid and invalid requests should be set to 0.
///
///
///         #. Case 2: receive overflow and disconnection
///             #. Install the request received callback on the server level and expect that it is called.
///             #. Expect that both valid and invalid request counters are set to 0 at this moment.
///             #. Receive *PIPC\_MAX\_PENDING\_RPC\_REQUESTS*. Expect the same number of calls also for the server callback.
///             #. Now, expect that the valid requests counter is set to *PIPC\_MAX\_PENDING\_RPC\_REQUESTS*.
///             #. Attempt to receive a new request: this will lead to disconnection.
///             #. Invalidate the pending requests above.
///             #. Now, expect that the valid requests counter is set to 0, and the invalid requests counter is set to *PIPC\_MAX\_PENDING\_RPC\_REQUESTS* (because of the previous step).
///             #. Try to receive another request (which will fail because the requests are invalidated)
///             #. Now try to get the next pending request. This will end in ReturnCode::kQueueEmpty because all the requests were invalidated.
///             #. In the end, check the value of the invalid requests counter (that should be *PIPC\_MAX\_PENDING\_RPC\_REQUESTS* \- 1 in this case).
///
///         #. Last case:
///             #. Install the request received callback on the server level and expect that it is called.
///             #. Call receive request. Expect that:
///                 #. The valid requests counter is now increased to 1
///                 #. The invalid requests counter is now decreased with 1
///
///             #. Get the next pending request. This will lead to a valid requests counter increased with 1. Check that the invalid requests counter remains the same as above.
///             #. Expect that there are no more pending requests.
///             #. Invalidate the pending requests. This will lead to:
///                 #. The valid requests counter set to 0
///                 #. The invalid requests counter set to *PIPC\_MAX\_PENDING\_RPC\_REQUESTS*
///
///             #. Disconnect and send a reply.
///             #. Expect that:
///                 #. The valid requests counter set to 0
///                 #. The invalid requests counter set to *PIPC\_MAX\_PENDING\_RPC\_REQUESTS* - 1
///
///
///
/// **Expected Result**
///     #. Expectation is:
///         #. Both valid and invalid requests counter work fine.
///         #. The invalidation of the requests works fine.
///         #. In the case when an overflow is happening, the additional requests are handled properly.
///
/// @endverbatim
TEST_F(LoanServerBase_UT, checkCounters)
{
    TestServer::RequestDatagram msg;

    TestServer::RpcRequest request;
    request.requestId       = 0U;
    request.data            = 0U;
    request.sessionId       = 0U;
    msg.payload().sessionId = 0U;
    utils::Placeholder placeholder;
    std::pair<uint64_t*, uint64_t*> dataPtrs;

    EXPECT_CALL(runtime, startOffer);
    testServer.startOffer();
    {
        protocol::EndpointId idx = 0;
        auto ptpEndpoint         = testServer.endpoint_.allocate(idx);
        ptpEndpoint->getNetworkLayer().init(socket);
        ptpEndpoint->getTransportLayer().init(42, 42);
    }
    msg.payload().sessionId = 0U;
    auto& debitor = testServer.endpoint_.get(0U)->getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getDebitor();

    EXPECT_CALL(debitor, getRawPtr).WillRepeatedly(Return(&placeholder));

    // Receive and reply sequence
    {
        EXPECT_EQ(testServer.validRequestCnt_, 0U);
        EXPECT_EQ(testServer.invalidRequestCnt_, 0U);
        MockFunctionWrapper<void()> requestReceivedCbk;
        testServer.requestReceivedCbk_ = requestReceivedCbk.asCommand();
        EXPECT_CALL(requestReceivedCbk, Call);
        testServer.receiveRequest(socket, msg);
        EXPECT_EQ(testServer.validRequestCnt_, 1U);
        EXPECT_EQ(testServer.invalidRequestCnt_, 0U);

        // Processing next call sequence
        EXPECT_EQ(testServer.getNextPendingRequest(request, dataPtrs, utils::NoLock{}), ReturnCode::kOk);
        testServer.reply(request, true, false);
        EXPECT_EQ(testServer.validRequestCnt_, 0U);
        EXPECT_EQ(testServer.invalidRequestCnt_, 0U);
    }

    { // Receive overflow and disconnection
        MockFunctionWrapper<void()> requestReceivedCbk;
        testServer.requestReceivedCbk_ = requestReceivedCbk.asCommand();
        EXPECT_EQ(testServer.validRequestCnt_, 0U);
        EXPECT_EQ(testServer.invalidRequestCnt_, 0U);
        EXPECT_CALL(requestReceivedCbk, Call).Times(PIPC_MAX_PENDING_RPC_REQUESTS);
        for (auto i = 0U; i <= PIPC_MAX_PENDING_RPC_REQUESTS; i++)
        {
            testServer.receiveRequest(socket, msg);
        }
        EXPECT_EQ(testServer.validRequestCnt_, PIPC_MAX_PENDING_RPC_REQUESTS);
        EXPECT_EQ(testServer.invalidRequestCnt_, 0U);
        EXPECT_CALL(socket, trySend_);
        testServer.receiveRequest(socket, msg);

        // Client disconnection
        testServer.invalidatePendingRequests(msg.payload().sessionId, utils::NoLock{});
        EXPECT_EQ(testServer.validRequestCnt_, 0U);
        EXPECT_EQ(testServer.invalidRequestCnt_, PIPC_MAX_PENDING_RPC_REQUESTS);
        EXPECT_TRUE(testServer.pendingRequests_.empty());

        // Try to do a receiveRequest, but fail because of invalidRequestCnt_+ validRequestCnt_ == PIPC_MAX_PENDING_RPC_REQUESTS
        EXPECT_CALL(socket, trySend_);
        testServer.receiveRequest(socket, msg);

        // Method queue hitting an empty local queue.
        EXPECT_EQ(testServer.getNextPendingRequest(request, dataPtrs, utils::NoLock{}), ReturnCode::kQueueEmpty);
        EXPECT_EQ(testServer.validRequestCnt_, 0U);
        EXPECT_EQ(testServer.invalidRequestCnt_, static_cast<size_t>(PIPC_MAX_PENDING_RPC_REQUESTS - 1));
    }

    {
        MockFunctionWrapper<void()> requestReceivedCbk;
        testServer.requestReceivedCbk_ = requestReceivedCbk.asCommand();
        EXPECT_CALL(requestReceivedCbk, Call);
        testServer.receiveRequest(socket, msg);
        EXPECT_EQ(testServer.validRequestCnt_, 1U);
        EXPECT_EQ(testServer.invalidRequestCnt_, static_cast<size_t>(PIPC_MAX_PENDING_RPC_REQUESTS - 1));
        // Processing next call sequence without calling reply directly
        EXPECT_EQ(testServer.getNextPendingRequest(request, dataPtrs, utils::NoLock{}), ReturnCode::kOk);
        EXPECT_EQ(testServer.validRequestCnt_, 1U);
        EXPECT_EQ(testServer.invalidRequestCnt_, static_cast<size_t>(PIPC_MAX_PENDING_RPC_REQUESTS - 1));
        EXPECT_TRUE(testServer.pendingRequests_.empty());
        // Client disconnection
        testServer.invalidatePendingRequests(msg.payload().sessionId, utils::NoLock{});
        EXPECT_EQ(testServer.validRequestCnt_, 0U);
        EXPECT_EQ(testServer.invalidRequestCnt_, PIPC_MAX_PENDING_RPC_REQUESTS);
        testServer.endpoint_.disconnect();
        // Reply
        testServer.reply(request, true, false);
        EXPECT_EQ(testServer.validRequestCnt_, 0U);
        EXPECT_EQ(testServer.invalidRequestCnt_, static_cast<size_t>(PIPC_MAX_PENDING_RPC_REQUESTS - 1));
    }
}

/// @addtogroup LoanServerBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to InvalidatePendingRequests with correct arguments and invalid arguments.**
///
/// **Test Steps**
///     #. Invalidate pending requests:
///         #. With valid arguments: the server and the valid session ID
///         #. With invalid arguments: use nullptr instead of a reference to the server object
///
/// **Expected Result**
///     #. Expectation is:
///         #. In the first case, the operation succeeds
///         #. In the second case, the operation fails (due to the invalid argument)
///
/// @endverbatim
TEST_F(LoanServerBase_UT, InvalidatePendingRequests)
{
    testServer.InvalidatePendingRequests(testServer, 1U);
}

/// @addtogroup LoanServerBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to reply.**
///
/// **Test Steps**
///     #. Construct the request:
///         #. Set its request id to 0
///         #. Set its data to 0
///         #. Set its session id to 0
///
///     #. Expect that the trySend method is called.
///     #. Reply to the given request. State that it is valid and there is no app error.
///
/// **Expected Result**
///     #. The trySend method, in this case, will happen successfully.
///
/// @endverbatim
TEST_F(LoanServerBase_UT, reply)
{
    TestServer::RpcRequest request;
    request.requestId = 0U;
    request.data      = 0U;
    request.sessionId = 0U;

    EXPECT_CALL(socket, trySend_);
    testServer.reply(request, true, false);
}

/// @addtogroup LoanServerBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to reply, with error trying to send.**
///
/// **Test Steps**
///     #. Construct the request:
///         #. Set its request id to 0
///         #. Set its data to 0
///         #. Set its session id to 0
///
///     #. Expect that the trySend method is called and ends with kNotConnected code.
///     #. Reply to the given request. State that it is valid and there is no app error.
///
/// **Expected Result**
///     #. The trySend method, in this case, will end in kNotConnected code.
///
/// @endverbatim
TEST_F(LoanServerBase_UT, reply_withSendDatagramError)
{
    TestServer::RpcRequest request;
    request.requestId = 0U;
    request.data      = 0U;
    request.sessionId = 0U;

    EXPECT_CALL(socket, trySend_).WillOnce(Return(ReturnCode::kNotConnected));
    testServer.reply(request, true, false);
}

/// @addtogroup LoanServerBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to reply without send.**
///
/// **Test Steps**
///     #. Set the server's port, on its transport layer to 42.
///     #. Initialise the server.
///     #. Construct the request:
///         #. Set its request id to 0
///         #. Set its data to 0
///         #. Set its session id to 0
///
///     #. Expect that the trySend method is not called.
///     #. Reply to the given request. State that it is valid and there is no app error.
///
/// **Expected Result**
///     #. The send method will not be called.
///
/// @endverbatim
TEST_F(LoanServerBase_UT, reply_endpoint_not_valid)
{
    LoanServerBase<> testServer2{MyProviderId, runtime, 16, 8};
    testServer2.getTransportLayer().setSrcPort(42);
    testServer2.init(true);

    TestServer::RpcRequest request;
    request.requestId = 0U;
    request.data      = 0U;
    request.sessionId = 0U;

    EXPECT_CALL(socket, trySend_).Times(0);
    testServer2.reply(request, true, false);
}

/// @addtogroup LoanServerBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to ReceiveRequest.**
///
/// **Test Steps**
///     #. State that the server is not offering.
///     #. Receive the request on the server's socket and store the request into the msg variable, as a result.
///     #. State that the server is offering.
///         #. Allocate the endpoint.
///         #. Initialise the socket on the network layer.
///         #. Initialise the destination and source ports on the transport layer, set them to 42.
///
///     #. Test the receiving of the request if:
///         #. The session ID is invalid (set to 1)
///         #. The socket is invalid (using an invalid socket object)
///         #. The loan is invalid (the debitor is not offering any loan)
///
///     #. Now test the method by using valid loans
///         #. Test with the requests queue
///             #. Fill the pending requests queue.
///             #. Receive the request.
///             #. Empty the pending requests queue by popping all the elements that it contains.
///
///         #. Test with valid request
///             #. Without received request callback
///             #. With received request callback
///
/// **Expected Result**
///     #. Expectation is:
///         #. In the first case, when the parameters are invalid, the request will not be received.
///         #. In the second case, the pending requests queue underlying operations (push and pop) are working as intended.
///         #. In the last case, the request is being received whether a callback is used or not (as the parameters are correct)
///
/// @endverbatim
TEST_F(LoanServerBase_UT, ReceiveRequest)
{
    TestServer::RequestDatagram msg;
    utils::Placeholder placeholder;
    network::Socket invalidSocket;

    // Not offering
    EXPECT_CALL(runtime, stopOffer);
    testServer.stopOffer();
    TestServer::ReceiveRequest(testServer, socket, msg);

    // Offering from here on
    EXPECT_CALL(runtime, startOffer);
    testServer.startOffer();
    {
        protocol::EndpointId idx = 0;
        auto ptpEndpoint         = testServer.endpoint_.allocate(idx);
        ptpEndpoint->getNetworkLayer().init(socket);
        ptpEndpoint->getTransportLayer().init(42, 42);
    }

    // Invalid session id
    msg.payload().sessionId = 1U;
    testServer.receiveRequest(socket, msg);

    // Invalid socket
    msg.payload().sessionId = 0U;
    testServer.receiveRequest(invalidSocket, msg);

    // Invalid loan
    auto& debitor = testServer.endpoint_.get(0U)->getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getDebitor();
    EXPECT_CALL(debitor, getRawPtr).WillOnce(Return(nullptr));
    EXPECT_CALL(socket, trySend_);
    testServer.receiveRequest(socket, msg);

    // Only valid loans from here on
    EXPECT_CALL(debitor, getRawPtr).WillRepeatedly(Return(&placeholder));

    // Pending requests queue is full
    for (size_t i = 0; i < testServer.pendingRequests_.capacity(); i++)
    {
        EXPECT_EQ(testServer.pendingRequests_.try_push({}), ReturnCode::kOk);
    }
    EXPECT_CALL(socket, trySend_);
    testServer.receiveRequest(socket, msg);
    {
        TestServer::RpcRequest request;
        for (size_t i = 0; i < testServer.pendingRequests_.capacity(); i++)
        {
            EXPECT_EQ(testServer.pendingRequests_.try_pop(request), ReturnCode::kOk);
        }
    }

    // Valid request without request received callback
    testServer.receiveRequest(socket, msg);
    EXPECT_FALSE(testServer.pendingRequests_.empty());

    // Valid request with request received callback
    MockFunctionWrapper<void()> requestReceivedCbk;
    testServer.requestReceivedCbk_ = requestReceivedCbk.asCommand();
    EXPECT_CALL(requestReceivedCbk, Call);
    testServer.receiveRequest(socket, msg);
}

/// @addtogroup LoanServerBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to getAs.**
///
/// **Test Steps**
///     #. Construct the base array containing 3 elements (1,2 and 3 in this order).
///     #. Get the array reference, store it in the pointer.
///     #. Then call, by using the pointer, getAs method. It will extract the last 2 elements. Check the extraction:
///         #. The first element from the resulted array is equal to the second last element from the original one.
///         #. The last element from the resulted array is equal to the last element from the original one.
///
///     #. Expect that both elements of the resulted array have the same type.
///     #. Try to call getAs with invalid position.
///
/// **Expected Result**
///     #. Expectation is that getAs method works as intended, extracting the elements starting from the given position until the end of the source array.
///
/// @endverbatim
TEST_F(LoanServerBase_UT, GetAs)
{
    int arrayBase[]{1, 2, 3};
    int* array1  = arrayBase;
    uint* array2 = LoanServerBase<>::getAs<uint>(array1, 1);
    EXPECT_EQ(array1[1], array2[0]);
    EXPECT_EQ(array1[2], array2[1]);
    const bool isUint = std::is_same<uint&, decltype(array2[0])>::value
                        && std::is_same<uint&, decltype(array2[1])>::value;
    EXPECT_TRUE(isUint);

    // call getAs with invalid position
    uint* array3 = LoanServerBase<>::getAs<uint>(array1, 3);
    // this is just to get rid of the unused warning at build
    static_cast<void>(array3);
}

/// @addtogroup LoanServerBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call doRegistration.**
///
/// **Test Steps**
///     #. State that the server has a dispatcher.
///     #. State that the dispatcher has a register callback.
///     #. Call doRegistration on the server.
///
/// **Expected Result**
///     #. doRegistration is happening successfully.
///
/// @endverbatim
TEST_F(LoanServerBase_UT, doRegistration)
{
    EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
    EXPECT_CALL(dispatcher, registerCbk).WillRepeatedly(Return(42));
    EXPECT_CALL(runtime, registerProvider);
    testServer.doRegistration();
}

} // namespace rpc_ut
} // namespace test
