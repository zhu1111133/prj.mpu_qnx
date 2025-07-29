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
///      :id: TS_CT_LOGGING
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_LOGGING
///      :tags:
///         no_test_equi_class,
///         no_test_boundary,
///         no_test_req_based,
///         test_interface,
///         no_test_fault_inj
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
///      **Test Method Rationales**
///
///          The logging component is only a thin wrapper for ara::log::Logger with phm defined logging contexts.
///          Therefore the component test is limiting the test to the context definitions and log level selection.
///          More exhaustive testing (e.g. equivalence class or boundary value) would only retest the
///          ara::log::LogStream class, which is already tested in the providing package (log-framework-if).
///
///          The logging component is only a small utility component without dedicated software requirements.
///          It is used by the other components to relay internal state(s) (changes), which is verified in binary
///          tests.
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
    void SetUp() override
    {
    }
    void TearDown() override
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

// clang-format off
/// @page LoggingCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify logging contexts and log levels.**
///
/// +---------+----------------------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                                          | Expected reaction                      |
/// +=========+======================================================================+========================================+
/// |   RUN   | | Run the test steps 1-2 with the following log context enum:        |                                        |
/// |         | | - 0: supervision (Sprv)                                            |                                        |
/// |         | | - 1: factory (Fcty)                                                |                                        |
/// |         | | - 2: recovery (Rcvy)                                               |                                        |
/// |         | | - 3: watchdog (Wdg)                                                |                                        |
/// +---------+----------------------------------------------------------------------+----------------------------------------+
/// |    1    | Initialize a PhmLogger object with <context>                         |                                        |
/// +---------+----------------------------------------------------------------------+----------------------------------------+
/// |    2    | | Pass test strings using the PhmLogger object                       | The captured console message matches   |
/// |         | | Invoke LogFatal() with test messages                               | with the test messages, log level and  |
/// |         | | Invoke LogError() with test messages                               | log context (see RUN).                 |
/// |         | | Invoke LogWarn() with test messages                                |                                        |
/// |         | | Invoke LogInfo() with test messages                                |                                        |
/// |         | | Invoke LogDebug() with test messages                               |                                        |
/// |         | | Invoke LogVerbose() with test messages                             |                                        |
/// |         | | Test string:                                                       |                                        |
/// |         | | "V 6 [Message String  18446744073709551615 4294967295 1 1 1.1011]" |                                        |
/// +---------+----------------------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}
// clang-format on
class Logging_SCT_Param_Context : public ::testing::WithParamInterface<logging::PhmLogger::EContext>, public Logging_SCT
{
};

INSTANTIATE_TEST_SUITE_P(
    LogContext, Logging_SCT_Param_Context,
    ::testing::Values(logging::PhmLogger::EContext::supervision, logging::PhmLogger::EContext::factory,
                      logging::PhmLogger::EContext::recovery, logging::PhmLogger::EContext::watchdog),
    [](const ::testing::TestParamInfo<Logging_SCT_Param_Context::ParamType>& info)
    {
        const std::string name = "LogContextVal_" + std::to_string(static_cast<uint8_t>(info.param));
        return name;
    });

TEST_P(Logging_SCT_Param_Context, VerifyLogContext)
{
    logging::PhmLogger::EContext context = GetParam();
    logging::PhmLogger& supervisionLogger_r(logging::PhmLogger::getLogger(context));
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

    auto sleep10ms = []() { std::this_thread::sleep_for(std::chrono::milliseconds(10)); };
    sleep10ms();

    ara::core::String contextName;
    switch (context)
    {
        case logging::PhmLogger::EContext::factory:
            contextName = "Fcty";
            break;
        case logging::PhmLogger::EContext::supervision:
            contextName = "Sprv";
            break;
        case logging::PhmLogger::EContext::recovery:
            contextName = "Rcvy";
            break;
        case logging::PhmLogger::EContext::watchdog:
            contextName = "Wdg";
            break;
        default:
            ASSERT_TRUE(false) << "Invalid context";
            break;
    }
    expectLogCalls(contextName.c_str());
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
