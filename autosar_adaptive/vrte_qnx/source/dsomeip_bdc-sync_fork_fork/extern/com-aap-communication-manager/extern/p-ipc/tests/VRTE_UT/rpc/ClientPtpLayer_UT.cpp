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

// Mockins
#include "mockins/pipc/protocol/PtmpEndpoint.hpp"
#include "mockins/pipc/protocol/PtpEndpoint.hpp"
#include "pipc/protocol/Layer.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/ClientBase.hpp"
#undef private
#undef protected

// Regular includes
#include "MockFunctionWrapper.hpp"
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace protocol;
using namespace rpc;

namespace test
{
namespace rpc_ut
{
/// @defgroup ClientPtpLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ClientPtpLayer_UT
///     :id: TS_UT_ClientPtpLayer
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///     This test is about checking different methods of the rpc ClientPtpLayer class. It tests a series of operations, namely:
///
///     - changing the layer's state on receiving notification if
///         - initial state is kValid
///             - state changes to kInvalid on notification (without using the server's availability callback)
///
///         - initial state is kInvalid
///             - state changes to kValid on notification (using the server's availability callback)
///
///         - initial state is kIdle
///             - state changes to kIdle on notification (without desired connection)
///             - state changes to kValid on notification (with desired connection)
///
///         - calling some other methods for coverage
///             - calling the register server availability callback
///             - calling to connection desired
///
///
///
///     *Test techniques rationale*
///
///     - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the rpc ClientPtpLayer class. See extended rationale for more details.
///     - **boundary testing**: applicable. Several methods of the class are tested under certain limits.
///     - **requirements testing**: not applicable. They are checked in COM.
///     - **interface testing**: applicable. The returned results of the public methods of the rpc ClientPtpLayer class are asserted.
///
///     *Extended test techniques rationale*
///
///     - void pipc::rpc::ClientPtpLayer::onNotification(pipc::protocol::DefaultLayer::PtpEndpoint<TLayers...> \&endpoint, pipc::protocol::DefaultLayer::StateChange change)
///         - equi class testing: applicable. Identified equi classes:
///             - change state from X to Y (where X is the current state and Y is the desired state); X, Y can take values from the following set \{kIdle, kValid, kInvalid\}
///                 - endpoint\{valid\}
///                     - call without callback
///                     - call with server availability callback
///                     - call with connection desired
///                     - call without connection desired
///
///                 - endpoint\{invalid\}
///                     - with all the sub cases above
///
///
///             - change state from X to Y (where one of \{X,Y\} or both are invalid states, not being defined)
///                 - with valid endpoint
///                 - with invalid endpoint
///
///
///           In this UT, the first equi class is being applicable with the transitions from *kValid* to *kInvalid* (and its reverse), followed by the transition from *kIdle* to itself and then to *kValid*. The last equi class is applicable, passing the target layer state as value 42 that is attempted to be converted to a LayerState value (which allows values from 0 to 2).
///         - boundary testing: applicable. By passing the value 42 to the method, it is invalid (bigger than maximum) and thus the layer state is not changed.
///         - interface testing: not applicable. The method is only called, it's a void method.
///
///     - void pipc::rpc::ClientPtpLayer::setConnectionDesired(bool desire)
///         - equi class testing: applicable. Identified equi classes:
///             - set connection desired to true
///             - set connection desired to false
///
///           In this UT, both equi classes are being tested.
///         - boundary testing: not applicable. The method accepts as input only a true or false value.
///         - interface testing: not applicable. It is a void method.
///
///     There is also a method that is called just for coverage, but it does not have different categories of input, it does not involve superior nor inferior limits and it is a void method
///     (thus, it does not have a return code). So, for this method, none of equi class, boundary, requirements and interface testing do not apply.
///     - void pipc::rpc::ClientPtpLayer::registerServerAvailabilityCbk(pipc::rpc::ClientPtpLayer::ServerAvailabilityCmd cbk)
///
///     .. doxygengroup:: ClientPtpLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class ClientPtpLayer_UT : public ::testing::Test
{
public:
    using ClientEndpoint
        = protocol::PtpEndpoint<mock::Mock_DefaultLayer, mock::Mock_DefaultLayer, mock::Mock_DefaultLayer, ClientPtpLayer>;

    ClientPtpLayer_UT()
    {
    }

    /** @brief The mocked endpoint & session layer. */
    ClientEndpoint endpoint;
    mock::Mock_DefaultLayer& sessionLayer = endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>();

    /** @brief The callback to notify about server offline. */
    MockFunctionWrapper<void(bool)> serverAvailabilityCbk;

    /** @brief Unit under Test. */
    ClientPtpLayer clientPtpLayer;
};

/// @addtogroup ClientPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test the onNotification method under various scenarios.**
///
/// **Test Steps**
///     #. First case: calls with kValid\/kInvalid without server availability callback
///         #. Call onNotification with the layer state change to valid, on the client's endpoint
///         #. Call onNotification with the layer state change to invalid, on the client's endpoint
///
///     #. Second case: the case above modified to use the server availability callback
///         #. Call onNotification with the layer state change to invalid, on the client's endpoint. Callback will not be invoked at this step.
///         #. Call onNotification with the layer state change to valid, on the client's endpoint. This will involve calling the callback.
///
///     #. Third case: calls with kIdle
///         #. Call onNotification with the layer state change to idle, on the client's endpoint, with connection desired.
///         #. Call onNotification with the layer state change to valid, on the client's endpoint, without connection desired.
///
///     #. Call with notification for LayerStateChange.
///
/// **Expected Result**
///     #. When a callback is used:
///         #. If the state change to valid is triggered then the callback will be called.
///         #. Otherwise if the state change to invalid is triggered then the callback will not be called.
///
///     #. When in idle state:
///         #. Either request activation or set the repeated attempts to connect to not be used, when the connection is pending.
///
/// @endverbatim
TEST_F(ClientPtpLayer_UT, onNotification)
{
    // Calls with kValid/kInvalid, without server availability callback
    {
        clientPtpLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint,
                                                                                      LayerStateChange::kValid);

        clientPtpLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint,
                                                                                      LayerStateChange::kInvalid);
    }

    // Calls with kValid/kInvalid, with server availability callback
    clientPtpLayer.registerServerAvailabilityCbk(serverAvailabilityCbk.asCommand());
    {
        EXPECT_CALL(serverAvailabilityCbk, Call(false));
        clientPtpLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint,
                                                                                      LayerStateChange::kInvalid);

        EXPECT_CALL(serverAvailabilityCbk, Call(true));
        clientPtpLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint,
                                                                                      LayerStateChange::kValid);
    }

    // Calls with kIdle
    {
        // Notification LayerStateChange::kIdle with connection desired
        EXPECT_CALL(sessionLayer, requestActivation_);
        clientPtpLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint, LayerStateChange::kIdle);

        // Notification LayerStateChange::kIdle without connection desired
        clientPtpLayer.setConnectionDesired(false);
        clientPtpLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint, LayerStateChange::kIdle);
    }

    // Notification LayerStateChange OOB
    clientPtpLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint,
                                                                                  static_cast<LayerStateChange>(42));
}

/// @addtogroup ClientPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test call to registerServerAvailabilityCbk (coverage only).**
///
/// **Test Steps**
///     #. Register the client's availability callback.
///
/// **Expected Result**
///     #. If the client is correctly initialised then the callback will be installed.
///
/// @endverbatim
TEST_F(ClientPtpLayer_UT, registerServerAvailabilityCbk)
{
    clientPtpLayer.registerServerAvailabilityCbk(serverAvailabilityCbk.asCommand());
}

/// @addtogroup ClientPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test call to connectionDesired (coverage only).**
///
/// **Test Steps**
///     #. State that whenever is possible, a connection will be requested.
///
/// **Expected Result**
///     #. Method works accordingly.
///
/// @endverbatim
TEST_F(ClientPtpLayer_UT, setConnectionDesired)
{
    clientPtpLayer.setConnectionDesired(true);
    clientPtpLayer.setConnectionDesired(false);
}

} // namespace rpc_ut
} // namespace test
