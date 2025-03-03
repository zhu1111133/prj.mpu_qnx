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
/// @author    Iulian Roman
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/core/string.h>
#include <ara/log/logger.h>
#include <csignal>
#include "ucm/ipc/ipc_client.h"
#include "ucm/ipc/message.h"
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

void MoveFile(const char* from_file_path, const char* to_file_path)
{
    chmod("/opt/vrte/tests/VRTE_BT/090006_ExM_CleanProcessDatabase_QT/daemons/exm/etc/ecu-cfg/ar-21-11", static_cast<mode_t>(511));
    remove(to_file_path);
    std::ifstream ifs(from_file_path, std::ios::in | std::ios::binary);
    std::ofstream ofs(to_file_path, std::ios::out | std::ios::binary);

    ofs << ifs.rdbuf();
    ofs.close();
    chmod(to_file_path, static_cast<mode_t>(511));
    remove(from_file_path);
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
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_A");

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }
    sleep(3);

    MoveFile(
            "/opt/vrte/tests/VRTE_BT/090006_ExM_CleanProcessDatabase_QT/daemons/exm/etc/ecu-cfg/ar-21-11/new/"
            "exm__SWCL_ExM_QT_flatcfg.bin",
            "/opt/vrte/tests/VRTE_BT/090006_ExM_CleanProcessDatabase_QT/daemons/exm/etc/ecu-cfg/ar-21-11/exm__SWCL_ExM_QT_flatcfg.bin");

    sleep(5);
    {
        bosch::vrte::ucm::ipc::lib::fun::string swc = "ucm-swc";

        const bosch::vrte::ucm::ipc::lib::fun::string socketName = "UCMS_IPC_EXM_SOCKET";
        bosch::vrte::ucm::ipc::IPC_Client ucm_client(socketName);

        bosch::vrte::ucm::ipc::Message::Result res;
        bosch::vrte::ucm::ipc::Message::Action act = bosch::vrte::ucm::ipc::Message::Action::kInstall;
        bosch::vrte::ucm::ipc::Message::UpdateContext updateCtx = bosch::vrte::ucm::ipc::Message::UpdateContext::kActivate;
        logger.LogInfo() << "Request swc[" << swc << "], act[" << bosch::vrte::ucm::ipc::Message::action_cstr(act) << "]";

        ucm_client.request(act, updateCtx, swc);

        swc.clear();
        act = bosch::vrte::ucm::ipc::Message::Action::kFailure;
        ucm_client.response(act, updateCtx, res, swc);

        if (res == bosch::vrte::ucm::ipc::Message::Result::kSuccess || res == bosch::vrte::ucm::ipc::Message::Result::kFailure)
        {
            logger.LogInfo() << "testing requirements SWS_EM_EXT_100004 : TEST_RESULT=PASS --> process_A has received the value \""
                             << bosch::vrte::ucm::ipc::Message::result_cstr(res) << "\" from EXM";
        }
        else
        {
            logger.LogError()
                    << "testing requirements SWS_EM_EXT_100004 : TEST_RESULT=FAILED --> process_A didn't received a value from EXM";
        }
        logger.LogInfo() << "Response swc[" << swc << "], act[" << bosch::vrte::ucm::ipc::Message::action_cstr(act) << "], res["
                         << bosch::vrte::ucm::ipc::Message::result_cstr(res) << "]";

        // waiting until EXM request termination
        while (gSignalStatus != SIGTERM)
        {
            sleep(1);
        }

        logger.LogInfo() << "SIGTERM sent. About to terminate...";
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
