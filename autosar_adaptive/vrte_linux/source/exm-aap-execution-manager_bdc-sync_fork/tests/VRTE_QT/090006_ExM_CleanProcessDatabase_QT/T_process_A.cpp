// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      T_process_A.cpp
/// @brief     process_A implementation
/// @copyright DENSO Corporation 2023
/// @author    Iulian Roman
//=============================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/core/string.h>
#include <ara/log/logger.h>
#include <csignal>
#include <exm/ucm/ipc/exm_client.h>
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

void MoveFile(const char* from_file_path, const char* to_file_path)
{
    chmod("/opt/vrte/tests/VRTE_QT/090006_ExM_CleanProcessDatabase_QT/daemons/exm/etc/ecu-cfg/ar-21-11", static_cast<mode_t>(511));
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

    MoveFile("/opt/vrte/tests/VRTE_QT/090006_ExM_CleanProcessDatabase_QT/daemons/exm/etc/ecu-cfg/ar-21-11/new/exm__SWCL_ExM_QT_flatcfg.bin", "/opt/vrte/tests/VRTE_QT/090006_ExM_CleanProcessDatabase_QT/daemons/exm/etc/ecu-cfg/ar-21-11/exm__SWCL_ExM_QT_flatcfg.bin");

    sleep(5);
    std::string swc = "ucm-swc";
    bosch::vrte::exm::ucm::ipc::EXM_Client ucm_client(42);

    bosch::vrte::exm::ucm::ipc::EXM_Message::Result res;
    bosch::vrte::exm::ucm::ipc::EXM_Message::Action act = bosch::vrte::exm::ucm::ipc::EXM_Message::Action::kInstall;
    logger.LogInfo() << "Request swc[" << swc << "], act["
                     << bosch::vrte::exm::ucm::ipc::EXM_Message::action_cstr(act) << "]";

    ucm_client.request(act, swc);

    swc.clear();
    act = bosch::vrte::exm::ucm::ipc::EXM_Message::Action::kFailure;
    ucm_client.response(act, res, swc);

    if (res == bosch::vrte::exm::ucm::ipc::EXM_Message::Result::kSuccess || res == bosch::vrte::exm::ucm::ipc::EXM_Message::Result::kFailure)
    {
        logger.LogInfo() << "testing requirements SWS_EM_EXT_100004 : TEST_RESULT=PASS --> process_A has received the value \"" << bosch::vrte::exm::ucm::ipc::EXM_Message::result_cstr(res) << "\" from EXM";
    }
    else
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100004 : TEST_RESULT=FAILED --> process_A didn't received a value from EXM";
    }
    logger.LogInfo() << "Response swc[" << swc << "], act["
                     << bosch::vrte::exm::ucm::ipc::EXM_Message::action_cstr(act) << "], res["
                     << bosch::vrte::exm::ucm::ipc::EXM_Message::result_cstr(res) << "]";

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

    (void)argc;
    return 0;
}