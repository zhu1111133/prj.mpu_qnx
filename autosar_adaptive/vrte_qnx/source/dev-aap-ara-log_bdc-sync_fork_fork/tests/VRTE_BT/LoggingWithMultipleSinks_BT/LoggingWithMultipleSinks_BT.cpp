//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2022-2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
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

    // With respect to flatcfg, context1 default log level should be kInfo on console and kError on remote
    ara::log::Logger& main_ctx1 = ara::log::CreateLogger("CTX1", "LoggingWithMultipleSinks_BT CTX1");

    // the below logs should not appear on any sink
    main_ctx1.LogVerbose() << "Ctx1 Logging with Verbose level";
    main_ctx1.LogDebug() << "Ctx1 Logging with Debug level";

    // the below logs should appear only on console
    main_ctx1.LogInfo() << "Ctx1 Logging with Info level";
    main_ctx1.LogWarn() << "Ctx1 Logging with Warn level";

    // the below logs should appear on console & remote
    main_ctx1.LogError() << "Ctx1 Logging with Error level";
    main_ctx1.LogFatal() << "Ctx1 Logging with Fatal level";

    // With respect to flatcfg, context2 default log level should be kError on console and kInfo on remote
    ara::log::Logger& main_ctx2 = ara::log::CreateLogger("CTX2", "LoggingWithMultipleSinks_BT CTX2");

    // the below logs should not appear on any sink
    main_ctx2.LogVerbose() << "Ctx2 Logging with Verbose level";
    main_ctx2.LogDebug() << "Ctx2 Logging with Debug level";

    // the below logs should appear only on remote
    main_ctx2.LogInfo() << "Ctx2 Logging with Info level";
    main_ctx2.LogWarn() << "Ctx2 Logging with Warn level";

    // the below logs should appear on console & remote
    main_ctx2.LogError() << "Ctx2 Logging with Error level";
    main_ctx2.LogFatal() << "Ctx2 Logging with Fatal level";

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
    return 0;
}
