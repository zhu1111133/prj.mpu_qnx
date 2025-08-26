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
/// @author    EXM PiNTeam
//====================================================================================
#define private public
#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/state_client.h"
#include "dirent.h"
#include <STM_App.hpp>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <sys/stat.h>
#include <unistd.h>
#include "test_support.hpp"
#include "OverseerClient.hpp"
#include <mutex>
#include <condition_variable>

std::mutex mtx;
std::condition_variable cv;
std::atomic<bool> terminate{false};

void signal_handler(int signal)
{
    static_cast<void>(signal);
    terminate.store(true);
    cv.notify_one();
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

    overseer::client::OverseerClient overseer{logger};

    static_cast<void>(overseer.Init());

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    {
        // MachineFG create
        auto machineFGResult = ara::exec::FunctionGroup::Create("/FunctionGroups/MachineFG");
        ara::exec::FunctionGroup machineFG = std::move(machineFGResult).Value();

        // MachineFG state create
        ara::exec::FunctionGroupState machineFGStartup =
                std::move(ara::exec::FunctionGroupState::Create(machineFG, "/FunctionGroups/MachineFG/Startup")).Value();

        ara::exec::FunctionGroupState machineFGShutdown =
                std::move(ara::exec::FunctionGroupState::Create(machineFG, "/FunctionGroups/MachineFG/Shutdown")).Value();

        // DefaultFG create
        auto defaultFGResult = ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG");
        ara::exec::FunctionGroup defaultFG = std::move(defaultFGResult).Value();

        // Create valid states for DefaultFG
        ara::exec::FunctionGroupState defaultFGOn =
                std::move(ara::exec::FunctionGroupState::Create(defaultFG, "/FunctionGroups/DefaultFG/On")).Value();
        ara::exec::FunctionGroupState defaultFGVerify =
                std::move(ara::exec::FunctionGroupState::Create(defaultFG, "/FunctionGroups/DefaultFG/Verify")).Value();
        ara::exec::FunctionGroupState defaultFGOff =
                std::move(ara::exec::FunctionGroupState::Create(defaultFG, "/FunctionGroups/DefaultFG/Off")).Value();

        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
        ara::exec::StateClient state_client(undefinedStateCallback);

        // Request a state transition to /FunctionGroups/MachineFG/Startup a second time
        logger.LogInfo() << "Requesting /FunctionGroups/MachineFG/Startup ";
        overseer.ReadyAndWait();
        auto machineFGStartup_future = state_client.SetState(machineFGStartup);
        machineFGStartup_future.wait();
        auto machineFGStartup_result = machineFGStartup_future.GetResult();

        if (!machineFGStartup_result.HasValue())
        {
            auto expectedResult5 = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kAlreadyInState);

            if (machineFGStartup_result.Error() == expectedResult5.Error())
            {
                logger.LogInfo() << "testing requirement SWS_EM_02278 : TEST_RESULT=PASS --> SetState return value is kAlreadyInState";
            }
            else
            {
                logger.LogError()
                        << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState return value is not kAlreadyInState";
            }
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/MachineFG/Startup succeeded";
        }

        overseer.Done();

        // Request the state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting first time /FunctionGroups/DefaultFG/Off...";
        auto defaultFGOff_future2 = state_client.SetState(defaultFGOff);
        defaultFGOff_future2.wait();
        auto defaultFGOff_result = defaultFGOff_future2.GetResult();

        if (!defaultFGOff_result.HasValue())
        {
            auto expectedResult4 = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kAlreadyInState);

            if (defaultFGOff_result.Error() == expectedResult4.Error())
            {
                logger.LogInfo() << "testing requirement SWS_EM_02278 : TEST_RESULT=PASS --> SetState return value is kAlreadyInState";
            }
            else
            {
                logger.LogError()
                        << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState return value is not kAlreadyInState";
            }
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/Off succeeded";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On ";
        auto defaultFGOn_future = state_client.SetState(defaultFGOn);

        overseer.ReadyAndWait();
        // Request the state transition to /FunctionGroups/DefaultFG/On a second time
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On - second time ";
        auto defaultFGOn_future2 = state_client.SetState(defaultFGOn);
        defaultFGOn_future2.wait();
        auto defaultFGOn_result2 = defaultFGOn_future2.GetResult();
        if (!defaultFGOn_result2.HasValue())
        {
            auto expectedResult2 = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kInTransitionToSameState);

            if (defaultFGOn_result2.Error() == expectedResult2.Error())
            {
                logger.LogInfo()
                        << "testing requirement SWS_EM_02278 : TEST_RESULT=PASS --> SetState return value is kInTransitionToSameState";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState return value is not "
                                     "kInTransitionToSameState";
            }
        }
        else
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/On succeeded";
        }
        overseer.Done();
        defaultFGOn_future.wait();
        if (defaultFGOn_future.GetResult().HasValue())
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_02278 : TEST_RESULT=PASS --> 1st SetState to /FunctionGroups/DefaultFG/On succeeded";
        }
        else
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> 1st SetState to /FunctionGroups/DefaultFG/On failed";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Verify
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify...";
        auto defaultFGVerify_future_first = state_client.SetState(defaultFGVerify);
        defaultFGVerify_future_first.wait();
        auto defaultFGVerify_result_first = defaultFGVerify_future_first.GetResult();

        overseer.ReadyAndWait();

        // Request the state transition to /FunctionGroups/DefaultFG/Verify a second time
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify...";
        auto defaultFGVerify_future = state_client.SetState(defaultFGVerify);
        defaultFGVerify_future.wait();
        auto defaultFGVerify_result = defaultFGVerify_future.GetResult();
        if (!defaultFGVerify_result.HasValue())
        {
            auto expectedResult3 = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kAlreadyInState);

            if (defaultFGVerify_result.Error() == expectedResult3.Error())
            {
                logger.LogInfo() << "testing requirement SWS_EM_02278 : TEST_RESULT=PASS --> SetState return value is kAlreadyInState";
            }
            else
            {
                logger.LogError()
                        << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState return value is not kAlreadyInState";
            }
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/Verify succeeded";
        }
        overseer.Done();

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
        auto defaultFGOff_future = state_client.SetState(defaultFGOff);
        defaultFGOff_future.wait();

        // kInvalidArguments error testing

        exm::utils::PmrString functionGroupName{
                defaultFG.GetFunctionGroupNamePath(), ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()};
        ara::core::String invalidFGStateArPath{"/FunctionGroups/DefaultFG/InvalidState"};
        exm::utils::PmrString functionGroupStateName{
                invalidFGStateArPath.c_str(), ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()};

        ara::exec::FunctionGroupState invalidState{functionGroupName, functionGroupStateName};

        // Request a state transition to /FunctionGroups/DefaultFG/InvalidState
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/InvalidState...";

        auto invalidState_future = state_client.SetState(invalidState);
        invalidState_future.wait();
        auto invalidState_future_result = invalidState_future.GetResult();
        if (!invalidState_future_result.HasValue())
        {
            auto expectedResult1 = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kInvalidArguments);

            if (invalidState_future_result.Error() == expectedResult1.Error())
            {
                logger.LogInfo() << "testing requirement SWS_EM_02278 : TEST_RESULT=PASS --> SetState return value is kInvalidArguments";
            }
            else
            {
                logger.LogError()
                        << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState return value is not kInvalidArguments";
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/InvalidState succeeded";
        }

        // Request a state transition to /FunctionGroups/MachineFG
        logger.LogInfo() << "Requesting /FunctionGroups/MachineFG...";
        state_client.SetState(machineFGShutdown);
    }
    // wait until we got a signal
    std::unique_lock<std::mutex> lk(mtx);
    cv.wait(lk, [] { return terminate.load(); });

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
