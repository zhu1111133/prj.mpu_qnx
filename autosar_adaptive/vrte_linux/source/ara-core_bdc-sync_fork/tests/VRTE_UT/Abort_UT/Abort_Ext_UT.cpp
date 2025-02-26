//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <csetjmp>
#include <csignal>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/abort.h"


using namespace ::testing;

/// @addtogroup Abort_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if ara::core::Abort() doesn't invokes any custom handler and raises SIGABRT signal.
///
/// @endverbatim

static struct sigaction g_originalHandler;
static volatile std::sig_atomic_t g_gotSigAbort;
static std::jmp_buf g_jmpbuf;

static void sigabrtHandler(int signo) {
    static_cast<void>(signo);

    g_gotSigAbort = 1;
    std::longjmp(g_jmpbuf, 1);
}

TEST(AbortTest, CustomAbortHandler_AbortExecution_WithoutHandler) {
    ara::core::AbortHandler oldHandler = ara::core::SetAbortHandler(nullptr);
    static_cast<void>(oldHandler);

    if (setjmp(g_jmpbuf) == 0) {
        struct sigaction act {};
        act.sa_handler = sigabrtHandler;
        sigaction(SIGABRT, &act, &g_originalHandler);
        const char *msg;
        msg = nullptr;
        ara::core::Abort(msg);

        // never reached, unless no SIGABRT is raised/caught
        FAIL();
    }

    sigaction(SIGABRT, &g_originalHandler, nullptr);

    EXPECT_EQ(g_gotSigAbort, 1);
}
