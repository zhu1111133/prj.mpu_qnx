/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */
/* PRQA S 4038 EOF #RB_DEVIATION_PJ-W3_qac_4038*/
#include <atomic>
#include <csignal> /* PRQA S 5187 #RB_DEVIATION_PJ-W3_ascm_5187 */
#include <thread>

#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "ara/runtime.h"

#include "DiagLog.h"
#include "DiagPowerStateClient.h"
#include "DiagVMStateClient.h"
#include "ara/phm/supervised_entities/evm_main.h"
#include "ara/phm/supervised_entity.h"
#include "eventHandler.h"
#include "eventHandlerforAsw.h"
#include "evmDispacther.h"
//#include "faultLightHandler.h"
#include "fidHandler.h"
//#include "remoteDtcReport.h"
#include "shadowModeHandler.h"
#include "eventConfig.h"

namespace Diag {
namespace EvM {
using myLoopCheckpoints = ara::phm::supervised_entities::evm_main::Checkpoints;
static ara::core::StringView inst_path("Exe_EvM/Exe_EvM_RootSwComponent/EvMPhm/RP_EvM_PhmInterface");
static ara::core::InstanceSpecifier evm_inst = ara::core::InstanceSpecifier::Create(inst_path).Value();
static ara::phm::SupervisedEntity<myLoopCheckpoints> evm_main(evm_inst);
} // end of namespace EvM
} // end of namespace Diag
using Diag::EvM::evm_main;

namespace Diag {
namespace EvM {
namespace Executable {
static std::atomic<bool> stopEvmMain{false};

static void stop()
{
    Diag::EvM::evmDispacther::getInstance().stop();
    Diag::EvM::eventHandler::getInstance().stop();
    Diag::EvM::fidHandler::getInstance().stop();
    Diag::EvM::eventHandlerforAsw::getInstance().stop();
    Diag::EvM::shadowModeHandler::getInstance().stop();
    Diag::EvM::TimerTaskThread::getInstance().stop();
    diag::rbcommon::proxy::DiagPowerStateClient::getInstance().unsubscribePowerStateService();
// #if defined(_WAVE33_P_)
//     Diag::EvM::faultLightHandler::getInstance().stop();
// #endif
}

static void evmSignalHandler(std::int32_t signal)
{
    std::ignore = signal;
    stop();
    Diag::EvM::Executable::stopEvmMain = true;
}
} // namespace Executable
} // end of namespace EvM
} // end of namespace Diag

int main(int argc, char* argv[]) /*PRQA S 1509 #RB_DEVIATION_PJ-W3_rcma_1509*/ /*PRQA S 1510 #RB_DEVIATION_PJ-W3_rcma_1510*/ // PRQA S 2427 #RB_DEVIATION_PJ-W3_qacpp_2427
{
    const std::string APP_NAME{"/EvM"}; // unique identifier

    ara::log::LogLevel logLevel = ara::log::LogLevel::kVerbose;
    if (argv == nullptr)
    {
        logLevel = ara::log::LogLevel::kWarn;
    }
    else
    {
        if (2 == argc)
        {
            if (0 == strncmp(DiagLogger::VERBOSE, argv[1], strlen(DiagLogger::VERBOSE)))
            {
                logLevel = ara::log::LogLevel::kVerbose;
            }
            else if (0 == strncmp(DiagLogger::DEBUG, argv[1], strlen(DiagLogger::DEBUG)))
            {
                logLevel = ara::log::LogLevel::kDebug;
            }
            else if (0 == strncmp(DiagLogger::INFO, argv[1], strlen(DiagLogger::INFO)))
            {
                logLevel = ara::log::LogLevel::kInfo;
            }
            else if (0 == strncmp(DiagLogger::WARNING, argv[1], strlen(DiagLogger::WARNING)))
            {
                logLevel = ara::log::LogLevel::kWarn;
            }
            else if (0 == strncmp(DiagLogger::ERROR, argv[1], strlen(DiagLogger::ERROR)))
            {
                logLevel = ara::log::LogLevel::kError;
            }
            else
            {
                logLevel = ara::log::LogLevel::kWarn;
            }
        }
    }

    std::ignore = DiagLogger::createDiagLogger("EvM", "Exe_EvM", logLevel);

    // Initalize adaptive AUTOSAR middleware components
    const ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        const ara::core::ErrorCode ec{rt.Error()};
        DIAG_LOG_E << "ara::core could not be initialized. Error: " << ec.Message() << "[" << ec.SupportData() << "]";
        return EXIT_FAILURE;
    }

    const ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME)); // This function initialises COM-Runtime

    DIAG_LOG_I << "main: Create instance";
    evm_main.ReportCheckpoint(ara::phm::supervised_entities::evm_main::Checkpoints::main_start);
    DIAG_LOG_I << "ReportCheckpoint state main_start";

    std::ignore = std::signal(SIGINT, &Diag::EvM::Executable::evmSignalHandler);
    std::ignore = std::signal(SIGTERM, &Diag::EvM::Executable::evmSignalHandler);

    try
    {
        std::ignore = Diag::DiagVMStateClient::getInstance("EvM");
        std::ignore = diag::rbcommon::proxy::DiagPowerStateClient::getInstance();
        std::ignore = Diag::EvM::evmDispacther::getInstance();
        Diag::EvM::evmDebounce::createInstance(Diag::EvM::evtDebounceMap);
        Diag::EvM::eventHandler::createInstance(Diag::EvM::evtSoc2McuMap);
        std::ignore = Diag::EvM::fidHandler::getInstance();
        Diag::EvM::eventHandlerforAsw::createInstance(Diag::EvM::evtAsw2McuMap);
        std::ignore = Diag::EvM::shadowModeHandler::getInstance();
        Diag::DiagVMStateClient::getInstance("EvM").registVMClient("Exe_EvM", 1);
// #if defined(_WAVE33_P_)
//     std::ignore = Diag::EvM::remoteDtcReport::getInstance();
//     std::ignore = Diag::EvM::faultLightHandler::getInstance();
// #endif
    }
    catch(const ara::com::ComErrorDomain::Exception& ex)
    {
        DIAG_LOG_E << "Failed to create instance" << ex.what();
    }

    // Report running state of the executable as running
    const auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (ret)
    {
        DIAG_LOG_I << "[EXM] Successfully reported execution state RUNNING";
    }
    else
    {
        DIAG_LOG_E << "[EXM] Could not report execution state RUNNING";
        DIAG_LOG_D << "Error:" << ret.Error();
    }

    Diag::EvM::TimerTaskThread::getInstance().start();
    DIAG_LOG_I << "ReportCheckpoint state main_end";
    evm_main.ReportCheckpoint(ara::phm::supervised_entities::evm_main::Checkpoints::main_end);
// #if defined(_WAVE33_P_)
//     Diag::EvM::faultLightHandler::getInstance().start();
// #endif

    while (Diag::EvM::Executable::stopEvmMain == false)
    {
        evm_main.ReportCheckpoint(ara::phm::supervised_entities::evm_main::Checkpoints::alive_checkpoint);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    DIAG_LOG_W << "Main: Stopped!";
    Diag::EvM::TimerTaskThread::getInstance().join();
// #if defined(_WAVE33_P_)
//     Diag::EvM::faultLightHandler::getInstance().join();
// #endif

    DIAG_LOG_W << "Main: Return";
    std::ignore = ara::core::Deinitialize();
    return 0;
}
