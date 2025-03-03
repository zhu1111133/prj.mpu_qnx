//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2020-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================
#include "common/ExcludeCoverageAdapter.h"
EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
EXCLUDE_COVERAGE_END

#include "core/log_manager.h"

using namespace bosch::vrte::log;

/// @brief LogManager class Unit-Tests
///
/// @page LogManagerUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogManager_UT
///    :id: TS_UT_LogManager
///    :status: accepted
///    :tests: SC_LOG_CORE
///    :satisfied_by: UT_TESTFILE_LOGMANAGER
///    :tags: test_interface, no_test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:type:`bosch::vrte::log::LogManager` type alias together with the :cpp:func:`bosch::vrte::log::GetLogManager` API are validated.
///    - Two instances of ``LogManager`` are created by calling the API and checked for equality.
///    - Due to the singleton nature of its design following the Scott-Meyers singleton design pattern, the check must return ``TRUE``.
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. The API does not take any input parameters, hence we do not use boundary value test strategy.
///    3. The requirements-based tests are performed on SWE.6 i.e Binary test level, and hence excluded from this unit-test.
///
///@endverbatim

class LogManager_UT : public ::testing::Test {
   public:
};

namespace logmanager_ut {

TEST_F(LogManager_UT, GetLogManager_ReturnsSameLogManagerInstance_CalledMultipleTimes) {
    // Arrange & Act
    auto& lm1 = GetLogManager();
    auto& lm2 = GetLogManager();

    // Assert
    EXPECT_EQ(&lm1, &lm2);
}

} // namespace logmanager_ut
