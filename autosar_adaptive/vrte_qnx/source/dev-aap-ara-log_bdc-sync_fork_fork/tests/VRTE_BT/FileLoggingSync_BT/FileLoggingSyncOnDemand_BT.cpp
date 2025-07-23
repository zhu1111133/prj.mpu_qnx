//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <dlt/dlt_client.h>
#include <err.h>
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

    ara::log::Logger& main_ctx = ara::log::CreateLogger("LTOF", "FileLogging_BT", ara::log::LogLevel::kInfo);
    main_ctx.LogWarn() << "Warn log #1";
    main_ctx.LogInfo() << "Info log #1";
    main_ctx.LogDebug() << "Debug log #1";

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();

    return 0;
}
