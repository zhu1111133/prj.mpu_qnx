//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2017-2023, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
//
/// @file      PHMMock.cpp
/// @brief     PHMMock implementation
/// @copyright DENSO Corporation 2022
/// @author    EXM PiNTeam
//=============================================================================

#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/exec/execution_client.h"
#include <algorithm>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include "test_support.hpp"
#include "utils/PrimaryConfig.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "exm/psc/ProcessDataBaseClient.hpp"
#include "exm/psc/ProcessStateClient.hpp"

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
    ara::log::Logger& logger = ara::log::CreateLogger("PHM", "PHMMock DLTLogChannel");

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    exm::psc::ProcessDataBaseClient pdbcClient;
    if (pdbcClient.Init() == ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError).Error())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> ProcessDataBaseClient initialization failed!";
    }

    exm::psc::ProcessStateClient pscClient;
    if (pscClient.Init() == ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError).Error())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> ProcessStateClient initialization failed!";
    }

    logger.LogInfo() << "PHMMock: Wait for UCM trigger to set the error ...";

    sleep(30); // give time to UCMTrigger to set the error

    // check error for ProcessDataBaseClient
    ara::core::Result<int16_t> pdbcRes = pdbcClient.GetIdByProcess("/opt/vrte");
    if (pdbcRes.HasValue())
    {
        logger.LogError() << "Testing requirement SWS_EM_EXT_100113: TEST_RESULT=FAILED --> ProcessDataBaseClient has NOT received the "
                             "error message from EXM!";
    }
    else
    {
        if (pdbcRes.CheckError(exm::psc::ProcessStateClientErrc::kNoExmConfiguration))
        {
            logger.LogInfo()
                    << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=PASS --> ProcessDataBaseClient has successfully received the "
                       "kNoExmConfiguration error message from the GetIdByProcess API!";
        }
        else
        {
            logger.LogInfo() << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=FAILED --> ProcessDataBaseClient has NOT received the "
                                "kNoExmConfiguration error."
                                "message from the GetIdByProcess API!, but it is not kNoOsInteraction!";
        }
    }

    ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> pscRes = pscClient.GetNextChangedPosixProcess();
    if (pscRes.HasValue())
    {
        logger.LogError() << "Testing requirement SWS_EM_EXT_100113: TEST_RESULT=FAILED --> ProcessStateClient has NOT received the error "
                             "message from EXM!";
    }
    else
    {
        if (pscRes.CheckError(exm::psc::ProcessStateClientErrc::kNoExmConfiguration))
        {
            logger.LogInfo()
                    << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=PASS --> ProcessStateClient has successfully received the "
                       "kNoExmConfiguration error message from the GetNextChangedPosixProcess() API!";
        }
        else
        {
            logger.LogInfo() << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=FAILED --> ProcessStateClient has NOT received the "
                                "kNoExmConfiguration error.";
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
