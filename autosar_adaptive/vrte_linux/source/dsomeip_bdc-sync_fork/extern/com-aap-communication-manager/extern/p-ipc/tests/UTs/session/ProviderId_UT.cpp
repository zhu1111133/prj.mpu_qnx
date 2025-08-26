/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#define private public
#include "pipc/session/ProviderId.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace session;
using namespace ::testing;

/**
 * @brief Basic function test.
 */
class ProviderId_UT : public ::testing::Test
{
public:
    ProviderId_UT()
    {
    }

    /** @brief Unit Under Test. */
    ProviderId providerId{0xDEAD, 0xC0DE, 0x12};
};

/**
 * @test Correct identity of ProviderId.
 */
TEST_F(ProviderId_UT, Identity)
{
    ASSERT_EQ(providerId.data_[0], 0xDEAD);
    ASSERT_EQ(providerId.data_[1], 0xC0DE);
    ASSERT_EQ(providerId.context_, 0x12);
    ASSERT_EQ(providerId.context_, providerId.getContext());
}

/**
 * @test Correct conversion of ProviderId to string.
 */
TEST_F(ProviderId_UT, StringConversion)
{
    ASSERT_EQ(providerId.toString(), "000000000000dead_000000000000c0de_12");
    ASSERT_EQ(providerId.toString(0x42, 0x43), "000000000000dead_000000000000c0de_12_0042_0043");
}

/**
 * @test Test equal operator
 */
TEST_F(ProviderId_UT, EqualOperator)
{
    ProviderId sameProvider{0xDEAD, 0xC0DE, 0x12};
    ProviderId differentProvider{0xDEAD, 0xC0DF, 0x12};

    EXPECT_TRUE(providerId == sameProvider);
    EXPECT_FALSE(providerId == differentProvider);
}

/**
 * @test Test not equal operator
 */
TEST_F(ProviderId_UT, NotEqualOperator)
{
    ProviderId sameProvider{0xDEAD, 0xC0DE, 0x12};
    ProviderId differentProvider{0xDEAD, 0xC0DE, 0x13};

    EXPECT_FALSE(providerId != sameProvider);
    EXPECT_TRUE(providerId != differentProvider);
}
