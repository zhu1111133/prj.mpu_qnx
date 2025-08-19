/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins etc.
#include "mockins/pipc/sd/Runtime.hpp"

// Unit Under Test
#include "runtime.cpp"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace testing
{
using namespace ::testing;

/** @test Calls to GetInstance. */
TEST(Runtime, GetInstance)
{
    // HINT:
    // Can't do EXPECT_CALL on the PIPC SD Runtime because it's a constructor argument

    // Call with std::string argument
    const std::string myName{"MyName"};
    ara::Runtime::GetInstance(myName);

    // Call without argument
    ara::Runtime::GetInstance();
}

} // namespace testing
} // namespace com
