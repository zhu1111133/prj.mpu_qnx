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
/// @author    Miho Kumazaki
//====================================================================================

#include "bosch/vrte/exm/Thread.hpp"
#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/state_client.h"
#include "dirent.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include "test_support.hpp"
#include <csignal>
#include <sys/stat.h>
#include <unistd.h>
#include <chrono>

volatile std::sig_atomic_t gSignalStatus;
ara::log::Logger logger = nullptr;

// Transition response value for each FG
bool gResA = false;
bool gResB = false;
bool gResC = false;

// Allowable transition time(9sec) sec -> ms
long transition_MAXms = 9000;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

void threadMainFunctionA(std::shared_ptr<ara::exec::IStateClient> p_client)
{
    // DefaultFG create
    ara::exec::FunctionGroup defaultfg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value(); // process_A

    // DefaultFG state(ON) create
    ara::exec::FunctionGroupState on_defaultfg =
            std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/On")).Value();

    // Start timing
    auto start = std::chrono::system_clock::now();

    logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On from thread...";

    auto defaultfgon_future = p_client->SetState(on_defaultfg);
    defaultfgon_future.wait();

    // End timing
    auto end = std::chrono::system_clock::now();

    auto defaultfgon_result = defaultfgon_future.GetResult();
    gResA = defaultfgon_result.HasValue();

    if (gResA)
    {
        if ((gResB) && (gResC))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/On & "
                                "/FunctionGroups/"
                                "DefaultFG[2-3]/On succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG[2-3]/On failed";
        }
    }
    else
    {
        logger.LogError()
                << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/On failed";
    }

    // calculate duration
    long durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    logger.LogInfo() << "SetState /FunctionGroups/DefaultFG/On duration = " << durationMs << " [msec]";

    if (durationMs <= transition_MAXms)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=PASS --> /FunctionGroups/DefaultFG response time < "
                            "parallel execution "
                            "time successed";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> /FunctionGroups/DefaultFG response time > "
                             "parallel execution "
                             "time failed";
    }
}

void threadMainFunctionB(std::shared_ptr<ara::exec::IStateClient> p_client)
{
    // /FunctionGroups/DefaultFG2 create
    ara::exec::FunctionGroup defaultfg2 = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG2")).Value(); // process_B

    // DefaultFG2 state(ON) create
    ara::exec::FunctionGroupState on_defaultfg2 =
            std::move(ara::exec::FunctionGroupState::Create(defaultfg2, "/FunctionGroups/DefaultFG2/On")).Value();

    // Start timing
    auto start = std::chrono::system_clock::now();

    logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG2/On from thread...";

    auto defaultfg2on_future = p_client->SetState(on_defaultfg2);
    defaultfg2on_future.wait();

    // End timing
    auto end = std::chrono::system_clock::now();

    auto defaultfg2on_result = defaultfg2on_future.GetResult();
    gResB = defaultfg2on_result.HasValue();

    if (gResB)
    {
        if ((!gResA) && (gResC))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG2[2-3]/On succeeded and "
                                "DefaultFG is not transitioned";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG3/On "
                                 "failed or /FunctionGroups/"
                                 "DefaultFG is transitioned";
        }
    }
    else
    {
        logger.LogError()
                << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG2/On failed";
    }

    // calculate duration
    long durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    logger.LogInfo() << "SetState /FunctionGroups/DefaultFG2/On duration = " << durationMs << " [msec]";

    if (durationMs <= transition_MAXms)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=PASS --> /FunctionGroups/DefaultFG2 response time < "
                            "parallel execution "
                            "time successed";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> /FunctionGroups/DefaultFG2 response time > "
                             "parallel execution "
                             "time failed";
    }
}

void threadMainFunctionC(std::shared_ptr<ara::exec::IStateClient> p_client)
{
    // DefaultFG3 create
    ara::exec::FunctionGroup defaultfg3 = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG3")).Value(); // process_C

    // DefaultFG3 state(ON) create
    ara::exec::FunctionGroupState on_defaultfg3 =
            std::move(ara::exec::FunctionGroupState::Create(defaultfg3, "/FunctionGroups/DefaultFG3/On")).Value();

    // Start timing
    auto start = std::chrono::system_clock::now();

    logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG3/On from thread...";

    auto defaultfg3on_future = p_client->SetState(on_defaultfg3);
    defaultfg3on_future.wait();

    // End timing
    auto end = std::chrono::system_clock::now();

    auto defaultfg3on_result = defaultfg3on_future.GetResult();
    gResC = defaultfg3on_result.HasValue();

    if (gResC)
    {
        if ((!gResB) && (!gResA))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG3/On "
                                "succeeded and "
                                "DefaultFG, DefaultFG2 is not transitioned";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG, "
                                 "/FunctionGroups/DefaultFG2 is transitioned";
        }
    }
    else
    {
        logger.LogError()
                << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> SetState to/FunctionGroups/DefaultFG3/On failed";
    }

    // calculate duration
    long durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    logger.LogInfo() << "SetState /FunctionGroups/DefaultFG3/On duration = " << durationMs << " [msec]";

    if (durationMs <= transition_MAXms)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=PASS --> /FunctionGroups/DefaultFG3 response time < "
                            "parallel execution "
                            "time succeed";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> /FunctionGroups/DefaultFG3 response time > "
                             "parallel execution "
                             "time failed";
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

        // DefaultFG state create. Declaration for shutdown. state ON will be executed later.
        ara::exec::FunctionGroup defaultfg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value();
        ara::exec::FunctionGroupState verify_defaultfg =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify")).Value();
        ara::exec::FunctionGroupState off_defaultfg =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Off")).Value();

        // DefaultFG2 state create. Declaration for shutdown. state ON will be executed later.
        ara::exec::FunctionGroup defaultfg2 = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG2")).Value();
        ara::exec::FunctionGroupState off_defaultfg2 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg2, "/FunctionGroups/DefaultFG2/Off")).Value();

        // DefaultFG3 state create. Declaration for shutdown. state ON will be executed later.
        ara::exec::FunctionGroup defaultfg3 = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG3")).Value();
        ara::exec::FunctionGroupState off_defaultfg3 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg3, "/FunctionGroups/DefaultFG3/Off")).Value();

        // state_client object allocated as pointer.
        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
        std::shared_ptr<ara::exec::IStateClient> state_client = std::make_shared<ara::exec::StateClient>(undefinedStateCallback);

        // Request a state transition to /FunctionGroups/DefaultFG/On /FunctionGroups/DefaultFG[2-3]/On
        ::bosch::vrte::exm::Thread thread_A("NoThreadAttrRef", "fgA", &threadMainFunctionA, state_client);
        ::bosch::vrte::exm::Thread thread_B("NoThreadAttrRef", "fgB", &threadMainFunctionB, state_client);
        ::bosch::vrte::exm::Thread thread_C("NoThreadAttrRef", "fgC", &threadMainFunctionC, state_client);

        sleep(1);

        if (exm::StdReturnType::OK != thread_C.join())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> thread_C join failed";
        }

        if (exm::StdReturnType::OK != thread_B.join())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> thread_B join failed";
        }

        if (exm::StdReturnType::OK != thread_A.join())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> thread_A join failed";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
        auto defaultfgoff_future = state_client->SetState(off_defaultfg);
        defaultfgoff_future.wait();
        auto defaultfgoff_result = defaultfgoff_future.GetResult();

        if (defaultfgoff_result.HasValue())
        {
            logger.LogInfo() << "SetState to /FunctionGroups/DefaultFG/Off succeeded";
        }
        else
        {
            logger.LogError() << "SetState to /FunctionGroups/DefaultFG/Off failed";
        }

        // Request a state transition to /FunctionGroups/DefaultFG2/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG2/Off...";
        auto defaultfg2off_future = state_client->SetState(off_defaultfg2);
        defaultfg2off_future.wait();
        auto defaultfg2off_result = defaultfg2off_future.GetResult();

        if (defaultfg2off_result.HasValue())
        {
            logger.LogInfo() << "SetState to /FunctionGroups/DefaultFG2/Off succeeded";
        }
        else
        {
            logger.LogError() << "SetState to /FunctionGroups/DefaultFG2/Off failed";
        }

        // Request a state transition to /FunctionGroups/DefaultFG3/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG3/Off...";
        auto defaultfg3off_future = state_client->SetState(off_defaultfg3);
        defaultfg3off_future.wait();
        auto defaultfg3off_result = defaultfg3off_future.GetResult();

        if (defaultfg3off_result.HasValue())
        {
            logger.LogInfo() << "SetState to /FunctionGroups/DefaultFG3/Off succeeded";
        }
        else
        {
            logger.LogError() << "SetState to /FunctionGroups/DefaultFG3/Off failed";
        }

        // Request a state transition to /FunctionGroups/MachineFG/Shutdown
        logger.LogInfo() << "Requesting /FunctionGroups/MachineFG/Shutdown...";
        auto machinefgoff_future = state_client->SetState(machinefgshutdown);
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