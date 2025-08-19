/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#include "utils/Apply.hpp"

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <tuple>

using namespace ::testing;
using namespace ::com::utils;

namespace com
{
namespace testing
{
/**
 * @test Check that Apply works correctly
 */
TEST(Apply_UT, CallWithMock)
{
    MockFunction<bool(uint32_t, uint16_t, uint8_t)> mockFunction;

    EXPECT_CALL(mockFunction, Call(3, 2, 1)).WillOnce(Return(true));

    std::tuple<uint32_t, uint16_t, uint8_t> tuple{3, 2, 1};

    ASSERT_TRUE(Apply(mockFunction.AsStdFunction(), tuple));
}

// TODO: Write a test with std::move

} // namespace testing
} // namespace com
