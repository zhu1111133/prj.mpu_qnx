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
/// @file      T_process_A.cpp
/// @brief     process_A implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Shota Inoue
//====================================================================================

#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <cstring>
#include <iostream>
#include <unistd.h>
#include "test_support.hpp"
#include "OverseerClient.hpp"
#include <mutex>
#include <condition_variable>

std::mutex mtx;
std::condition_variable cv;
std::atomic<bool> terminate{false};

void signal_handler(int signal)
{
    static_cast<void>(signal);
    terminate.store(true);
    cv.notify_one();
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
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_A DLTLogChannel");
    overseer::client::OverseerClient overseer{logger};
    static_cast<void>(overseer.Init());
    try
    {
        // report to EXM
        ara::exec::ExecutionClient client;
        auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
        if (!result.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
            logger.LogInfo() << "ara::exec::ExecutionClient::ReportExecutionState(1st) err."
                             << " err:" << result.Error().Value();
        }

        overseer.ReadyAndWait();
        // report to EXM again
        result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
        if (!result.HasValue())
        {
            logger.LogInfo() << "ara::exec::ExecutionClient::ReportExecutionState(2nd) err."
                             << " err:" << result.Error().Value();

            if (result.Error().Value() != static_cast<ara::core::ErrorDomain::CodeType>(ara::exec::ExecErrc::kInvalidTransition))
            {
                logger.LogError() << "TEST_RESULT=FAILED --> Execution Management has not returned kInvalidTransition via "
                                     "ara::exec::ExecutionClient::ReportExecutionState.";
            }

            // Throw Exception
            ara::core::ErrorDomain::SupportDataType data = 2;
            ara::core::ErrorCode araCoreErrCode = ara::exec::MakeErrorCode(static_cast<ara::exec::ExecErrc>(result.Error().Value()), data);
            auto& execErrorDomain = ara::exec::GetExecErrorDomain();
            // check GetExecErrorDomain result
            auto result = std::is_same<decltype(execErrorDomain), const ara::core::ErrorDomain&>::value;
            if (result)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02547 : TEST_RESULT=PASS --> ara::exec::GetExecErrorDomain returns a "
                                    "reference to the global ExecErrorDomain object.";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02547 : TEST_RESULT=FAILED --> ara::exec::GetExecErrorDomain doesn't "
                                     "return a reference to the global ExecErrorDomain object.";
            }

            execErrorDomain.ThrowAsException(araCoreErrCode);
        }

        // it should not is run due to an exception interrupt.
        logger.LogError() << "testing requirement SWS_EM_02548 : TEST_RESULT=FAILED --> Exception interrupt is not working.";
    }
    catch (ara::exec::ExecException& exceptionValue)
    {
        logger.LogInfo() << "testing requirement SWS_EM_02548 : TEST_RESULT=PASS --> Exception interrupt is working and "
                            ",ara::exec::ExecException value is thrown.";

        ara::core::ErrorCode error = exceptionValue.Error();
        logger.LogInfo() << "exception( ExecException )"
                         << " Domain:" << error.Domain().Name() << " Value:" << error.Value() << " SupportData:" << error.SupportData()
                         << " message:" << error.Message();

        if (error.Value() == static_cast<ara::core::ErrorDomain::CodeType>(ara::exec::ExecErrc::kInvalidTransition))
        {
            logger.LogInfo() << "testing requirement SWS_EM_02547 : TEST_RESULT=PASS --> error value is correct.";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02547 : TEST_RESULT=FAILED --> error value is not correct.";
        }

        if (error.SupportData() == 2)
        {
            logger.LogInfo() << "testing requirement SWS_EM_02547 : TEST_RESULT=PASS --> support data is correct.";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02547 : TEST_RESULT=FAILED --> support data is not correct.";
        }

        if (strcmp(error.Domain().Name(), "Exec") == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_02547, SWS_EM_02292 : TEST_RESULT=PASS --> domain name is correct.";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02547, SWS_EM_02292 : TEST_RESULT=FAILED --> domain name is not correct.";
        }

        auto result = std::is_same<decltype(error.Domain().Message(error.Value())), const char*>::value;
        if (result)
        {
            logger.LogInfo() << "testing requirement SWS_EM_02547 : TEST_RESULT=PASS --> message is const char*.";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02547 : TEST_RESULT=FAILED --> message is not const char*.";
        }
    }

    overseer.Done();

    // wait until we got a signal
    std::unique_lock<std::mutex> lk(mtx);
    cv.wait(lk, [] { return terminate.load(); });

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
