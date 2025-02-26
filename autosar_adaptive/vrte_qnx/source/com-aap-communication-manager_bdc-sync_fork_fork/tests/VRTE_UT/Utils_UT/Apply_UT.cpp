/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
// hint: For functions with constexpr, coverage cannot be taken,
// so remove constexpr and perform the test. However, constexpr is used in <iostream>,
// so to exclude <iostream> in utils/Apply.hpp, include <iostream> before the following
// definition constexpr:
#if defined(__QNX__)
#    include <iostream>
#    define constexpr
#    include "utils/Apply.hpp"
#    undef constexpr
#else
#    include "utils/Apply.hpp"
#endif // __QNX__

#include "utils/MockFunctionWrapper.hpp"

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <tuple>

using namespace ::testing;
using namespace ::com::utils;

namespace com
{
namespace testing
{
/// @defgroup Apply_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Apply_UT
///     :id: TS_UT_APPLY
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          Apply function.
///
///      **Test Design**
///
///          GoogleTests that call the Apply function with a mock.
///
///     .. doxygengroup:: Apply_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class Apply_UT : public ::testing::Test
{
};

/// @addtogroup Apply_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that Apply() calls the passed function with expected
/// parameters**
///
/// **Test Steps**
///
///  1. Call Apply() with a mocked function and a tuple with matching values.
///
/// **Expected Result**
///
///  1. The mocked function was called with the parameters specified in the
///     tuple.
///
/// @endverbatim
TEST_F(Apply_UT, CallWithMock)
{
    MockFunctionWrapper<bool(uint32_t, uint16_t, uint8_t)> mockFunction;

    EXPECT_CALL(mockFunction, Call(3, 2, 1)).WillOnce(Return(true));

    std::tuple<uint32_t, uint16_t, uint8_t> tuple{3, 2, 1};

    ASSERT_TRUE(Apply(mockFunction.asCommand(), tuple));
}

// TODO: Write a test with std::move

} // namespace testing
} // namespace com
