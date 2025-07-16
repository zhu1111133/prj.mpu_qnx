//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "LoggingMock.h"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::Exactly;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Matcher;
using ::testing::Return;

namespace tests
{
namespace unittests
{
namespace phmlogger_ut
{
/// @brief Unit Test of class PhmLogger
///
/// @page PhmLoggerUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PhmLogger_UT
///      :id: TS_CLASS_PHMLOGGER
///      :status: accepted
///      :tests:
///          SC_BOSCH_VRTE_SAF_LOGGING
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of PhmLogger class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for PhmLogger class.
///
/// @endverbatim
/// @}
class PhmLogger_UT : public ::testing::Test
{
public:
    inline void expectCreateLoggerWithLogLevel(ara::log::LogLevel logLevel)
    {
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_))
            .WillRepeatedly(testing::ReturnRef(ctxt));
    }
    inline void expectCallToFatalLog()
    {
        ara::log::Logger ctxt("ctxId", "ctxDescription", ara::log::LogLevel::kFatal);
        EXPECT_CALL(*ara_logger_mock, LogFatal())
            .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(ara::log::LogLevel::kFatal, ctxt))));
    }
    inline void expectCallToErrorLog()
    {
        ara::log::Logger ctxt("ctxId", "ctxDescription", ara::log::LogLevel::kError);
        EXPECT_CALL(*ara_logger_mock, LogError())
            .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(ara::log::LogLevel::kError, ctxt))));
    }
    inline void expectCallToWarnLog()
    {
        ara::log::Logger ctxt("ctxId", "ctxDescription", ara::log::LogLevel::kWarn);
        EXPECT_CALL(*ara_logger_mock, LogWarn())
            .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(ara::log::LogLevel::kWarn, ctxt))));
    }
    inline void expectCallToDebugLog()
    {
        ara::log::Logger ctxt("ctxId", "ctxDescription", ara::log::LogLevel::kDebug);
        EXPECT_CALL(*ara_logger_mock, LogDebug())
            .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(ara::log::LogLevel::kDebug, ctxt))));
    }
    inline void expectCallToInfoLog()
    {
        ara::log::Logger ctxt("ctxId", "ctxDescription", ara::log::LogLevel::kInfo);
        EXPECT_CALL(*ara_logger_mock, LogInfo())
            .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(ara::log::LogLevel::kInfo, ctxt))));
    }
    inline void expectCallToVerboseLog()
    {
        ara::log::Logger ctxt("ctxId", "ctxDescription", ara::log::LogLevel::kVerbose);
        EXPECT_CALL(*ara_logger_mock, LogVerbose())
            .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(ara::log::LogLevel::kVerbose, ctxt))));
    }

protected:
    PhmLogger_UT()
    {
    }
    void SetUp()
    {
        // Logger mocks
        loggingMock_ptr = ara_logging_mock;  // defined in #include "LoggingMock.h"
        loggerMock_ptr = ara_logger_mock;    // defined in #include "LoggingMock.h"
    }
    void TearDown()
    {
        loggingMock_ptr.reset();
        loggerMock_ptr.reset();
    }
    ~PhmLogger_UT()
    {
        ara_logging_mock.reset();
        ara_logger_mock.reset();
    }

    // logger mocks
    std::shared_ptr<ara::log::LoggingMock> ara_logging_mock{std::make_shared<ara::log::LoggingMock>()};
    std::shared_ptr<ara::log::LoggerMock> ara_logger_mock{std::make_shared<ara::log::LoggerMock>()};

private:
};

TEST_F(PhmLogger_UT, VerifySupervisionContextFatalMessage)
{
    ara::log::LogLevel fatalLogLevel = ara::log::LogLevel::kFatal;
    expectCreateLoggerWithLogLevel(fatalLogLevel);

    logging::PhmLogger& supervisionLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision));

    expectCallToFatalLog();
    supervisionLogger_r.LogFatal() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                   << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                   << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifySupervisionContextErrorMessage)
{
    ara::log::LogLevel errorLogLevel = ara::log::LogLevel::kError;
    expectCreateLoggerWithLogLevel(errorLogLevel);

    logging::PhmLogger& supervisionLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision));

    expectCallToErrorLog();
    supervisionLogger_r.LogError() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                   << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                   << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifySupervisionContextDebugMessage)
{
    ara::log::LogLevel debugLogLevel = ara::log::LogLevel::kDebug;
    expectCreateLoggerWithLogLevel(debugLogLevel);

    logging::PhmLogger& supervisionLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision));

    expectCallToDebugLog();
    supervisionLogger_r.LogDebug() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                   << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                   << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifySupervisionContextWarnMessage)
{
    ara::log::LogLevel warnLogLevel = ara::log::LogLevel::kWarn;
    expectCreateLoggerWithLogLevel(warnLogLevel);

    logging::PhmLogger& supervisionLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision));

    expectCallToWarnLog();
    supervisionLogger_r.LogWarn() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                  << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                  << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifySupervisionContextInfoMessage)
{
    ara::log::LogLevel infoLogLevel = ara::log::LogLevel::kInfo;
    expectCreateLoggerWithLogLevel(infoLogLevel);

    logging::PhmLogger& supervisionLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision));

    expectCallToInfoLog();
    supervisionLogger_r.LogInfo() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                  << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                  << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifySupervisionContextVerboseMessage)
{
    ara::log::LogLevel verboseLogLevel = ara::log::LogLevel::kVerbose;
    expectCreateLoggerWithLogLevel(verboseLogLevel);

    logging::PhmLogger& supervisionLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision));

    expectCallToVerboseLog();
    supervisionLogger_r.LogVerbose() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                     << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                     << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyFactoryContextFatalMessage)
{
    ara::log::LogLevel fatalLogLevel = ara::log::LogLevel::kFatal;
    expectCreateLoggerWithLogLevel(fatalLogLevel);

    logging::PhmLogger& factoryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory));

    expectCallToFatalLog();
    factoryLogger_r.LogFatal() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyFactoryContextErrorMessage)
{
    ara::log::LogLevel errorLogLevel = ara::log::LogLevel::kError;
    expectCreateLoggerWithLogLevel(errorLogLevel);

    logging::PhmLogger& factoryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory));

    expectCallToErrorLog();
    factoryLogger_r.LogError() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyFactoryContextDebugMessage)
{
    ara::log::LogLevel debugLogLevel = ara::log::LogLevel::kDebug;
    expectCreateLoggerWithLogLevel(debugLogLevel);

    logging::PhmLogger& factoryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory));

    expectCallToDebugLog();
    factoryLogger_r.LogDebug() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyFactoryContextWarnMessage)
{
    ara::log::LogLevel warnLogLevel = ara::log::LogLevel::kWarn;
    expectCreateLoggerWithLogLevel(warnLogLevel);

    logging::PhmLogger& factoryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory));

    expectCallToWarnLog();
    factoryLogger_r.LogWarn() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                              << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                              << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyFactoryContextInfoMessage)
{
    ara::log::LogLevel infoLogLevel = ara::log::LogLevel::kInfo;
    expectCreateLoggerWithLogLevel(infoLogLevel);

    logging::PhmLogger& factoryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory));

    expectCallToInfoLog();
    factoryLogger_r.LogInfo() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                              << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                              << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyFactoryContextVerboseMessage)
{
    ara::log::LogLevel verboseLogLevel = ara::log::LogLevel::kVerbose;
    expectCreateLoggerWithLogLevel(verboseLogLevel);

    logging::PhmLogger& factoryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory));

    expectCallToVerboseLog();
    factoryLogger_r.LogVerbose() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                 << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                 << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyRecoveryContextFatalMessage)
{
    ara::log::LogLevel fatalLogLevel = ara::log::LogLevel::kFatal;
    expectCreateLoggerWithLogLevel(fatalLogLevel);

    logging::PhmLogger& recoveryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::recovery));

    expectCallToFatalLog();
    recoveryLogger_r.LogFatal() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyRecoveryContextErrorMessage)
{
    ara::log::LogLevel errorLogLevel = ara::log::LogLevel::kError;
    expectCreateLoggerWithLogLevel(errorLogLevel);

    logging::PhmLogger& recoveryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::recovery));

    expectCallToErrorLog();
    recoveryLogger_r.LogError() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyRecoveryContextDebugMessage)
{
    ara::log::LogLevel debugLogLevel = ara::log::LogLevel::kDebug;
    expectCreateLoggerWithLogLevel(debugLogLevel);

    logging::PhmLogger& recoveryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::recovery));

    expectCallToDebugLog();
    recoveryLogger_r.LogDebug() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyRecoveryContextWarnMessage)
{
    ara::log::LogLevel warnLogLevel = ara::log::LogLevel::kWarn;
    expectCreateLoggerWithLogLevel(warnLogLevel);

    logging::PhmLogger& recoveryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::recovery));

    expectCallToWarnLog();
    recoveryLogger_r.LogWarn() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyRecoveryContextInfoMessage)
{
    ara::log::LogLevel infoLogLevel = ara::log::LogLevel::kInfo;
    expectCreateLoggerWithLogLevel(infoLogLevel);

    logging::PhmLogger& recoveryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::recovery));

    expectCallToInfoLog();
    recoveryLogger_r.LogInfo() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyRecoveryContextVerboseMessage)
{
    ara::log::LogLevel verboseLogLevel = ara::log::LogLevel::kVerbose;
    expectCreateLoggerWithLogLevel(verboseLogLevel);

    logging::PhmLogger& recoveryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::recovery));

    expectCallToVerboseLog();
    recoveryLogger_r.LogVerbose() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                  << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                  << static_cast<double_t>(1.1011);
}
TEST_F(PhmLogger_UT, VerifyWatchdogContextFatalMessage)
{
    ara::log::LogLevel fatalLogLevel = ara::log::LogLevel::kFatal;
    expectCreateLoggerWithLogLevel(fatalLogLevel);

    logging::PhmLogger& watchdogLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::watchdog));

    expectCallToFatalLog();
    watchdogLogger_r.LogFatal() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyWatchdogContextErrorMessage)
{
    ara::log::LogLevel errorLogLevel = ara::log::LogLevel::kError;
    expectCreateLoggerWithLogLevel(errorLogLevel);

    logging::PhmLogger& watchdogLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::watchdog));

    expectCallToErrorLog();
    watchdogLogger_r.LogError() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyWatchdogContextDebugMessage)
{
    ara::log::LogLevel debugLogLevel = ara::log::LogLevel::kDebug;
    expectCreateLoggerWithLogLevel(debugLogLevel);

    logging::PhmLogger& watchdogLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::watchdog));

    expectCallToDebugLog();
    watchdogLogger_r.LogDebug() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyWatchdogContextWarnMessage)
{
    ara::log::LogLevel warnLogLevel = ara::log::LogLevel::kWarn;
    expectCreateLoggerWithLogLevel(warnLogLevel);

    logging::PhmLogger& watchdogLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::watchdog));

    expectCallToWarnLog();
    watchdogLogger_r.LogWarn() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyWatchdogContextInfoMessage)
{
    ara::log::LogLevel infoLogLevel = ara::log::LogLevel::kInfo;
    expectCreateLoggerWithLogLevel(infoLogLevel);

    logging::PhmLogger& watchdogLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::watchdog));

    expectCallToInfoLog();
    watchdogLogger_r.LogInfo() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyWatchdogContextVerboseMessage)
{
    ara::log::LogLevel verboseLogLevel = ara::log::LogLevel::kVerbose;
    expectCreateLoggerWithLogLevel(verboseLogLevel);

    logging::PhmLogger& watchdogLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::watchdog));

    expectCallToVerboseLog();
    watchdogLogger_r.LogVerbose() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                  << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                  << static_cast<double_t>(1.1011);
}

TEST_F(PhmLogger_UT, VerifyDefaultContextLogMessage)
{
    ara::log::LogLevel fatalLogLevel = ara::log::LogLevel::kFatal;
    expectCreateLoggerWithLogLevel(fatalLogLevel);
    logging::PhmLogger::EContext unspecifiedContext = logging::PhmLogger::EContext(100);
    logging::PhmLogger& defaultLogger_r(logging::PhmLogger::getLogger(unspecifiedContext));

    expectCallToFatalLog();
    defaultLogger_r.LogFatal() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);
}

}  // namespace phmlogger_ut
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
