//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <ara/core/future.h>
#include <ara/core/initialization.h>
#include <ara/core/promise.h>
#include <ara/log/logger.h>

#include <chrono>
#include <thread>

using ara::log::ClientState;
using ara::log::CreateLogger;
using ara::log::Logger;
using ara::log::LogLevel;

ara::core::String first_message = "State is not changed";
ara::core::String second_message = "State is not changed";

ara::core::Promise<void> first_promise;
ara::core::Promise<void> second_promise;

void first_callback(ClientState cs) {
    switch (cs) {
        case ClientState::kUnknown:
            first_message = "callback[1]: Logging back-end not up and running yet, state cannot be determined";
            break;
        case ClientState::kNotConnected:
            first_message = "callback[1]: No remote client detected";
            break;
        case ClientState::kConnected:
            first_message = "callback[1]: Remote client is connected";
            break;
        default:
            first_message = "callback[1]: Unknown ClientState";
    }
    first_promise.set_value();
}

void second_callback(ClientState cs) {
    switch (cs) {
        case ClientState::kUnknown:
            second_message = "callback[2]: Logging back-end not up and running yet, state cannot be determined";
            break;
        case ClientState::kNotConnected:
            second_message = "callback[2]: No remote client detected";
            break;
        case ClientState::kConnected:
            second_message = "callback[2]: Remote client is connected";
            break;
        default:
            second_message = "callback[2]: Unknown ClientState";
    }
    second_promise.set_value();
}

int main() {
    ara::core::Initialize();
    const ara::core::String timeout_message = "callback is not called in given timeout";
    const int sleep_time = 15;  // in seconds

    auto first_future = first_promise.get_future();
    auto second_future = second_promise.get_future();

    Logger& main_ctx = CreateLogger("CHNG", "LogState_BT", LogLevel::kInfo);

    // register a callback
    RegisterConnectionStateHandler(first_callback);

    // future will wait for SLEEP_TIME or until it is ready
    auto status = first_future.wait_for(std::chrono::seconds(sleep_time));
    if (status == ara::core::future_status::kReady) {
        main_ctx.LogInfo() << "LogState_BT:" << first_message;
    } else {
        main_ctx.LogInfo() << "LogState_BT:" << timeout_message;
    }

    // second callback will override the first one
    RegisterConnectionStateHandler(second_callback);

    // future will wait for SLEEP_TIME or until it is ready
    status = second_future.wait_for(std::chrono::seconds(sleep_time));
    if (status == ara::core::future_status::kReady) {
        main_ctx.LogInfo() << "LogState_BT:" << second_message;
    } else {
        main_ctx.LogInfo() << "LogState_BT:" << timeout_message;
    }

    ara::core::Deinitialize();
    return 0;
}
