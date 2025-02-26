//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "Logging_ISafetyLogger.hpp"
#include "Logging_LogDisabled.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf::logging;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of class LogDisabled
///
/// @page LogDisabledUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LogDisabled_UT
///      :id: TS_CLASS_LOG-DISABLED
///      :status: accepted
///      :tests:
///          SC_BOSCH_VRTE_SAF_LOGGING
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of LogDisabled class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for LogDisabled class.
///
///      **Test cases**
///
///      .. doxygenpage:: LogDisabledUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

// Provide access to protected elements of class under test
class LogDisabledTestWrapper : public LogDisabled
{
public:
};

class LogDisabled_UT : public ::testing::Test
{
public:
protected:
    LogDisabled_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~LogDisabled_UT()
    {
    }

private:
};

/// @page LogDisabledUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify if logging does not happen after invoking LogDisabled()**
///
/// ========= ===================================================================================== ====================
/// Test Step         Description                                                                    Expected Result
/// ========= ===================================================================================== ====================
///     1      Invoke the LogDisabled() functionality
///
///     2      Call logging functon with type as fatal and one message string s1                      No log message
///
///     3      Call logging functon with type as error and two message strings s1, s2                 No log message
///
///     4      Call logging functon with type as warning and three message strings s1, s2, s3         No log message
///
///     5      Call logging functon with type as inform and four message strings s1, s2,s3, s4        No log message
///
///     6      Call logging functon with type as debug, a message string s1 and a variable varu8      No log message
///
///     7      Call logging functon with type as verbose, a message string s1 and a variable varu16   No log message
///
///     8      Call logging functon with type as fatal, a message string s1 and a variable varu32     No log message
///
///     9      Call logging functon with type as error, a message string s1 and a variable varu64     No log message
/// ========= ===================================================================================== ====================
///
/// @endverbatim
/// @}
TEST_F(LogDisabled_UT, VerifyLogMessage)
{
    const ara::core::String s1 = "msg1", s2 = "msg2", s3 = "msg3", s4 = "msg4";
    const uint8_t varu8 = 100U;
    const uint16_t varu16 = 10000U;
    const uint32_t varu32 = 100000000U;
    const uint64_t varu64 = 10000000000000000U;

    LogDisabled* ld_p = new LogDisabled();

    // 1. calling of logging operations
    ld_p->logMessage(ELogType::fatal, s1);
    ld_p->logMessage(ELogType::error, s1, s2);
    ld_p->logMessage(ELogType::warning, s1, s2, s3);
    ld_p->logMessage(ELogType::inform, s1, s2, s3, s4);
    ld_p->logMessage(ELogType::debug, s1, varu8);
    ld_p->logMessage(ELogType::verbose, s1, varu16);
    ld_p->logMessage(ELogType::fatal, s1, varu32);
    ld_p->logMessage(ELogType::error, s1, varu64);

    delete ld_p;
}

/// @page LogDisabledUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify LogDisabled object from ISafetyLogger**
///
/// ========= ===================================================================== ======================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ======================
///     1     | Call logMessage() for Error Management by LogDisabled object
///           | from ISafetyLogger with type as fatal and one message string s1     No log message
///     2     | Call logMessage() for Software Watchdog by LogDisabled object
///           | from ISafetyLogger with type as error and one message string s1     No log message
///     3     | Call logMessage() for invalid case by LogDisabled object
///           | from ISafetyLogger with type as warning and one message string s1   No log message
/// ========= ===================================================================== ======================
///
/// @endverbatim
/// @}
TEST_F(LogDisabled_UT, VerifyGetInstance)
{
    std::string strMsg("message");

    // Calling of logging operation by LogDisabled object from ISafetyLogger

    // 1. for Error Management
    (ISafetyLogger::getInstance(ELoggerName::errorManagement)).logMessage(ELogType::fatal, strMsg);

    // 2. for Software Watchdog
    (ISafetyLogger::getInstance(ELoggerName::softwareWatchdog)).logMessage(ELogType::error, strMsg);

    // 3. for invalid case
    (ISafetyLogger::getInstance(static_cast<ELoggerName>(2))).logMessage(ELogType::warning, strMsg);
}
}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testResult = RUN_ALL_TESTS();
    return testResult;
}
