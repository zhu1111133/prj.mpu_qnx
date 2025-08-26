//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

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

    // when loglevel is provided with CreateLogger() given loglevel is read even with no config
    ara::log::Logger& main_ctx1 =
        ara::log::CreateLogger("CTX1", "LoggingWithDefaultConfig_BT", ara::log::LogLevel::kVerbose);

    // all the below logs will appear on console
    main_ctx1.LogVerbose() << "Ctx1 Default Logging with Verbose level";
    main_ctx1.LogDebug() << "Ctx1 Default Logging with Debug level";
    main_ctx1.LogInfo() << "Ctx1 Default Logging with Info level";
    main_ctx1.LogWarn() << "Ctx1 Default Logging with Warn level";
    main_ctx1.LogError() << "Ctx1 Default Logging with Error level";
    main_ctx1.LogFatal() << "Ctx1 Default Logging with Fatal level";

    // when loglevel is not provided with CreateLogger() default loglevel (kWarn) is read with no config
    ara::log::Logger& main_ctx2 = ara::log::CreateLogger("CTX2", "LoggingWithDefaultConfig_BT");

    // the below logs should not appear on console
    main_ctx2.LogVerbose() << "Ctx2 Default Logging with Verbose level";
    main_ctx2.LogDebug() << "Ctx2 Default Logging with Debug level";
    main_ctx2.LogInfo() << "Ctx2 Default Logging with Info level";

    // the below logs should appear on console
    main_ctx2.LogWarn() << "Ctx2 Default Logging with Warn level";
    main_ctx2.LogError() << "Ctx2 Default Logging with Error level";
    main_ctx2.LogFatal() << "Ctx2 Default Logging with Fatal level";

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
    return 0;
}
