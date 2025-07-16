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
/// @file      T_process_A.cpp
/// @brief     process_A implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Shota Inoue
//====================================================================================

#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/state_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include "test_support.hpp"
#include <csignal>
#include <unistd.h>

volatile std::sig_atomic_t g_signalStatus;
volatile bool g_stateClientCallbackFlag;
void signal_handler(int signal)
{
    g_signalStatus = signal;
}

void stateclient_handler(const ara::exec::ExecutionErrorEvent& event)
{
    // Consume unused parameters
    static_cast<void>(event);

    g_stateClientCallbackFlag = true;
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
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_A DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }
    {
        // DefaultFG create
        ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value();

        // DefaultFG state create
        ara::exec::FunctionGroupState defaultFGVerify =
                std::move(ara::exec::FunctionGroupState::Create(defaultFG, "/FunctionGroups/DefaultFG/Verify")).Value();

        std::function<void(const ara::exec::ExecutionErrorEvent&)> stateCallback = stateclient_handler;
        ara::exec::StateClient state_client(stateCallback);

        // set expected Result(kCommunicationError)
        auto expectedResult = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kCommunicationError);

        // sleep to wait for changes to /FunctionGroups/DefaultFG/On
        sleep(1);

        // GetInitialMachineStateTransitionResult
        logger.LogInfo() << "invoking GetInitialMachineStateTransitionResult...";

        auto getIniMachineStTrs_res = state_client.GetInitialMachineStateTransitionResult();
        getIniMachineStTrs_res.wait();
        auto getIniMachineStTrs_result = getIniMachineStTrs_res.GetResult();

        // check GetInitialMachineStateTransitionResult
        if (getIniMachineStTrs_result.HasValue())
        {
            logger.LogError()
                    << "testing requirement SWS_EM_02297 : TEST_RESULT=FAILED --> GetInitialMachineStateTransitionResult succeeded";
        }
        else
        {
            if (getIniMachineStTrs_result.Error() == expectedResult.Error())
            {
                logger.LogInfo()
                        << "testing requirement SWS_EM_02297 : TEST_RESULT=PASS --> The GetInitialMachineStateTransitionResult error "
                           "value is kCommunicationError";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02297 : TEST_RESULT=FAILED --> The GetInitialMachineStateTransitionResult "
                                     "error value is wrong("
                                  << getIniMachineStTrs_result.Error() << ")";
            }
        }

        // changeState /FunctionGroups/DefaultFG/Verify
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify...";

        auto defaultfgverify_future = state_client.SetState(defaultFGVerify);

        logger.LogInfo() << "Requesting wait for /FunctionGroups/DefaultFG/Verify ...";
        defaultfgverify_future.wait();
        logger.LogInfo() << "wait end of /FunctionGroups/DefaultFG/Verify ...";
        auto defaultfgverify_result = defaultfgverify_future.GetResult();

        // check SetState
        if (defaultfgverify_result.HasValue())
        {
            logger.LogError()
                    << "testing requirement SWS_EM_02297 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/Verify succeeded";
        }
        else
        {
            if (defaultfgverify_result.Error() == expectedResult.Error())
            {
                logger.LogInfo() << "testing requirement SWS_EM_02297 : TEST_RESULT=PASS --> SetState return value is kCommunicationError";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02297 : TEST_RESULT=FAILED --> SetState return value is wrong("
                                  << defaultfgverify_result.Error() << ")";
            }
        }

        // check GetExecutionError
        logger.LogInfo() << "invoking GetExecutionError...";
        ara::core::Result<ara::exec::ExecutionErrorEvent> execError = state_client.GetExecutionError(defaultFG);

        if (execError.HasValue())
        {
            logger.LogError() << "testing requirement SWS_EM_02297 : TEST_RESULT=FAILED --> The ExecutionError succeeded";
        }
        else
        {
            if (execError.Error() == expectedResult.Error())
            {
                logger.LogInfo()
                        << "testing requirement SWS_EM_02297 : TEST_RESULT=PASS --> ExecutionError return value is kCommunicationError";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02297 : TEST_RESULT=FAILED --> ExecutionError return value is wrong("
                                  << execError.Error() << ")";
            }
        }

        // waiting until EXM request termination
        while (g_signalStatus != SIGTERM)
        {
            sleep(1);
        }

        logger.LogInfo() << "SIGTERM sent. About to terminate...";
    }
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