/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
/**
 * @brief Basic function test.
 */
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
    mock::Mock_DefaultLayer& sessionLayer = endpoint.getLayer<protocol::kSession>();

    /** @brief The callback to notify about server offline. */
    MockFunctionWrapper<void(bool)> serverAvailabilityCbk;

    /** @brief Unit under Test. */
    ClientPtpLayer clientPtpLayer;
};

/** @brief Test onNotification. */
TEST_F(ClientPtpLayer_UT, onNotification)
{
    // Calls with kValid/kInvalid, without server availability callback
    {
        clientPtpLayer.onNotification<protocol::kApp>(endpoint, LayerStateChange::kValid);

        clientPtpLayer.onNotification<protocol::kApp>(endpoint, LayerStateChange::kInvalid);
    }

    // Calls with kValid/kInvalid, with server availability callback
    clientPtpLayer.registerServerAvailabilityCbk(serverAvailabilityCbk.AsStdFunction());
    {
        EXPECT_CALL(serverAvailabilityCbk, Call(false));
        clientPtpLayer.onNotification<protocol::kApp>(endpoint, LayerStateChange::kInvalid);

        EXPECT_CALL(serverAvailabilityCbk, Call(true));
        clientPtpLayer.onNotification<protocol::kApp>(endpoint, LayerStateChange::kValid);
    }

    // Calls with kIdle
    {
        // Notification LayerStateChange::kIdle with connection desired
        EXPECT_CALL(sessionLayer, requestActivation_);
        clientPtpLayer.onNotification<protocol::kApp>(endpoint, LayerStateChange::kIdle);

        // Notification LayerStateChange::kIdle without connection desired
        clientPtpLayer.setConnectionDesired(false);
        clientPtpLayer.onNotification<protocol::kApp>(endpoint, LayerStateChange::kIdle);
    }

    // Notification LayerStateChange OOB
    clientPtpLayer.onNotification<protocol::kApp>(endpoint, static_cast<LayerStateChange>(42));
}

/** @brief Test call to registerServerAvailabilityCbk. */
TEST_F(ClientPtpLayer_UT, registerServerAvailabilityCbk)
{
    clientPtpLayer.registerServerAvailabilityCbk(serverAvailabilityCbk.AsStdFunction());
}

/** @brief Test call to setConnectionDesired. */
TEST_F(ClientPtpLayer_UT, setConnectionDesired)
{
    clientPtpLayer.setConnectionDesired(true);
}

} // namespace rpc_ut
} // namespace test
