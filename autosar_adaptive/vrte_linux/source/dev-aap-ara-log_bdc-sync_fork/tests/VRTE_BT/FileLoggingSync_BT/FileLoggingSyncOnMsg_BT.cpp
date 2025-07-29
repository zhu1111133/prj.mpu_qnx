//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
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
#include <chrono>

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    ara::core::Initialize();

    ara::log::Logger& main_ctx = ara::log::CreateLogger("LTOF", "FileLogging_BT", ara::log::LogLevel::kInfo);
    // NOTE: Calculated the actual packet size to be written into the file to invoke fsync:
    // StandardHeader                                                                   = 16 bytes
    // Storage+ExtendedHeader                                                           = 26 bytes
    // Payload=<type info field>+<length field>+<payload>=std::uint32_t+std::uint16_t+"Warn log # X"= 19bytes
    // ------------------------------------------------------------------------------------------------
    // Total:                                                                             61 bytes/msg
    // once
    main_ctx.LogWarn() << "Warn log # 1";
    main_ctx.LogWarn() << "Warn log # 2";
    main_ctx.LogWarn() << "Warn log # 3";

    ara::core::Deinitialize();
    return 0;
}
