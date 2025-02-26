//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      T_stm_daemon_mock.cpp
/// @brief     State Manager daemon mock
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Katsuya Ishii
//====================================================================================

#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/state_client.h"
#include "dirent.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <sys/stat.h>
#include <unistd.h>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

int main(int argc, char* argv[])
{
    CONSUME_ARGC_AND_ARGV_PARAM;

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    // initialize ara::core
    auto rez = ara::core::Initialize();

    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        /**
         * An error in Initialize is according to specification not
         * recoverable, we are in an undefined state and ARA APIs SHALL not be
         * called.
         **/
        std::cout << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    // create an ara::log::Logger
    ara::log::Logger& logger = ara::log::CreateLogger("STMM", "stm_daemon_mock");

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }
    {
        // create MachineFG
        ara::exec::FunctionGroup Machinefg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/MachineFG")).Value();

        // create MachineFG state
        ara::exec::FunctionGroupState MachinefgShutdown =
                std::move(ara::exec::FunctionGroupState::Create(Machinefg, "/FunctionGroups/MachineFG/Shutdown")).Value();

        // create DefaultFG
        ara::exec::FunctionGroup Defaultfg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value();

        // create DefaultFG state
        ara::exec::FunctionGroupState DefaultfgOn =
                std::move(ara::exec::FunctionGroupState::Create(Defaultfg, "/FunctionGroups/DefaultFG/On")).Value();

        // create DefaultFG2 state
        ara::exec::FunctionGroup Defaultfg2 = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG2")).Value();

        // create DefaultFG2 state
        ara::exec::FunctionGroupState Defaultfg2On =
                std::move(ara::exec::FunctionGroupState::Create(Defaultfg2, "/FunctionGroups/DefaultFG2/On")).Value();

        // create DefaultFG3 state
        ara::exec::FunctionGroup Defaultfg3 = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG3")).Value();

        // create DefaultFG3 state
        ara::exec::FunctionGroupState Defaultfg3On =
                std::move(ara::exec::FunctionGroupState::Create(Defaultfg3, "/FunctionGroups/DefaultFG3/On")).Value();

        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
        ara::exec::StateClient state_client(undefinedStateCallback);

        auto kFailedUTEnter = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kFailedUnexpectedTerminationOnEnter);

        // changeState /FunctionGroups/DefaultFG/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On...";
        auto SetStateDefaultfg_Res = state_client.SetState(DefaultfgOn);
        SetStateDefaultfg_Res.wait();
        auto SetDefaultfg_result = SetStateDefaultfg_Res.GetResult();

        // check SetState
        if (!SetDefaultfg_result.HasValue())
        {
            if (SetDefaultfg_result.Error() == kFailedUTEnter.Error())
            {
                logger.LogInfo() << "testing requirement SWS_EM_02278, SWS_EM_02313 : TEST_RESULT=PASS --> SetState return value is "
                                    "kFailedUnexpectedTerminationOnEnter.";

                // check ExecutionError
                auto execError_result = state_client.GetExecutionError(Defaultfg);

                if (execError_result.HasValue())
                {
                    if (execError_result.Value().executionError == static_cast<std::uint32_t>(1))
                    {
                        logger.LogInfo() << "testing requirement SWS_EM_02543 : TEST_RESULT=PASS --> The ExecutionError error value is "
                                            "1(default value).";
                    }
                    else
                    {
                        logger.LogError()
                                << "testing requirement SWS_EM_02543 : TEST_RESULT=FAILED --> The ExecutionError error value is not "
                                   "1(default value).";
                    }
                }
                else
                {
                    logger.LogError() << "testing requirement SWS_EM_02543 : TEST_RESULT=FAILED --> Failed to get ExecutionError.";
                }
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02278, SWS_EM_02313 : TEST_RESULT=FAILED --> SetState return value is not "
                                     "kFailedUnexpectedTerminationOnEnter.";
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02313 : TEST_RESULT=FAILED --> SetState is not failed.";
        }

        // changeState /FunctionGroups/DefaultFG2/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG2/On...";
        auto SetStateDefaultfg2_Res = state_client.SetState(Defaultfg2On);
        SetStateDefaultfg2_Res.wait();
        auto SetDefaultfg2_result = SetStateDefaultfg2_Res.GetResult();

        if (!SetDefaultfg2_result.HasValue())
        {
            if (SetDefaultfg2_result.Error() == kFailedUTEnter.Error())
            {
                logger.LogInfo() << "testing requirement SWS_EM_02278, SWS_EM_02313 : TEST_RESULT=PASS --> SetState return value is "
                                    "kFailedUnexpectedTerminationOnEnter.";

                // ExecutionError check
                auto execError_result = state_client.GetExecutionError(Defaultfg2);

                if (execError_result.HasValue())
                {
                    if (execError_result.Value().executionError == static_cast<std::uint32_t>(2))
                    {
                        logger.LogInfo() << "testing requirement SWS_EM_02541 : TEST_RESULT=PASS --> The ExecutionError error value is "
                                            "2(configured value).";
                    }
                    else
                    {
                        logger.LogError()
                                << "testing requirement SWS_EM_02541 : TEST_RESULT=FAILED --> The ExecutionError error value is not "
                                   "2(configured value).";
                    }
                }
                else
                {
                    logger.LogError() << "testing requirement SWS_EM_02541 : TEST_RESULT=FAILED --> Failed to get ExecutionError.";
                }
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02278, SWS_EM_02313 : TEST_RESULT=FAILED --> SetState return value is not "
                                     "kFailedUnexpectedTerminationOnEnter.";
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02313 : TEST_RESULT=FAILED --> SetState is not failed.";
        }

        // changeState /FunctionGroups/DefaultFG3/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG3/On...";
        auto SetStateDefaultfg3_Res = state_client.SetState(Defaultfg3On);
        SetStateDefaultfg3_Res.wait();
        auto SetDefaultfg3_result = SetStateDefaultfg3_Res.GetResult();

        if (!SetDefaultfg3_result.HasValue())
        {
            if (SetDefaultfg3_result.Error() == kFailedUTEnter.Error())
            {
                logger.LogInfo() << "testing requirement SWS_EM_02278, SWS_EM_02313 : TEST_RESULT=PASS --> SetState return value is "
                                    "kFailedUnexpectedTerminationOnEnter on DefaultFG3.";

                // ExecutionError check
                auto execError_result = state_client.GetExecutionError(Defaultfg3);

                if (execError_result.HasValue())
                {
                    if (execError_result.Value().executionError == static_cast<std::uint32_t>(1))
                    {
                        logger.LogInfo() << "testing requirement SWS_EM_02541 : TEST_RESULT=PASS --> The ExecutionError error value for "
                                            "process_C is 1.";
                    }
                    else
                    {
                        logger.LogError() << "testing requirement SWS_EM_02541 : TEST_RESULT=FAILED --> The ExecutionError error value for "
                                             "process_C is not 1.";
                    }
                }
                else
                {
                    logger.LogError() << "testing requirement SWS_EM_02541 : TEST_RESULT=FAILED --> Failed to get ExecutionError.";
                }
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02278, SWS_EM_02313 : TEST_RESULT=FAILED --> SetState return value is not "
                                     "kFailedUnexpectedTerminationOnEnter in DefaultFG3.";
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02313 : TEST_RESULT=FAILED --> SetState is not failed in DefaultFG3.";
        }

        sleep(1);

        // shutdown
        state_client.SetState(MachinefgShutdown);
    }
    // waiting until EXM request termination
    logger.LogInfo() << "Requesting /FunctionGroups/MachineFG/Shutdown...";

    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";

    // deinitialize ara::core
    rez = ara::core::Deinitialize();
    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    return 0;
}