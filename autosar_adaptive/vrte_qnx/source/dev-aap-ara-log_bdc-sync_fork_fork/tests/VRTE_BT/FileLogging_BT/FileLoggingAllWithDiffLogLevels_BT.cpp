//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2023-2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    ara::core::Initialize();
    
    bosch::vrte::log::heap::Tracer::Enable();

    // the context is configured with multiple log sinks, each sink having different log level
    // Console -> DEBUG level
    // Remote -> Info level
    // File -> Error level
    ara::log::Logger& main_ctx = ara::log::CreateLogger("CTX1", "FileLoggingAllWithDiffLogLevels_BT");

    // the below log messages should not appear on any sink
    main_ctx.LogVerbose() << "CTX1 FileLoggingAllWithDiffLogLevels_BT with Verbose level";

    // the below log messages should appear on console sink only
    main_ctx.LogDebug() << "CTX1 FileLoggingAllWithDiffLogLevels_BT with Debug level";

    // the below log messages should appear on console and remote sinks
    main_ctx.LogInfo() << "CTX1 FileLoggingAllWithDiffLogLevels_BT with Info level";
    main_ctx.LogWarn() << "CTX1 FileLoggingAllWithDiffLogLevels_BT with Warn level";

    // the below log messages should appear on all three log sinks
    main_ctx.LogError() << "CTX1 FileLoggingAllWithDiffLogLevels_BT with Error level";
    main_ctx.LogFatal() << "CTX1 FileLoggingAllWithDiffLogLevels_BT with Fatal level";

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();

    return 0;
}
