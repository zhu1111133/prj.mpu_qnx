//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2022-2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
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
#include <dlt/dlt_user_shared.h>
#include <dlt/dlt_user_shared_cfg.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <unistd.h>
#include <cstring> // std::memcpy

#include <chrono>
#include <thread>
#include <tracer.hpp>

#include "core/pool_allocator.h"
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

using ara::log::ClientState;
using ara::log::CreateLogger;
using ara::log::Logger;
using ara::log::LogLevel;

std::unique_ptr<ara::log::internal::StringType> first_message;
std::unique_ptr<ara::log::internal::StringType> second_message;

ara::core::Promise<void> first_promise;
ara::core::Promise<void> second_promise;

typedef struct {
    DltUserHeader header;
    DltUserControlMsgLogState logStateMsg;
} DLT_PACKED LogStateChangeMsg;

#define APPEND(x, y) x ## y
#define U32(x) APPEND(x, UL)

void first_callback(ClientState cs) {
    switch (cs) {
        case ClientState::kUnknown:
            *first_message = "callback[1]: Logging back-end not up and running yet, state cannot be determined";
            break;
        case ClientState::kNotConnected:
            *first_message = "callback[1]: No remote client detected";
            break;
        case ClientState::kConnected:
            *first_message = "callback[1]: Remote client is connected";
            break;
        default:
            *first_message = "callback[1]: Unknown ClientState";
    }
    first_promise.set_value();
}

void second_callback(ClientState cs) {
    switch (cs) {
        case ClientState::kUnknown:
            *second_message = "callback[2]: Logging back-end not up and running yet, state cannot be determined";
            break;
        case ClientState::kNotConnected:
            *second_message = "callback[2]: No remote client detected";
            break;
        case ClientState::kConnected:
            *second_message = "callback[2]: Remote client is connected";
            break;
        default:
            *second_message = "callback[2]: Unknown ClientState";
    }
    second_promise.set_value();
}

void write_change_state(LogStateChangeMsg message) {
    usleep(1000);
    int fd_log_ctrl_;
    int pid = getpid();
    char mypid[10];   // ex. 34567
    sprintf(mypid, "%d", pid);
    ara::core::String myfifo = "/tmp/dlt" + ara::core::String(mypid);

    // open fifo
    fd_log_ctrl_ = open(myfifo.c_str(), O_WRONLY, 0644);
    if (fd_log_ctrl_ == -1) {
        std::cout << "LogState_BT: Open " << myfifo.c_str() << " failed." << std::endl;
    }
    std::cout << "LogState_BT: Open " << myfifo.c_str() << " successfully!!!";
    struct iovec iov[1];
    iov[0].iov_base = static_cast<void *>(reinterpret_cast<char *>(&message));
    iov[0].iov_len = sizeof(message);

    // write fifo
    long int sz = writev(fd_log_ctrl_, iov, 1);
    if (sz == -1) {
        int eno = errno;
        if (eno == EAGAIN) {
            std::cout  << "LogState_BT: write AGAIN, could not send" << std::endl;
        } else if (eno == EPIPE) {
            std::cout  << "LogState_BT: write EPIPE, transport was disconnected" << std::endl;
        } else {
            std::cout << "LogState_BT: write failed with eno " << eno << std::endl;
        }
    }
    else {
        std::cout << "LogState_BT: write suceesully ... " << std::endl;
    }
    close(fd_log_ctrl_);
}

int main() {
    ara::core::Initialize();
    first_message.reset(new ara::log::internal::StringType("State is not changed"));
    second_message.reset(new ara::log::internal::StringType("State is not changed"));
    
    bosch::vrte::log::heap::Tracer::Enable();

    const ara::core::String timeout_message = "callback is not called in given timeout";
    const int sleep_time = 15;  // in seconds

    auto first_future = first_promise.get_future();
    auto second_future = second_promise.get_future();

    Logger& main_ctx = CreateLogger("CHNG", "LogState_BT", LogLevel::kInfo);

    // register a callback
    RegisterConnectionStateHandler(first_callback);

    // pop-up thread to change log state to 0 here
    LogStateChangeMsg pkt;
    const char dltHeaderPattern[] = "DUH\x01";
    std::memcpy(pkt.header.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt.header.message = U32(DLT_USER_MESSAGE_LOG_STATE);
    pkt.logStateMsg.log_state = std::uint8_t(0);
    write_change_state(pkt);


    // future will wait for SLEEP_TIME or until it is ready
    auto status = first_future.wait_for(std::chrono::seconds(sleep_time));
    if (status == ara::core::future_status::kReady) {
        main_ctx.LogInfo() << "LogState_BT:" << *first_message;
    } else {
        main_ctx.LogInfo() << "LogState_BT:" << timeout_message;
    }

    // second callback will override the first one
    RegisterConnectionStateHandler(second_callback);

    LogStateChangeMsg pkt2;
    std::memcpy(pkt2.header.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt2.header.message = U32(DLT_USER_MESSAGE_LOG_STATE);
    pkt2.logStateMsg.log_state = std::uint8_t(1);
    write_change_state(pkt2);

    // future will wait for SLEEP_TIME or until it is ready
    status = second_future.wait_for(std::chrono::seconds(sleep_time));
    if (status == ara::core::future_status::kReady) {
        main_ctx.LogInfo() << "LogState_BT:" << *second_message;
    } else {
        main_ctx.LogInfo() << "LogState_BT:" << timeout_message;
    }

    bosch::vrte::log::heap::Tracer::Disable();
    first_message.reset();
    second_message.reset();
    ara::core::Deinitialize();
    return 0;
}
