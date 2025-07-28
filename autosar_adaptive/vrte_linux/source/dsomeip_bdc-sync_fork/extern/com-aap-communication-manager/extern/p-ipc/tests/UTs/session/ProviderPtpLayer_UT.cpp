/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#define private public
#include "pipc/session/ProviderPtpLayer.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace session;
using namespace ::testing;

/**
 * @brief Basic function test.
 */
class ProviderPtpLayer_UT : public ::testing::Test
{
public:
    ProviderPtpLayer_UT()
    {
    }

    ProviderPtpLayer testLayer;
};

/**
 * @test Test init
 */
TEST_F(ProviderPtpLayer_UT, Init)
{
    EXPECT_EQ(testLayer.sessionId_, INVALID_SESSION_ID);

    testLayer.init(20);

    EXPECT_EQ(testLayer.sessionId_, 20);
}

/**
 * @test Test prepare
 */
TEST_F(ProviderPtpLayer_UT, Prepare)
{
    testLayer.init(20);

    ProviderPtpLayer::Header ptpHeader;
    testLayer.prepare(ptpHeader);

    EXPECT_TRUE(ptpHeader == ProviderPtpLayer::Header{20});
}
