//========================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------
// [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//========================================================================================

#include <ara/core/future.h>
#include <ara/core/initialization.h>
#include <ara/core/promise.h>
#include <ara/log/common.h>
#include <ara/log/logger.h>
#include <ara/log/sync.h>
#include <tracer.hpp>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <string>
#include <thread>

#include "core/pool_allocator.h"
#include <chrono>
#include <thread>

using namespace std::chrono_literals;
using namespace ara::log;

TEST(SyncTest, Sync_Blocks_ConsoleMode) {
    // Arrange
    int timeout = 30;         // in seconds
    int sleep_time = 100;     // in ms
    int min_sync_time = 300;  // in ms
    int num_msgs = 10000;
    std::string ctx_id = "SBCL";
    uint64_t sync_start_time, sync_end_time;
    std::atomic<uint64_t> current_time;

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
            current_time.store(std::chrono::duration_cast<std::chrono::milliseconds>(
                                   std::chrono::steady_clock::now().time_since_epoch())
                                   .count(),
                               std::memory_order_relaxed);
            sync_start_time = current_time.load(std::memory_order_relaxed);
            ara::log::Sync();
            current_time.store(std::chrono::duration_cast<std::chrono::milliseconds>(
                                   std::chrono::steady_clock::now().time_since_epoch())
                                   .count(),
                               std::memory_order_relaxed);
            sync_end_time = current_time.load(std::memory_order_relaxed);
            sync_promise.set_value();
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));  // Wait for Sync() to start

        // Verify that Sync() is blocking
        ASSERT_FALSE(sync_future.is_ready());                 // Sync() should not have been called yet
        sync_future.wait_for(std::chrono::seconds(timeout));  // Wait for timeout or Sync() to finish
        ASSERT_TRUE(sync_future.is_ready())
            << "ERROR: Timeout exceeded. Sync() didn't return in given timeout.";  // Sync() should have been called by
                                                                                   // now

        // Verify that Sync() was blocked for at least [min_sync_time]ms
        auto sync_elapsed_time = sync_end_time - sync_start_time;
        std::cout << "Sync() call execution took " << sync_elapsed_time << "ms\n";
        ASSERT_GE(sync_elapsed_time, min_sync_time);

        sync_thread.join();
    }

    bosch::vrte::log::heap::Tracer::Disable();
    auto deinit_rt = ara::core::Deinitialize();
    ASSERT_TRUE(deinit_rt.HasValue());
}
