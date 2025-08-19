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
#include "Logging_LogToConsole.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf::logging;

namespace tests
{
namespace unittests
{
/// @brief Unit Test of class LogToConsole
///
/// @page LogToConsoleUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LogToConsole_UT
///      :id: TS_CLASS_LOG-TO-CONSOLE
///      :status: accepted
///      :tests:
///          SC_BOSCH_VRTE_SAF_LOGGING
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of LogToConsole class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for LogToConsole class.
///
///      **Test cases**
///
///      .. doxygenpage:: LogToConsoleUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class LogToConsole_UT : public ::testing::Test
{
public:
protected:
    LogToConsole_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~LogToConsole_UT()
    {
    }

private:
};

/// @page LogToConsoleUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify logging of messages to console**
///
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// |Test Step |        Description                                                 |    Expected Result               |
/// +==========+====================================================================+==================================+
/// |  1       |Create a pointer to LogToConsole object,                            |                                  |
/// |          |create sample message strings and variables                         |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// |  2       |Call logMessage functon with ELogType::fatal and one message        |log message reports "FATAL" with  |
/// |          |string s1                                                           |string s1                         |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// |  3       |Call logMessage functon with ELogType::error and two message        |log message reports "ERROR" with  |
/// |          |strings s1, s2                                                      |strings s1, s2                    |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// |  4       |Call logMessage functon with ELogType::warning and three message    |log message reports "WARNG" with  |
/// |          |strings s1, s2 and s3                                               |strings s1, s2 and s3             |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// |  5       |Call logMessage functon with ELogType::inform and four message      |log message reports "INFO" with   |
/// |          |strings s1, s2, s3 and s4                                           |strings s1, s2, s3 and s4         |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// |  6       |Call logMessage functon with ELogType::debug, a message string s1   |log message reports "DEBUG" with  |
/// |          |and a uint8 variable with low value varu8min(0x0U)                  |string s1 and value (0x0U)        |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// |  7       |Call logMessage functon with ELogType::debug, a message string s1   |log message reports "DEBUG" with  |
/// |          |and a uint8 variable with mid value varu8mid(0xFU)                  |string s1 and value (0xFU)        |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// |  8       |Call logMessage functon with ELogType::debug, a message string s1   |log message reports "DEBUG" with  |
/// |          |and a uint8 variable with max value varu8max(0xFFU)                 |string s1 and value (0xFFU)       |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// |  9       |Call logMessage functon with ELogType::verbose, a message string s1 |log message reports "UNKWN" with  |
/// |          |and a uint16 variable with low value varu16min(0x0U)                |string s1 and value (0x0U)        |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// | 10       |Call logMessage functon with ELogType::verbose, a message string s1 |log message reports "UNKWN" with  |
/// |          |and a uint16 variable with mid value varu16mid(0xFFU)               |string s1 and value (0xFFU)       |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// | 11       |Call logMessage functon with ELogType::verbose, a message string s1 |log message reports "UNKWN" with  |
/// |          |and a uint16 variable with max value varu16max(0xFFFFU)             |string s1 and value (0xFFFFU)     |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// | 12       |Call logMessage functon with ELogType::fatal, a message string s1   |log message reports "FATAL" with  |
/// |          |and a uint32 variable with low value varu32min(0x0U)                |string s1 and value (0x0U)        |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// | 13       |Call logMessage functon with ELogType::fatal, a message string s1   |log message reports "FATAL" with  |
/// |          |and a uint8 variable with mid value varu32mid(0xFFFFU)              |string s1 and value (0xFFFFU)     |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// | 14       |Call logMessage functon with ELogType::fatal, a message string s1   |log message reports "FATAL" with  |
/// |          |and a uint8 variable with max value varu32max(0xFFFFFFFFU)          |string s1 and value (0xFFFFFFFFU) |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// | 15       |Call logMessage functon with ELogType::error, a message string s1   |log message reports "UNKWN" with  |
/// |          |and a uint16 variable with low value varu64min(0x0U)                |string s1 and value (0x0U)        |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// | 16       |Call logMessage functon with ELogType::error, a message string s1   |log message reports "UNKWN" with  |
/// |          |and a uint16 variable with mid value varu64mid(0xFFFFFFFFU)         |string s1 and value (0xFFFFFFFFU) |
/// |          |                                                                    |                                  |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// | 17       |Call logMessage functon with ELogType::error, a message string s1   |log message reports "INFO" with   |
/// |          |and a uint16 variable with max value varu64max(0xFFFFFFFFFFFFFFFFU) |string s1 and value               |
/// |          |                                                                    |(0xFFFFFFFFFFFFFFFFU)             |
/// +----------+--------------------------------------------------------------------+----------------------------------+
/// @endverbatim
/// @}
TEST_F(LogToConsole_UT, VerifyLogMessage)
{
    const ara::core::String logname = "loggername";
    const ara::core::String s1 = "msg1", s2 = "msg2", s3 = "msg3", s4 = "msg4";
    ara::core::String valStr, strStdout, strExpected;
    const uint8_t varu8min = 0x0U, varu8mid = 0xFU, varu8max = 0xFFU;
    const uint16_t varu16min = 0x0U, varu16mid = 0xFFU, varu16max = 0xFFFFU;
    const uint32_t varu32min = 0x0U, varu32mid = 0xFFFFU, varu32max = 0xFFFFFFFFU;
    const uint64_t varu64min = 0x0U, varu64mid = 0xFFFFFFFFU, varu64max = 0xFFFFFFFFFFFFFFFFU;

    // 1. calling of logging operations
    //    Result: log messages are handled by standard console

    LogToConsole* lc_p = new LogToConsole(logname);

    // 2. logging with one message
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::fatal, s1);
    strStdout = testing::internal::GetCapturedStdout();
    strExpected = logname + " - FATAL: " + s1 + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 3. logging with two messages
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::error, s1, s2);
    strStdout = testing::internal::GetCapturedStdout();
    strExpected = logname + " - ERROR: " + s1 + s2 + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 4. logging with three messages
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::warning, s1, s2, s3);
    strStdout = testing::internal::GetCapturedStdout();
    strExpected = logname + " - WARNG: " + s1 + s2 + s3 + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 5. logging with four messages
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::inform, s1, s2, s3, s4);
    strStdout = testing::internal::GetCapturedStdout();
    strExpected = logname + " - INFO:  " + s1 + s2 + s3 + s4 + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 6. logging with minimum value of U8
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::debug, s1, varu8min);
    strStdout = testing::internal::GetCapturedStdout();
    valStr = std::to_string(static_cast<uint16_t>(varu8min));
    strExpected = logname + " - DEBUG: " + s1 + valStr + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 7. logging with middle value of U8
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::debug, s1, varu8mid);
    strStdout = testing::internal::GetCapturedStdout();
    valStr = std::to_string(static_cast<uint16_t>(varu8mid));
    strExpected = logname + " - DEBUG: " + s1 + valStr + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 8. logging with maximum value of U8
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::debug, s1, varu8max);
    strStdout = testing::internal::GetCapturedStdout();
    valStr = std::to_string(static_cast<uint16_t>(varu8max));
    strExpected = logname + " - DEBUG: " + s1 + valStr + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 9. logging with minimum value of U16
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::verbose, s1, varu16min);
    strStdout = testing::internal::GetCapturedStdout();
    valStr = std::to_string(varu16min);
    strExpected = logname + " - UNKWN: " + s1 + valStr + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 10. logging with middle value of U16
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::verbose, s1, varu16mid);
    strStdout = testing::internal::GetCapturedStdout();
    valStr = std::to_string(varu16mid);
    strExpected = logname + " - UNKWN: " + s1 + valStr + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 11. logging with maximum value of U16
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::verbose, s1, varu16max);
    strStdout = testing::internal::GetCapturedStdout();
    valStr = std::to_string(varu16max);
    strExpected = logname + " - UNKWN: " + s1 + valStr + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 12. logging with minimum value of U32
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::fatal, s1, varu32min);
    strStdout = testing::internal::GetCapturedStdout();
    valStr = std::to_string(varu32min);
    strExpected = logname + " - FATAL: " + s1 + valStr + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 13. logging with middle value of U32
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::fatal, s1, varu32mid);
    strStdout = testing::internal::GetCapturedStdout();
    valStr = std::to_string(varu32mid);
    strExpected = logname + " - FATAL: " + s1 + valStr + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 14. logging with maximum value of U32
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::fatal, s1, varu32max);
    strStdout = testing::internal::GetCapturedStdout();
    valStr = std::to_string(varu32max);
    strExpected = logname + " - FATAL: " + s1 + valStr + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 15. logging with minimum value of U64
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::error, s1, varu64min);
    strStdout = testing::internal::GetCapturedStdout();
    valStr = std::to_string(varu64min);
    strExpected = logname + " - ERROR: " + s1 + valStr + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 16. logging with middle value of U64
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::error, s1, varu64mid);
    strStdout = testing::internal::GetCapturedStdout();
    valStr = std::to_string(varu64mid);
    strExpected = logname + " - ERROR: " + s1 + valStr + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    // 17. logging with maximum value of U64
    testing::internal::CaptureStdout();
    lc_p->logMessage(ELogType::error, s1, varu64max);
    strStdout = testing::internal::GetCapturedStdout();
    valStr = std::to_string(varu64max);
    strExpected = logname + " - ERROR: " + s1 + valStr + "\n";

    EXPECT_STREQ(strStdout.c_str(), strExpected.c_str());

    delete lc_p;
}
/// @page LogToConsoleUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify LogToConsole object from ISafetyLogger**
///
/// +----------+------------------------------------------------------------------------+----------------------------+
/// |Test Step |        Description                                                     |    Expected Result         |
/// +==========+========================================================================+============================+
/// |  1       |Create strings with sample log name, type and message                   |                            |
/// +----------+------------------------------------------------------------------------+----------------------------+
/// |  2       |Obtain an instance of ISafetyLogger for ELoggerName::errorManagement,   |log message contains        |
/// |          |then call logMessage with ELogType::fatal and a strMsg ("message")      |"ErrorManagement - FATAL`:` |
/// |          |                                                                        |message"                    |
/// +----------+------------------------------------------------------------------------+----------------------------+
/// |  3       |Obtain an instance of ISafetyLogger for ELoggerName::softwareWatchdog,  |log message contains        |
/// |          |then call logMessage with ELogType::error and a strMsg ("message")      |"SoftwareWatchdog - ERROR`:`|
/// |          |                                                                        |message"                    |
/// +----------+------------------------------------------------------------------------+----------------------------+
/// |  4       |Obtain an instance of ISafetyLogger for ELoggerName::errorManagement,   |log message contains        |
/// |          |then call logMessage with ELogType::warning and a strMsg ("message")    |"ErrorManagement - WARNG`:` |
/// |          |                                                                        |message"                    |
/// +----------+------------------------------------------------------------------------+----------------------------+
/// @endverbatim
/// @}
TEST_F(LogToConsole_UT, VerifyGetInstance)
{
    std::string strLogName, strLogType, strMsg, strStdout, strExpected;

    // Calling of logging operation by LogToConsole object from ISafetyLogger

    // 2. Object for Error Management
    //    Result: Log message for "Error management" is displayed in console.
    strLogName = "ErrorManagement ";
    strLogType = " - FATAL: ";
    strMsg = "message";

    testing::internal::CaptureStdout();
    (ISafetyLogger::getInstance(ELoggerName::errorManagement)).logMessage(ELogType::fatal, strMsg);
    strStdout = testing::internal::GetCapturedStdout();
    strExpected = strLogName + strLogType + strMsg + "\n";

    EXPECT_STREQ(strExpected.c_str(), strStdout.c_str());

    // 3. Object for Software Watchdog
    //    Result: Log message for "Software Watchdog" is displayed in console.
    strLogName = "SoftwareWatchdog";
    strLogType = " - ERROR: ";
    strMsg = "message";

    testing::internal::CaptureStdout();
    (ISafetyLogger::getInstance(ELoggerName::softwareWatchdog)).logMessage(ELogType::error, strMsg);
    strStdout = testing::internal::GetCapturedStdout();
    strExpected = strLogName + strLogType + strMsg + "\n";

    EXPECT_STREQ(strExpected.c_str(), strStdout.c_str());

    // 4. Invalid case
    //    Result: Log message for "Error management" is displayed in console.
    strLogName = "ErrorManagement ";
    strLogType = " - WARNG: ";
    strMsg = "message";

    testing::internal::CaptureStdout();
    (ISafetyLogger::getInstance(static_cast<ELoggerName>(2))).logMessage(ELogType::warning, strMsg);
    strStdout = testing::internal::GetCapturedStdout();
    strExpected = strLogName + strLogType + strMsg + "\n";

    EXPECT_STREQ(strExpected.c_str(), strStdout.c_str());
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
