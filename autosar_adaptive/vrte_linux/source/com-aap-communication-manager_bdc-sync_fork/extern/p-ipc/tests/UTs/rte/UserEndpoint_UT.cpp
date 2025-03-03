/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
/**
 * @brief Basic function test.
 */
class UserEndpoint_UT : public ::testing::Test
{
public:
    using UserEndpoint = rte::UserEndpoint<protocol::mock::Mock_DefaultLayer>;

    network::Socket socket;
    UserEndpoint endpoint;
};

/**
 * @test Test init
 */
TEST_F(UserEndpoint_UT, init)
{
    transport::Port endpointPort = 30;

    endpoint.init(socket, endpointPort);

    EXPECT_EQ(endpoint.template getLayer<protocol::kTransport>().dstPort_, transport::MakePort(endpointPort));
}

/**
 * @test Test requestConnection.
 */
TEST_F(UserEndpoint_UT, RequestConnection)
{
    endpoint.requestConnection();
}

/**
 * @test Test getConnectionState.
 */
TEST_F(UserEndpoint_UT, GetConnectionState)
{
    EXPECT_EQ(endpoint.getConnectionState(), protocol::LayerState::kInvalid);
}

} // namespace rte_ut
} // namespace test
