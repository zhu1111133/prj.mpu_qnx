//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file  Flush_BT.cpp
/// @brief Verify the behavior of Flush API
//==============================================================================

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

using namespace ara::log;
using namespace ara::core;

int main() {
    ara::core::Initialize();
    
    bosch::vrte::log::heap::Tracer::Enable();

    int value = 248;

    auto logger = ara::log::CreateLogger("FLSH", "Flush_BT Description");

    {
        LogStream log_warn = logger.LogWarn();
        log_warn << "Flush_BT: This is";
        log_warn << "a single message";
        log_warn << "with value:";
        log_warn << value;

        // sends out the current log buffer
        log_warn.Flush();

        log_warn << "Flush_BT: This is a new message";
        log_warn << "after Flush and before LogStream object went";
        log_warn << "out of scope";
    }  // sends out the current log buffer

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
    return 0;
}
