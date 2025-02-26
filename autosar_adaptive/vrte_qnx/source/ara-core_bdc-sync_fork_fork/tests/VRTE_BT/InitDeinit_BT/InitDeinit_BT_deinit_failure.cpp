//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2020-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <ara/core/future_error_domain.h>
#include <ara/core/initialization.h>
#include <gtest/gtest.h>

#include <algorithm>  // otherwise error when calling std::all_of on Linux
#include <atomic>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <vector>

using namespace ara::core;

extern void lib_name();

static Result<void> failure_indicator;

/// @traceid{SWS_CORE_10001}
TEST(InitDeinit_BT, Init) {
    // calling this here so the linker won't remove the shared object
    lib_name();
    const Result<void> res = Initialize();
    EXPECT_TRUE(res.HasValue());
}

/// @traceid{SWS_CORE_10002}
TEST(InitDeinit_BT, Deinit) {
    failure_indicator = Deinitialize();
    EXPECT_FALSE(failure_indicator.HasValue());
}

/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222589}
TEST(InitDeinit_BT, Reinit) {
    auto res = Initialize();
    EXPECT_EQ(res.HasValue(), failure_indicator.HasValue());
    failure_indicator = Deinitialize();
    EXPECT_FALSE(failure_indicator.HasValue());
    res = Initialize();
    EXPECT_EQ(res.HasValue(), failure_indicator.HasValue());
    failure_indicator = Deinitialize();
    EXPECT_FALSE(failure_indicator.HasValue());
}

/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222384}
TEST(InitDeinit_BT, MultipleInit) {
    auto res1 = Initialize();
    auto res2 = Initialize();
    EXPECT_EQ(res1.HasValue(), res2.HasValue());
    failure_indicator = Deinitialize();
    EXPECT_FALSE(failure_indicator.HasValue());
}

/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222384}
TEST(InitDeinit_BT, MultithreadedDeInit) {
    std::atomic_int32_t num_successes(0);
    std::atomic_int32_t num_failures(0);

    std::srand(static_cast<unsigned>(std::time(nullptr)));
    int num_runs = 2 + (std::rand() % 5);

    std::vector<std::thread> init_threads;
    for (int i = 0; i < num_runs; ++i) {
        init_threads.emplace_back([&] {
            auto res = Initialize();
            if (res.HasValue()) {
                num_successes++;
            } else {
                num_failures++;
            }
        });
    }

    for (auto& t : init_threads) {
        t.join();
    }

    EXPECT_TRUE((num_successes == num_runs) || (num_successes == 0));
    EXPECT_TRUE((num_failures == num_runs) || (num_failures == 0));

    num_successes = 0;
    num_failures = 0;

    std::vector<std::thread> deinit_threads;
    for (int i = 0; i < num_runs; ++i) {
        deinit_threads.emplace_back([&] {
            failure_indicator = Deinitialize();
            if (failure_indicator.HasValue()) {
                num_successes++;
            } else {
                num_failures++;
            }
        });
    }

    for (auto& t : deinit_threads) {
        t.join();
    }

    EXPECT_EQ(num_failures, num_runs);
    EXPECT_EQ(num_successes, 0);
}
