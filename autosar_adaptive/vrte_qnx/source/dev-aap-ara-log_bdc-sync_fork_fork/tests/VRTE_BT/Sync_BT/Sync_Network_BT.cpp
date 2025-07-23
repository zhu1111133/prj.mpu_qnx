//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2021-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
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
#include <ara/log/common.h>
#include <ara/log/logger.h>
#include <ara/log/sync.h>
#include <tracer.hpp>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <chrono>
#include <string>
#include <thread>

#include "core/pool_allocator.h"
#include <chrono>
#include <thread>

using namespace std::chrono_literals;
using namespace ara::log;

TEST(SyncTest, Sync_NonBlocking_NetworkMode) {
    // Arrange
    int sleep_time = 100;    // in ms
    int min_sync_time = 25;  // in ms
    int num_msgs = 10000;
    std::string ctx_id = "SBNL";
    std::chrono::steady_clock::time_point sync_start_time, sync_end_time;

    ara::core::Promise<void> sync_promise;
    ara::core::Future<void> sync_future = sync_promise.get_future();

    auto init_rt = ara::core::Initialize();
    ASSERT_TRUE(init_rt.HasValue());
    
    bosch::vrte::log::heap::Tracer::Enable();

    {
        ara::log::Logger& ctx = ara::log::CreateLogger(ctx_id, "console logging", ara::log::LogLevel::kInfo);

        for (int i = 0; i < num_msgs; i++) {
            ctx.LogInfo() << ctx_id << ": Log message" << i;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));

        // Start a thread to call Sync() after a delay
        std::thread sync_thread([&]() {
            sync_start_time = std::chrono::steady_clock::now();
            ara::log::Sync();
            sync_end_time = std::chrono::steady_clock::now();
            sync_promise.set_value();
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));  // Wait for Sync() to start

        // Verify that Sync() is non-blocking
        ASSERT_TRUE(sync_future.is_ready())
            << "ERROR: Sync() should be called immediately.";  // Sync() should have been called immediately

        // Verify that Sync() was executed in less than min_sync_time
        auto sync_elapsed_time =
            std::chrono::duration_cast<std::chrono::milliseconds>(sync_end_time - sync_start_time).count();
        std::cout << "Sync() call execution took " << sync_elapsed_time << "ms\n";
        ASSERT_LE(sync_elapsed_time, min_sync_time);

        sync_thread.join();
    }

    bosch::vrte::log::heap::Tracer::Disable();
    auto deinit_rt = ara::core::Deinitialize();
    ASSERT_TRUE(deinit_rt.HasValue());

}
