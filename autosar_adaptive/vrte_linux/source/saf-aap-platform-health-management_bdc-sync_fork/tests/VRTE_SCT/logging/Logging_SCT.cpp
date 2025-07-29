//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ara/core/initialization.h>
#include <unistd.h>

#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>
#include <vector>

#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using ::testing::_;

namespace tests
{
namespace componenttests
{
namespace logging_sct
{
/// @brief Logging Component Test
///
/// @page LoggingCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Logging_SCT
///      :id: TS_COMPONENT_LOGGING`
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_LOGGING
///
///      **Test Scope**
///
///          This component test is focusing on logging component.
///          The use of PhmLogger to log messages is tested.
///
///      **Test Design**
///
///          The test uses the Logging software component without modifications.
///          The test needs ara::log::Logger and ara::log::LogStream classes
///          from log-framework-if and Initialize/Deinitialize calls from ara::core
///          to log messages with different contexts and log levels on the console.
///          The log messages are then verified with the expected log level for
///          a given logging context.
///
///      **Test cases**
///
///      .. doxygenpage:: LoggingCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class Logging_SCT : public ::testing::Test
{
public:
    Logging_SCT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~Logging_SCT()
    {
    }
    void expectLogCalls(const char* contextID)
    {
        const char* logEcuAppID = "ECU1 PHML";
        const char* testMessages = "V 6 [Message String  18446744073709551615 4294967295 1 1 1.1011]";
        logCheck.expectLogs(__LINE__, {{"000", logEcuAppID, contextID, "log fatal", testMessages},
                                       {"001", logEcuAppID, contextID, "log error", testMessages},
                                       {"002", logEcuAppID, contextID, "log warn", testMessages},
                                       {"003", logEcuAppID, contextID, "log info", testMessages},
                                       {"004", logEcuAppID, contextID, "log debug", testMessages},
                                       {"005", logEcuAppID, contextID, "log verbose", testMessages}});
    }
    test::LogCheck logCheck;
};

/// @page LoggingCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify logging using supervision context(Sprv) for different log levels and types of messages**
///
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                               | Expected reaction                      |
/// +=========+===========================================================+========================================+
/// |    1    | Initialize a PhmLogger object with supervision context    |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    2    | Initiate capturing console messages using logCheck object |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    3    | Pass test strings using the PhmLogger object              | The captured console message matches   |
/// |         | | Invoke LogFatal() with test messages                    | with the test messages with correct    |
/// |         | | Invoke LogError() with test messages                    | log level                              |
/// |         | | Invoke LogWarn() with test messages                     |                                        |
/// |         | | Invoke LogInfo() with test messages                     |                                        |
/// |         | | Invoke LogDebug() with test messages                    |                                        |
/// |         | | Invoke LogVerbose() with test messages                  |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Logging_SCT, VerifySupervisionLogContext)
{
    auto sleep10ms = []() { std::this_thread::sleep_for(std::chrono::milliseconds(10)); };
    logging::PhmLogger& supervisionLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision));
    logCheck.capture();
    supervisionLogger_r.LogFatal() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                   << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                   << static_cast<double_t>(1.1011);

    supervisionLogger_r.LogError() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                   << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                   << static_cast<double_t>(1.1011);

    supervisionLogger_r.LogWarn() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                  << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                  << static_cast<double_t>(1.1011);

    supervisionLogger_r.LogInfo() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                  << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                  << static_cast<double_t>(1.1011);

    supervisionLogger_r.LogDebug() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                   << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                   << static_cast<double_t>(1.1011);

    supervisionLogger_r.LogVerbose() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                     << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                     << static_cast<double_t>(1.1011);
    sleep10ms();
    const char* supervisionContextID = "Sprv";
    expectLogCalls(supervisionContextID);
}

/// @page LoggingCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify logging using Factory context(Fcty) for different log levels and types of messages**
///
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                               | Expected reaction                      |
/// +=========+===========================================================+========================================+
/// |    1    | Initialize a PhmLogger object with factory context        |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    2    | Initiate capturing console messages using logCheck object |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    3    | Pass test strings using the PhmLogger object              | The captured console message matches   |
/// |         | | Invoke LogFatal() with test messages                    | with the test messages with correct    |
/// |         | | Invoke LogError() with test messages                    | log level                              |
/// |         | | Invoke LogWarn() with test messages                     |                                        |
/// |         | | Invoke LogInfo() with test messages                     |                                        |
/// |         | | Invoke LogDebug() with test messages                    |                                        |
/// |         | | Invoke LogVerbose() with test messages                  |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Logging_SCT, VerifyFactoryLogContext)
{
    auto sleep10ms = []() { std::this_thread::sleep_for(std::chrono::milliseconds(10)); };
    logging::PhmLogger& factoryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory));
    logCheck.capture();
    factoryLogger_r.LogFatal() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);

    factoryLogger_r.LogError() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);

    factoryLogger_r.LogWarn() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                              << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                              << static_cast<double_t>(1.1011);

    factoryLogger_r.LogInfo() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                              << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                              << static_cast<double_t>(1.1011);

    factoryLogger_r.LogDebug() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);

    factoryLogger_r.LogVerbose() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                 << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                 << static_cast<double_t>(1.1011);
    sleep10ms();
    const char* factoryContextID = "Fcty";
    expectLogCalls(factoryContextID);
}

/// @page LoggingCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify logging using Recovery context(Rcvy) for different log levels and types of messages**
///
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                               | Expected reaction                      |
/// +=========+===========================================================+========================================+
/// |    1    | Initialize a PhmLogger object with recovery context       |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    2    | Initiate capturing console messages using logCheck object |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    3    | Pass test strings using the PhmLogger object              | The captured console message matches   |
/// |         | | Invoke LogFatal() with test messages                    | with the test messages with correct    |
/// |         | | Invoke LogError() with test messages                    | log level                              |
/// |         | | Invoke LogWarn() with test messages                     |                                        |
/// |         | | Invoke LogInfo() with test messages                     |                                        |
/// |         | | Invoke LogDebug() with test messages                    |                                        |
/// |         | | Invoke LogVerbose() with test messages                  |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Logging_SCT, VerifyRecoveryLogContext)
{
    auto sleep10ms = []() { std::this_thread::sleep_for(std::chrono::milliseconds(10)); };
    logging::PhmLogger& recoveryLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::recovery));
    logCheck.capture();
    recoveryLogger_r.LogFatal() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                << static_cast<double_t>(1.1011);

    recoveryLogger_r.LogError() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                << static_cast<double_t>(1.1011);

    recoveryLogger_r.LogWarn() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);

    recoveryLogger_r.LogInfo() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);

    recoveryLogger_r.LogDebug() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                << static_cast<double_t>(1.1011);

    recoveryLogger_r.LogVerbose() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                  << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                  << static_cast<double_t>(1.1011);
    sleep10ms();
    const char* recoveryContextID = "Rcvy";
    expectLogCalls(recoveryContextID);
}

/// @page LoggingCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify logging using Watchdog context(Wdg) for different log levels and types of messages**
///
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                               | Expected reaction                      |
/// +=========+===========================================================+========================================+
/// |    1    | Initialize a PhmLogger object with watchdog context       |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    2    | Initiate capturing console messages using logCheck object |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    3    | Pass test strings using the PhmLogger object              | The captured console message matches   |
/// |         | | Invoke LogFatal() with test messages                    | with the test messages with correct    |
/// |         | | Invoke LogError() with test messages                    | log level                              |
/// |         | | Invoke LogWarn() with test messages                     |                                        |
/// |         | | Invoke LogInfo() with test messages                     |                                        |
/// |         | | Invoke LogDebug() with test messages                    |                                        |
/// |         | | Invoke LogVerbose() with test messages                  |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Logging_SCT, VerifyWatchdogLogContext)
{
    auto sleep10ms = []() { std::this_thread::sleep_for(std::chrono::milliseconds(10)); };
    logging::PhmLogger& watchdogLogger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::watchdog));
    logCheck.capture();
    watchdogLogger_r.LogFatal() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                << static_cast<double_t>(1.1011);

    watchdogLogger_r.LogError() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                << static_cast<double_t>(1.1011);

    watchdogLogger_r.LogWarn() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);

    watchdogLogger_r.LogInfo() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                               << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                               << static_cast<double_t>(1.1011);

    watchdogLogger_r.LogDebug() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                << static_cast<double_t>(1.1011);

    watchdogLogger_r.LogVerbose() << "Message String " << static_cast<uint64_t>(__UINT64_MAX__)
                                  << static_cast<uint32_t>(__UINT32_MAX__) << true << static_cast<float_t>(1.0)
                                  << static_cast<double_t>(1.1011);
    sleep10ms();
    const char* watchdogContextID = "Wdg";
    expectLogCalls(watchdogContextID);
}

}  // namespace logging_sct
}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    ara::core::Result<void> rt_ara_core;
    rt_ara_core = ara::core::Initialize();

    if (rt_ara_core.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt_ara_core.Error();
        std::cout << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    rt_ara_core = ara::core::Deinitialize();
    if (rt_ara_core.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt_ara_core.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    return result;
}
