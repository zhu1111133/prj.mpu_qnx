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

    // Context1 logs should log to both console and remote
    ara::log::Logger& main_ctx1 = ara::log::CreateLogger("CTX1", "LoggingWithoutDltContext_BT in Console Mode");

    // the below logs should not appear
    main_ctx1.LogVerbose() << "Ctx1 LoggingWithoutDltContext with Verbose level";
    main_ctx1.LogDebug() << "Ctx1 LoggingWithoutDltContext with Debug level";

    // the below logs should appear on console only
    main_ctx1.LogInfo() << "Ctx1 LoggingWithoutDltContext with Info level";
    main_ctx1.LogWarn() << "Ctx1 LoggingWithoutDltContext with Warn level";

    // the below logs should appear on both console and remote
    main_ctx1.LogError() << "Ctx1 LoggingWithoutDltContext with Error level";
    main_ctx1.LogFatal() << "Ctx1 LoggingWithoutDltContext with Fatal level";

    // NOTE: When main_ctx1 is created an empty context_id will be added since DltContext element is not defined
    // When main_ctx2 is created (CTX2 is also not defined), empty context_id is already exists so highest log_level is
    // taken from the logsink associated with CTX1, CTX2 (if they are different).

    // Context2 logs should log to to both console and remote
    ara::log::Logger& main_ctx2 = ara::log::CreateLogger("CTX2", "LoggingWithoutDltContext_BT in Remote Mode");

    // the below logs should not appear
    main_ctx2.LogVerbose() << "Ctx2 LoggingWithoutDltContext with Verbose level";
    main_ctx2.LogDebug() << "Ctx2 LoggingWithoutDltContext with Debug level";

    // the below logs should appear on console only
    main_ctx2.LogInfo() << "Ctx2 LoggingWithoutDltContext with Info level";
    main_ctx2.LogWarn() << "Ctx2 LoggingWithoutDltContext with Warn level";

    // the below logs should appear on both console and remote
    main_ctx2.LogError() << "Ctx2 LoggingWithoutDltContext with Error level";
    main_ctx2.LogFatal() << "Ctx2 LoggingWithoutDltContext with Fatal level";

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
    return 0;
}
