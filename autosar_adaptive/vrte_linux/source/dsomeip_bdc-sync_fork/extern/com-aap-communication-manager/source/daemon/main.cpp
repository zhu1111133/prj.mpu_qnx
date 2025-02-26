#include "AraOnPipcDaemon.hpp"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "utils/Logger.hpp"

#include <signal.h>

static com::daemon::AraOnPipcDaemon araOnPipcDaemon;
static pipc::utils::Semaphore stopSignal{0, false};

/* RULECHECKER_comment(0, 100, check_definition_duplicate, "False Positive", true_no_defect) */

/**
 * @brief Handler for termination signals.
 *
 * Stops and shuts down the daemon gracefully.
 */
void sig_handler(int)
{
    stopSignal.post();
}

/**
 * @brief Main function of the daemon.
 */
int main()
{
    signal(SIGINT, sig_handler);
    signal(SIGTERM, sig_handler);

    ara::core::Result<void> initResult = ara::core::Initialize();
    if (!initResult.HasValue())
    {
        ara::core::ErrorCode errorCode = initResult.Error();
        std::cout << "ara::core::Initialize error: " << errorCode.Message() << "[" << errorCode.SupportData()
                  << std::endl;
        return 1;
    }

    auto logger = com::utils::Logger::GetInstance("COM", "Ara Pipc Daemon");

    ara::exec::ExecutionClient client;
    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!rv.HasValue())
    {
        logger.LogWarn() << "Couldn't report state kRunning to EXM!";
    }
    else
    {
        logger.LogDebug() << "Reported state kRunning to EXM.";
    }

    araOnPipcDaemon.start();
    stopSignal.wait();
    araOnPipcDaemon.stop();

    ara::core::Result<void> deinitResult = ara::core::Deinitialize();
    if (!deinitResult.HasValue())
    {
        ara::core::ErrorCode errorCode = deinitResult.Error();
        logger.LogError() << "ara::core::Deinitialize error: " << errorCode.Message() << "[" << errorCode.SupportData();
        return 1;
    }

    return 0;
}
