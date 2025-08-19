//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2023-2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <iostream>
#include <unistd.h>
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

// NOTE: Calculated the actual packet size to be written into the file to invoke fsync:
// StandardHeader                                                                   = 16 bytes
// Storage+ExtendedHeader                                                           = 26 bytes
// Payload=<type info field>+<length field>+<payload>=std::uint32_t+std::uint16_t+"Pattern # X"= 18bytes
// ------------------------------------------------------------------------------------------------
// Total:                                                                             60 bytes/msg

void sendMsg() {
    ara::log::Logger& pat1_ctx = ara::log::CreateLogger("CTX1", "FileLoggingConsoleFileWithCtx_BT", ara::log::LogLevel::kInfo);
    pat1_ctx.LogInfo() << "Pattern # 1";  // 60 bytes

    ara::log::Logger& pat2_ctx = ara::log::CreateLogger("CTX2", "FileLoggingConsoleFileWithCtx_BT", ara::log::LogLevel::kInfo);
    pat2_ctx.LogInfo() << "Pattern # 2";  // 60 bytes
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    ara::core::Initialize();
    
    bosch::vrte::log::heap::Tracer::Enable();

    sendMsg();
    usleep(1000 * 1000);

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();

    return 0;
}
