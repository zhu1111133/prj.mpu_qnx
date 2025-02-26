//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Other includes
#include <gtest/gtest.h>
#include <iostream>

// Unit under Test
#include "pipc/utils/ErrnoToReturnCode.hpp"

using namespace pipc;
using namespace utils;

namespace test
{
namespace utils_ut
{
/// @defgroup ErrnoToReturnCode_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ErrnoToReturnCode_UT
///     :id: TS_UT_ErrnoToReturnCode
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_interface, test_equi_class, test_boundary
///
///     **Test Scope**
///
///         Testing of ErrnoToReturnCode.
///
///     **Test Design**
///
///         Call ErrnoToReturnCode methods, and check the results for all the values which function deal with and the
///         invalid value -1.
///
///     .. doxygengroup:: ErrnoToReturnCode_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class ErrnoToReturnCode_UT : public testing::Test
{
};

/// @addtogroup ErrnoToReturnCode_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to ErrnoToReturnCode.**
///
/// **Test Steps**
///  1. Call ErrnoToReturnCode with EPERM.
///  2. Call ErrnoToReturnCode with EACCES.
///  3. Call ErrnoToReturnCode with ECONNREFUSED.
///  4. Call ErrnoToReturnCode with EINVAL.
///  5. Call ErrnoToReturnCode with ENOENT.
///  6. Call ErrnoToReturnCode with EMFILE.
///  7. Call ErrnoToReturnCode with ENFILE.
///  8. Call ErrnoToReturnCode with ENOMEM.
///  9. Call ErrnoToReturnCode with EBADF.
///  10. Call ErrnoToReturnCode with ESRCH.
///  11. Call ErrnoToReturnCode with EBUSY.
///  12. Call ErrnoToReturnCode with EEXIST.
///  13. Call ErrnoToReturnCode with other error.
///
/// **Expected Result**
///  1. ErrnoToReturnCode returns kPermissionDenied.
///  2. ErrnoToReturnCode returns kPermissionDenied.
///  3. ErrnoToReturnCode returns kNotAvailable.
///  4. ErrnoToReturnCode returns kInvalidInput.
///  5. ErrnoToReturnCode returns kNoSuchFileOrDirectory.
///  6. ErrnoToReturnCode returns kTooManyOpenFiles.
///  7. ErrnoToReturnCode returns kTooManyOpenFiles.
///  8. ErrnoToReturnCode returns kOutOfMemory.
///  9. ErrnoToReturnCode returns kBadFileDescriptor.
///  10. ErrnoToReturnCode returns kNoSuchProcess.
///  11. ErrnoToReturnCode returns kBusy.
///  12. ErrnoToReturnCode returns kExists.
///  13. ErrnoToReturnCode returns kGeneralError.
///
/// @endverbatim
TEST_F(ErrnoToReturnCode_UT, ErrnoToReturnCode)
{
    EXPECT_EQ(ErrnoToReturnCode(EPERM), ReturnCode::kPermissionDenied);
    EXPECT_EQ(ErrnoToReturnCode(EACCES), ReturnCode::kPermissionDenied);
    EXPECT_EQ(ErrnoToReturnCode(ECONNREFUSED), ReturnCode::kNotAvailable);
    EXPECT_EQ(ErrnoToReturnCode(EINVAL), ReturnCode::kInvalidInput);
    EXPECT_EQ(ErrnoToReturnCode(ENOENT), ReturnCode::kNoSuchFileOrDirectory);
    EXPECT_EQ(ErrnoToReturnCode(EMFILE), ReturnCode::kTooManyOpenFiles);
    EXPECT_EQ(ErrnoToReturnCode(ENFILE), ReturnCode::kTooManyOpenFiles);
    EXPECT_EQ(ErrnoToReturnCode(ENOMEM), ReturnCode::kOutOfMemory);
    EXPECT_EQ(ErrnoToReturnCode(EBADF), ReturnCode::kBadFileDescriptor);
    EXPECT_EQ(ErrnoToReturnCode(ESRCH), ReturnCode::kNoSuchProcess);
    EXPECT_EQ(ErrnoToReturnCode(EBUSY), ReturnCode::kBusy);
    EXPECT_EQ(ErrnoToReturnCode(EEXIST), ReturnCode::kExists);
    EXPECT_EQ(ErrnoToReturnCode(-1), ReturnCode::kGeneralError);
}

} // namespace utils_ut
} // namespace test
