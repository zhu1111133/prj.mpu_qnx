//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and DENSO corporation. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ara/core/initialization.h>
#include <ara/log/logger.h>

#include <chrono>
#include <thread>

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    ara::core::Initialize();

    ara::log::Logger& remote_ctx =
        ara::log::CreateLogger("MAIN", "Kill and restart DLTD", ara::log::LogLevel::kVerbose);
    auto sleep_time = std::chrono::seconds(1);

    while (true) {
        remote_ctx.LogVerbose() << "MAIN Logging with Verbose level";
        std::this_thread::sleep_for(sleep_time);

        remote_ctx.LogDebug() << "MAIN Logging with Debug level";
        std::this_thread::sleep_for(sleep_time);

        remote_ctx.LogInfo() << "MAIN Logging with Info level";
        std::this_thread::sleep_for(sleep_time);

        remote_ctx.LogWarn() << "MAIN Logging with Warn level";
        std::this_thread::sleep_for(sleep_time);

        remote_ctx.LogError() << "MAIN Logging with Error level";
        std::this_thread::sleep_for(sleep_time);

        remote_ctx.LogFatal() << "MAIN Logging with Fatal level";
        std::this_thread::sleep_for(sleep_time);
    }

    ara::core::Deinitialize();
    return 0;
}
