/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins

// Unit under Test
#define private public
#define protected public
#include "pipc/rte/StandaloneRuntime.hpp"
#undef private
#undef protected

// Regular includes
#include "mocks/pipc/rte/Mock_IApp.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte;

namespace test
{
namespace rte_ut
{
/**
 * @brief Basic function test.
 */
class StandaloneRuntime_UT : public ::testing::Test
{
public:
    StandaloneRuntime_UT()
    {
    }

    /** @brief Test app. */
    mock::Mock_IApp app;

    /** @brief Unit under Test. */
    StandaloneRuntime& runtime{StandaloneRuntime::GetInstance(42)};
};

/** @test Call to getDispatcher. */
TEST_F(StandaloneRuntime_UT, getDispatcher)
{
    static_cast<void>(runtime.getDispatcher());
}

/** @test Call to registerProvider. */
TEST_F(StandaloneRuntime_UT, registerProvider)
{
    EXPECT_CALL(app, init(true));
    ASSERT_EQ(runtime.registerProvider(app), ReturnCode::kOk);
}

/** @test Call to registerUser. */
TEST_F(StandaloneRuntime_UT, registerUser)
{
    EXPECT_CALL(app, init(true));
    ASSERT_EQ(runtime.registerUser(app), ReturnCode::kOk);
}

/** @test Call to unregisterProvider. */
TEST_F(StandaloneRuntime_UT, unregisterProvider)
{
    runtime.unregisterProvider(app);
}

/** @test Call to unregisterProvider. */
TEST_F(StandaloneRuntime_UT, unregisterUser)
{
    runtime.unregisterUser(app);
}

/** @test Call to startOffer. */
TEST_F(StandaloneRuntime_UT, startOffer)
{
    runtime.startOffer(app);
}

/** @test Call to startOffer. */
TEST_F(StandaloneRuntime_UT, stopOffer)
{
    runtime.stopOffer(app);
}

/** @test Call to startOffer. */
TEST_F(StandaloneRuntime_UT, getNodeId)
{
    ASSERT_EQ(runtime.getNodeId(), 42);
}

} // namespace rte_ut
} // namespace test
