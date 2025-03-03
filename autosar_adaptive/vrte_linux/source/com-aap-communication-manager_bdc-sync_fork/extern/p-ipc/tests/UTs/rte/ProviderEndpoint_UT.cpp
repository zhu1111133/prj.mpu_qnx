/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/network/Socket.hpp"
// #include "mockins/pipc/session/UserPtpLayer.hpp"

// Mocks
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

#define private public
#include "pipc/rte/ProviderEndpoint.hpp"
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
class ProviderEndpoint_UT : public ::testing::Test
{
public:
    using ProviderEndpoint
        = rte::ProviderEndpoint<4U, protocol::mock::Mock_DefaultLayer, protocol::mock::Mock_DefaultLayer>;

    network::Socket socket0;
    network::Socket socket1;
    ProviderEndpoint endpoint;
};

/**
 * @test Calls to disconnect.
 */
TEST_F(ProviderEndpoint_UT, disconnect)
{
    // Set up some endpoint entries to reach all branches
    auto& entries = endpoint.getEndpointEntries();
    // Invalid
    // entries[0]...
    // Valid and socket0
    EXPECT_TRUE(entries[1].tryAllocate());
    entries[1].getEndpoint().getLayer<protocol::kNetwork>().socket_ = &socket0;
    // Valid and socket1
    EXPECT_TRUE(entries[2].tryAllocate());
    entries[2].getEndpoint().getLayer<protocol::kNetwork>().socket_ = &socket1;
    // Valid and socket0
    EXPECT_TRUE(entries[3].tryAllocate());
    entries[3].getEndpoint().getLayer<protocol::kNetwork>().socket_ = &socket0;

    // Disconnect only socket1
    EXPECT_CALL(endpoint.getLayer<protocol::kApp>(), onNotification_);
    endpoint.disconnect(socket1);
    EXPECT_TRUE(entries[1].isValid());
    EXPECT_FALSE(entries[2].isValid());
    EXPECT_TRUE(entries[3].isValid());

    // Disconnect all remaining endpoints
    EXPECT_CALL(endpoint.getLayer<protocol::kApp>(), onNotification_).Times(2);
    endpoint.disconnect();
    EXPECT_FALSE(entries[1].isValid());
    EXPECT_FALSE(entries[2].isValid());
    EXPECT_FALSE(entries[3].isValid());
}

} // namespace rte_ut
} // namespace test
