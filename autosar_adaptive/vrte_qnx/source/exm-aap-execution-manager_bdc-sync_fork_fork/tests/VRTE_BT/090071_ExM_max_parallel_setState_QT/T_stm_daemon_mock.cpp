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
/// @file      T_stm_daemon_mock.cpp
/// @brief     State Manager daemon mock
/// @copyright DENSO Corporation 2023
/// @author    Miho Kumazaki
//=============================================================================

#include "bosch/vrte/exm/Thread.hpp"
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
#include <chrono>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;
ara::log::Logger logger = nullptr;

bool gFlgSetState[3] = {false};
void signal_handler(int signal)
{
    gSignalStatus = signal;
}

void threadMainFunctionOn(std::shared_ptr<ara::exec::IStateClient> p_client, std::string fgName, std::uint32_t fgNo)
{
    // FG create
    std::string tmpFgName = fgName;
    if (fgNo != 40)
    {
        tmpFgName += std::to_string(fgNo);
    }
    ara::exec::FunctionGroup defaultfg = std::move(ara::exec::FunctionGroup::Create(tmpFgName)).Value();
    // DefaultFG state(ON) create
    tmpFgName += "/On";
    ara::exec::FunctionGroupState on_defaultfg = std::move(ara::exec::FunctionGroupState::Create(defaultfg, tmpFgName)).Value();

    logger.LogInfo() << "Requesting " << tmpFgName << " from thread...";

    auto defaultfgon_future = p_client->SetState(on_defaultfg);
    if (fgNo < 4)
    {
        gFlgSetState[fgNo - 1] = true;
    }
    defaultfgon_future.wait();

    std::chrono::milliseconds span(101);
    while (defaultfgon_future.wait_for(span) == ara::core::future_status::kTimeout)
    {
        sleep(5);
        logger.LogInfo() << "Still waiting..";
    }

    auto defaultfgon_result = defaultfgon_future.GetResult();
    bool res = defaultfgon_result.HasValue();

    if (fgNo < 4)
    {
        if (!res)
        {
            auto expectedResult = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kCancelled);
            if (defaultfgon_result.Error() == expectedResult.Error())
            {
                logger.LogInfo() << "testing requirement SWS_EM_02278, SWS_EM_EXT_100171 : TEST_RESULT=PASS --> SetState to " << tmpFgName
                                 << " return value is kCancelled";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02278, SWS_EM_EXT_100171 : TEST_RESULT=FAILED --> SetState to " << tmpFgName
                                  << " return value is not kCancelled";
            }
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_100171 : TEST_RESULT=FAILED --> SetState to " << tmpFgName << " was not canceled";
        }
    }
    else
    {
        if (res)
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_100171 : TEST_RESULT=PASS --> SetState to " << tmpFgName << " succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_100171 : TEST_RESULT=FAILED --> SetState to " << tmpFgName << " failed";
        }
    }
}

void threadMainFunctionVerify(std::shared_ptr<ara::exec::IStateClient> p_client, std::uint32_t fgNo)
{
    // FG create
    std::string fgName = "/FunctionGroups/DefaultFG";
    fgName += std::to_string(fgNo);
    ara::exec::FunctionGroup defaultfg = std::move(ara::exec::FunctionGroup::Create(fgName)).Value();
    // DefaultFG state(Verify) create
    fgName += "/Verify";
    ara::exec::FunctionGroupState verify_defaultfg = std::move(ara::exec::FunctionGroupState::Create(defaultfg, fgName)).Value();

    // check SetState On finished
    while (1)
    {
        if (gFlgSetState[fgNo - 1])
        {
            break;
        }
        usleep(500U);
    }

    logger.LogInfo() << "Requesting " << fgName << " from thread...";

    auto defaultfgVerify_future = p_client->SetState(verify_defaultfg);
    defaultfgVerify_future.wait();

    std::chrono::milliseconds span(101);
    while (defaultfgVerify_future.wait_for(span) == ara::core::future_status::kTimeout)
    {
        sleep(5);
        logger.LogInfo() << "Still waiting..";
    }

    auto defaultfgVerify_result = defaultfgVerify_future.GetResult();
    bool res = defaultfgVerify_result.HasValue();

    if (res)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_100171 : TEST_RESULT=PASS --> SetState to " << fgName << " succeeded";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_100171 : TEST_RESULT=FAILED --> SetState to " << fgName << " failed";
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

    // create an ara::log::Logger
    logger = ara::log::CreateLogger("STMM", "stm_daemon_mock");

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);

    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }
    {
        // MachineFG create
        ara::exec::FunctionGroup machinefg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/MachineFG")).Value();
        // MachineFG state create
        ara::exec::FunctionGroupState machinefgshutdown =
                std::move(ara::exec::FunctionGroupState::Create(machinefg, "/FunctionGroups/MachineFG/Shutdown")).Value();
        // ara::exec::FunctionGroupState machinefgshutdown = std::move(ara::exec::FunctionGroupState(machinefg.short_name, "On"));

        // state_client object allocated as pointer.
        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
        std::shared_ptr<ara::exec::IStateClient> state_client = std::make_shared<ara::exec::StateClient>(undefinedStateCallback);

        ::bosch::vrte::exm::Thread* threads[43];
        std::string thread_name;

        threads[40] = new ::bosch::vrte::exm::Thread("NoThreadAttrRef", "fg1_A", &threadMainFunctionVerify, state_client, 1);
        threads[41] = new ::bosch::vrte::exm::Thread("NoThreadAttrRef", "fg2_B", &threadMainFunctionVerify, state_client, 2);
        threads[42] = new ::bosch::vrte::exm::Thread("NoThreadAttrRef", "fg3_C", &threadMainFunctionVerify, state_client, 3);

        for (int fgNo = 1; fgNo < 40; fgNo++)
        {
            thread_name = "fg" + std::to_string(fgNo);
            threads[fgNo - 1] = new ::bosch::vrte::exm::Thread(
                    "NoThreadAttrRef", thread_name.c_str(), &threadMainFunctionOn, state_client, "/FunctionGroups/DefaultFG", fgNo);
        }

        threads[39] = new ::bosch::vrte::exm::Thread(
                "NoThreadAttrRef", "fg40", &threadMainFunctionOn, state_client, "/FunctionGroups/MachineFG", 40);

        // check thread join success
        for (::bosch::vrte::exm::Thread* thread : threads)
        {
            thread_name = thread->getThreadName()->AsStr();
            if (thread->join() == exm::StdReturnType::OK)
            {
                logger.LogInfo() << "join to " << thread_name << " is successfully";
            }
            else
            {
                logger.LogInfo() << "join to " << thread_name << " is failed";
            }
        }

        // DefaultFG[1-39] FG and state create. Declaration for shutdown. state ON will be executed later.
        for (int fgNo = 1; fgNo < 40; fgNo++)
        {
            std::string fgName = "/FunctionGroups/DefaultFG";
            fgName += std::to_string(fgNo);

            // DefaultFGX Name create
            ara::exec::FunctionGroup defaultfg = std::move(ara::exec::FunctionGroup::Create(fgName)).Value();
            fgName += "/Off";
            ara::exec::FunctionGroupState off_defaultfg = std::move(ara::exec::FunctionGroupState::Create(defaultfg, fgName)).Value();

            logger.LogInfo() << "Requesting " << fgName << "::Off...";
            auto defaultfgoff_future = state_client->SetState(off_defaultfg);
            defaultfgoff_future.wait();

            std::chrono::milliseconds span(101);
            while (defaultfgoff_future.wait_for(span) == ara::core::future_status::kTimeout)
            {
                sleep(5);
                logger.LogInfo() << "Still waiting..";
            }

            auto defaultfgoff_result = defaultfgoff_future.GetResult();

            if (defaultfgoff_result.HasValue())
            {
                logger.LogInfo() << "testing requirement SWS_EM_EXT_100171 : TEST_RESULT=PASS --> SetState to " << fgName << " succeeded";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_EXT_100171 : TEST_RESULT=FAILED --> SetState to " << fgName << " failed";
            }
        }

        for (::bosch::vrte::exm::Thread* thread : threads)
        {
            delete thread;
        }

        // Request a state transition to MachineFG::Shutdown
        logger.LogInfo() << "Requesting MachineFG::Shutdown...";
        state_client->SetState(machinefgshutdown);
    }
    // waiting until EXM request termination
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
