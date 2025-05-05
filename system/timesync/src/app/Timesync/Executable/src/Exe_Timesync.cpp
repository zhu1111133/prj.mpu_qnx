#include <iostream>
#include <string>
#include <atomic>
#include <csignal> /* PRQA S 5187 #RB_DEVIATION_PJ-W3_ascm_5187 */
#include <tuple>
#include <unistd.h>
#include "version.h"
#include <thread>
#include <chrono>

#include "TimesyncHandler.hpp"
#include "ara/exec/execution_client.h"
#include "ara/core/initialization.h"
#include "ara/runtime.h"

namespace Executable
{
    static std::atomic<bool> signalShutdown(false);
    static void signalHandler_ts([[maybe_unused]]std::int32_t signal)/*qac qacpp-6.2.0:3242*/
    {
        signalShutdown.store(true);
    }
}

// PRQA S 1509 #need test client, there are more than two main functions,will be distinguished while compiling.
// PRQA S 1510 #need test client, there are more than two main functions,will be distinguished while compiling.
int32_t main(void)
{
    // Initalize ara::log
    ara::log::Logger &mLogger{ara::log::CreateLogger("TSYN", "timesync", ara::log::LogLevel::kVerbose)};

    // ra::core Initalize
    ara::core::Result<void> const rt { ara::core::Initialize() };
    if (rt.HasValue() == false)
    {
        const ara::core::ErrorCode ec { rt.Error() };
        mLogger.LogError() << "ara::core::Initialize failed. " << ec.Message();
        return EXIT_FAILURE;
    }

    // This function initialises COM-Runtime
    const std::string APP_NAME { "/timesync" };    // unique identifier
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME));


    // // Initalize ara::exec & report status
    ara::exec::ExecutionClient const exec_client;
    const auto reportRet = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (reportRet)
    {
        mLogger.LogInfo() << "Successfully reported execution state RUNNING";
    }
    else
    {
        mLogger.LogWarn() << "Could not report execution state RUNNING, Error code:"<< reportRet.Error();
    }

    mLogger.LogInfo() << "commitid_string = " << bosch::bsw::commitid_string();

    std::ignore = std::signal(SIGINT, &Executable::signalHandler_ts);
    std::ignore = std::signal(SIGTERM, &Executable::signalHandler_ts);

    // timesync function.
    com::bosch::timesync::TimesyncHandler tsHandler;
    tsHandler.startTimesync();

    while (Executable::signalShutdown.load() == false) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    mLogger.LogInfo() << "Deinitialize and program exit!";
    tsHandler.stop();
    // // release ara::com resouce
    std::ignore = ara::core::Deinitialize();

    return 0;
}

