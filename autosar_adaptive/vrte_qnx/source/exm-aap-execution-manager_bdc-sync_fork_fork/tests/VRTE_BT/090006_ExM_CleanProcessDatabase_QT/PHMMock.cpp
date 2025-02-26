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
/// @file      PHMMock.cpp
/// @brief     PHMMock implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Iulian Roman
//====================================================================================

#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/exec/execution_client.h"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include <algorithm>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <exm/psc/ProcessDataBaseClient.hpp>
#include <exm/psc/ProcessStateClient.hpp>
#include <unistd.h>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

// a vector of updates that we are expecting to get from EXM
ara::core::Vector<exm::psc::PosixProcess> expectedUpdates;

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
    ara::log::Logger& logger = ara::log::CreateLogger("PHM", "PHM Mock");

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }
    {
        // declaring and initializing the ProcessDataBaseClient
        exm::psc::ProcessDataBaseClient pdbpClient;
        if (pdbpClient.Init() == ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError).Error())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> ProcessDataBaseClient initialization failed!";
        }

        // we are creating a vector with all the Function Group States defined in the first ARXML configuration
        ara::core::Vector<ara::core::String> states;
        states.push_back("/FunctionGroups/MachineFG/Startup");
        states.push_back("/FunctionGroups/MachineFG/Shutdown");
        states.push_back("/FunctionGroups/MachineFG/Off");
        states.push_back("/FunctionGroups/MachineFG/Restart");

        // we retrieve a vector with the IDs of the Function Group States ARPath
        ara::core::Result<ara::core::Vector<int16_t>> getFunctionGroupStateIdsByNamesResult =
                pdbpClient.GetFunctionGroupStateIdsByNames(states);
        if (getFunctionGroupStateIdsByNamesResult.HasValue() == false)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> GetFunctionGroupStateIdsByNames parameter is empty!";
        }
        ara::core::Vector<int16_t> getFunctionGroupStateIdsByNames = getFunctionGroupStateIdsByNamesResult.Value();

        if (getFunctionGroupStateIdsByNames.size() == 0)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> GetFunctionGroupStateIdsByNames parameter is empty!";
        }
        else
        {
            for (size_t i = 0; i < getFunctionGroupStateIdsByNames.size(); i++)
            {
                if (getFunctionGroupStateIdsByNames[i] != -1)
                {
                    logger.LogInfo() << "testing requirements SWS_EM_EXT_100104 : TEST_RESULT=PASS --> " << states[i]
                                     << " found(id= " + ara::core::to_string(static_cast<int>(getFunctionGroupStateIdsByNames[i])) << ")";
                }
                else
                {
                    logger.LogInfo()
                            << "testing requirements SWS_EM_EXT_100104 : TEST_RESULT=FAILED --> " << states[i]
                            << " not found(id= " + ara::core::to_string(static_cast<int>(getFunctionGroupStateIdsByNames[i])) << ")";
                }
            }
        }
        // We are creating a vector with almost all the processes defined in the ARXML configuration
        ara::core::Vector<ara::core::String> names;
        names.push_back("/xaap/Processes/PHMMock");
        names.push_back("/xaap/Processes/stm_daemon_mock");
        names.push_back("/xaap/Processes/process_A");

        // we retrieve a vector with the IDs of processes ARPath
        ara::core::Result<ara::core::Vector<int16_t>> getProcessIdsByNamesResult = pdbpClient.GetProcessIdsByNames(names);
        if (getProcessIdsByNamesResult.HasValue() == false)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> GetProcessIdsByNames has errors!";
        }
        ara::core::Vector<int16_t> getProcessIdsByNames = getProcessIdsByNamesResult.Value();

        if (getProcessIdsByNames.size() == 0)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> GetProcessIdsByNames parameter is empty!";
        }
        else
        {

            for (size_t i = 0; i < getProcessIdsByNames.size(); i++)
            {
                if (getProcessIdsByNames[i] != -1)
                {
                    logger.LogInfo() << "testing requirements SWS_EM_EXT_100104 : TEST_RESULT=PASS --> " << names[i]
                                     << " found(id= " + ara::core::to_string(static_cast<int>(getProcessIdsByNames[i])) << ")";
                }
                else
                {
                    logger.LogInfo() << "testing requirements SWS_EM_EXT_100104 : TEST_RESULT=FAILED --> " << names[i]
                                     << " not found(id= " + ara::core::to_string(static_cast<int>(getProcessIdsByNames[i])) << ")";
                }
            }
        }

        logger.LogInfo() << "Waiting for the UcmTrigger";
        sleep(10);
        logger.LogInfo() << "Finish waiting for the UcmTrigger";

        // after a reloading of the configuration the ProcessDataBaseClient needs to be initialize again
        if (pdbpClient.Init() == ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError).Error())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> ProcessDataBaseClient reinitialization failed!";
        }

        // add the new FunctionGroupStates ARPaths from the second configuration to the states vector
        states.push_back("/FunctionGroups/DefaultFG/Off");
        states.push_back("/FunctionGroups/DefaultFG/On");
        states.push_back("/FunctionGroups/DefaultFG/Verify");

        // we retrieve a vector with the IDs of the Function Group States ARPath
        getFunctionGroupStateIdsByNamesResult = pdbpClient.GetFunctionGroupStateIdsByNames(states);
        if (getFunctionGroupStateIdsByNamesResult.HasValue() == false)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> GetFunctionGroupStateIdsByNames has errors!";
        }
        getFunctionGroupStateIdsByNames = getFunctionGroupStateIdsByNamesResult.Value();
        if (getFunctionGroupStateIdsByNames.size() == 0)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> GetFunctionGroupStateIdsByNames parameter is empty!";
        }
        else
        {
            for (size_t i = 0; i < getFunctionGroupStateIdsByNames.size(); i++)
            {
                if (getFunctionGroupStateIdsByNames[i] != -1)
                {
                    logger.LogInfo() << "testing requirements SWS_EM_EXT_100104, SWS_EM_EXT_100003 : TEST_RESULT=PASS --> " << states[i]
                                     << " found(id= " + ara::core::to_string(static_cast<int>(getFunctionGroupStateIdsByNames[i])) << ")";
                }
                else
                {
                    logger.LogInfo()
                            << "testing requirements SWS_EM_EXT_100104, SWS_EM_EXT_100003 : TEST_RESULT=FAILED --> " << states[i]
                            << " not found(id= " + ara::core::to_string(static_cast<int>(getFunctionGroupStateIdsByNames[i])) << ")";
                }
            }
        }

        // we add the new process from the second configuration in the names vector
        names.push_back("/xaap/Processes/process_B");

        // we retrieve a vector with the IDs of processes ARPath
        getProcessIdsByNamesResult = pdbpClient.GetProcessIdsByNames(names);
        if (getProcessIdsByNamesResult.HasValue() == false)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> GetProcessIdsByNames has errors!";
        }
        getProcessIdsByNames = getProcessIdsByNamesResult.Value();

        if (getProcessIdsByNames.size() == 0)
        {
            logger.LogError() << "testing requirements: TEST_RESULT=FAILED --> GetProcessIdsByNames parameter is empty!";
        }
        else
        {

            for (size_t i = 0; i < getProcessIdsByNames.size(); i++)
            {
                if (getProcessIdsByNames[i] != -1)
                {
                    logger.LogInfo() << "testing requirements SWS_EM_EXT_100104, SWS_EM_EXT_100003 : TEST_RESULT=PASS --> " << names[i]
                                     << " found(id= " + ara::core::to_string(static_cast<int>(getProcessIdsByNames[i])) << ")";
                }
                else
                {
                    logger.LogInfo() << "testing requirements SWS_EM_EXT_100104, SWS_EM_EXT_100003 : TEST_RESULT=FAILED --> " << names[i]
                                     << " not found(id= " + ara::core::to_string(static_cast<int>(getProcessIdsByNames[i])) << ")";
                }
            }
        }
    }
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

    return 0;
}
