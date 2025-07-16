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

// Mockins
#include "mockins/pipc/psx/Psx.hpp"

// Unit under Test
#define PIPC_NORETURN
#define private public
#include "pipc/utils/ErrorHandler.hpp"
#undef private

// Other includes
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace pipc;
using namespace utils;

namespace test
{
namespace utils_ut
{
/// @defgroup ErrorHandler_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ErrorHandler_UT
///     :id: TS_UT_ErrorHandler
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_interface, test_equi_class, test_boundary
///
///     **Test Scope**
///
///         Testing of ErrorHandler.
///
///     **Test Design**
///
///         Construct a new ErrorHandler instance, call its methods, and check the results for all the values of
///         ErrorType and the invalid value greater than ErrorType.
///
///     .. doxygengroup:: ErrorHandler_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class ErrorHandler_UT : public testing::Test
{
public:
    ErrorHandler_UT()
    {
        psx::mock::MockPsx = &mockPsx;
        testing::Mock::AllowLeak(&mockPsx);
    }

    ~ErrorHandler_UT()
    {
        mockPsx.setDefaultExpectations();
    }

    /** @brief The mocked(-in) posix callouts. */
    psx::mock::Mock_Psx mockPsx;

    /** @brief Unit under test */
    ErrorHandler errorHandler;
};

/// @addtogroup ErrorHandler_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to CriticalError.**
///
/// **Test Steps**
///  1. Call CriticalError with kPosix.
///  2. Call CriticalError with kGeneral.
///  3. Call CriticalError with other error.
///
/// **Expected Result**
///  1. abort is called once.
///  2. abort is called once.
///  3. abort is called once.
///
/// @endverbatim
TEST_F(ErrorHandler_UT, CriticalErrorOK)
{
    EXPECT_CALL(mockPsx, abort).Times(1);
    errorHandler.CriticalError(ErrorType::kPosix, "test");

    EXPECT_CALL(mockPsx, abort).Times(1);
    errorHandler.CriticalError(ErrorType::kGeneral, "test");

    EXPECT_CALL(mockPsx, abort).Times(1);
    errorHandler.CriticalError(static_cast<ErrorType>(3), "test");
}

/// @addtogroup ErrorHandler_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to Error.**
///
/// **Test Steps**
///  1. Call Error with kGeneral.
///  2. Call Error with kPosix.
///  3. Call Error with other error.
///
/// **Expected Result**
///  1. No fatal failure occurs.
///  2. No fatal failure occurs.
///  3. No fatal failure occurs.
///
/// @endverbatim
TEST_F(ErrorHandler_UT, ErrorOK)
{
    EXPECT_NO_FATAL_FAILURE(errorHandler.Error(ErrorType::kGeneral, "test"));
    EXPECT_NO_FATAL_FAILURE(errorHandler.Error(ErrorType::kPosix, "test"));
    EXPECT_NO_FATAL_FAILURE(errorHandler.Error(static_cast<ErrorType>(3), "test"));
}
} // namespace utils_ut
} // namespace test
