/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins

// Unit under Test
#define private public
#define protected public
#include "pipc/rte/App.hpp"
#undef private
#undef protected

#include <gmock/gmock.h>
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
class App_UT : public ::testing::Test
{
public:
    /** @brief Test Class for App. */
    class MockApp
    {
    public:
        MockApp()
        {
            EXPECT_CALL(*this, doRegistration());
            EXPECT_CALL(*this, doUnregistration());
        }

    protected:
        MOCK_METHOD0(doRegistration, void());
        MOCK_METHOD0(doUnregistration, void());
    };
};

/** @test Construction and destruction of an app. */
TEST_F(App_UT, Construction_Destruction)
{
    rte::App<MockApp> app;
}

} // namespace rte_ut
} // namespace test
