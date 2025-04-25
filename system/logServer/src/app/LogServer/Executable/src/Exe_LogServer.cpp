/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

//#include <libxml/parser.h>
#include <fstream>
#include <thread>
#include <atomic>
#include <csignal> /*PRQA S 5187 EOF*/
#include <exception>

#ifdef __LOG_SERVER_ORIN__
#include "LogServerFSI.h"
#endif

#include "LogServerMCU.h"
#if defined(WAVE3_3S)
#include "LogServerLCM.h"
#endif
#include "ShadowLogServer.hpp"
#include "LogManagementServer.hpp"

#include <ara/core/initialization.h> /*PRQA S 1012 EOF*/
#include <ara/exec/execution_client.h>

using namespace wave3::log; /*PRQA S 2519 EOF*/
//using namespace rb::vrte;
namespace ExecutionLimit
{
static std::atomic<bool> stopMain_LogServer{false}; /*PRQA S 1104 EOF*/

/*PRQA S 3804 EOF #RB_DEVIATION_PJ-W3_qacpp_3804*/
/*PRQA S 4038 EOF #RB_DEVIATION_PJ-W3_qacpp_4038*/
static void signalHandler_LogServer(std::int32_t signal)
{
    printf("reveive signal %d\n", signal);
    std::ignore = signal;
    stopMain_LogServer = true;
}
}  // namespace ExecutionLimit

// PRQA S 1509 #need test client, there are more than two main functions,will be distinguished while compiling.
// PRQA S 1510 #need test client, there are more than two main functions,will be distinguished while compiling.
int32_t main(void)
{
    // (void)argc;
    // (void)argv;
    try {
        std::ignore = ara::core::Initialize();

        const std::string APP_NAME{"/LogServer"};  // unique identifier
        // This function initialises COM-Runtime
        static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

        std::ignore = std::signal(SIGINT, &ExecutionLimit::signalHandler_LogServer); /*PRQA S 5022, 0228 EOF*/
        std::ignore = std::signal(SIGTERM, &ExecutionLimit::signalHandler_LogServer);

        ara::exec::ExecutionClient const exec_client;

        std::ignore = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);

        // Create cycle
        std::ignore = LogServerMCU::getInstance().start();
#ifdef __LOG_SERVER_ORIN__
        std::ignore = LogServerFSI::getInstance().start();
#endif

#if defined(WAVE3_3S)
        std::ignore = LogServerLCM::getInstance().start();
#endif
        ara::log::Logger myLogger{ara::log::CreateLogger("LGSV", "PROC_EXEC_LOG_SERVER", ara::log::LogLevel::kVerbose)};

        const ara::com::MethodCallProcessingMode& mode = ara::com::MethodCallProcessingMode::kEventSingleThread;
        //shadow server
        ara::com::InstanceIdentifier const instanceId_shadow("1");
        rb::vrte::ShadowLogServer shadowLogServer(instanceId_shadow, mode);
        if (shadowLogServer.Init() != 0) {
            myLogger.LogError() << "shadowLogServer could not be initialized";
            return -1;
        }

        if (shadowLogServer.Run() != 0) {
            myLogger.LogError() << "shadowLogServer is not running";
            return -1;
        }

        //log management server
        ara::com::InstanceIdentifier const instanceId_logM("2");
        rb::vrte::LogManagementServer logMServer(instanceId_logM, mode);
        if (logMServer.Init() != 0) {
            myLogger.LogError() << "logMServer could not be initialized";
            return -1;
        }

        if (logMServer.Run() != 0) {
            myLogger.LogError() << "logMServer is not running";
            return -1;
        }

        while (ExecutionLimit::stopMain_LogServer == false) {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }

        // exe_client.ReportExecutionState(ara::exec::ExecutionState::kTerminating);
        std::ignore = LogServerMCU::getInstance().stop();
#ifdef __LOG_SERVER_ORIN__
        LogServerFSI::getInstance().stop();
#endif

#if defined(WAVE3_3S)
        std::ignore = LogServerLCM::getInstance().stop();
#endif

        if (shadowLogServer.Shutdown() != 0) {
            myLogger.LogError() << "shadowLogServer  could not be shutdown";
            return -1;
        }
        if (logMServer.Shutdown() != 0) {
            myLogger.LogError() << "logMServer  could not be shutdown";
            return -1;
        }

        std::ignore = ara::core::Deinitialize();
    }
    catch (std::exception& e) {
        std::cout << "Log_server main exception!: " << e.what() << "\n";
        return EXIT_FAILURE;
    }

    return 0;
}
