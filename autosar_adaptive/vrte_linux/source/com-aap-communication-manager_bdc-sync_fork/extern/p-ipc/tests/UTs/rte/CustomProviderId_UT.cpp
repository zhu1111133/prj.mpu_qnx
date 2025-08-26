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
 * @brief Empty struct for testing.
 */
struct Format
{
    void init()
    {
    }
};

/**
 * @brief Basic function test.
 */
class CustomProviderId_UT : public ::testing::Test
{
public:
};

/**
 * @test All values initialized to zero.
 *
 * We need to make sure that memory areas, which are not covered by
 * the ProviderIdFormat, are initialized to zero
 */
TEST_F(CustomProviderId_UT, ZeroInitialization)
{
    CustomProviderId<Format, 2> providerId;
    ASSERT_EQ(providerId.data_[0], 0);
    ASSERT_EQ(providerId.data_[1], 0);
    ASSERT_EQ(providerId.context_, 2);
}

} // namespace rte_UT
} // namespace test
