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
    // NOTE: Calculated the actual packet size to be written into the cache:
    // StandardHeader                                                                   = 16 bytes
    // Storage+ExtendedHeader                                                           = 26 bytes
    // Payload 1 =<type info field>+<length field>+<payload>=std::uint32_t+std::uint16_t+"Warn log #"= 17bytes
    // Payload 2 =<type info field>+<payload>=std::uint32_t+std::uint16_t               =  6 bytes
    // ------------------------------------------------------------------------------------------------
    // Total:                                                                             65 bytes/msg
    // Given specificSize is 500 bytes. If number of msg is 30, 65 bytes each, sync should happen
    // at least 3 times
    for (std::uint16_t i = 0; i <= 30; i++) {
        main_ctx.LogWarn() << "Warn log #" << i;
    }

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();

    return 0;
}
