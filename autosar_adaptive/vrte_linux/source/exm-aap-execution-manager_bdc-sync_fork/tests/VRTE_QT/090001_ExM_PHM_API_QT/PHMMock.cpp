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
/// @file      PHMMock.cpp
/// @brief     PHMMock implementation
/// @copyright DENSO Corporation 2022
/// @author    EXM PiNTeam
//=============================================================================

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
volatile std::sig_atomic_t gSignalStatus;

// a vector of updates that we are expecting to get from EXM
ara::core::Vector<exm::psc::PosixProcess> expectedUpdates;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

// function to return the name of a process state id
// it's just for having nice logs of the test
ara::core::String processStateIdToString(exm::apl::State state)
{
    switch (state)
    {
        case exm::apl::State::IDLE:
            return "IDLE";
            break;
        case exm::apl::State::STARTING:
            return "STARTING";
            break;
        case exm::apl::State::INITIALIZING:
            return "INITIALIZING";
            break;
        case exm::apl::State::RUNNING:
            return "RUNNING";
            break;
        case exm::apl::State::TERMINATING:
            return "TERMINATING";
            break;
        case exm::apl::State::TERMINATED:
            return "TERMINATED";
            break;
        default:
            return "STATE DOESN'T EXIST";
            break;
    }
}

// function to check if the process state update that we receive on the socket is something that we are expecting to receive
bool checkPosixUpdate(exm::psc::PosixProcess process)
{
    for (size_t i = 0; i < expectedUpdates.size(); i++)
    {
        if (expectedUpdates[i].id == process.id && expectedUpdates[i].funcGroupStateId == process.funcGroupStateId && expectedUpdates[i].processStateId == process.processStateId && expectedUpdates[i].parsedByPHM == process.parsedByPHM)
        {
            // in case that the process state update is something that we expected we are erase it from the vector
            // in this test we are expecting that every process state update is different
            expectedUpdates.erase(expectedUpdates.begin() + i);
            return true;
        }
    }
    return false;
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
    ara::log::Logger& logger = ara::log::CreateLogger("PHM", "PHM Mock");

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // declaring and initializing the ProcessDataBaseClient
    exm::psc::ProcessDataBaseClient pdbpClient;
    if (pdbpClient.Init() == ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError).Error())
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100152, SWS_EM_EXT_100156, SWS_EM_EXT_100101 : TEST_RESULT=FAILED --> ProcessDataBaseClient initialization failed!";
    }
    else
    {
        logger.LogInfo() << "testing requirements SWS_EM_EXT_100152, SWS_EM_EXT_100156, SWS_EM_EXT_100101 : TEST_RESULT=PASS --> ProcessDataBaseClient initialization succeeded!";
    }

    // retrieving id of one process ARPath
    int16_t getIdByProcess = pdbpClient.GetIdByProcess("/xaap/Processes/PHMMock");
    if (getIdByProcess == -1)
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100159, SWS_EM_EXT_100106 : TEST_RESULT=FAILED --> ArPath of PHMMock (/xaap/Processes/PHMMock) not found!";
    }
    else
    {
        logger.LogInfo() << "testing requirements SWS_EM_EXT_100159, SWS_EM_EXT_100106 : TEST_RESULT=PASS --> ArPath of PHMMock (/xaap/Processes/PHMMock) found with id " << getIdByProcess << "!";
    }

    // process_B is a non-reporting process so we should not have his id in the ProcessDataBase
    getIdByProcess = pdbpClient.GetIdByProcess("/xaap/Processes/process_B");
    if (getIdByProcess == -1)
    {
        logger.LogInfo() << "testing requirements SWS_EM_EXT_100103 : TEST_RESULT=PASS --> ArPath of process_B (/xaap/Processes/process_B) not found!";
    }
    else
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100103 : TEST_RESULT=FAILED --> ArPath of process_B (/xaap/Processes/process_B) found with id " << getIdByProcess << "!";
    }

    // we are creating a vector with all the Function Group States defined in the ARXML configuration
    ara::core::Vector<ara::core::String> states;
    states.push_back("/FunctionGroups/MachineFG/Startup");
    states.push_back("/FunctionGroups/MachineFG/Shutdown");
    states.push_back("/FunctionGroups/MachineFG/Off");
    states.push_back("/FunctionGroups/MachineFG/Restart");
    states.push_back("/FunctionGroups/DefaultFG/Off");
    states.push_back("/FunctionGroups/DefaultFG/On");
    states.push_back("/FunctionGroups/DefaultFG/Verify");

    // we create a map with ids and the coresponding Function Group States ARPath
    // we will use it just for nicer logs
    ara::core::Map<int16_t, ara::core::String> stateIdToString;

    // we retrieve a vector with the IDs of the Function Group States ARPath
    ara::core::Vector<int16_t> getFunctionGroupStateIdsByNames = pdbpClient.GetFunctionGroupStateIdsByNames(states);

    if (getFunctionGroupStateIdsByNames.size() == 0)
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100157, SWS_EM_EXT_100105 : TEST_RESULT=FAILED --> GetFunctionGroupStateIdsByNames parameter is empty!";
    }
    else
    {
        if (std::find(getFunctionGroupStateIdsByNames.begin(), getFunctionGroupStateIdsByNames.end(), static_cast<int16_t>(-1)) != getFunctionGroupStateIdsByNames.end())
        {
            logger.LogError() << "testing requirements SWS_EM_EXT_100157, SWS_EM_EXT_100105 : TEST_RESULT=FAILED --> One of the Fg state not found!";
        }
        else
        {
            ara::core::String fgs = "";
            for (size_t i = 0; i < getFunctionGroupStateIdsByNames.size(); i++)
            {
                fgs = fgs + states[i] + " found(with id= " + ara::core::to_string(static_cast<int>(getFunctionGroupStateIdsByNames[i])) + "), ";
                stateIdToString.insert({ getFunctionGroupStateIdsByNames[i], states[i] });
            }
            logger.LogInfo() << "testing requirements SWS_EM_EXT_100158, SWS_EM_EXT_100106 : TEST_RESULT=PASS --> " << fgs;
        }
    }
    // We are creating a vector with almost all the processes defined in the ARXML configuration
    // NOTE: process_B is a non-reporting process and we already tested that his id is not present in the ProcessDataBase
    ara::core::Vector<ara::core::String> names;
    names.push_back("/xaap/Processes/PHMMock");
    names.push_back("/xaap/Processes/stm_daemon_mock");
    names.push_back("/xaap/Processes/process_C");
    names.push_back("/xaap/Processes/process_D");

    // we create a map with ids and the coresponding process ARPaths
    // we will use it just for nicer logs
    ara::core::Map<int16_t, ara::core::String> processIdToString;

    // we retrieve a vector with the IDs of processes ARPath
    ara::core::Vector<int16_t> getProcessIdsByNames = pdbpClient.GetProcessIdsByNames(names);

    if (getProcessIdsByNames.size() == 0)
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100158, SWS_EM_EXT_100106 : TEST_RESULT=FAILED --> GetProcessIdsByNames parameter is empty!";
    }
    else
    {
        if (std::find(getProcessIdsByNames.begin(), getProcessIdsByNames.end(), static_cast<int16_t>(-1)) != getProcessIdsByNames.end())
        {
            logger.LogError() << "testing requirements SWS_EM_EXT_100158, SWS_EM_EXT_100106 : TEST_RESULT=FAILED --> One of the processes not found!";
        }
        else
        {
            ara::core::String prcs = "";
            for (size_t i = 0; i < getProcessIdsByNames.size(); i++)
            {
                prcs = prcs + names[i] + " found(with id= " + ara::core::to_string(static_cast<int>(getProcessIdsByNames.at(i))) + "), ";
                processIdToString.insert({ getProcessIdsByNames[i], names[i] });
            }
            logger.LogInfo() << "testing requirements SWS_EM_EXT_100158, SWS_EM_EXT_100106 : TEST_RESULT=PASS --> " << prcs;
        }
    }
    // declaring and initializing ProcessStateClient
    exm::psc::ProcessStateClient pscClient;
    if (pscClient.Init() == ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError).Error())
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100161, SWS_EM_EXT_100107 and SWS_EM_EXT_100165 : TEST_RESULT=FAILED --> ProcessStateClient initialization failed!";
    }
    else
    {
        logger.LogInfo() << "testing requirements SWS_EM_EXT_100161, SWS_EM_EXT_100107 and SWS_EM_EXT_100165  : TEST_RESULT=PASS --> ProcessStateClient initialization succeeded!";
    }
    // we wait a little bit to be sure that we get process state updates from EXM
    sleep(3);

    // we verify if an overflow occured on the socket
    if (pscClient.QueuedPosixProcessesOverflow() == false)
    {
        logger.LogInfo() << "testing requirements SWS_EM_EXT_100167 : TEST_RESULT=PASS --> Overflow on socket not occured";
    }
    else
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100167 : TEST_RESULT=FAILED --> Overflow on socket occured";
    }

    // we verify that we have a update on the socket
    if (pscClient.AnyProcessStateChanged() == false)
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100166, SWS_EM_EXT_100108 and SWS_EM_EXT_100109 : TEST_RESULT=FAILED --> We should have a process state update present in the queue!";
    }
    else
    {
        logger.LogInfo() << "testing requirements SWS_EM_EXT_100166, SWS_EM_EXT_100108 and SWS_EM_EXT_100109  : TEST_RESULT=PASS --> We have a process state update present in the queue";
    }

    // we fill the expectedUpdates vector with updates that should appear on the socket
    struct timespec tp;

    expectedUpdates.push_back(exm::psc::PosixProcess { 1, exm::apl::State::INITIALIZING, 6, tp, false });
    expectedUpdates.push_back(exm::psc::PosixProcess { 1, exm::apl::State::RUNNING, 6, tp, false });
    expectedUpdates.push_back(exm::psc::PosixProcess { 0, exm::apl::State::RUNNING, 6, tp, false });

    expectedUpdates.push_back(exm::psc::PosixProcess { 3, exm::apl::State::INITIALIZING, 4, tp, false });
    expectedUpdates.push_back(exm::psc::PosixProcess { 4, exm::apl::State::INITIALIZING, 4, tp, false });
    expectedUpdates.push_back(exm::psc::PosixProcess { 3, exm::apl::State::RUNNING, 4, tp, false });
    expectedUpdates.push_back(exm::psc::PosixProcess { 4, exm::apl::State::RUNNING, 4, tp, false });
    expectedUpdates.push_back(exm::psc::PosixProcess { 3, exm::apl::State::TERMINATING, 4, tp, false });
    expectedUpdates.push_back(exm::psc::PosixProcess { 4, exm::apl::State::TERMINATING, 4, tp, false });
    expectedUpdates.push_back(exm::psc::PosixProcess { 3, exm::apl::State::TERMINATED, 4, tp, false });
    expectedUpdates.push_back(exm::psc::PosixProcess { 4, exm::apl::State::TERMINATED, 4, tp, false });

    // we use this struct to retrieve an update from the socket
    exm::psc::PosixProcess posix;

    // we declared a variable to keep track if we get any process state update of the process_B
    bool procBUpdate = false;

    // here we are mocking a pooling
    // in this case we check for updates until we get the SIGTERM from EXM
    while (gSignalStatus != SIGTERM)
    {
        // we read from the socket until there is nothing left
        while (pscClient.AnyProcessStateChanged())
        {
            // we retrieve an update from the socket
            posix = pscClient.GetNextChangedPosixProcess().Value();
            if (checkPosixUpdate(posix) || posix.id == 1 || posix.id == 2 || posix.id == 0)
            {
                logger.LogInfo() << "testing requirements SWS_EM_EXT_100168, SWS_EM_EXT_100166, SWS_EM_EXT_100108 and SWS_EM_EXT_100109  : TEST_RESULT=PASS -->New process state update on PHM side: Function Group State:" << posix.funcGroupStateId << ", process:" << posix.id << ", parsedByPHM:" << posix.parsedByPHM << ", processStateId:" << processStateIdToString(posix.processStateId) << ", systemClockTimestamp:" << posix.systemClockTimestamp.tv_nsec << ", " << posix.systemClockTimestamp.tv_sec;
            }
            else
            {
                if (posix.id == 3)
                {
                    procBUpdate = true;
                }
                logger.LogError() << "testing requirements SWS_EM_EXT_100168, SWS_EM_EXT_100166, SWS_EM_EXT_100108 and SWS_EM_EXT_100109  : TEST_RESULT=FAILED --> We should not get this process state update on PHM side: Function Group State:" << posix.funcGroupStateId << ", process:" << posix.id << ", parsedByPHM:" << posix.parsedByPHM << ", processStateId:" << processStateIdToString(posix.processStateId) << ", systemClockTimestamp:" << posix.systemClockTimestamp.tv_nsec << ", " << posix.systemClockTimestamp.tv_sec;
            }
        }
    }

    // we check if we got an update for process_B
    if (procBUpdate == true)
    {
        logger.LogError() << "testing requirements  : TEST_RESULT=FAILED --> We got an update of process_B state";
    }
    else
    {
        logger.LogInfo() << "testing requirements  : TEST_RESULT=PASS --> We didn't get any update of process_B state";
    }

    // Test result failed for all the updates that we didn't received
    for (auto update : expectedUpdates)
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100168, SWS_EM_EXT_100166, SWS_EM_EXT_100108 and SWS_EM_EXT_100109  : TEST_RESULT=FAILED --> PHM didn't received this process state update: Function Group State:" << update.funcGroupStateId << ", process:" << update.id << ", parsedByPHM:" << update.parsedByPHM << ", processStateId:" << processStateIdToString(update.processStateId) << ", systemClockTimestamp:" << update.systemClockTimestamp.tv_nsec << ", " << update.systemClockTimestamp.tv_sec;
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
