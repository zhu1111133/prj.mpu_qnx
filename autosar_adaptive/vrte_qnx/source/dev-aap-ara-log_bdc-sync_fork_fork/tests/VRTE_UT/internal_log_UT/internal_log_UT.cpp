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

/// @brief Internal Logging Unit-Tests
///
/// @page InternalLogUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: InternalLog_UT
///    :id: TS_UT_INTERNAL_LOG
///    :status: accepted
///    :tests: SC_LOG_CORE
///    :satisfied_by: UT_TESTFILE_INTERNAL_LOG
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The ``FATAL_LOG()``, ``ERROR_LOG()``, ``WARN_LOG()``, ``INFO_LOG()``, ``DEBUG_LOG()`` and ``VERBOSE_LOG()``macros used internally in the LOG library are tested.
///    - A message with the user-supplied arguments is created and passed on to the macro
///    - The ``INTERNAL_LOG_LEVEL`` environment variable is set to ``DEBUG``, which will print msgs with higher severity but skip ``VERBOSE`` level logs.
///    - The LogMode enum to LogMode String conversion map is tested for valid ``kConsole``, ``kRemote``, ``kFile`` and another invalid enum value.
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

class InternalLog_UT : public ::testing::Test {
   public:
};

namespace internal_log_ut {

TEST_F(InternalLog_UT, InvokeLogMacros_SetEnvVarDebug_VerboseMsgsExcluded) {
    // Arrange
    setenv("ENABLE_INTERNAL_LOG", "ON", 1);
    setenv("INTERNAL_LOG_LEVEL", "DEBUG", 1);

    // INTERNAL_LOG_LEVEL is set to DEBUG for this test, which means the VERBOSE log should not be printed
    ara::core::StringView msg = "This is a test internal log message!";
    ara::core::Array<ara::core::StringView, 5> present_loglvls { "FATAL", "ERROR", "WARN", "INFO", "DEBUG"};
    ara::core::StringView missing_loglvl = "VERBOSE";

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
    }
    // The VERBOSE log should not be in the output error stream, since INTERNAL_LOG_LEVEL=DEBUG
    EXPECT_THAT(output_stderr, Not(testing::HasSubstr(missing_loglvl.data())));

    setenv("ENABLE_INTERNAL_LOG", "OFF", 1);
    setenv("INTERNAL_LOG_LEVEL", "", 1);
}

TEST_F(InternalLog_UT, LogModeToString_ValidLogMode_ReturnsString) {
    ara::log::LogMode modes[] = {ara::log::LogMode::kRemote, ara::log::LogMode::kFile, ara::log::LogMode::kConsole,
                                 static_cast<ara::log::LogMode>(UINT8_MAX)};
    const char* strings[] = {"Remote", "File", "Console", "Invalid Log Mode!"};

    for (unsigned int i = 0; i < sizeof(modes) / sizeof(modes[0]); i++) {
        EXPECT_STREQ(GetLogModeString(modes[i]), strings[i]);
    }
}

} // namespace internal_log_ut
