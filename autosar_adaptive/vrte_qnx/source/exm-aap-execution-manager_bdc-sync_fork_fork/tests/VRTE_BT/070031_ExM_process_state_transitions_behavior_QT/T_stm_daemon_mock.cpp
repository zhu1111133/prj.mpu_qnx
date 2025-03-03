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

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }
    {
        ara::exec::MyStateClient defaultFG_client("/FunctionGroups/DefaultFG", logger);

        // Request state transition and wait for exm to start the applications
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On...";
        defaultFG_client.ChangeStateTo("/FunctionGroups/DefaultFG/On");

        sleep(3);
        // create file check buffer
        struct stat buffer;

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_A_running.txt").c_str(),
                 &buffer)
            == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_01066 : TEST_RESULT=PASS --> process_A_running.txt found!";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01066 : TEST_RESULT=FAILED --> process_A_running.txt not found!";
        }

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_1st.txt").c_str(),
                 &buffer)
            == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_01066 : TEST_RESULT=PASS --> process_B_running_1st.txt found!";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01066 : TEST_RESULT=FAILED --> process_B_running_1st.txt not found!";
        }

        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify...";
        defaultFG_client.ChangeStateTo("/FunctionGroups/DefaultFG/Verify");

        sleep(3);

        if (!stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_A_terminating.txt").c_str(),
                  &buffer)
            == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_A_terminating.txt not found!";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_A_terminating.txt found!";
        }

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_1st.txt")
                         .c_str(),
                 &buffer)
            == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_terminating_1st.txt found!";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_terminating_1st.txt not found!";
        }

        sleep(1);
        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_2nd.txt").c_str(),
                 &buffer)
            == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_running_2nd.txt found!";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_running_2nd.txt not found!";
        }

        // add Verify2 - Verify9
        {
            logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify2...";
            defaultFG_client.ChangeStateTo("/FunctionGroups/DefaultFG/Verify2");

            sleep(3);

            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_A_terminating.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_01060 : TEST_RESULT=PASS --> process_A_terminating.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_01060 : TEST_RESULT=FAILED --> process_A_terminating.txt not found!";
            }

            sleep(1);
            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_2nd.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_terminating_2nd.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_terminating_2nd.txt not found!";
            }

            sleep(1);
            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_3rd.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_running_3rd.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_running_3rd.txt not found!";
            }
        }

        {
            logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify3...";
            defaultFG_client.ChangeStateTo("/FunctionGroups/DefaultFG/Verify3");

            sleep(3);

            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_3rd.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_terminating_3rd.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_terminating_3rd.txt not found!";
            }

            sleep(1);
            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_4th.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_running_4th.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_running_4th.txt not found!";
            }
        }

        {
            logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify4...";
            defaultFG_client.ChangeStateTo("/FunctionGroups/DefaultFG/Verify4");

            sleep(3);

            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_4th.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_terminating_4th.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_terminating_4th.txt not found!";
            }

            sleep(1);
            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_5th.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_running_5th.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_running_5th.txt not found!";
            }
        }

        {
            logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify5...";
            defaultFG_client.ChangeStateTo("/FunctionGroups/DefaultFG/Verify5");

            sleep(3);

            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_5th.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_terminating_5th.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_terminating_5th.txt not found!";
            }

            sleep(1);
            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_6th.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_running_6th.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_running_6th.txt not found!";
            }
        }

        {
            logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify6...";
            defaultFG_client.ChangeStateTo("/FunctionGroups/DefaultFG/Verify6");

            sleep(3);

            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_6th.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_terminating_6th.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_terminating_6th.txt not found!";
            }

            sleep(1);
            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_7th.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_running_7th.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_running_7th.txt not found!";
            }
        }

        {
            logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify7...";
            defaultFG_client.ChangeStateTo("/FunctionGroups/DefaultFG/Verify7");

            sleep(3);

            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_7th.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_terminating_7th.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_terminating_7th.txt not found!";
            }

            sleep(1);
            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_8th.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_running_8th.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_running_8th.txt not found!";
            }
        }

        {
            logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify8...";
            defaultFG_client.ChangeStateTo("/FunctionGroups/DefaultFG/Verify8");

            sleep(3);

            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_8th.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_terminating_8th.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_terminating_8th.txt not found!";
            }

            sleep(1);
            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_9th.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_running_9th.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_running_9th.txt not found!";
            }
        }

        {
            logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify9...";
            defaultFG_client.ChangeStateTo("/FunctionGroups/DefaultFG/Verify9");

            sleep(3);
            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_9th.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_terminating_9th.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_terminating_9th.txt not found!";
            }

            sleep(1);
            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_10th.txt")
                             .c_str(),
                     &buffer)
                == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02251 : TEST_RESULT=PASS --> process_B_running_10th.txt found!";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02251 : TEST_RESULT=FAILED --> process_B_running_10th.txt not found!";
            }
        }

        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
        defaultFG_client.ChangeStateTo("/FunctionGroups/DefaultFG/Off");

        sleep(5);

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_10th.txt")
                         .c_str(),
                 &buffer)
            == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_01060 : TEST_RESULT=PASS --> process_B_terminating_10th.txt found!";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01060 : TEST_RESULT=FAILED --> process_B_terminating_10th.txt not found!";
        }

        logger.LogInfo() << "Requesting /FunctionGroups/MachineFG/Shutdown...";
        requestShutdown(logger);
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

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_A_running.txt").c_str())
        == -1)
    {
        logger.LogError()
                << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_A_running.txt";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_1st.txt").c_str())
        == -1)
    {
        logger.LogError()
                << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_1st.txt";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_2nd.txt").c_str())
        == -1)
    {
        logger.LogError()
                << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_2nd.txt";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_A_terminating.txt").c_str())
        == -1)
    {
        logger.LogError()
                << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_A_terminating.txt";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_1st.txt")
                       .c_str())
        == -1)
    {
        logger.LogError()
                << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_1st.txt";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_2nd.txt")
                       .c_str())
        == -1)
    {
        logger.LogError()
                << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_2nd.txt";
    }

    {
        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_3rd.txt")
                           .c_str())
            == -1)
        {
            logger.LogError()
                    << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_3rd.txt";
        }

        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_3rd.txt")
                           .c_str())
            == -1)
        {
            logger.LogError() << "Fail to remove "
                                 "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_3rd.txt";
        }
    }
    {
        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_4th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError()
                    << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_4th.txt";
        }

        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_4th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError() << "Fail to remove "
                                 "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_4th.txt";
        }
    }
    {
        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_5th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError()
                    << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_5th.txt";
        }

        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_5th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError() << "Fail to remove "
                                 "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_5th.txt";
        }
    }
    {
        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_6th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError()
                    << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_6th.txt";
        }

        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_6th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError() << "Fail to remove "
                                 "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_6th.txt";
        }
    }
    {
        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_7th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError()
                    << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_7th.txt";
        }

        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_7th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError() << "Fail to remove "
                                 "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_7th.txt";
        }
    }
    {
        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_8th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError()
                    << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_8th.txt";
        }

        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_8th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError() << "Fail to remove "
                                 "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_8th.txt";
        }
    }
    {
        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_9th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError()
                    << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_9th.txt";
        }

        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_9th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError() << "Fail to remove "
                                 "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_9th.txt";
        }
    }
    {
        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_10th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError()
                    << "Fail to remove /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_10th.txt";
        }

        if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_10th.txt")
                           .c_str())
            == -1)
        {
            logger.LogError() << "Fail to remove "
                                 "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_10th.txt";
        }
    }

    return 0;
}