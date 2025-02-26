// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      T_process_A.cpp
/// @brief     process_A implementation
/// @copyright DENSO Corporation 2023
/// @author    Shota Inoue
//=============================================================================

#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/state_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>

#include <csignal>
#include <unistd.h>

volatile std::sig_atomic_t gSignalStatus;
volatile bool gStateclientCallbackFlag;
void signal_handler(int signal)
{
    gSignalStatus = signal;
}

void stateclient_handler(const ara::exec::ExecutionErrorEvent& event)
{
    gStateclientCallbackFlag = true;
}

int main(int argc, char* argv[])
{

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
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_A DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // create DefaultFG
    auto defaultfg_result = ara::exec::FunctionGroup::Create("DefaultFG");
    ara::exec::FunctionGroup defaultfg { defaultfg_result.Value().short_name };

    // create DefaultFG state
    auto defaultfgverify_res = ara::exec::FunctionGroupState::Create(defaultfg, "Verify");
    ara::exec::FunctionGroupState defaultfgverify { defaultfgverify_res.Value().short_name_fg, defaultfgverify_res.Value().short_name_state };

    std::function<void(const ara::exec::ExecutionErrorEvent&)> stateCallback = stateclient_handler;
    ara::exec::StateClient state_client(stateCallback);

    // set expected Result(kCommunicationError)
    auto expectedResult = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kCommunicationError);

    // sleep to wait for changes to DefaultFG::On
    sleep(1);

    // GetInitialMachineStateTransitionResult
    logger.LogInfo() << "invoking GetInitialMachineStateTransitionResult...";

    auto getIniMachineStTrs_res = state_client.GetInitialMachineStateTransitionResult();
    getIniMachineStTrs_res.wait();
    auto getIniMachineStTrs_result = getIniMachineStTrs_res.GetResult();

    // check GetInitialMachineStateTransitionResult
    if (getIniMachineStTrs_result.HasValue())
    {
        logger.LogError() << "testing requirement SWS_EM_02297 : TEST_RESULT=FAILED --> GetInitialMachineStateTransitionResult succeeded";
    }
    else
    {
        if (getIniMachineStTrs_result.Error() == expectedResult.Error())
        {
            logger.LogInfo() << "testing requirement SWS_EM_02297 : TEST_RESULT=PASS --> The GetInitialMachineStateTransitionResult error value is kCommunicationError";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02297 : TEST_RESULT=FAILED --> The GetInitialMachineStateTransitionResult error value is wrong("
                              << getIniMachineStTrs_result.Error() << ")";
        }
    }

    // changeState DefaultFG::Verify
    logger.LogInfo() << "Requesting DefaultFG::Verify...";

    auto defaultfgverify_future =  state_client.SetState(defaultfgverify);

    logger.LogInfo() << "Requesting wait for DefaultFG::Verify ...";
    defaultfgverify_future.wait();
    logger.LogInfo() << "wait end of DefaultFG::Verify ...";
    auto defaultfgverify_result = defaultfgverify_future.GetResult();

    // check SetState
    if (defaultfgverify_result.HasValue())
    {
        logger.LogError() << "testing requirement SWS_EM_02297 : TEST_RESULT=FAILED --> SetState to DefaultFG::Verify succeeded";
    }
    else
    {
        if (defaultfgverify_result.Error() == expectedResult.Error())
        {
            logger.LogInfo() << "testing requirement SWS_EM_02297 : TEST_RESULT=PASS --> SetState return value is kCommunicationError";
        }
        else
        {
            logger.LogError()   << "testing requirement SWS_EM_02297 : TEST_RESULT=FAILED --> SetState return value is wrong("
                        << defaultfgverify_result.Error() << ")";
        }
    }

    // check GetExecutionError
    logger.LogInfo() << "invoking GetExecutionError...";
    ara::core::Result<ara::exec::ExecutionErrorEvent>execError = state_client.GetExecutionError(defaultfg);

    if (execError.HasValue())
    {
        logger.LogError() << "testing requirement SWS_EM_02297 : TEST_RESULT=FAILED --> The ExecutionError succeeded";
    }
    else
    {
        if (execError.Error() == expectedResult.Error())
        {
            logger.LogInfo() << "testing requirement SWS_EM_02297 : TEST_RESULT=PASS --> ExecutionError return value is kCommunicationError";
        }
        else
        {
            logger.LogError()  << "testing requirement SWS_EM_02297 : TEST_RESULT=FAILED --> ExecutionError return value is wrong("
                        << execError.Error() << ")";
        }
    }

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(1);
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

    (void)argc;
    (void)argv;
    return 0;
}