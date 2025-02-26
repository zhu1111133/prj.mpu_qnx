//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2021-2024 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "Concurrency_BT.h"

#include <ara/core/initialization.h>
#include <dlt/dlt.h>
#include <err.h>
#include <unistd.h>

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>

using namespace std;

// global own application context
Logger& g_log_ctx_ctx1{CreateLogger("CTX1", "my default context 1")};

string uint8_vector_to_hex_string(const std::uint8_t v) {
    stringstream ss;
    ss << hex << setfill('0');
    ss << "0x" << setw(2) << static_cast<unsigned>(v);
    return ss.str();
}

std::string get_current_dir() {
    char buff[FILENAME_MAX];  // create string buffer to hold path
    auto rt = getcwd(buff, FILENAME_MAX);
    if (rt == nullptr) {
        throw std::runtime_error("getcwd() returned nullptr");
    }
    string current_working_dir(buff);
    return current_working_dir;
}

// test will spawn multiple threads accessing the logging API concurrently
void testConcurrency() {
    auto w_func = [](std::uint8_t thId) {
        // context resource handling is a locked operation in LogManager, let's test it
        Logger& ctx2{CreateLogger("CTX2", "another context")};
        ctx2.LogInfo() << "I'm thread:" << thId << ", doing early logging...";

        // c++11 static object instantiation is thread-safe by itself, let's test it
        ara::core::Initialize();

        // COVESA DLT supports multi-threaded message sent, let's test it
        ctx2.LogInfo() << "Hello, I'm thread:" << thId;

        if (g_log_ctx_ctx1.IsEnabled(LogLevel::kVerbose)) {
            g_log_ctx_ctx1.LogVerbose() << "IsEnabled from thread:" << thId;
        }

        Logger& ctx3{CreateLogger("CTX3", "another context")};
        Logger& ctx4{CreateLogger("CTX4", "another context")};
        Logger& ctx5{CreateLogger("CTX5", "another context")};

        ctx3.LogInfo() << "I'm thread:" << thId;
        ctx4.LogInfo() << "I'm thread:" << thId;

        std::uint8_t cnt = 10;
        while (cnt--) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            ctx5.LogInfo() << "I'm thread:" << thId << ", cnt: " << cnt;
        }
    };

    constexpr std::uint8_t kNumThreads = 20;
    std::thread t[kNumThreads];

    for (std::uint8_t i = 0; i < kNumThreads; ++i) {
        t[i] = std::thread(w_func, i);
    }
    for (std::uint8_t i = 0; i < kNumThreads; ++i) {
        t[i].join();
    }
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    ara::core::Initialize();
    testConcurrency();
    ara::core::Deinitialize();
    return 0;
}
