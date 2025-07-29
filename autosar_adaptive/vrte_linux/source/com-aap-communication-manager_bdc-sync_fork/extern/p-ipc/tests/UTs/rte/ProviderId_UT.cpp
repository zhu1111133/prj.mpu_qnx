/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#define private public
#include "pipc/rte/ProviderId.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace rte;
using namespace ::testing;

namespace test
{
namespace rte_UT
{
/**
 * @brief Basic function test.
 */
class ProviderId_UT : public ::testing::Test
{
public:
    /** @brief Unit Under Test. */
    ProviderId providerId{static_cast<uint64_t>(0xDEAD), static_cast<uint32_t>(0xC0DE), static_cast<uint16_t>(0x12)};
};

/**
 * @test Correct identity according to the rte's default format.
 */
TEST_F(ProviderId_UT, Identity)
{
    ASSERT_EQ(providerId->serviceId, 0xDEAD);
    ASSERT_EQ(providerId->instanceId, 0xC0DE);
    ASSERT_EQ(providerId->componentId, 0x12);
    ASSERT_EQ(providerId.getContext(), 1U);
    // Also check the derefence operator for pointers
    ASSERT_EQ((*providerId).componentId, 0x12);
}

/**
 * @test Functions for accessing the ProviderId with const qualifier.
 */
TEST_F(ProviderId_UT, ConstAccess)
{
    const ProviderId providerId{static_cast<uint64_t>(0xDEAD),
                                static_cast<uint32_t>(0xC0DE),
                                static_cast<uint16_t>(0x12)};
    ASSERT_EQ(providerId->serviceId, 0xDEAD);
    ASSERT_EQ(providerId->instanceId, 0xC0DE);
    ASSERT_EQ(providerId->componentId, 0x12);
    ASSERT_EQ(providerId.getContext(), 1U);
    // Also check the derefence operator for pointers
    ASSERT_EQ((*providerId).componentId, 0x12);
}

/**
 * @test Test comparison operators.
 */
TEST_F(ProviderId_UT, ComparisonOperators)
{
    ProviderId sameProvider{static_cast<uint64_t>(0xDEAD), static_cast<uint32_t>(0xC0DE), static_cast<uint16_t>(0x12)};
    ProviderId differentProvider{static_cast<uint64_t>(0xDEAD),
                                 static_cast<uint32_t>(0xC0DF),
                                 static_cast<uint16_t>(0x12)};

    EXPECT_TRUE(providerId == sameProvider);
    EXPECT_FALSE(providerId != sameProvider);

    EXPECT_FALSE(providerId == differentProvider);
    EXPECT_TRUE(providerId != differentProvider);
}

} // namespace rte_UT
} // namespace test
