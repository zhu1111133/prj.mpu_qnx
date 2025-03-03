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

// Mocks
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"
#include "pipc/protocol/Layer.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/LoanClientPtpLayer.hpp"
#undef private
#undef protected

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace protocol;
using namespace protocol::mock;
using namespace rpc;

namespace test
{
namespace rpc_ut
{
/// @defgroup LoanClientPtpLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanClientPtpLayer_UT
///     :id: TS_UT_LoanClientPtpLayer
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class
///
///
///     **Test design**
///
///     This test is about checking different methods of the rpc LoanClientPtpLayer class. It tests a series of operations, namely processing a notification about a connect and a disconnect.
///
///     *Test techniques rationale*
///
///     - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the rpc LoanClientPtpLayer class. See extended rationale for more details.
///     - **boundary testing**: not applicable. No superior nor inferior limits are involved in testing the methods.
///     - **requirements testing**: not applicable. They are checked in COM.
///     - **interface testing**: not applicable. There is just one method that is being called for changing the layer's state in order to create the test scenario.
///
///     *Extended test techniques rationale*
///
///     - void pipc::rpc::LoanClientPtpLayer<NLoans>::onNotification(pipc::protocol::DefaultLayer::PtpEndpoint<TLayers...> \&endpoint, pipc::protocol::DefaultLayer::StateChange change)
///         - equi class testing: applicable. Identified equi classes:
///             - change state from X to Y (where X is the current state and Y is the desired state); X, Y can take values from the following set \{kIdle, kValid, kInvalid\}
///                 - endpoint\{valid\}
///                     - call with notification about a connection
///                     - call with notification about a disconnection
///
///                 - endpoint\{invalid\}
///                     - with all the sub cases above
///
///
///             - change state from X to Y (where one of \{X,Y\} or both are invalid states, not being defined)
///                     - with valid endpoint (with all sub cases above)
///                     - with invalid endpoint (with all sub cases above)
///
///
///           In this UT, the first equi class is being applicable with the transitions from *kValid* to *kInvalid* (with notification about a connection) and its reverse (with notification about disconnection).
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: not applicable. The method is only called, it's a void method.
///
///     .. doxygengroup:: LoanClientPtpLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class LoanClientPtpLayer_UT : public ::testing::Test
{
public:
    /** @brief Unit Under Test. */
    LoanClientPtpLayer<64> testLayer;
};

/// @addtogroup LoanClientPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Process a notification about a disconnect.**
///
/// **Test Steps**
///     #. Initialise the endpoint for the loan client.
///     #. Call onNotification on the app layer, on the endpoint from the step above and with the layer state change to Invalid.
///
/// **Expected Result**
///     #. Disconnect notification is successfully processed.
///
/// @endverbatim
TEST_F(LoanClientPtpLayer_UT, onNotification_Invalid)
{
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, LoanClientPtpLayer<64>> endpoint;

    testLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint, LayerStateChange::kInvalid);
}

/// @addtogroup LoanClientPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Process a notification about a connect.**
///
/// **Test Steps**
///     #. Initialise the endpoint for the loan client.
///     #. Call onNotification on the app layer, on the endpoint from the step above and with the layer state change to Valid.
///
/// **Expected Result**
///     #. Connect notification is successfully processed.
///
/// @endverbatim
TEST_F(LoanClientPtpLayer_UT, onNotification_Valid)
{
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, LoanClientPtpLayer<64>> endpoint;

    testLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint, LayerStateChange::kValid);
}

} // namespace rpc_ut
} // namespace test
