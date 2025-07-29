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
/// @author    Junya Sakamoto
//====================================================================================

#include "ara/exec/execution_client.h"
#include "dirent.h"
#include <STM_App.hpp>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <sys/stat.h>
#include <csignal>
#include <unistd.h>
#include "test_support.hpp"
#include "T_common.hpp"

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

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }
    {
        // Request a state transition to /FunctionGroups/DefaultFG/On
        ara::exec::MyStateClientWait defaultfg_client("/FunctionGroups/DefaultFG", logger);
        auto stateclient_ret = defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/On");
        if (0 != stateclient_ret)
        {
            logger.LogError() << "TEST_RESULT=PASS --> State transition to "
                                 "/FunctionGroups/DefaultFG/On failed";
        }
        else
        {
            logger.LogError() << "TEST_RESULT=FAILED --> State transition to "
                                 "/FunctionGroups/DefaultFG/On succeeded";
        }

        // wait for process_runnning.txt is completely deployed
        sleep(8);

        if (!fileExists(filenameA))
        {
            logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_A_running.txt not found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_A_running.txt found";
        }

        if (fileExists(filenameB))
        {
            logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_B_running.txt found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_B_running.txt not found";
        }

        if (fileExists(filenameD))
        {
            logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_D_running.txt found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_D_running.txt not found";
        }

        if (!fileExists(filenameF))
        {
            logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_F_running.txt not found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_F_running.txt found";
        }

#ifdef __QNX__
        if (fileExists(filenameC))
        {
            logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_C_running.txt found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_C_running.txt not found";
        }

        if (fileExists(filenameE))
        {
            logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_E_running.txt found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_E_running.txt not found";
        }

        if (!fileExists(filenameG))
        {
            logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_G_running.txt not found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_G_running.txt found";
        }

        if (fileExists(filenameH))
        {
            logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_H_running.txt found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_H_running.txt not found";
        }
#else  // Linux
        if (!fileExists(filenameC))
        {
            logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_C_running.txt not found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_C_running.txt found";
        }

        if (!fileExists(filenameE))
        {
            logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_E_running.txt not found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_E_running.txt found";
        }

        if (fileExists(filenameG))
        {
            logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_G_running.txt found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_G_running.txt not found";
        }

        if (!fileExists(filenameH))
        {
            logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_H_running.txt not found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_H_running.txt found";
        }
#endif // __QNX__

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        stateclient_ret = defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/Off");

        if (0 != stateclient_ret)
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> State transition to "
                                 "/FunctionGroups/DefaultFG/Off failed";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> State transition to "
                                 "/FunctionGroups/DefaultFG/Off succeeded";
        }

        // Request a state transition to /FunctionGroups/MachineFG/Shutdown
        ara::exec::MyStateClient machinefg_client("/FunctionGroups/MachineFG", logger);
        machinefg_client.ChangeStateTo("/FunctionGroups/MachineFG/Shutdown");
    }
    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";
    logger.LogInfo() << "Cleanup...";

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070081_ExM_scheduling_priority_QT/process_*.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070081_ExM_scheduling_priority_QT/process_*.txt file";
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
