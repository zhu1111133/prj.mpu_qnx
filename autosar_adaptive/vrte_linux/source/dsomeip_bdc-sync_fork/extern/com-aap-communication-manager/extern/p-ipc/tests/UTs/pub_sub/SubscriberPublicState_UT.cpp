/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#include "pipc/pub_sub/SubscriberPublicState.hpp"

#include "gtest/gtest.h"

using namespace pipc::pub_sub;

namespace test
{
namespace pub_sub_ut
{
/**
 * @brief Basic function tests for SubscriberPublicState.
 */
class SubscriberPublicState_UT : public ::testing::Test
{
public:
};

/**
 * @test Calls to ToString.
 *
 * @remark
 * No testing of output strings needed, just for coverage.
 */
TEST_F(SubscriberPublicState_UT, ToString)
{
    for (size_t i = 0; i<10; i++)
    {
        static_cast<void>(ToString(static_cast<SubscriberPublicState>(i)));
    }
}

} // namespace pub_sub_ut
} // namespace test
