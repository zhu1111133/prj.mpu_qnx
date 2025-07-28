// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      T_process_D.cpp
/// @brief     process_D implementation
/// @copyright DENSO Corporation 2022
/// @author    EXM PiNTeam
//=============================================================================

#include "ara/exec/execution_client.h"
#include <R2111/ara/exec/function_group.h>
#include <R2111/ara/exec/function_group_state.h>
#include <ara/core/initialization.h>
#include <ara/core/string_view.h>
#include <ara/exec/function_group.h>
#include <ara/exec/function_group_state.h>
#include <ara/log/logger.h>
#include <csignal>
#include <type_traits>
#include <unistd.h>

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

bool kMetaModelCreate(ara::log::Logger& logger)
{
    bool result = 0;
    auto fgroup = ara::exec::FunctionGroup::Create("/random/path/to/UnconfiguredFG"); // unconfigured fg => kmetamodelerror

    if (fgroup.CheckError(ara::exec::ExecErrc::kMetaModelError) == 1)
    {
        logger.LogInfo() << "Testing requirement SWS_EM_02323: TEST_RESULT = PASS --> The ara::exec::FunctionGroup::Create method has returned kMetaModelError";
    }
    else
    {
        logger.LogError() << "Testing requirement SWS_EM_02323: TEST_RESULT = FAILED -->  The ara::exec::FunctionGroup::Create method has not returned kMetaModelError";
        result += 1;
    }


    auto validFgroup = ara::exec::FunctionGroup::Create("/MachineFG");                                // create a valid fgroup
    auto fgroupstate = ara::exec::FunctionGroupState::Create(validFgroup.Value().short_name, "Offf"); // unconfigured fgstate => kmetamodelerror

    if (fgroupstate.CheckError(ara::exec::ExecErrc::kMetaModelError) == 1)
    {
        logger.LogInfo() << "Testing requirement SWS_EM_02326: TEST_RESULT = PASS --> The ara::exec::FunctionGroupState::Create method has returned kMetaModelError";
    }
    else
    {
        logger.LogError() << "Testing requirement SWS_EM_02326: TEST_RESULT = FAILED --> The ara::exec::FunctionGroupState::Create method has not returned kMetaModelError";
        result = 1;
    }

    return result;
}

bool kGeneralErrorCreate(ara::log::Logger& logger)
{
    bool result = 0;

    ara::core::StringView message;
    auto fgroup = ara::exec::FunctionGroup::Create(message); // invalid argument => kGeneralError

    if (fgroup.CheckError(ara::exec::ExecErrc::kGeneralError) == 1)
    {
        logger.LogInfo() << "Testing requirement SWS_EM_02323: TEST_RESULT = PASS --> The ara::exec::FunctionGroup::Create method has returned kGeneralError";
    }
    else
    {
        logger.LogError() << "Testing requirement SWS_EM_02323: TEST_RESULT = FAILED --> The ara::exec::FunctionGroup::Create method has not returned kGeneralError";
        result = 1;
    }

    auto validFgroup = ara::exec::FunctionGroup::Create("/MachineFG");                                 // create a valid fgroup
    auto fgroupstate = ara::exec::FunctionGroupState::Create(validFgroup.Value().short_name, message); // invalid fgstate => kGeneralError

    if (fgroupstate.CheckError(ara::exec::ExecErrc::kGeneralError) == 1)
    {
        logger.LogInfo() << "Testing requirement SWS_EM_02326: TEST_RESULT = PASS --> The ara::exec::FunctionGroupState::Create method has returned kGeneralError";
    }
    else
    {
        logger.LogError() << "Testing requirement SWS_EM_02326: TEST_RESULT = FAILED --> The ara::exec::FunctionGroupState::Create method has not returned kGeneralError";
        result = 1;
    }

    return result;
}

bool kGeneralErrorRES(ara::log::Logger& logger) // RES = report execution state
{
    ara::exec::ExecutionClient client;
    auto repexecstate = client.ReportExecutionState(static_cast<ara::exec::ExecutionState>(-1));

    if (repexecstate.CheckError(ara::exec::ExecErrc::kGeneralError) == 1)
    {
        logger.LogInfo() << "Testing requirement SWS_EM_02003: TEST_RESULT = PASS --> The ara::exec::ExecutionState::ReportExecutionState method has returned kGeneralError";
        return 0;
    }
    else
    {
        logger.LogError() << "Testing requirement SWS_EM_02003: TEST_RESULT = FAILED --> The ara::exec::ExecutionState::ReportExecutionState method has not returned kGeneralError";
        return 1;
    }
}

void runTests(ara::log::Logger& logger)
{
    unsigned result = 0;

    // result += kMetaModelCreate(logger);     // commented until PWI 42678 is resolved
    // result += kGeneralErrorCreate(logger);  // commented until PWI 42678 is resolved
    result += kGeneralErrorRES(logger);

    if (result)
    {
        logger.LogError() << "One or more tests failed in T_process_D";
    }
    else
    {
        logger.LogInfo() << "All tests passed for T_process_D!";
    }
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
    ara::log::Logger& logger = ara::log::CreateLogger("PROD", "process_D DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // waiting 2 seconds
    sleep(2);

    runTests(logger);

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
    return 0;
}
