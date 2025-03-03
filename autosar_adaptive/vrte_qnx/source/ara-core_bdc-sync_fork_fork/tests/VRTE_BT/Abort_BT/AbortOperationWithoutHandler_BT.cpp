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

static std::jmp_buf g_jmpbuf;

static void sigabrtHandler(int signo) {
    static_cast<void>(signo);

    g_gotSigAbort = 1;
    std::longjmp(g_jmpbuf, 1);
}

/// @traceid{SWS_CORE_12405}
TEST(Abort_BT, CustomAbortHandler_AbortOperationWithoutHandler) {
    // custom handler is set to nullptr
    ara::core::AbortHandler oldHandler = ara::core::SetAbortHandler(nullptr);
    static_cast<void>(oldHandler);

    if (setjmp(g_jmpbuf) == 0) {  // execution context is saved here
        struct sigaction act {};
        act.sa_handler = sigabrtHandler;
        sigaction(SIGABRT, &act, &g_originalHandler);

        ara::core::Abort("Final action without AbortHandler");

        // never reached, unless no SIGABRT is raised/caught
        FAIL();
    }

    sigaction(SIGABRT, &g_originalHandler, nullptr);

    // ensures that SIGABRT is raised by std::abort() invocation
    EXPECT_EQ(g_gotSigAbort, 1);
}
