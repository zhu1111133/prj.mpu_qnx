//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define COM_MAX_LOG_LEVEL 6

// Unit Under Test
// clang-format off
#include "include/utils/Logger.hpp"
#include "Logger.cpp"
// clang-format on

#include "gtest/gtest.h"
#include "gtest/internal/gtest-port.h"

using namespace ::testing;
using namespace ::com::utils;

namespace com
{
namespace testing
{
/// @defgroup Logger_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Logger_UT
///     :id: TS_UT_LOGGER
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          GetInstance function.
///
///      **Test Design**
///
///          GoogleTests that call the GetInstance function.
///
///     .. doxygengroup:: Logger_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class Logger_UT : public ::testing::Test
{
};

/// @addtogroup Logger_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check GetInstance**
///
/// **Test Steps**
///
///  1. Call GetInstance.
///
/// **Expected Result**
///
///  1. GetInstance does not throw any exception.
///
/// @endverbatim
TEST_F(Logger_UT, GetInstance)
{
    EXPECT_NO_THROW(Logger::GetInstance());
}

} // namespace testing
} // namespace com
