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
/// @author    Hitoki Seki
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include <spawn.h>
#include "test_support.hpp"
#include <secpol/secpol.h>
#include "utils/StdReturnType.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

template <typename F>
static exm::StdReturnType RobustCall(const uint32_t max_trials, F func)
{
    auto result = exm::StdReturnType::GENERAL_ERROR;
    uint32_t trials = 0U;

    while (trials < max_trials)
    {
        result = func();
        if (exm::StdReturnType::INVALID_STATE != result)
        {
            break;
        }

        trials++;
    }

    return result;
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

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // check security policy type name
    secpol_file_t* secpolFileHandler = secpol_open("/opt/vrte/exm-aap-execution-manager/lib/qnx_security_policy/secpol/secpol.bin", 0);
    if (nullptr != secpolFileHandler)
    {
        uint32_t type_id = secpol_type_id();
        const char* secpolTypeName = secpol_get_type_name(secpolFileHandler, type_id);
        if (strcmp("default", secpolTypeName) == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_184464 : TEST_RESULT=PASS --> security policy type is default ";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_184464 : TEST_RESULT=FAILED --> security policy type is not default typename:"
                    << secpolTypeName;
        }

        secpol_close(secpolFileHandler);
    }
    else
    {
        logger.LogError() << "TEST_RESULT=FAILED --> secpol_open() failed";
    }

    // If posix_spawn() fails because of a "bad file descriptor" (EBADF), we retry to
    // call it multiple times (with a sleep in between). This may happen if an operation is made on a file
    // descriptor that is not under the control of the exm, e.g. from another
    // library.
    // This approach is recommended by QNX, see also:
    // http://www.qnx.com/developers/docs/7.0.0/#com.qnx.doc.neutrino.lib_ref/topic/p/posix_spawn.html

    posix_spawnattr_t spawn_attributes;
    int spawn_result = posix_spawnattr_init(&spawn_attributes);
    pid_t childpid;
    char exe_path[128] = {};
    strcpy(exe_path, "/opt/vrte/tests/VRTE_BT/090030_EXM_QNX_security_policy_QT/apps/dummy_app/bin/dummy_app_090030");
    if (spawn_result == 0)
    {

        constexpr uint32_t TRIALS = 20U;
        if (exm::StdReturnType::OK == RobustCall(TRIALS, [&] {
                /* RULECHECKER_comment(1, 1, check_pointer_qualifier_cast_const, "Remove const for standard library
                 * with char type arguments.", true); */
                auto spawn_rv = posix_spawn(&childpid, exe_path, NULL, &spawn_attributes, nullptr, nullptr);
                if (0 != spawn_rv)
                {
                    if (errno == EBADF)
                    {
                        // Give whatever it was that was causing the conflict some time to resolve itself
                        usleep(500U);

                        return exm::StdReturnType::INVALID_STATE;
                    }
                    return exm::StdReturnType::GENERAL_ERROR;
                }
                return exm::StdReturnType::OK;
            }))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_184464 : TEST_RESULT=PASS --> process spawn success path:" << exe_path;

            sleep(2);

            // killing spawned Process_A's child process
            kill(childpid, SIGKILL);
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_184464 : TEST_RESULT=FAILED --> process spawn failed result:" << spawn_result
                    << "path:" << exe_path;
        }
    }
    else
    {
        logger.LogError() << "TEST_RESULT=FAILED --> posix_spawnattr_init() failed";
    }

    // waiting until EXM request termination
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
