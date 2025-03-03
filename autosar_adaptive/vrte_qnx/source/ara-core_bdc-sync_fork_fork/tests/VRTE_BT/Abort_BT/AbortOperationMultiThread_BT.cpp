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

#include <atomic>
#include <csetjmp>
#include <csignal>
#include <iostream>
#include <mutex>
#include <thread>

#include "ara/core/abort.h"
#include "gtest/gtest.h"

static struct sigaction g_originalHandler;
static std::atomic<int> g_sigabortRaised{0};

static constexpr int thread_count = 2;
static std::atomic<int> g_completeCustomHandler{0};
static std::atomic<int> g_startAbort{0};
const int TIMEOUT = 5000;

static void sigabrtHandler(int signo) {
    static_cast<void>(signo);

    g_sigabortRaised++;
    std::this_thread::sleep_for(std::chrono::milliseconds(TIMEOUT));
}

static void MyHandler() noexcept {
    g_completeCustomHandler++;
}

void AbortOperation() {
    ara::core::AbortHandler oldHandler = ara::core::SetAbortHandler(MyHandler);
    static_cast<void>(oldHandler);

    struct sigaction act {};
    act.sa_handler = sigabrtHandler;
    sigaction(SIGABRT, &act, &g_originalHandler);

    std::cerr << "Thread:  " << std::this_thread::get_id() << " Started\n";

    // track number of times ara::core::Abort is called
    g_startAbort++;

    ara::core::Abort("Thread-safety of Explicit Abort Operation");

    // never reached, unless no SIGABRT is raised/caught
    FAIL();
}

/// @traceid{SWS_CORE_12407}
TEST(Abort_BT, CustomAbortHandler_AbortOperationMultiThread) {
    std::thread threads[thread_count];
    constexpr int timeout = 2000;

    threads[0] = std::thread(AbortOperation);
    threads[1] = std::thread(AbortOperation);

    std::this_thread::sleep_for(std::chrono::milliseconds(timeout));

    threads[0].detach();
    threads[1].detach();

    // Abort operation is started by multiple threads
    // ensures that ara::core::Abort() is called by multiple threads
    EXPECT_EQ(thread_count, g_startAbort);

    // verifying that custom abort handler is executed only once
    EXPECT_EQ(1, g_completeCustomHandler);

    // ensuring that SIGABRT is raised only once in the given timeout
    // while the other thread is blocked
    EXPECT_EQ(1, g_sigabortRaised);
}
