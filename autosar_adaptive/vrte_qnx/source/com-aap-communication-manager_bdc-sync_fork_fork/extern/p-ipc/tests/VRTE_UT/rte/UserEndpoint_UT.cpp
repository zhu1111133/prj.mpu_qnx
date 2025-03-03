//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/network/Socket.hpp"

// Mocks
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

#define private public
#include "pipc/rte/UserEndpoint.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace session;
using namespace ::testing;

namespace test
{
namespace rte_ut
{
/// @defgroup UserEndpoint_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UserEndpoint_UT
///     :id: TS_UT_UserEndpoint
///     :status: accepted
///     :tests: SC_PIPC_RTE
///     :tags: test_interface
///
///
///     **Test design**
///
///         This test is about checking the public methods of the UserEndpoint class, namely:
///
///         - initialisation of the endpoint
///         - the request of the connection
///         - the connection state
///
///     *Test techniques rationale*
///
///         - **equi class testing**: not applicable. No multiple cases identified.
///         - **boundary testing**: not applicable, as equivalence class testing also does not apply.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The return values of various methods are asserted.
///
///     *Extended test techniques rationale*
///
///     - TTransportLayer \&pipc::protocol::EndpointBase<...>::getTransportLayer()
///         - equi class testing: not applicable. the method just fetches the current transport layer.
///         - boundary testing: not applicable. It is a getter method.
///         - interface testing: not applicable. The method gives access to some specific fields (for example, dstPort\_)
///
///     - pipc::protocol::LayerState pipc::rte::UserEndpoint<TAppLayer>::getConnectionState()
///         - equi class testing: not applicable. It just returns the connection state of the endpoint.
///         - boundary testing: not applicable. No values are tested here.
///         - interface testing: applicable. The return value of the method is being asserted.
///
///     .. doxygengroup:: UserEndpoint_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class UserEndpoint_UT : public ::testing::Test
{
public:
    using UserEndpoint = rte::UserEndpoint<protocol::mock::Mock_DefaultLayer>;

    network::Socket socket;
    UserEndpoint endpoint;
};

/// @addtogroup UserEndpoint_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Initialisation of an endpoint.**
///
/// **Test Steps**
///     #. State that the endpoint port will be 30.
///     #. Initialise the endpoint, mentioning its socket and its port.
///
/// **Expected Result**
///     #. Assert the correct value of the destination port that should be set to the mentioned port above.
///
/// @endverbatim
TEST_F(UserEndpoint_UT, init)
{
    transport::Port endpointPort = 30;

    endpoint.init(socket, endpointPort);

    EXPECT_EQ(endpoint.getTransportLayer().dstPort_, transport::MakePort(endpointPort));
}

/// @addtogroup UserEndpoint_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test that the request of the connection works.**
///
/// **Test Steps**
///     #. Call the method that requests the connection.
///
/// **Expected Result**
///     #. Expectation is that the method works accordingly.
///
/// @endverbatim
TEST_F(UserEndpoint_UT, RequestConnection)
{
    endpoint.requestConnection();
}

/// @addtogroup UserEndpoint_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test that the connection state of the endpoint.**
///
/// **Test Steps**
///     #. Call the method that fetches the current connection state of the endpoint.
///
/// **Expected Result**
///     #. Expectation, in this case, is that the connection is invalid.
///
/// @endverbatim
TEST_F(UserEndpoint_UT, GetConnectionState)
{
    EXPECT_EQ(endpoint.getConnectionState(), protocol::LayerState::kInvalid);
}

} // namespace rte_ut
} // namespace test
