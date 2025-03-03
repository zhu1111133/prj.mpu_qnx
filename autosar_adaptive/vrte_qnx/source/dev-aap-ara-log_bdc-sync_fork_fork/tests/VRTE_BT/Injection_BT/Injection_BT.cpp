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
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

using ara::log::CreateLogger;
using ara::log::Logger;
using ara::log::LogLevel;

void log_message_before(Logger& ctx, std::string log) {
    ctx.LogFatal()  << "Fatal" << log <<"#1";
    ctx.LogError()  << "Error" << log <<"#1";
    ctx.LogWarn()   << "Warn"  << log <<"#1";
    ctx.LogInfo()   << "Info"  << log <<"#1";
    ctx.LogDebug()  << "Debug" << log <<"#1";
    ctx.LogVerbose()<< "Verbose"<< log <<"#1";
}

void log_message_after(Logger& ctx, std::string log) {
    ctx.LogFatal()  << "Fatal" << log <<"#2";
    ctx.LogError()  << "Error" << log <<"#2";
    ctx.LogWarn()   << "Warn"  << log <<"#2";
    ctx.LogInfo()   << "Info"  << log <<"#2";
    ctx.LogDebug()  << "Debug" << log <<"#2";
    ctx.LogVerbose()<< "Verbose"<< log <<"#2";
}

int main() {
    ara::core::Initialize();
    
    bosch::vrte::log::heap::Tracer::Enable();

    Logger& main_ctx = CreateLogger("CHNG", "Injection_BT", LogLevel::kInfo);
    Logger& ctx_2nd = CreateLogger("CTX2", "Injection_BT", LogLevel::kVerbose);
    Logger& ctx_3nd = CreateLogger("CTX3", "Injection_BT", LogLevel::kFatal);

    log_message_before(main_ctx, "log");
    log_message_before(ctx_2nd, "log_2");

    ctx_3nd.LogWarn() << "Warn log_3 #1";
    ctx_3nd.LogFatal() << "Fatal log_3 #1";

    // lock Injection_BT
    getc(stdin);

    log_message_after(main_ctx, "log");
    log_message_after(ctx_2nd, "log_2");

    ctx_3nd.LogWarn() << "Warn log_3 #2";
    ctx_3nd.LogFatal() << "Fatal log_3 #2";

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
    return 0;
}
