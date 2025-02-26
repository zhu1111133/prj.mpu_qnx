/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/sd/Runtime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/sd/App.hpp"
#undef private
#undef protected

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace sd;
using namespace sd::mock;

namespace test
{
namespace sd_ut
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
        MockApp(Mock_Runtime& runtime) : runtime_(runtime)
        {
            EXPECT_CALL(*this, doRegistration());
            EXPECT_CALL(*this, doUnregistration());
            EXPECT_CALL(runtime_, threadSync);
        }

    protected:
        MOCK_METHOD0(doRegistration, void());
        MOCK_METHOD0(doUnregistration, void());
        Mock_Runtime& runtime_;
    };

    /** @brief Mocked runtime. */
    Mock_Runtime runtime;
};

/** @test Construction and destruction of an app. */
TEST_F(App_UT, Construction_Destruction)
{
    sd::App<MockApp> app{runtime};
}

} // namespace rte_ut
} // namespace test
