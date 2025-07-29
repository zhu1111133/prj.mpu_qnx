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
/// @author    Andreea Matis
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
std::shared_ptr<ara::exec::StateClient> state_client;

// create an ara::log::Logger
ara::log::Logger& logger = ara::log::CreateLogger("STMM", "stm_daemon_mock");

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

void undefined_fgs_handler(const ara::exec::ExecutionErrorEvent& event)
{
    ara::core::StringView DefaultFgName = "/FunctionGroups/DefaultFG";
    ara::core::StringView MachineFgName = "/FunctionGroups/MachineFG";

    logger.LogInfo() << "StateClient callback function is called. functionGroup:" << event.functionGroup.GetFunctionGroupNamePath()
                     << " executionError:" << event.executionError;

    // check callback FunctionGroupName
    if (event.functionGroup.GetFunctionGroupNamePath() == DefaultFgName)
    {
        logger.LogInfo() << "testing requirement SWS_EM_02544, SWS_EM_02546 : TEST_RESULT=PASS --> The callback functionGroup is /FunctionGroups/DefaultFG.";

        // check callback ExecutionError
        if (event.executionError == static_cast<std::uint32_t>(1))
        {
            logger.LogInfo() << "testing requirement SWS_EM_02544, SWS_EM_02545 : TEST_RESULT=PASS --> The callback ExecutionError error value is 1.";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02544, SWS_EM_02545 : TEST_RESULT=FAILED --> The callback ExecutionError error value is not 1.";
        }

        // create DefaultFG
        ara::exec::FunctionGroup Defaultfg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value();

        // create DefaultFG states
        ara::exec::FunctionGroupState DefaultfgOff =
                std::move(ara::exec::FunctionGroupState::Create(Defaultfg, "/FunctionGroups/DefaultFG/Off")).Value();

        // check ExecutionError
        auto onExecErrorA = state_client->GetExecutionError(Defaultfg);
        if (onExecErrorA.HasValue())
        {
            if (onExecErrorA.Value().executionError == static_cast<std::uint32_t>(1))
            {
                logger.LogInfo() << "testing requirement SWS_EM_01309 : TEST_RESULT=PASS --> The ExecutionError error value is 1.";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_01309 : TEST_RESULT=FAILED --> The ExecutionError error value is not 1.";
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01309 : TEST_RESULT=FAILED --> Failed to get ExecutionError.";
        }

        // changeState /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "undefined_fgs_handler: Requesting /FunctionGroups/DefaultFG/Off...";
        auto setOn_Res = state_client->SetState(DefaultfgOff);
        setOn_Res.wait();
        auto setOn_result = setOn_Res.GetResult();

        // check SetState
        if (setOn_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_01309 : TEST_RESULT=PASS --> SetState succeeded.";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01309 : TEST_RESULT=FAILED --> SetState(FunctionGroups/DefaultFG/Off) failed.";
        }
    }
    else if(event.functionGroup.GetFunctionGroupNamePath() == MachineFgName)
    {
        logger.LogInfo() << "testing requirement SWS_EM_02544, SWS_EM_02546 : TEST_RESULT=PASS --> The callback functionGroup is /FunctionGroups/MachineFG.";
        
        // check callback ExecutionError
        if (event.executionError == static_cast<std::uint32_t>(1))
        {
            logger.LogInfo() << "testing requirement SWS_EM_02544, SWS_EM_02545 : TEST_RESULT=PASS --> The callback ExecutionError error value is 1.";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02544, SWS_EM_02545 : TEST_RESULT=FAILED --> The callback ExecutionError error value is not 1.";
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02544, SWS_EM_02546 : TEST_RESULT=FAILED --> The callback functionGroup is" << event.functionGroup.GetFunctionGroupNamePath();
    }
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

        // create DefaultFG states
        ara::exec::FunctionGroupState DefaultfgOn =
                std::move(ara::exec::FunctionGroupState::Create(Defaultfg, "/FunctionGroups/DefaultFG/On")).Value();
        ara::exec::FunctionGroupState DefaultfgVerify =
                std::move(ara::exec::FunctionGroupState::Create(Defaultfg, "/FunctionGroups/DefaultFG/Verify")).Value();

        std::function<void(const ara::exec::ExecutionErrorEvent&)> stateCallback = undefined_fgs_handler;
        
        state_client = std::make_shared<ara::exec::StateClient>(stateCallback);

        sleep(1);
        // changeState /FunctionGroups/DefaultFG/Verify
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify...";
        auto setVerify_Res = state_client->SetState(DefaultfgVerify);
        setVerify_Res.wait();
        auto setVerify_result = setVerify_Res.GetResult();

        // check SetState
        if (setVerify_result.HasValue())
        {
            logger.LogInfo() << "testing self-terminating process ended with no error : TEST_RESULT=PASS --> "
                                "SetState(FunctionGroups/DefaultFG/Verify) succeeded.";
        }
        else
        {
            logger.LogError() << "testing self-terminating process ended with no error : TEST_RESULT=FAILED --> "
                                 "SetState(FunctionGroups/DefaultFG/Verify) failed.";
        }

        // check ExecutionError for self terminating process_B
        sleep(1); // Sleep 1 sec to be finalized the process_b termination
        auto verifyExecError = state_client->GetExecutionError(Defaultfg);
        if (verifyExecError.HasValue())
        {
            logger.LogError() << "testing self-terminating process ended with no error : TEST_RESULT=FAILED --> The ExecutionError error "
                                 "value is not 0.";
        }
        else
        {
            logger.LogError() << "testing self-terminating process ended with no error : TEST_RESULT=PASS --> No ExecutionError.";
        }

        // changeState /FunctionGroups/DefaultFG/On
        sleep(1);
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On...";
        auto setOn_Res = state_client->SetState(DefaultfgOn);
        setOn_Res.wait();
        auto setOn_result = setOn_Res.GetResult();

        // check SetState
        if (setOn_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_01309 : TEST_RESULT=PASS --> SetState succeeded.";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01309 : TEST_RESULT=FAILED --> SetState(FunctionGroups/DefaultFG/On) failed.";
        }

        // check ExecutionError
        sleep(1); // Sleep 1 sec to be finalized the process_a termination
        auto onExecErrorA = state_client->GetExecutionError(Defaultfg);
        if (onExecErrorA.HasValue())
        {
            logger.LogError() << "testing self-terminating process ended with no error : TEST_RESULT=FAILED --> The ExecutionError error "
                                 "value is not 0.";
        }
        else
        {
            logger.LogError() << "testing self-terminating process ended with no error : TEST_RESULT=PASS --> No ExecutionError.";
        }

        // check ExecutionError
        sleep(1); // Sleep 1 sec to be finalized the process_C termination
        auto onExecErrorC = state_client->GetExecutionError(Machinefg);
        if (onExecErrorC.HasValue())
        {
            if (onExecErrorC.Value().executionError == static_cast<std::uint32_t>(1))
            {
                logger.LogInfo() << "testing requirement SWS_EM_01309 : TEST_RESULT=PASS --> The ExecutionError error value is 1.";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_01309 : TEST_RESULT=FAILED --> The ExecutionError error value is not 1.";
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01309 : TEST_RESULT=FAILED --> Failed to get ExecutionError.";
        }

        struct stat buffer;

        while (stat(std::string("/opt/vrte/tests/VRTE_BT/070035_ExM_unexpectedly_terminated_process_QT/process_C_terminated.txt").c_str(),
                    &buffer)
               != 0)
        {
            sleep(1);
        }

        // shutdown
        state_client->SetState(MachinefgShutdown);
    }
    // waiting until EXM request termination
    logger.LogInfo() << "Requesting /FunctionGroups/MachineFG/Shutdown...";

    // MachineFG transitions to Undefined Function Group State.
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";

    logger.LogInfo() << "Cleanup...";

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070035_ExM_unexpectedly_terminated_process_QT/process_*.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070035_ExM_unexpectedly_terminated_process_QT/process_*.txt file";
    }

    // deinitialize ara::core
    rez = ara::core::Deinitialize();
    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}