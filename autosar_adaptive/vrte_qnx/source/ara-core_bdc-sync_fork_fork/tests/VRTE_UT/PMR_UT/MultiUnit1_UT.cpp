//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cassert>
EXCLUDE_COVERAGE_END

#include "Multiunit_UT.h"

/// @addtogroup PMR_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test case: Verify that linking multiple source files including the safe_memory_resource header works**
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Create a small program split over multiple   The program compiles and links
///           source files, all of which include a common  without multiple definitions errors
///           header which includes safe_memory_resource
/// ========= ============================================ ====================================
///
/// @endverbatim

TEST(Linking, LinkMultipleCompilationUnits) {
    // The test itself is not important, only that the program compiles
    EXPECT_EQ(test_func(1), 2);
}
