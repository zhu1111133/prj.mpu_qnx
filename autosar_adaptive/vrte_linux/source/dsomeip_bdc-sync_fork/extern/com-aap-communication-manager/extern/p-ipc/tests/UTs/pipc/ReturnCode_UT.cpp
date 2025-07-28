/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins

// Unit under Test
#define private public
#define protected public
#include "pipc/ReturnCode.hpp"
#undef private
#undef protected

// Regular includes
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;

namespace test
{
namespace pipc_ut
{
/**
 * @brief Basic function test.
 */
class ReturnCode_UT : public ::testing::Test
{
public:
    ReturnCode_UT()
    {
    }
};

/** @test Call to ToString. */
TEST_F(ReturnCode_UT, ToString)
{
    // Coding for coverage
    for (size_t i = 0; i < 100; i++)
    {
        ReturnCode ret = static_cast<ReturnCode>(i);
        static_cast<void>(ToString(ret));
    }
}

} // namespace pipc_ut
} // namespace test
