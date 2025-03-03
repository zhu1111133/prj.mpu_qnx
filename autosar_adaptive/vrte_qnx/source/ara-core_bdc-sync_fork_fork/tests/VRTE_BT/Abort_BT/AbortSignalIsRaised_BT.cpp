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

#include <csetjmp>
#include <csignal>
#include <iostream>
#include <thread>

#include "ara/core/abort.h"
#include "gtest/gtest.h"

static struct sigaction g_originalHandler;
static volatile std::sig_atomic_t g_gotSigAbort;

static bool g_enteredAbortHandler;

static std::jmp_buf g_jmpbuf;

static void sigabrtHandler(int signo) {
    static_cast<void>(signo);

    g_gotSigAbort = 1;
    std::longjmp(g_jmpbuf, 1);
}

static void MyHandler() noexcept {
    g_enteredAbortHandler = true;
}

/// @traceid{SWS_CORE_00052}
TEST(Abort_BT, CustomAbortHandler_AbortSignalIsRaised) {
    ara::core::AbortHandler oldHandler = ara::core::SetAbortHandler(MyHandler);
    static_cast<void>(oldHandler);

    if (setjmp(g_jmpbuf) == 0) {  // execution context is saved here
        struct sigaction act {};
        act.sa_handler = sigabrtHandler;
        sigaction(SIGABRT, &act, &g_originalHandler);

        ara::core::Abort("Abort signal is raised");

        // never reached, unless no SIGABRT is raised/caught
        FAIL();
    }

    sigaction(SIGABRT, &g_originalHandler, nullptr);

    EXPECT_TRUE(g_enteredAbortHandler);
    EXPECT_EQ(g_gotSigAbort, 1);
}
