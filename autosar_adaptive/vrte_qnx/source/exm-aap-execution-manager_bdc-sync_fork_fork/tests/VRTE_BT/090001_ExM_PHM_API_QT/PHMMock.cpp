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
/// @author    EXM PiNTeam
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
// a vector of possible updates from EXM, no problem if they don't arrive since they should come in the shutdown part
ara::core::Vector<exm::psc::PosixProcess> extraUpdates;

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
        if (expectedUpdates[i].id == process.id && expectedUpdates[i].funcGroupStateId == process.funcGroupStateId
            && expectedUpdates[i].processStateId == process.processStateId)
        {
            // in case that the process state update is something that we expected we are erase it from the vector
            // in this test we are expecting that every process state update is different
            expectedUpdates.erase(expectedUpdates.begin() + i);
            return true;
        }
    }
    for (size_t i = 0; i < extraUpdates.size(); i++)
    {
        if (extraUpdates[i].id == process.id && extraUpdates[i].funcGroupStateId == process.funcGroupStateId
            && extraUpdates[i].processStateId == process.processStateId)
            extraUpdates.erase(extraUpdates.begin() + i);
        return true;
    }
    return false;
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

    // declaring and initializing the ProcessDataBaseClient
    exm::psc::ProcessDataBaseClient pdbpClient;
    if (pdbpClient.Init() == ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError).Error())
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100152, SWS_EM_EXT_100156, SWS_EM_EXT_100101 : TEST_RESULT=FAILED --> "
                             "ProcessDataBaseClient initialization failed!";
    }
    else
    {
        logger.LogInfo() << "testing requirements SWS_EM_EXT_100152, SWS_EM_EXT_100156, SWS_EM_EXT_100101 : TEST_RESULT=PASS --> "
                            "ProcessDataBaseClient initialization succeeded!";
    }

    // retrieving id of one process ARPath
    ara::core::Result<int16_t> getIdByProcessResult = pdbpClient.GetIdByProcess("/xaap/Processes/PHMMock");
    int16_t getIdByProcess = -1;
    if (getIdByProcessResult.HasValue() == false)
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100159, SWS_EM_EXT_100106 : TEST_RESULT=FAILED --> Getting ArPath of PHMMock "
                             "(/xaap/Processes/PHMMock) threw an Error!";
    }
    else
    {
        getIdByProcess = getIdByProcessResult.Value();
    }
    if (getIdByProcess == -1)
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100159, SWS_EM_EXT_100106 : TEST_RESULT=FAILED --> ArPath of PHMMock "
                             "(/xaap/Processes/PHMMock) not found!";
    }
    else
    {
        logger.LogInfo() << "testing requirements SWS_EM_EXT_100159, SWS_EM_EXT_100106 : TEST_RESULT=PASS --> ArPath of PHMMock "
                            "(/xaap/Processes/PHMMock) found with id "
                         << getIdByProcess << "!";
    }

    // process_B is a non-reporting process so we should not have his id in the ProcessDataBase
    getIdByProcessResult = pdbpClient.GetIdByProcess("/xaap/Processes/process_B");
    if (getIdByProcessResult.HasValue() == false)
    {
        getIdByProcess = -1;
        logger.LogError() << "testing requirements SWS_EM_EXT_100159, SWS_EM_EXT_100106 : TEST_RESULT=FAILED --> Getting ArPath of PHMMock "
                             "(/xaap/Processes/PHMMock) threw an Error!";
    }
    else
    {
        getIdByProcess = getIdByProcessResult.Value();
    }
    if (getIdByProcess == -1)
    {
        logger.LogInfo() << "testing requirements SWS_EM_EXT_100103 : TEST_RESULT=PASS --> ArPath of process_B "
                            "(/xaap/Processes/process_B) not found!";
    }
    else
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100103 : TEST_RESULT=FAILED --> ArPath of process_B "
                             "(/xaap/Processes/process_B) found with id "
                          << getIdByProcess << "!";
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
    ara::core::Result<ara::core::Vector<int16_t>> getFunctionGroupStateIdsByNamesResult =
            pdbpClient.GetFunctionGroupStateIdsByNames(states);
    ara::core::Vector<int16_t> getFunctionGroupStateIdsByNames;
    if (getFunctionGroupStateIdsByNamesResult.HasValue() == false)
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100157, SWS_EM_EXT_100105 : TEST_RESULT=FAILED --> "
                          << "GetFunctionGroupStateIdsByNames threw an error!";
    }
    else
    {
        getFunctionGroupStateIdsByNames = getFunctionGroupStateIdsByNamesResult.Value();
    }

    if (getFunctionGroupStateIdsByNames.size() == 0)
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100157, SWS_EM_EXT_100105 : TEST_RESULT=FAILED --> "
                          << "GetFunctionGroupStateIdsByNames parameter is empty!";
    }
    else
    {
        for (size_t i = 0; i < getFunctionGroupStateIdsByNames.size(); i++)
        {
            if (getFunctionGroupStateIdsByNames[i] != -1)
            {
                logger.LogInfo() << "testing requirements SWS_EM_EXT_100157, SWS_EM_EXT_100105 : TEST_RESULT=PASS --> " << states[i]
                                 << " found(id= " + ara::core::to_string(static_cast<int>(getFunctionGroupStateIdsByNames[i])) << ")";
            }
            else
            {
                logger.LogError() << "testing requirements SWS_EM_EXT_100157, SWS_EM_EXT_100105 : TEST_RESULT=FAILED --> " << states[i]
                                  << " not found(id= " + ara::core::to_string(static_cast<int>(getFunctionGroupStateIdsByNames[i])) << ")";
            }
        }
    }

    // We are creating a vector with almost all the processes defined in the ARXML configuration
    // NOTE: process_B is a non-reporting process and we already tested that his id is not present in the ProcessDataBase
    ara::core::Vector<ara::core::String> names;
    names.push_back("/xaap/Processes/PHMMock");
    names.push_back("/xaap/Processes/stm_daemon_mock");
    names.push_back("/xaap/Processes/process_C");
    names.push_back("/xaap/Processes/process_D");
    names.push_back("/xaap/Processes/process_E");

    // we create a map with ids and the coresponding process ARPaths
    // we will use it just for nicer logs
    ara::core::Map<int16_t, ara::core::String> processIdToString;

    // we retrieve a vector with the IDs of processes ARPath
    ara::core::Result<ara::core::Vector<int16_t>> getProcessIdsByNamesResult = pdbpClient.GetProcessIdsByNames(names);
    ara::core::Vector<int16_t> getProcessIdsByNames;
    if (getProcessIdsByNamesResult.HasValue() == false)
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100158, SWS_EM_EXT_100106 : TEST_RESULT=FAILED --> GetProcessIdsByNames "
                          << "threw an error!";
    }
    else
    {
        getProcessIdsByNames = getProcessIdsByNamesResult.Value();
    }

    if (getProcessIdsByNames.size() == 0)
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100158, SWS_EM_EXT_100106 : TEST_RESULT=FAILED --> GetProcessIdsByNames "
                          << "parameter is empty!";
    }
    else
    {

        for (size_t i = 0; i < getProcessIdsByNames.size(); i++)
        {
            if (getProcessIdsByNames[i] != -1)
            {
                logger.LogInfo() << "testing requirements SWS_EM_EXT_100158, SWS_EM_EXT_100106 : TEST_RESULT=PASS --> " << names[i]
                                 << " found(id= " + ara::core::to_string(static_cast<int>(getProcessIdsByNames[i])) << ")";
            }
            else
            {
                logger.LogError() << "testing requirements SWS_EM_EXT_100158, SWS_EM_EXT_100106 : TEST_RESULT=FAILED --> " << names[i]
                                  << " not found(id= " + ara::core::to_string(static_cast<int>(getProcessIdsByNames[i])) << ")";
            }
        }
    }

    // declaring and initializing ProcessStateClient
    exm::psc::ProcessStateClient pscClient;
    if (pscClient.Init() == ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError).Error())
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100161, SWS_EM_EXT_100107 and SWS_EM_EXT_100165 : TEST_RESULT=FAILED --> "
                             "ProcessStateClient initialization failed!";
    }
    else
    {
        logger.LogInfo() << "testing requirements SWS_EM_EXT_100161, SWS_EM_EXT_100107 and SWS_EM_EXT_100165  : TEST_RESULT=PASS --> "
                            "ProcessStateClient initialization succeeded!";
    }
    // we wait a little bit to be sure that we get process state updates from EXM
    sleep(3);

    // we fill the expectedUpdates vector with updates that should appear on the socket
    struct timespec tp;

    expectedUpdates.push_back(exm::psc::PosixProcess{2, exm::apl::State::INITIALIZING, 6, tp});
    expectedUpdates.push_back(exm::psc::PosixProcess{2, exm::apl::State::RUNNING, 6, tp});
    expectedUpdates.push_back(exm::psc::PosixProcess{1, exm::apl::State::RUNNING, 6, tp});

    expectedUpdates.push_back(exm::psc::PosixProcess{4, exm::apl::State::INITIALIZING, 4, tp});
    expectedUpdates.push_back(exm::psc::PosixProcess{0, exm::apl::State::INITIALIZING, 6, tp});
    expectedUpdates.push_back(exm::psc::PosixProcess{5, exm::apl::State::INITIALIZING, 6, tp});
    expectedUpdates.push_back(exm::psc::PosixProcess{4, exm::apl::State::RUNNING, 4, tp});
    expectedUpdates.push_back(exm::psc::PosixProcess{0, exm::apl::State::RUNNING, 6, tp});
    expectedUpdates.push_back(exm::psc::PosixProcess{5, exm::apl::State::RUNNING, 6, tp});
    expectedUpdates.push_back(exm::psc::PosixProcess{4, exm::apl::State::TERMINATING, 4, tp});
    expectedUpdates.push_back(exm::psc::PosixProcess{0, exm::apl::State::TERMINATING, 6, tp});
    expectedUpdates.push_back(exm::psc::PosixProcess{4, exm::apl::State::TERMINATED, 4, tp});
    extraUpdates.push_back(exm::psc::PosixProcess{0, exm::apl::State::TERMINATED, 6, tp});
    expectedUpdates.push_back(exm::psc::PosixProcess{5, exm::apl::State::TERMINATED, 6, tp});

    // we use this struct to retrieve an update from the socket
    exm::psc::PosixProcess posix;
    ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> retVal = pscClient.GetNextChangedPosixProcess();

    // we declared a variable to keep track if we get any process state update of the process_B
    bool procBUpdate = false;

    // here we are mocking a pooling
    // in this case we check for updates until we get the SIGTERM from EXM
    bool checkedForFirstUpdate = false;
    while (gSignalStatus != SIGTERM)
    {
        if (!checkedForFirstUpdate)
        {
            if (retVal.HasValue())
            {
                logger.LogInfo() << "testing requirements SWS_EM_EXT_100168 : TEST_RESULT=PASS --> No error on socket occured";
            }
            else
            {
                logger.LogError() << "testing requirements SWS_EM_EXT_100168 : TEST_RESULT=FAILED --> Error on socket occured";
            }
            if (retVal.Value())
            {
                logger.LogInfo()
                        << "testing requirements SWS_EM_EXT_100168, SWS_EM_EXT_100108 and SWS_EM_EXT_100109  : TEST_RESULT=PASS --> We "
                           "have a process state update present in the queue";
            }
            else
            {
                logger.LogError() << "testing requirements SWS_EM_EXT_100168, SWS_EM_EXT_100108 and SWS_EM_EXT_100109 : "
                                     "TEST_RESULT=FAILED --> We "
                                     "should have a process state update present in the queue!";
            }
            checkedForFirstUpdate = true;
        }
        // we read from the socket until there is nothing left
        while (retVal.HasValue() && retVal.Value())
        {
            posix = *(retVal.Value());
            if (checkPosixUpdate(posix) || posix.id == 2 || posix.id == 1)
            {
                logger.LogInfo()
                        << "testing requirements SWS_EM_EXT_100168, SWS_EM_EXT_100108 and SWS_EM_EXT_100109  : "
                           "TEST_RESULT=PASS -->New process state update on PHM side: Function Group State:"
                        << posix.funcGroupStateId << ", process:" << posix.id
                        << ", processStateId:" << processStateIdToString(posix.processStateId)
                        << ", systemClockTimestamp:" << posix.systemClockTimestamp.tv_nsec << ", " << posix.systemClockTimestamp.tv_sec;
            }
            else
            {
                if (posix.id == 3)
                {
                    procBUpdate = true;
                }
                logger.LogError()
                        << "testing requirements SWS_EM_EXT_100168, SWS_EM_EXT_100108 and SWS_EM_EXT_100109  : "
                           "TEST_RESULT=FAILED --> We should not get this process state update on PHM side: Function Group State:"
                        << posix.funcGroupStateId << ", process:" << posix.id
                        << ", processStateId:" << processStateIdToString(posix.processStateId)
                        << ", systemClockTimestamp:" << posix.systemClockTimestamp.tv_nsec << ", " << posix.systemClockTimestamp.tv_sec;
            }
            retVal = pscClient.GetNextChangedPosixProcess();
        }
        retVal = pscClient.GetNextChangedPosixProcess();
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
        logger.LogError() << "testing requirements SWS_EM_EXT_100168, SWS_EM_EXT_100166, SWS_EM_EXT_100108 and SWS_EM_EXT_100109  : "
                             "TEST_RESULT=FAILED --> PHM didn't received this process state update: Function Group State:"
                          << update.funcGroupStateId << ", process:" << update.id
                          << ", processStateId:" << processStateIdToString(update.processStateId)
                          << ", systemClockTimestamp:" << update.systemClockTimestamp.tv_nsec << ", " << update.systemClockTimestamp.tv_sec;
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
