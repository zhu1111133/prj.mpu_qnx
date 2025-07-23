//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// (c) 2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//====================================================================================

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

    const int message_count = 5;
    ara::core::Initialize();

    bosch::vrte::log::heap::Tracer::Enable();

    ara::log::Logger& main_ctx = ara::log::CreateLogger("LTPT", "ProcessTermination_BT", ara::log::LogLevel::kInfo);

    for (std::uint16_t i = 0; i <= message_count; i++) {
        main_ctx.LogWarn() << "Warn log #" << i;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
    return 0;
}
