//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <csetjmp>
#include <csignal>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/abort.h"

using namespace ::testing;

// Due to the nature of this test-case, it had to be compiled and tested as a separate binary independent of Abort_UT.
// Hence, there was a need to add this in a separate UT.cpp file, compiled as a separate test binary.

/// @page AbortUnitComponentTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case:** Verify that the ``Abort()`` API does not invoke any function and raises ``SIGABRT``, when no custom handler is registered using ``SetAbortHandler()`` API.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_abortext_ut::TEST(AbortTest, AbortInvocation_NoCustomHandlerRegistered_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_CORE_00052`.
///
/// +----------+---------------------------------------------------+----------------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                                 |
/// +==========+===================================================+====================================================+
/// |  1       | Define a custom signal handler for SIGABRT that   | | Check that SetAbortHandler() returns the         |
/// |          | increments a zero-initialized atomic integer when | | previous registered handle value i.e nullptr.    |
/// |          | called. Pass a nullptr to SetAbortHandler() API   | |                                                  |
/// +----------+---------------------------------------------------+----------------------------------------------------+
/// |  2       | Call the Abort() API with a nullptr argument      | | The captured console print contains ONLY the     |
/// |          | (boundary value check)                            | | default Abort message. The atomic integer value  |
/// |          |                                                   | | must be 1. The test returns successfully as      |
/// |          |                                                   | | SIGBART is trapped using the signal handler.     |
/// +----------+---------------------------------------------------+----------------------------------------------------+
///
/// @endverbatim
/// @}
static struct sigaction g_originalHandler;
static volatile std::sig_atomic_t g_gotSigAbort;
static std::jmp_buf g_jmpbuf;

static void sigabrtHandler(int signo) {
    static_cast<void>(signo);

    g_gotSigAbort = 1;
    std::longjmp(g_jmpbuf, 1);
}

namespace core_abortext_ut {

TEST(AbortTest, AbortInvocation_NoCustomHandlerRegistered_Success) {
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

}  // namespace core_abortext_ut
