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
/// @file      T_process_B.cpp
/// @brief     process_B implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Katsuya Ishii
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include "test_support.hpp"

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
    ara::log::Logger& logger = ara::log::CreateLogger("PROB", "process_B DLTLogChannel");

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    std::string argument;

    if (2 == argc)
    {
        argument = argv[1];

        // Change the process depending on the Argument
        if ("1st" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_running_1st.txt";

            if (system(std::string(
                               "touch /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_1st.txt")
                               .c_str())
                == -1)
            {
                logger.LogError() << "Fail to create "
                                     "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_1st.txt";
            }
        }
        else if ("2nd" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_running_2nd.txt";

            if (system(std::string(
                               "touch /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_2nd.txt")
                               .c_str())
                == -1)
            {
                logger.LogError() << "Fail to create "
                                     "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_2nd.txt";
            }
        }
        else if ("3rd" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_running_3rd.txt";

            if (system(std::string(
                               "touch /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_3rd.txt")
                               .c_str())
                == -1)
            {
                logger.LogError() << "Fail to create "
                                     "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_3rd.txt";
            }
        }
        else if ("4th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_running_4th.txt";

            if (system(std::string(
                               "touch /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_4th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError() << "Fail to create "
                                     "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_4th.txt";
            }
        }
        else if ("5th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_running_5th.txt";

            if (system(std::string(
                               "touch /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_5th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError() << "Fail to create "
                                     "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_5th.txt";
            }
        }
        else if ("6th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_running_6th.txt";

            if (system(std::string(
                               "touch /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_6th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError() << "Fail to create "
                                     "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_6th.txt";
            }
        }
        else if ("7th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_running_7th.txt";

            if (system(std::string(
                               "touch /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_7th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError() << "Fail to create "
                                     "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_7th.txt";
            }
        }
        else if ("8th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_running_8th.txt";

            if (system(std::string(
                               "touch /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_8th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError() << "Fail to create "
                                     "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_8th.txt";
            }
        }
        else if ("9th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_running_9th.txt";

            if (system(std::string(
                               "touch /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_9th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError() << "Fail to create "
                                     "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_9th.txt";
            }
        }
        else if ("10th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_running_10th.txt";

            if (system(std::string(
                               "touch /opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_10th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError() << "Fail to create "
                                     "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_running_10th.txt";
            }
        }
        else
        {
            // argument mismatch
            logger.LogError() << "TEST_RESULT=FAILED --> process_B argument tag does not match 1st and 2nd ";
        }
    }
    else
    {
        // No argument tag
        logger.LogError() << "TEST_RESULT=FAILED --> No argument tag in process_B ";
    }

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(1);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";

    if (!argument.empty())
    {
        if ("1st" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_terminating_1st.txt";

            if (system(std::string("touch "
                                   "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_1st.txt")
                               .c_str())
                == -1)
            {
                logger.LogError()
                        << "Fail to create "
                           "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_1st.txt";
            }
        }
        else if ("2nd" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_terminating_2nd.txt";

            if (system(std::string("touch "
                                   "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_2nd.txt")
                               .c_str())
                == -1)
            {
                logger.LogError()
                        << "Fail to create "
                           "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_2nd.txt";
            }
        }
        else if ("3rd" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_terminating_3rd.txt";

            if (system(std::string("touch "
                                   "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_3rd.txt")
                               .c_str())
                == -1)
            {
                logger.LogError()
                        << "Fail to create "
                           "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_3rd.txt";
            }
        }
        else if ("4th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_terminating_4th.txt";

            if (system(std::string("touch "
                                   "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_4th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError()
                        << "Fail to create "
                           "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_4th.txt";
            }
        }
        else if ("5th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_terminating_5th.txt";

            if (system(std::string("touch "
                                   "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_5th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError()
                        << "Fail to create "
                           "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_5th.txt";
            }
        }
        else if ("6th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_terminating_6th.txt";

            if (system(std::string("touch "
                                   "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_6th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError()
                        << "Fail to create "
                           "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_6th.txt";
            }
        }
        else if ("7th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_terminating_7th.txt";

            if (system(std::string("touch "
                                   "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_7th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError()
                        << "Fail to create "
                           "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_7th.txt";
            }
        }
        else if ("8th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_terminating_8th.txt";

            if (system(std::string("touch "
                                   "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_8th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError()
                        << "Fail to create "
                           "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_8th.txt";
            }
        }
        else if ("9th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_terminating_9th.txt";

            if (system(std::string("touch "
                                   "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_9th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError()
                        << "Fail to create "
                           "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_9th.txt";
            }
        }
        else if ("10th" == argument)
        {
            logger.LogInfo() << "Deployment of file process_B_terminating_10th.txt";

            if (system(std::string("touch "
                                   "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_10th.txt")
                               .c_str())
                == -1)
            {
                logger.LogError()
                        << "Fail to create "
                           "/opt/vrte/tests/VRTE_BT/070031_ExM_process_state_transitions_behavior_QT/process_B_terminating_10th.txt";
            }
        }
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