//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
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

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    const int message_count = 60;
    ara::core::Initialize();

    ara::log::Logger& main_ctx = ara::log::CreateLogger("LTOF", "RemoteSinkCustomIPC_BT", ara::log::LogLevel::kInfo);
    for (std::uint16_t i = 0; i <= message_count; i++) {
        main_ctx.LogWarn() << "Warn log #" << i;
    }

    ara::core::Deinitialize();
    return 0;
}
