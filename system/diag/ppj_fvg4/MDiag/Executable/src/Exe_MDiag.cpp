/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */
/* PRQA S 4038 EOF #RB_DEVIATION_PJ-W3_qac_4038*/
#include <thread>
#include <csignal>  /* PRQA S 5187 #RB_DEVIATION_PJ-W3_ascm_5187 */
#include <atomic>

#include "ara/runtime.h"
#include "ara/exec/execution_client.h"
#include "ara/core/initialization.h"

#include "DiagIncHandler.h"
#include "rbDiag.h"
#include "secDiag.h"
#include "custDiag.h"
#include "DiagVMStateClient.h"
#include "DiagLog.h"

namespace Diag {
namespace MDiag {
namespace Executable
{
    static volatile std::atomic<bool> stopMDiagMain{false};
    static void stop()
    {
        Diag::MDiag::DiagServer::getInstance()->stop();
        Diag::MDiag::custDiag::getInstance()->stop();
        Diag::MDiag::secDiag::getInstance().stop();
        Diag::MDiag::DiagIncHandler::getInstance().stop();
    }
    static void mDiagSignalHandler(std::int32_t signal)
    {
        std::ignore = signal;
        stop();
        Diag::MDiag::Executable::stopMDiagMain = true;
    }
} // namespace Executable
} // namespace MDiag
} // namespace Diag

int main() /*PRQA S 1509 #RB_DEVIATION_PJ-W3_rcma_1509*/ /*PRQA S 1510 #RB_DEVIATION_PJ-W3_rcma_1510*/ //PRQA S 2427 #RB_DEVIATION_PJ-W3_qacpp_2427
{
    const std::string APP_NAME{"/MDiag"}; // unique identifier

    DiagLogger& logger = DiagLogger::createDiagLogger("MDIA", "Exe_MDiag", ara::log::LogLevel::kVerbose);
    logger.setLimitLevel(DiagLogLevel::DIAG_LOG_LEVEL_VERBOSE);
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

    DIAG_LOG_I<<"Start MDiag Process";

    auto signal_ret = std::signal(SIGINT, &Diag::MDiag::Executable::mDiagSignalHandler);
    if (signal_ret == SIG_ERR) /*PRQA S 3080 #RB_DEVIATION_PJ-W3_qacpp_3080*/ /*PRQA S 3048 #RB_DEVIATION_PJ-W3_qacpp_3048*/
    {
        DIAG_LOG_E << "could not register handler for SIGINT";
    }
    signal_ret = std::signal(SIGTERM, &Diag::MDiag::Executable::mDiagSignalHandler);
    if (signal_ret == SIG_ERR) /*PRQA S 3080 #RB_DEVIATION_PJ-W3_qacpp_3080*/ /*PRQA S 3048 #RB_DEVIATION_PJ-W3_qacpp_3048*/
    {
        DIAG_LOG_E << "could not register handler for SIGTERM";
    }

    // Initialize the components
    try
    {
        Diag::DiagVMStateClient::getInstance("MDIA"); /*PRQA S 3803 #RB_DEVIATION_PJ-W3_qacpp_3803*/ // since other component depends on rbCommon, initialize first
        Diag::MDiag::DiagIncHandler::getInstance();      /*PRQA S 3803 #RB_DEVIATION_PJ-W3_qacpp_3803*/
        Diag::MDiag::secDiag::getInstance();   /*PRQA S 3803 #RB_DEVIATION_PJ-W3_qacpp_3803*/
        Diag::MDiag::DiagServer::createInstance();  /*PRQA S 3803 #RB_DEVIATION_PJ-W3_qacpp_3803*/
        Diag::MDiag::custDiag::createInstance();  /*PRQA S 3803 #RB_DEVIATION_PJ-W3_qacpp_3803*/
        Diag::DiagVMStateClient::getInstance("MDIA").registVMClient("Exe_MDiag", 1);
        // Report running state of the executable as running
        Diag::MDiag::DiagServer::getInstance()->start();
        Diag::MDiag::custDiag::getInstance()->start();
    }
    catch(const ara::com::ComErrorDomain::Exception& ex)
    {
        DIAG_LOG_E << "Failed to create instance" << ex.what();
    }

    const auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (ret)
    {
        DIAG_LOG_I << "[EXM] Successfully reported execution state RUNNING";
    }
    else
    {
        DIAG_LOG_E << "[EXM] Could not report execution state RUNNING";
        DIAG_LOG_I << "Error code:"<< ret.Error();
    }
    
    DIAG_LOG_I << "MDiag Process started successfully";
    // Wait for someone to stop the executable via a SIGINT (ctrl+C)

    while (Diag::MDiag::Executable::stopMDiagMain == false)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    DIAG_LOG_I << "Main: Stopped!";

    // Shutdown the components

    DIAG_LOG_I << "Main: Return";
    const auto deinit_ret = ara::core::Deinitialize();
    if (deinit_ret.HasValue() == false)
    {
        const ara::core::ErrorCode error = deinit_ret.Error();
        DIAG_LOG_E << "Deinitialize failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
    return 0;
}
