/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#include "mockins/pipc/network/Listener.hpp"
#include "mockins/pipc/network/Socket.hpp"

// Units under test
#include "pipc/daemon/SdRegistry.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace daemon;

namespace test
{
namespace daemon_ut
{
/**
 * @brief Basic function test.
 */
class SdRegistry_UT : public ::testing::Test
{
public:
    SdRegistry_UT()
    {
    }

    /**
     * @brief SdRegistry.
     *
     * @remark The SdRegistry cannot be made local in the test function because its to big(~20MB).
     */
    SdRegistry sdRegistry;
};

/**
 * @test Basic operations of the SdRegistry.
 *
 */
TEST_F(SdRegistry_UT, BasicTests)
{
    session::ProviderId providerId1{1, 1, 1};
    session::ProviderId providerId2{2, 2, 2};

    bool created = false;
    ASSERT_NE(sdRegistry.get(providerId1, created), nullptr);
    ASSERT_TRUE(created);
    ASSERT_NE(sdRegistry.get(providerId1, created), nullptr);
    ASSERT_FALSE(created);

    ASSERT_NE(sdRegistry.find(providerId1), nullptr);
    ASSERT_EQ(sdRegistry.find(providerId2), nullptr);
}

} // namespace daemon_ut
} // namespace test
