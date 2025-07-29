//==============================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

// Unit Under Test
#include "someip/logger/someip_log.hpp"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace someip
{
namespace testing
{
using namespace ::testing;

/// @defgroup SomeIpLogger_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SomeIpLogger_UT
///     :id: TS_UT_SomeIpLogger
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing SomeIpLogger.
///
///     **Test Design**
///
///         Obtain an instance of SomeIpLogger.
///
///     .. doxygengroup:: SomeIpLogger_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class SomeIpLogger_UT : public ::testing::Test
{
};

/// @addtogroup SomeIpLogger_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Get Someip Logger Instance.**
///
/// **Test Steps**
///  1. Call Someip Logger GetInstance function.
///
/// **Expected Result**
///  1. GetInstance does not throw any exception.
///
/// @endverbatim
TEST_F(SomeIpLogger_UT, GetInstance)
{
    EXPECT_NO_THROW(com::someip::Logger::GetInstance());
}

} // namespace testing
} // namespace someip
} // namespace com
