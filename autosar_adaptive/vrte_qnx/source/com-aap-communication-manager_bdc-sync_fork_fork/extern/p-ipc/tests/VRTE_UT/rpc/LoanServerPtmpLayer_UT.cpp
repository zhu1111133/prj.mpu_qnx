//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// mockins
#include "mockins/pipc/loan/Debitor.hpp"
#include "mockins/pipc/network/Socket.hpp"

// mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"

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
using namespace ::testing;
using EndpointId = protocol::EndpointId;

using PtpEndpoint
    = protocol::PtpEndpoint<network::PtpLayer, transport::PtpLayer, session::ProviderPtpLayer, LoanServerPtpLayer<>>;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rpc_ut
{
/// @defgroup LoanServerPtmpLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanServerPtmpLayer_UT
///     :id: TS_UT_LoanServerPtmpLayer
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///        The main scope of this test is to check the public functions of the LoanServerPtmpLayer class.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable. The function that is being tested, different classes are identified. See extended rationale.
///         - **boundary testing**  is not applicable. No superior nor inferior limits are being tested.
///         - **requirement based testing** is not applicable, the requirements are tested in COM.
///         - **interface testing** applicable, the public functions of LoanServerPtmpLayer class are tested.
///
///     *Extended test techniques rationale*
///        
///     - void pipc::rpc::LoanServerPtmpLayer::onNotification(pipc::protocol::PtmpEndpoint<...> &endpoint, pipc::protocol::DefaultLayer::StateChange change, pipc::protocol::PtpEndpoint<...> &client)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Server calls onNotification method with LayerStateChange set to kValid.
///             - Server calls onNotification method with LayerStateChange set to kIdle.
///
///         - interface testing: applicable, *onNotification* is a public method of LoanServerPtmpLayer class and and its behaviour is tested. We check that the *getNodeId* and *openSampleStorage* are called after the *onNotification* function call.
///
///     .. doxygengroup:: LoanServerPtmpLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class LoanServerPtmpLayer_UT : public ::testing::Test
{
public:
    /** @brief definition of types to be used as TRequest & TReply for the whole test. */
    using Request_T = uint16_t;
    using Reply_T   = uint32_t;

    LoanServerPtmpLayer_UT()
    {
        samplePool.create(0600);
    }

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
    /** @brief Unit under Test. */
    LoanServer<Reply_T, Request_T> server{MyProviderId, runtime};
};

/// @addtogroup LoanServerPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to onNotification and failed to open sample storage.**
///
/// **Test Steps**
///     #. Allocate a client.
///     #. Initialize a debitor.
///     #. Call onNotification.
///     #. Expect that the getNodeId return the clientNodeId.
///     #. Expect that the sample storage failed to open.
///
/// **Expected Result**
///     #. Failed to open sample storage.
///
/// @endverbatim
TEST_F(LoanServerPtmpLayer_UT, onNotification_not_success)
{
    server.getTransportLayer().setSrcPort(42);
    server.init(true);

    protocol::EndpointId idx = 0;
    PtpEndpoint* ptpEndpoint = server.endpoint_.allocate(idx);
    ptpEndpoint->getNetworkLayer().init(clientSocket);
    ptpEndpoint->getTransportLayer().init(clientPort, serverPort);
    auto& debitor = server.endpoint_.get(0U)->getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().getDebitor();

    EXPECT_CALL(clientSocket, getNodeId).WillOnce(Return(clientNodeId));
    EXPECT_CALL(debitor, openSampleStorage).WillOnce(Return(false));
    // Call process notification with state change kValid (this is needed to open sampleStorage)
    server.getAppLayer()
        .template onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(server.endpoint_,
                                                                                 protocol::LayerStateChange::kValid,
                                                                                 *ptpEndpoint);
}

/// @addtogroup LoanServerPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to onNotification and do nothing because StateChange is kIdle.**
///
/// **Test Steps**
///     #. Allocate a client.
///     #. Call onNotification with LayerStateChange set to kIdle.
///     #. Expect that the getNodeId is not called.
///
/// **Expected Result**
///     #. getNodeId is not called.
///
/// @endverbatim
TEST_F(LoanServerPtmpLayer_UT, onNotification_StateChange_kIdle)
{
    server.getTransportLayer().setSrcPort(42);
    server.init(true);

    protocol::EndpointId idx = 0;
    PtpEndpoint* ptpEndpoint = server.endpoint_.allocate(idx);
    ptpEndpoint->getNetworkLayer().init(clientSocket);
    ptpEndpoint->getTransportLayer().init(clientPort, serverPort);

    EXPECT_CALL(clientSocket, getNodeId).Times(0);
    // Call process notification with state change kIdle
    server.getAppLayer()
        .template onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(server.endpoint_,
                                                                                 protocol::LayerStateChange::kIdle,
                                                                                 *ptpEndpoint);
}

} // namespace rpc_ut
} // namespace test
