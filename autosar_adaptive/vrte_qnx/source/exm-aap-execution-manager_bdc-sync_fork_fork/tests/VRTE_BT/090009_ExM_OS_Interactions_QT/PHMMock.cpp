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
/// @author    Denis Gurita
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

    // declaring and initializing the ProcessStateClient
    exm::psc::ProcessStateClient psc;
    if (psc.Init() == ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError).Error())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> ProcessStateClient initialization failed!";
    }

    // wait for exm to attempt starting process_B and report the kNoOsInteraction error
    sleep(5);
    ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> res = psc.GetNextChangedPosixProcess();

    if (res.HasValue())
    {
        logger.LogError()
                << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=FAILED --> PHM has not received the error message from EXM!";
    }
    else
    {
        if (res.CheckError(exm::psc::ProcessStateClientErrc::kNoOsInteraction))
        {
            logger.LogInfo() << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=PASS --> PHM has successfully received the "
                                "kNoOsInteraction error message from the GetNextChangedPosixProcess API!";
        }
        else
        {
            logger.LogInfo() << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=FAILED --> PHM has successfully received the error "
                                "message from the GetNextChangedPosixProcess API, but it is not kNoOsInteraction!";
        }
    }

    exm::psc::ProcessDataBaseClient pdc;
    if (pdc.Init() == ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError).Error())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> ProcessStateClient initialization failed!";
    }

    ara::core::String idPath = "/opt/vrte";
    ara::core::Result<int16_t> res1 = pdc.GetIdByProcess(idPath);

    if (res1.HasValue())
    {
        logger.LogError()
                << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=FAILED --> PHM has not received the error message from EXM!";
    }
    else
    {
        if (res1.CheckError(exm::psc::ProcessStateClientErrc::kNoOsInteraction))
        {
            logger.LogInfo() << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=PASS --> PHM has successfully received the "
                                "kNoOsInteraction error message from the GetIdByProcess API!";
        }
        else
        {
            logger.LogInfo() << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=FAILED --> PHM has successfully received the error "
                                "message from the GetIdByProcess API!, but it is not kNoOsInteraction!";
        }
    }

    ara::core::Vector<ara::core::String> fgName;
    fgName.push_back("/FunctionGroups/MachineFG");
    ara::core::Result<ara::core::Vector<int16_t>> res2 = pdc.GetFunctionGroupStateIdsByNames(fgName);

    if (res2.HasValue())
    {
        logger.LogError()
                << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=FAILED --> PHM has not received the error message from EXM!";
    }
    else
    {
        if (res2.CheckError(exm::psc::ProcessStateClientErrc::kNoOsInteraction))
        {
            logger.LogInfo() << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=PASS --> PHM has successfully received the "
                                "kNoOsInteraction error message from the GetFunctionGroupStateIdsByNames API!";
        }
        else
        {
            logger.LogInfo() << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=FAILED --> PHM has successfully received the error "
                                "message from the GetFunctionGroupStateIdsByNames API!, but it is not kNoOsInteraction!";
        }
    }
    ara::core::Vector<ara::core::String> idName;
    idName.push_back("stm_daemon_mock");
    ara::core::Result<ara::core::Vector<int16_t>> res3 = pdc.GetProcessIdsByNames(idName);

    if (res3.HasValue())
    {
        logger.LogError()
                << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=FAILED --> PHM has not received the error message from EXM!";
    }
    else
    {
        if (res3.CheckError(exm::psc::ProcessStateClientErrc::kNoOsInteraction))
        {
            logger.LogInfo() << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=PASS --> PHM has successfully received the "
                                "kNoOsInteraction error message from the GetProcessIdsByNames API!";
        }
        else
        {
            logger.LogInfo() << "Testing requirement SWS_EM_EXT_100111: TEST_RESULT=FAILED --> PHM has successfully received the error "
                                "message from the GetProcessIdsByNames API!, but it is not kNoOsInteraction!";
        }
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
