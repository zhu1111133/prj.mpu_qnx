// ==============================================================================
// C O P Y R I G H T
// ------------------------------------------------------------------------------
// @copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// ==============================================================================

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

ara::log::Logger &g_logger = ara::log::CreateLogger("CN_0", "CreateLogger_BT - Static Init");

struct Dtor_CreateLogger {
    ~Dtor_CreateLogger() {
        auto lgr = ara::log::CreateLogger("CN_4", "CreateLogger_BT - Static Deinit");
        lgr.LogInfo() << "This should never work";
    }
};

Dtor_CreateLogger g_dtor{};

int main() {
    auto lgr1 = ara::log::CreateLogger("CN_1", "CreateLogger_BT - Before Init");
    ara::core::Initialize();

    bosch::vrte::log::heap::Tracer::Enable();
    auto lgr2 = ara::log::CreateLogger("CN_2", "CreateLogger_BT - Normal");
    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
    auto lgr3 = ara::log::CreateLogger("CN_3", "CreateLogger_BT - After Init");
}
