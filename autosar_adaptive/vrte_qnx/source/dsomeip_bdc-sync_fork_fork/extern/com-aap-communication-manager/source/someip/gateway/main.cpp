//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Gateway.hpp"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "iam/DummyIam.hpp"
#include "iam/IamImpl.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"

#include <csignal>

namespace
{
using Logger = com::someip::Logger;

// clang-format off
/* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This is a semaphore and should NOT be marked as const", true) */
// clang-format on
static pipc::utils::Semaphore stopSignalGateway{0, false};

/* RULECHECKER_comment(0, 200, check_definition_duplicate, "False Positive", true_no_defect) */

/**
 * @brief Handler for termination signals.
 *
 * Stops and shuts down the gateway gracefully.
 */
void sig_handlerGateway(int)
{
    stopSignalGateway.post();
}
} // namespace

/**
 * @brief Main function of the gateway.
 */

// rational for the RULECHECKER comment below (coverity, A15-5-3): no exceptions will occur because each operation is
// being monitored for its return value, thus error is reported if this is the case and the main method is left with the
// corresponding return code.

// clang-format off
// coverity[autosar_cpp14_a15_5_3_violation] No exceptions will occur, meaning that terminate will not be called.
int main(int argc, char** argv)
// clang-format on
{
    int ret{0};
    // clang-format off
    /* RULECHECKER_comment(3, 1, check_cast_integer_to_pointer, "This is the definition provided by the OS and casts integer to pointer.", true) */
    /* RULECHECKER_comment(2, 1, check_c_style_cast, "This is the definition provided by the OS and does a C-style cast.", true) */
    // clang-format on
    if (signal(SIGINT, sig_handlerGateway) == SIG_ERR)
    {
        std::cerr << "SIGINT error: " << std::endl;
        return 1;
    }
    // clang-format off
    /* RULECHECKER_comment(3, 1, check_cast_integer_to_pointer, "This is the definition provided by the OS and casts integer to pointer.", true) */
    /* RULECHECKER_comment(2, 1, check_c_style_cast, "This is the definition provided by the OS and does a C-style cast.", true) */
    // clang-format on
    if (signal(SIGTERM, sig_handlerGateway) == SIG_ERR)
    {
        std::cerr << "SIGTERM error: " << std::endl;
        return 1;
    }

    ara::core::Result<void> initResult{ara::core::Initialize()};
    if (!initResult.HasValue())
    {
        ara::core::ErrorCode errorCode{initResult.Error()};
        std::cerr << "ara::core::Initialize error: " << errorCode.Message() << "[" << errorCode.SupportData() << "]"
                  << std::endl;
        return 1;
    }

    ::pipc::sd::Runtime::GetInstance("/COMSIPGATEWAY");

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

    try
    {
        std::unique_ptr<pipc::sd::App<com::someip::Gateway>> someIpGateway
            = std::make_unique<pipc::sd::App<com::someip::Gateway>>(iamChecker);

        someIpGateway->start();

        Logger::GetInstance().LogDebug() << "someip gateway is initialized.";

        ara::exec::ExecutionClient client;
        auto rv{client.ReportExecutionState(ara::exec::ExecutionState::kRunning)};
        if (!rv.HasValue())
        {
            Logger::GetInstance().LogWarn() << "Couldn't report state kRunning to EXM!";
        }
        else
        {
            Logger::GetInstance().LogDebug() << "Reported state kRunning to EXM.";
        }

        stopSignalGateway.wait();
        someIpGateway->stop();
    }
    catch (const std::exception& ex)
    {
        Logger::GetInstance().LogFatal() << "someip gateway failed due to exception: " << ex.what();
        ret = 1;
    }

    ara::core::Result<void> deinitResult{ara::core::Deinitialize()};
    if (!deinitResult.HasValue())
    {
        ara::core::ErrorCode errorCode{deinitResult.Error()};
        std::cerr << "ara::core::Deinitialize error: " << errorCode.Message() << "[" << errorCode.SupportData() << "]"
                  << std::endl;
        return 1;
    }

    return ret;
}
