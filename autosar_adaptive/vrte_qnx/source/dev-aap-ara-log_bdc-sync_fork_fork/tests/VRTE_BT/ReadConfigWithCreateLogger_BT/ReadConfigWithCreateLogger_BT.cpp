//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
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

    // logger with context[CTBI] is configured with kDebug level
    ara::log::Logger& ctx_before_init = ara::log::CreateLogger("CTBI", "logger before Initialize()");

    ctx_before_init.LogVerbose() << "CTBI: verbose message before initialize";
    ctx_before_init.LogDebug() << "CTBI: debug message before initialize";
    ctx_before_init.LogFatal() << "CTBI: fatal message before initialize";

    ara::core::Initialize();
    
    bosch::vrte::log::heap::Tracer::Enable();

    ctx_before_init.LogInfo() << "CTBI: info message after initialize";

    // logger with context[CTAI] is configured with kInfo level
    ara::log::Logger& ctx_after_init = ara::log::CreateLogger("CTAI", "logger after Initialize()");

    ctx_after_init.LogWarn() << "CTAI: warn message after initialize";
    ctx_before_init.LogWarn() << "CTBI: warn message after initialize";

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();

    return 0;
}
