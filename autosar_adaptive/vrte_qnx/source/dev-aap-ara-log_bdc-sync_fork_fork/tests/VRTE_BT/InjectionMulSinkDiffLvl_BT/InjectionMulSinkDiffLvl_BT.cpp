//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023-2024 by Robert Bosch GmbH and DENSO corporation. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <chrono>
#include <thread>
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    ara::core::Initialize();
    
    bosch::vrte::log::heap::Tracer::Enable();

    // When the remote context is defined before the console context, ChangeLogLevel messages from dltd intended for main_ctx1
    // will change the log level for main_ctx2. This misbehavior is fixed in story #40176
    
    // main_ctx1 will log to remote
    // Pytest will inject a log level change message to change the level of main_ctx1 to kWarn
    ara::log::Logger& main_ctx1 = ara::log::CreateLogger("MAIN", "LoggingWithMultipleSinks_BT in Remote Mode", ara::log::LogLevel::kVerbose);
    // main_ctx2 will log to console
    ara::log::Logger& main_ctx2 = ara::log::CreateLogger("CTX2", "LoggingWithMultipleSinks_BT in Console Mode", ara::log::LogLevel::kInfo);

    auto sleep_time = std::chrono::seconds(5);

    // The below log should only appear on remote
    main_ctx1.LogVerbose() << "Ctx1 Logging with Verbose level";
    main_ctx2.LogVerbose() << "Ctx2 Logging with Verbose level";

    // During this sleep, log level of main_ctx1 is changed to kWarn by the pytest framework
    std::this_thread::sleep_for(sleep_time);

    // The below log message should appear in neither context
    main_ctx1.LogDebug() << "Ctx1 Logging with Debug level";
    main_ctx2.LogDebug() << "Ctx2 Logging with Debug level";


    // From here on, all messages should appear only on console
    main_ctx1.LogInfo() << "Ctx1 Logging with Info level";
    main_ctx2.LogInfo() << "Ctx2 Logging with Info level";


    // From here on, messages should also appear on remote
    main_ctx1.LogWarn() << "Ctx1 Logging with Warn level";
    main_ctx2.LogWarn() << "Ctx2 Logging with Warn level"; 

    
    main_ctx1.LogError() << "Ctx1 Logging with Error level";
    main_ctx2.LogError() << "Ctx2 Logging with Error level";


    main_ctx1.LogFatal() << "Ctx1 Logging with Fatal level";
    main_ctx2.LogFatal() << "Ctx2 Logging with Fatal level";
    
    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
    return 0;
}
