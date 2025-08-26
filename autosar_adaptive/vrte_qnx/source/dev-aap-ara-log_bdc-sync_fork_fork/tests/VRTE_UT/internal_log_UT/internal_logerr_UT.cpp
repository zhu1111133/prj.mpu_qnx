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

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <ara/core/array.h>
EXCLUDE_COVERAGE_END

#include "core/internal_log.h"

using namespace bosch::vrte::log;
using testing::_;

/// @brief Internal Logging Unit-Tests (Fault Injection)
///
/// @page InternalLoggingErrorUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: InternalLog_UT
///    :id: TS_UT_INTERNAL_LOGERR
///    :status: accepted
///    :tests: SC_LOG_CORE
///    :satisfied_by: UT_TESTFILE_INTERNAL_ERRLOG
///    :tags: test_interface, test_boundary, test_fault_inj, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The ``FATAL_LOG()``, ``ERROR_LOG()``, ``WARN_LOG()``, ``INFO_LOG()``, ``DEBUG_LOG()`` and ``VERBOSE_LOG()``macros used internally in the LOG library are tested.
///    - A message with the user-supplied arguments is created and passed on to the macro
///    - The`` INTERNAL_LOG_LEVEL`` environment variable is set to a garbage value, which results in setting the internal loglevel to the default = ``WARNING`` level.
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. The internal logging mechanism is an implementation detail and has no dedicated requirements, hence requirements-based testing is excluded here.
///
///@endverbatim

namespace internal_logerr_ut {

TEST(InternalLog_UT, InvokeLogMacros_LogLevelEnvGarbage_WarnLevelChosen) {
    // Arrange
    setenv("ENABLE_INTERNAL_LOG", "ON", 1);
    setenv("INTERNAL_LOG_LEVEL", "HELLO", 1);

    // INTERNAL_LOG_LEVEL is set to HELLO for this test, the conversion map lookup fails and WARN is set
    ara::core::StringView msg = "This is a test internal log message!";
    ara::core::Array<ara::core::StringView, 3> present_loglvls { "FATAL", "ERROR", "WARN" };
    ara::core::Array<ara::core::StringView, 3> missing_loglvls { "INFO", "DEBUG", "VERBOSE" };

    testing::internal::CaptureStderr();

    // Act
    FATAL_LOG(msg);
    ERROR_LOG(msg);
    WARN_LOG(msg);
    INFO_LOG(msg);
    DEBUG_LOG(msg);
    VERBOSE_LOG(msg);

    std::string output_stderr = testing::internal::GetCapturedStderr();

    // Assert
    for(unsigned int i = 0; i < present_loglvls.size(); i++)
    {
        EXPECT_THAT(output_stderr, testing::HasSubstr(present_loglvls[i].data()));
        EXPECT_THAT(output_stderr, Not(testing::HasSubstr(missing_loglvls[i].data())));
    }

    setenv("ENABLE_INTERNAL_LOG", "OFF", 1);
    setenv("INTERNAL_LOG_LEVEL", "", 1);
}

} // namespace internal_logerr_ut 
