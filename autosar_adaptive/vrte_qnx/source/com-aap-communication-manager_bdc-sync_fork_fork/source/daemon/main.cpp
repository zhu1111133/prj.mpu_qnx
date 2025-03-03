//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "AraOnPipcDaemon.hpp"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#ifdef ENABLE_HEAP_MEASUREMENT
#    include "tracer.hpp"
#endif
#include "iam/DummyIam.hpp"
#include "iam/IamImpl.hpp"
#include "utils/Logger.hpp"

#include <csignal>

namespace
{
// clang-format off
/* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This is a semaphore and should not be marked as const", true) */
// clang-format on
static pipc::utils::Semaphore stopSignalDaemon{0, false};

/* RULECHECKER_comment(0, 100, check_definition_duplicate, "False Positive", true_no_defect) */

/**
 * @brief Handler for termination signals.
 *
 * Stops and shuts down the daemon gracefully.
 */
void sig_handlerDaemon(int)
{
    stopSignalDaemon.post();
}
} // namespace
/**
 * @brief Main function of the daemon.
 */
int main(int argc, char* argv[])
{
    int ret{0};
    try
    {
        // clang-format off
        /* RULECHECKER_comment(3, 1, check_cast_integer_to_pointer, "This is the definition provided by the OS and casts integer to pointer.", true) */
        /* RULECHECKER_comment(2, 1, check_c_style_cast, "This is the definition provided by the OS and does a C-style cast.", true) */
        // clang-format on
        if (signal(SIGINT, sig_handlerDaemon) == SIG_ERR)
        {
            std::cerr << "SIGINT set error: " << std::endl;
            return 1;
        }
        // clang-format off
        /* RULECHECKER_comment(3, 1, check_cast_integer_to_pointer, "This is the definition provided by the OS and casts integer to pointer.", true) */
        /* RULECHECKER_comment(2, 1, check_c_style_cast, "This is the definition provided by the OS and does a C-style cast.", true) */
        // clang-format on
        if (signal(SIGTERM, sig_handlerDaemon) == SIG_ERR)
        {
            std::cerr << "SIGTERM set error: " << std::endl;
            return 1;
        }

        ara::core::Result<void> initResult{ara::core::Initialize()};
        if (!initResult.HasValue())
        {
            ara::core::ErrorCode errorCode{initResult.Error()};
            std::cout << "ara::core::Initialize error: " << errorCode.Message() << "[" << errorCode.SupportData()
                      << std::endl;
            return 1;
        }

        auto logger = com::utils::Logger::GetInstance(ara::core::StringView("COM"),
                                                      ara::core::StringView("Ara Pipc Daemon"));

        std::shared_ptr<com::iam::Iam> iamChecker{nullptr};

        // clang-format off
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here by using the indexing operator, which is compliant.
        if (argc >= 2 && (strcmp(argv[1], "--use-iam") == 0))
        // clang-format on
        {
            iamChecker = std::make_shared<com::iam::IamImpl>();
        }
        else
        {
            iamChecker = std::make_shared<com::iam::DummyIam>();
        }

        std::unique_ptr<com::daemon::AraOnPipcDaemon> araOnPipcDaemon = std::make_unique<com::daemon::AraOnPipcDaemon>(
            iamChecker);

        araOnPipcDaemon->start();

        ara::exec::ExecutionClient client;
        auto rv{client.ReportExecutionState(ara::exec::ExecutionState::kRunning)};
        if (!rv.HasValue())
        {
            logger.LogWarn() << "Couldn't report state kRunning to EXM!";
        }
        else
        {
            logger.LogDebug() << "Reported state kRunning to EXM.";
        }

#ifdef ENABLE_HEAP_MEASUREMENT
        com::heap::Tracer::Enable();
#endif
        stopSignalDaemon.wait();
        araOnPipcDaemon->stop();
#ifdef ENABLE_HEAP_MEASUREMENT
        com::heap::Tracer::Disable();
#endif
        ara::core::Result<void> deinitResult{ara::core::Deinitialize()};
        if (!deinitResult.HasValue())
        {
            ara::core::ErrorCode errorCode{deinitResult.Error()};
            logger.LogError() << "ara::core::Deinitialize error: " << errorCode.Message() << "["
                              << errorCode.SupportData();
            return 1;
        }

#ifdef ENABLE_HEAP_MEASUREMENT
        size_t maxUseMemorySize{com::heap::Tracer::GetMaxUsedMemory()};
        // if "maxUseMemorySize" is 0, then the heap tracer is not preloaded
        if (maxUseMemorySize)
        {
            logger.LogWarn() << "Pipc Daemon (HeapTracer): maximum allocated memory: " << maxUseMemorySize;
        }
#endif
    }

    catch (...)
    {
        std::cerr << "Daemon main function caught an exception." << std::endl;
        ret = 1;
    }

    return ret;
}
