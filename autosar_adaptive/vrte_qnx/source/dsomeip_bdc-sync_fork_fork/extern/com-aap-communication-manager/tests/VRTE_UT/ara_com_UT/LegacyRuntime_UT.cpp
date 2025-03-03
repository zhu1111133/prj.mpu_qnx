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

/// @defgroup LegacyRuntime_UT_Test LegacyRuntime UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LegacyRuntime_UT
///     :id: TS_UT_LegacyRuntime
///     :status: draft
///     :tests:
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of LegacyRuntime.
///
///     **Test Design**
///
///         Construct a new Runtime instance and call the various member functions.
///
///     .. doxygengroup:: LegacyRuntime_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim

/// @addtogroup LegacyRuntime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to GetInstance.**
///
/// **Test Steps**
///  1. Call GetInstance with a std::string
///  2. Call GetInstance without argument
///
/// **Expected Result**
///  1.
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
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
