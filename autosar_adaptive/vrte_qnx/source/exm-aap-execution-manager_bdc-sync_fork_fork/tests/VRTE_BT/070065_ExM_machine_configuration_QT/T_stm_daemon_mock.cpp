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
/// @author    Yuki Yasui
//====================================================================================

#include "ara/exec/execution_client.h"
#include "dirent.h"
#include <STM_App.hpp>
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

/// @brief a StateClient for the MachineFG needs to be created and has to call the /FunctionGroups/MachineFG/Off
/// @note this method is just for testing purposes. A proper implementation needs to be done, where there is 1 stateclient
///         needed FunctionGroup, without creating objects again and again.
void requestShutdown(ara::log::Logger& logger)
{
    // creating StateClient object for MachineFG
    ara::exec::MyStateClient MyMachineFGClient("/FunctionGroups/MachineFG", logger);

    // requesting state transition
    MyMachineFGClient.ChangeStateTo("/FunctionGroups/MachineFG/Shutdown");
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

    sleep(1);
    {
        ara::exec::MyStateClientWait stateclient("/FunctionGroups/DefaultFG", logger);

        // Request state transition and wait for exm to start the applications
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On...";
        auto stateclient_ret = stateclient.ChangeStateTo("/FunctionGroups/DefaultFG/On");
        if (stateclient_ret != 0)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> State transition result to /FunctionGroups/DefaultFG/On failed";
        }

        sleep(1);

        // create file check buffer
        struct stat buffer;

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_A_running.txt").c_str(), &buffer) == 0)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_01013,SWS_EM_01033,SWS_EM_01107 : TEST_RESULT=PASS --> process_A_running.txt found!";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01013,SWS_EM_01033,SWS_EM_01107 : TEST_RESULT=FAILED --> "
                                 "process_A_running.txt not found!";
        }

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_B_running.txt").c_str(), &buffer) != 0)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_01013,SWS_EM_01033,SWS_EM_01107 : TEST_RESULT=PASS --> process_B_running.txt not found!";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_01013,SWS_EM_01033,SWS_EM_01107 : TEST_RESULT=FAILED --> process_B_running.txt found!";
        }

        // Request state transition and wait for exm to do its job
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify...";
        stateclient_ret = stateclient.ChangeStateTo("/FunctionGroups/DefaultFG/Verify");
        if (stateclient_ret != 0)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> State transition result to /FunctionGroups/DefaultFG/Verify failed";
        }

        sleep(1);

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_A_terminating.txt").c_str(), &buffer)
            != 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_01013,SWS_EM_01033,SWS_EM_01107 : TEST_RESULT=PASS --> "
                                "process_A_terminating.txt not found!";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01013,SWS_EM_01033,SWS_EM_01107 : TEST_RESULT=FAILED --> "
                                 "process_A_terminating.txt found!";
        }

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_B_running.txt").c_str(), &buffer) == 0)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_01013,SWS_EM_01033,SWS_EM_01107 : TEST_RESULT=PASS --> process_B_running.txt found!";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01013,SWS_EM_01033,SWS_EM_01107 : TEST_RESULT=FAILED --> "
                                 "process_B_running.txt not found!";
        }

        // Request state transition and wait for exm to do its job
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
        stateclient_ret = stateclient.ChangeStateTo("/FunctionGroups/DefaultFG/Off");
        if (stateclient_ret != 0)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> State transition result to /FunctionGroups/DefaultFG/Off failed";
        }

        sleep(1);

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_A_terminating.txt").c_str(), &buffer)
            == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_01013,SWS_EM_01107 : TEST_RESULT=PASS --> process_A_terminating.txt found!";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_01013,SWS_EM_01107 : TEST_RESULT=FAILED --> process_A_terminating.txt not found!";
        }

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_B_terminating.txt").c_str(), &buffer)
            == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_01013,SWS_EM_01107 : TEST_RESULT=PASS --> process_B_terminating.txt found!";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_01013,SWS_EM_01107 : TEST_RESULT=FAILED --> process_B_terminating.txt not found!";
        }
    }

    requestShutdown(logger);

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";
    logger.LogInfo() << "Cleanup...";

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_A_running.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_A_running.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_A_terminating.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_A_terminating.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_B_running.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_B_running.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_B_terminating.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070065_ExM_machine_configuration_QT/process_B_terminating.txt file";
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
