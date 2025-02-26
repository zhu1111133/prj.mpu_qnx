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
//=============================================================================

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <ara/log/sync.h>
#include <core/log_message_data.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <chrono>
#include <thread>
#include <tracer.hpp>

using namespace std::chrono_literals;
using namespace bosch::vrte::log;

#define xstr(s) ystr(s)
#define ystr(s) #s

// Needs to be defined tp calculate the buffer size
struct Node {
    LogMessageData data;
    std::atomic_bool isDequeued;
    std::atomic_bool isLocked;
};

TEST(LibQueueSize_BT, resize_large) {
    auto orig = 50000 / static_cast<int>(sizeof(Node));  // Default
    auto new_element = 60000;                            // Same as libQueueSize ecucfg SDG parameter
    auto first = new_element / static_cast<int>(sizeof(Node));
    auto missing = first - orig + 1;
    auto second = 10;
    std::stringstream ss{};
    std::string cap;
    std::string caperr;

    ara::log::Logger& ctx = ara::log::CreateLogger("CTX0", "test context");

    for (int i = 0; i < first + 1; i++) {
        ctx.LogWarn() << "Test before init" << i;
    }

    testing::internal::CaptureStdout();
    testing::internal::CaptureStderr();

    ara::core::Initialize();
    
    bosch::vrte::log::heap::Tracer::Enable();
    ara::log::Sync();

    // First check: Check output so far before ara::core::Initialize()
    cap = testing::internal::GetCapturedStdout();
    caperr = testing::internal::GetCapturedStderr();

    ss << missing << " log messages were lost due to ring buffer overflow!";
    EXPECT_THAT(caperr, testing::HasSubstr(ss.str()));
    for (int i = 0; i < first + 1; i++) {
        ss.str("");
        ss << "[Test before init " << i << "]";
        if (i < missing) {
            // Was logged but overwritten
            EXPECT_THAT(cap, Not(testing::HasSubstr(ss.str())));
        } else {
            EXPECT_THAT(cap, testing::HasSubstr(ss.str()));
        }
    }
    // First check done

    testing::internal::CaptureStdout();
    for (int i = 0; i < second; i++) {
        ctx.LogWarn() << "Test after init" << i;
    }
    ara::log::Sync();

    // Second check: Check output after ara::core::Initialize()
    cap = testing::internal::GetCapturedStdout();

    for (int i = 0; i < second + 1; i++) {
        ss.str("");
        ss << "[Test after init " << i << "]";
        if (i == second) {
            // Was not logged
            EXPECT_THAT(cap, Not(testing::HasSubstr(ss.str())));
        } else {
            EXPECT_THAT(cap, testing::HasSubstr(ss.str()));
        }
    }

    // Second check done
    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
}
