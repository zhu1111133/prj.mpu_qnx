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
#include <ara/log/sync.h>
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

static void log_and_sync(ara::log::Logger *ctx, int batch, int loop) {
    for (auto i = 0; i < loop; ++i) {
        for (auto j = 0; j < batch; ++j) {
            ctx->LogInfo() << "Burst log " << j;
        }
        ara::log::Sync();
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        std::cout << "USAGE: " << argv[0] << " BATCH_COUNT LOOP_COUNT\n";
        return 2;
    }

    auto batch_count = atoi(argv[1]);
    auto loop_count = atoi(argv[2]);

    ara::core::Initialize();
    
    bosch::vrte::log::heap::Tracer::Enable();

    ara::log::Logger &ctx = ara::log::CreateLogger("PERF", "IPCPerformance_BT", ara::log::LogLevel::kInfo);

    log_and_sync(&ctx, batch_count, loop_count);

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();

    return 0;
}
