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

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "LoggingMock.h"
#include "Logging_ISafetyLogger.hpp"
#include "Logging_LogToDlt.hpp"

using namespace bosch::vrte::saf::logging;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of class LogToDlt
///
/// @page LogToDltUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LogToDlt_UT
///      :id: TS_CLASS_LOG-TO-DLT
///      :status: accepted
///      :tests:
///          SC_BOSCH_VRTE_SAF_LOGGING
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of LogToDlt class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for LogToDlt class.
///
///      **Test cases**
///
///      .. doxygenpage:: LogToDltUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class LogToDlt_UT : public ::testing::Test
{
public:
protected:
    LogToDlt_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~LogToDlt_UT()
    {
    }

private:
};

/// @page LogToDltUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify logging of message in DLT**
///
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// |Test Step |        Description                                                  |    Expected Result              |
/// +==========+=====================================================================+=================================+
/// |  1       |Create sample message strings, contentId, contextDescription         |                                 |
/// |          |and sample variables                                                 |                                 |
/// +----------+---------------------------------------------------------------------+------------+--------------------+
/// |  2       |Checking mapping between ELogType and  ara::log::LogLevel            |ElogType    |ara::log::LogLevel  |
/// |          |                                                                     +------------+--------------------+
/// |          |                                                                     | | fatal    | | kFatal           |
/// |          |                                                                     | | error    | | kError           |
/// |          |                                                                     | | warning  | | kWarn            |
/// |          |                                                                     | | inform   | | kInfo            |
/// |          |                                                                     | | debug    | | kDebug           |
/// |          |                                                                     | | verbose  | | kVerbose         |
/// +----------+---------------------------------------------------------------------+------------+--------------------+
/// |  3       |Call logMessage functon with ELogType::fatal and one message         |ara::log::LogLevel is "kFatal"   |
/// |          |string s1 and expect ara::logger_mock call with ara::log::LogStream  |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// |  4       |Call logMessage functon with ELogType::error and two message strings |ara::log::LogLevel is "kError"   |
/// |          |s1, s2 and expect ara::logger_mock call with ara::log::LogStream     |                                 |
/// |          |                                                                     |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// |  5       |Call logMessage functon with ELogType::warning and three message     |ara::log::LogLevel is "kWarn"    |
/// |          |strings s1, s2 and s3 and expect ara::logger_mock call               |                                 |
/// |          |with ara::log::LogStream                                             |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// |  6       |Call logMessage functon with ELogType::inform and four message       |ara::log::LogLevel is "kInfo"    |
/// |          |strings s1, s2, s3 and s4                                            |                                 |
/// |          |and expect ara::logger_mock call with ara::log::LogStream            |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// |  7       |Call logMessage functon with ELogType::debug, a message string s1    |ara::log::LogLevel is "kDebug"   |
/// |          |and a uint8 variable with low value varu8min(0x0U)                   |                                 |
/// |          |and expect ara::logger_mock call with ara::log::LogStream            |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// |  8       |Call logMessage functon with ELogType::debug, a message string s1    |ara::log::LogLevel is "kDebug"   |
/// |          |and a uint8 variable with mid value varu8mid(0xFU)                   |                                 |
/// |          |and expect ara::logger_mock call with ara::log::LogStream            |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// |  9       |Call logMessage functon with ELogType::debug, a message string s1    |ara::log::LogLevel is "kDebug"   |
/// |          |and a uint8 variable with max value varu8max(0xFFU)                  |                                 |
/// |          |and expect ara::logger_mock call with ara::log::LogStream            |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// | 10       |Call logMessage functon with ELogType::verbose, a message string s1  |ara::log::LogLevel is "kVerbose" |
/// |          |and a uint16 variable with low value varu16min(0x0U)                 |                                 |
/// |          |and expect ara::logger_mock call with ara::log::LogStream            |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// | 11       |Call logMessage functon with ELogType::verbose, a message string s1  |ara::log::LogLevel is "kVerbose" |
/// |          |and a uint16 variable with mid value varu16mid(0xFFU)                |                                 |
/// |          |and expect ara::logger_mock call with ara::log::LogStream            |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// | 12       |Call logMessage functon with ELogType::verbose, a message string s1  |ara::log::LogLevel is "kVerbose" |
/// |          |and a uint16 variable with max value varu16max(0xFFFFU)              |                                 |
/// |          |and expect ara::logger_mock call with ara::log::LogStream            |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// | 13       |Call logMessage functon with ELogType::fatal, a message string s1    |ara::log::LogLevel is "kFatal"   |
/// |          |and a uint32 variable with low value varu32min(0x0U)                 |                                 |
/// |          |and expect ara::logger_mock call with ara::log::LogStream            |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// | 14       |Call logMessage functon with ELogType::fatal, a message string s1    |ara::log::LogLevel is "kFatal"   |
/// |          |and a uint8 variable with mid value varu32mid(0xFFFFU)               |                                 |
/// |          |and expect ara::logger_mock call with ara::log::LogStream            |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// | 15       |Call logMessage functon with ELogType::fatal, a message string s1    |ara::log::LogLevel is "kFatal"   |
/// |          |and a uint8 variable with max value varu32max(0xFFFFFFFFU)           |                                 |
/// |          |and expect ara::logger_mock call with ara::log::LogStream            |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// | 16       |Call logMessage functon with ELogType::error, a message string s1    |ara::log::LogLevel is "kError"   |
/// |          |and a uint16 variable with low value varu64min(0x0U)                 |                                 |
/// |          |and expect ara::logger_mock call with ara::log::LogStream            |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// | 17       |Call logMessage functon with ELogType::error, a message string s1    |ara::log::LogLevel is "kError"   |
/// |          |and a uint16 variable with mid value varu64mid(0xFFFFFFFFU)          |                                 |
/// |          |and expect ara::logger_mock call with ara::log::LogStream            |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// | 18       |Call logMessage functon with ELogType::error, a message string s1    |ara::log::LogLevel is "kError"   |
/// |          |and a uint16 variable with max value varu64max(0xFFFFFFFFFFFFFFFFU)  |                                 |
/// |          |and expect ara::logger_mock call with ara::log::LogStream            |                                 |
/// +----------+---------------------------------------------------------------------+---------------------------------+
/// @endverbatim
/// @}
TEST_F(LogToDlt_UT, VerifyLogMessage)
{
    const ara::core::String ctxtId = "contextId", ctxtDes = "contextDes";
    const ara::core::String s1 = "msg1", s2 = "msg2", s3 = "msg3", s4 = "msg4";
    ara::core::String valStr;
    ara::core::String strExpected;

    const uint8_t varu8min = 0x0U, varu8mid = 0xFU, varu8max = 0xFFU;
    const uint16_t varu16min = 0x0U, varu16mid = 0xFFU, varu16max = 0xFFFFU;
    const uint32_t varu32min = 0x0U, varu32mid = 0xFFFFU, varu32max = 0xFFFFFFFFU;
    const uint64_t varu64min = 0x0U, varu64mid = 0xFFFFFFFFU, varu64max = 0xFFFFFFFFFFFFFFFFU;

    // 2. checking mapping between ELogType and  ara::log::LogLevel
    //    Enum class LogLevel : uint8_t begins with kOff = 0x00, ///< No logging  see include/ara/log/common.h
    uint8_t shift = 1;
    EXPECT_EQ(static_cast<uint8_t>(ELogType::fatal) + shift, static_cast<uint8_t>(ara::log::LogLevel::kFatal));
    EXPECT_EQ(static_cast<uint8_t>(ELogType::error) + shift, static_cast<uint8_t>(ara::log::LogLevel::kError));
    EXPECT_EQ(static_cast<uint8_t>(ELogType::warning) + shift, static_cast<uint8_t>(ara::log::LogLevel::kWarn));
    EXPECT_EQ(static_cast<uint8_t>(ELogType::inform) + shift, static_cast<uint8_t>(ara::log::LogLevel::kInfo));
    EXPECT_EQ(static_cast<uint8_t>(ELogType::debug) + shift, static_cast<uint8_t>(ara::log::LogLevel::kDebug));
    EXPECT_EQ(static_cast<uint8_t>(ELogType::verbose) + shift, static_cast<uint8_t>(ara::log::LogLevel::kVerbose));

    std::shared_ptr<ara::log::LoggingMock> ara_logging_mock{std::make_shared<ara::log::LoggingMock>()};
    std::shared_ptr<ara::log::LoggerMock> ara_logger_mock{std::make_shared<ara::log::LoggerMock>()};
    loggingMock_ptr = ara_logging_mock;  // defined in #include "LoggingMock.h"
    loggerMock_ptr = ara_logger_mock;    // defined in #include "LoggingMock.h"

    // calling of logging operations
    // Result: log messages are handled by DLT

    ara::log::LogLevel logLevel = ara::log::LogLevel::kFatal;
    ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);

    EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_)).WillOnce(testing::ReturnRef(ctxt));
    LogToDlt* ld_p = new LogToDlt(ctxtId, ctxtDes);

    // 3. logging with one message
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kFatal;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogFatal())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::fatal, s1);
    }

    // 4. logging with two messages
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kError;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogError())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::error, s1, s2);
    }

    // 5. logging with three messages
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kWarn;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogWarn())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::warning, s1, s2, s3);
    }

    // 6. logging with four messages
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kInfo;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogInfo())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::inform, s1, s2, s3, s4);
    }

    // 7. logging with minimum value of U8
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kDebug;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogDebug())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::debug, s1, varu8min);
    }

    // 8. logging with middle value of U8
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kDebug;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogDebug())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::debug, s1, varu8mid);
    }

    // 9. logging with maximum value of U8
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kDebug;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogDebug())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::debug, s1, varu8max);
    }

    // 10. logging with minimum value of U16
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kVerbose;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogVerbose())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::verbose, s1, varu16min);
    }

    // 11. logging with middle value of U16
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kVerbose;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogVerbose())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::verbose, s1, varu16mid);
    }

    // 12. logging with maximum value of U16
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kVerbose;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogVerbose())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::verbose, s1, varu16max);
    }

    // 13. logging with minimum value of U32
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kFatal;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogFatal())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::fatal, s1, varu32min);
    }

    // 14. logging with middle value of U32
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kFatal;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogFatal())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::fatal, s1, varu32mid);
    }

    // 15. logging with maximum value of U32
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kFatal;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogFatal())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::fatal, s1, varu32max);
    }

    // 16. logging with minimum value of U64
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kError;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogError())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::error, s1, varu64min);
    }

    // 17. logging with middle value of U64
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kError;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogError())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::error, s1, varu64mid);
    }

    // 18. logging with maximum value of U64
    {
        ara::log::LogLevel logLevel = ara::log::LogLevel::kError;
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logger_mock, LogError())
            .WillOnce(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
        ld_p->logMessage(ELogType::error, s1, varu64max);
    }

    delete ld_p;
}

/// @page LogToDltUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify LogToDlt object from ISafetyLogger**
///
/// +----------+------------------------------------------------------------------------+------------------------------+
/// |Test Step |        Description                                                     |    Expected Result           |
/// +==========+========================================================================+==============================+
/// |  1       |Create strings with sample log name, type and message                   |                              |
/// +----------+------------------------------------------------------------------------+------------------------------+
/// |  2       |Obtain an instance of ISafetyLogger for ELoggerName::errorManagement,   |Log message for               |
/// |          |then call logMessage with ELogType::fatal and a strMsg ("message")      |"Error management"            |
/// |          |                                                                        |is displayed in DLT           |
/// +----------+------------------------------------------------------------------------+------------------------------+
/// |  3       |Obtain an instance of ISafetyLogger for ELoggerName::softwareWatchdog,  |Log message for "Software     |
/// |          |then call logMessage with ELogType::error and a strMsg ("message")      |Watchdog" is displayed in DLT |
/// |          |                                                                        |                              |
/// +----------+------------------------------------------------------------------------+------------------------------+
/// |  4       |Obtain an instance of ISafetyLogger for ELoggerName::errorManagement,   |Log message for               |
/// |          |then call logMessage with ELogType::warning and a strMsg ("message")    |"Error management"            |
/// |          |                                                                        |is displayed in DLT           |
/// +----------+------------------------------------------------------------------------+------------------------------+
/// @endverbatim
/// @}
TEST_F(LogToDlt_UT, VerifyGetInstance)
{
    std::string strMsg("message");

    // calling of logging operation by LogToDlt object from ISafetyLogger

    // 2. Object for Error Management
    //    Result: Log message for "Error management" is displayed in DLT.
    (ISafetyLogger::getInstance(ELoggerName::errorManagement)).logMessage(ELogType::fatal, strMsg);
    // EXPECT_STREQ(mockLoggerCtxId.c_str(), "ERM1");

    // 3. Object for Software Watchdog
    //    Result: Log message for "Software Watchdog" is displayed in DLT.
    (ISafetyLogger::getInstance(ELoggerName::softwareWatchdog)).logMessage(ELogType::error, strMsg);
    // EXPECT_STREQ(mockLoggerCtxId.c_str(), "SWD1");

    // 3. Invalid case
    //    Result: Log message for "Error management" is displayed in DLT.
    (ISafetyLogger::getInstance(static_cast<ELoggerName>(2))).logMessage(ELogType::warning, strMsg);
    // EXPECT_STREQ(mockLoggerCtxId.c_str(), "ERM1");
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
