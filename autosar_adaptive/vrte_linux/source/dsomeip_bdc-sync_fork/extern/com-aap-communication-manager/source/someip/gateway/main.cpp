/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "Gateway.hpp"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "ara/runtime.h"
#include "pipc/sd/App.hpp"

#include <csignal>

using Logger = com::someip::Logger;

static pipc::utils::Optional<pipc::sd::App<com::someip::Gateway>> someIpGateway;
static pipc::utils::Semaphore stopSignal{0, false};

/* RULECHECKER_comment(0, 100, check_definition_duplicate, "False Positive", true_no_defect) */

/**
 * @brief Handler for termination signals.
 *
 * Stops and shuts down the gateway gracefully.
 */
void sig_handler(int)
{
    stopSignal.post();
}

/**
 * @brief Main function of the gateway.
 */
int main()
{
    signal(SIGINT, sig_handler);
    signal(SIGTERM, sig_handler);

    // temporary for dsomeip
    char* app_name = getenv("APPLICATION_NAME");
    if (app_name == nullptr)
    {
        setenv("APPLICATION_NAME", "COMSIPGATEWAY", 1);
    }

    ara::core::Result<void> initResult = ara::core::Initialize();
    if (!initResult.HasValue())
    {
        ara::core::ErrorCode errorCode = initResult.Error();
        std::cerr << "ara::core::Initialize error: " << errorCode.Message() << "[" << errorCode.SupportData()
                  << std::endl;
        return 1;
    }

    ara::Runtime::GetInstance("/COMSIPGATEWAY");

    {
        someIpGateway.emplace();
        someIpGateway->start();

        Logger::GetInstance().LogDebug() << "someip gateway is initialized.";

        ara::exec::ExecutionClient client;
        auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
        if (!rv.HasValue())
        {
            Logger::GetInstance().LogWarn() << "Couldn't report state kRunning to EXM!";
        }
        else
        {
            Logger::GetInstance().LogDebug() << "Reported state kRunning to EXM.";
        }

        stopSignal.wait();
        someIpGateway->stop();
        someIpGateway.reset();
    }

    ara::core::Result<void> deinitResult = ara::core::Deinitialize();
    if (!deinitResult.HasValue())
    {
        ara::core::ErrorCode errorCode = deinitResult.Error();
        std::cerr << "ara::core::Deinitialize error: " << errorCode.Message() << "[" << errorCode.SupportData()
                  << std::endl;
        return 1;
    }

    return 0;
}
