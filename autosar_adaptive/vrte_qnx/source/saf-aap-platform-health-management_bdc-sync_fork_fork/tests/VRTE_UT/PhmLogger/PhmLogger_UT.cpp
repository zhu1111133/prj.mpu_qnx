//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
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
// clang-format off
/// @brief Unit Test of class PhmLogger
///
/// @page PhmLoggerUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PhmLogger_UT
///      :id: TS_UT_PHMLOGGER
///      :status: accepted
///      :tests:
///          SC_BOSCH_VRTE_SAF_LOGGING
///      :tags:
///         no_test_req_based,
///         no_test_boundary,
///         test_equi_class,
///         test_interface,
///         test_fault_inj
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of PhmLogger class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for PhmLogger class.
///
///      **Test Method Rationales**
///
///        .. note::
///           - As there are no dedicated requirements for this class, requirements based testing method is not applicable.
///           - No dedicated boundary test for this class as the returned ara::log::LogStream is an external class from an external library and is not verified here.
///
///      **Test cases**
///
///      .. doxygenpage:: PhmLoggerUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on
class PhmLogger_UT : public testing::TestWithParam<std::tuple<logging::PhmLogger::EContext, std::string>>
{
public:
    inline void expectCreateLoggerWithLogLevel(ara::log::LogLevel logLevel)
    {
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);
        EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_))
            .WillRepeatedly(testing::ReturnRef(ctxt));
    }
    void expectCallToLog(ara::log::LogLevel logLevel)
    {
        ara::log::Logger ctxt("ctxId", "ctxDescription", logLevel);

        switch (logLevel)
        {
            case ara::log::LogLevel::kFatal:
            {
                EXPECT_CALL(*ara_logger_mock, LogFatal())
                    .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
                break;
            }
            case ara::log::LogLevel::kError:
            {
                EXPECT_CALL(*ara_logger_mock, LogError())
                    .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
                break;
            }
            case ara::log::LogLevel::kDebug:
            {
                EXPECT_CALL(*ara_logger_mock, LogDebug())
                    .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
                break;
            }
            case ara::log::LogLevel::kWarn:
            {
                EXPECT_CALL(*ara_logger_mock, LogWarn())
                    .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
                break;
            }
            case ara::log::LogLevel::kInfo:
            {
                EXPECT_CALL(*ara_logger_mock, LogInfo())
                    .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
                break;
            }
            case ara::log::LogLevel::kVerbose:
            {
                EXPECT_CALL(*ara_logger_mock, LogVerbose())
                    .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(logLevel, ctxt))));
                break;
            }
            default:
            {
            }
        }
    }

protected:
    PhmLogger_UT()
    {
    }
    void SetUp() override
    {
        // Logger mocks
        loggingMock_ptr = ara_logging_mock;  // defined in #include "LoggingMock.h"
        loggerMock_ptr = ara_logger_mock;    // defined in #include "LoggingMock.h"
    }
    void TearDown() override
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

/// @page PhmLoggerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify default behavior of getLogger**
///
/// ========= ===================================================================== ================================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ================================
///   SETUP   Create logger with valid context
///     1     Get logger with invalid context ID                                    Always returns a working logger
/// ========= ===================================================================== ================================
///
/// @endverbatim
/// @}
TEST_F(PhmLogger_UT, VerifyInvalidContextLogMessage)
{
    ara::log::LogLevel fatalLogLevel = ara::log::LogLevel::kFatal;
    expectCreateLoggerWithLogLevel(fatalLogLevel);
    // 1
    logging::PhmLogger::EContext unspecifiedContext = logging::PhmLogger::EContext(100);
    logging::PhmLogger& defaultLogger_r(logging::PhmLogger::getLogger(unspecifiedContext));

    expectCallToLog(fatalLogLevel);
    defaultLogger_r.LogFatal() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);
}

/// @page PhmLoggerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify different log levels of PhmLogger instance**
///
/// ========= ===================================================================== =============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =============================
///     1     Verify different log levels(Fatal, Error, Warn, Debug Info, Verbose)
///           for the PhmLogger instance(Supervision, Factory, Recovery, Watchdog)   all loglevels are successful
/// ========= ===================================================================== =============================
///
/// @endverbatim
/// @}
TEST_P(PhmLogger_UT, VerifyLogMessages)
{
    logging::PhmLogger::EContext loggerContext = std::get<0>(GetParam());

    expectCreateLoggerWithLogLevel(ara::log::LogLevel::kFatal);
    logging::PhmLogger& logger_r(logging::PhmLogger::getLogger(loggerContext));
    expectCallToLog(ara::log::LogLevel::kFatal);
    logger_r.LogFatal() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                        << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                        << static_cast<double_t>(1.1011);

    expectCreateLoggerWithLogLevel(ara::log::LogLevel::kError);
    expectCallToLog(ara::log::LogLevel::kError);
    logger_r.LogError() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                        << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                        << static_cast<double_t>(1.1011);

    expectCreateLoggerWithLogLevel(ara::log::LogLevel::kDebug);
    expectCallToLog(ara::log::LogLevel::kDebug);
    logger_r.LogDebug() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                        << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                        << static_cast<double_t>(1.1011);

    expectCreateLoggerWithLogLevel(ara::log::LogLevel::kWarn);
    expectCallToLog(ara::log::LogLevel::kWarn);
    logger_r.LogWarn() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                       << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                       << static_cast<double_t>(1.1011);

    expectCreateLoggerWithLogLevel(ara::log::LogLevel::kInfo);
    expectCallToLog(ara::log::LogLevel::kInfo);
    logger_r.LogInfo() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                       << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                       << static_cast<double_t>(1.1011);

    expectCreateLoggerWithLogLevel(ara::log::LogLevel::kVerbose);
    expectCallToLog(ara::log::LogLevel::kVerbose);
    logger_r.LogVerbose() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                          << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                          << static_cast<double_t>(1.1011);
}

INSTANTIATE_TEST_CASE_P(
    VerifyLogMessages, PhmLogger_UT,
    ::testing::Values(std::make_tuple(logging::PhmLogger::EContext::supervision, "VerifysupervisionLogMessages"),
                      std::make_tuple(logging::PhmLogger::EContext::factory, "VerifyFactoryLogMessages"),
                      std::make_tuple(logging::PhmLogger::EContext::recovery, "VerifyRecoveryLogMessages"),
                      std::make_tuple(logging::PhmLogger::EContext::watchdog, "VerifyWatchdogLogMessages")),
    [](const ::testing::TestParamInfo<PhmLogger_UT::ParamType>& info)
    {
        const std::string name = std::get<1>(info.param);
        return name;
    });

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
