//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "bosch/vrte/saf/daemon/PhmSignalHandler.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest-spi.h"
#include "gtest/gtest.h"
#include "posix/MockSignalLibrary.hpp"

using namespace bosch::vrte::saf::daemon;

namespace tests
{
namespace unittests
{

/// @brief Unit Test for sigHandler function of PhmSignalHandler
///
/// @page PhmSignalHandlerUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: PhmSignalHandler_UT
///     :id: TS_CLASS_PHMSIGNALHANDLER
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_DAEMON
///
///     **Test Scope**
///
///         Verify the functional behavior of PhmSignalHandler on a class level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for csignal functions.
///
///     **Test cases**
///
///     .. doxygenpage:: PhmSignalHandlerUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}

/// @page PhmSignalHandlerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for sigHandler function**
///
/// ========== ================================================================ ======================================
/// Test Step   Description                                                      Expected result
/// ========== ================================================================ ======================================
///     1      | Pass all the signals which doesn't request rb-phmd termination |  PhmSignalHandler::
///            |                                                                |  receivedTerminationSignal is not set
///     2      | Pass all the signals which request rb-phmd termination         |  PhmSignalHandler::
///            |                                                                |  receivedTerminationSignal is  set
/// ========== ================================================================ ======================================
///
/// @endverbatim
/// @}
TEST(PhmSignalHandler_UT, sigHandler_Test)
{
    // Termination signals for rb-phmd
    std::vector<int> TerminateSignals_List{SIGINT, SIGTERM};
    // Not handled signals for rb-phmd
#if defined(__QNXNTO__)
    std::vector<int> IgnoredSignals_List{SIGHUP,   SIGQUIT, SIGILL,  SIGTRAP, SIGIOT,  SIGABRT, SIGEMT,   SIGDEADLK,
                                         SIGFPE,   SIGKILL, SIGBUS,  SIGSEGV, SIGSYS,  SIGPIPE, SIGCHLD,  SIGPWR,
                                         SIGWINCH, SIGURG,  SIGSTOP, SIGTSTP, SIGCONT, SIGTTIN, SIGTTOU,  SIGXCPU,
                                         SIGXFSZ,  SIGUSR1, SIGUSR2, SIGALRM, SIGIO,   SIGPROF, SIGVTALRM};
#else
    std::vector<int> IgnoredSignals_List{SIGHUP,  SIGQUIT, SIGILL,  SIGTRAP, SIGIOT,   SIGABRT, SIGFPE,   SIGKILL,
                                         SIGBUS,  SIGSEGV, SIGSYS,  SIGPIPE, SIGCHLD,  SIGPWR,  SIGWINCH, SIGURG,
                                         SIGSTOP, SIGTSTP, SIGCONT, SIGTTIN, SIGTTOU,  SIGXCPU, SIGXFSZ,  SIGUSR1,
                                         SIGUSR2, SIGALRM, SIGIO,   SIGPROF, SIGVTALRM};
#endif

    PhmSignalHandler::receivedTerminationSignal = false;

    // loop through all ignored signals
    for (auto ignoredSignal : IgnoredSignals_List)
    {
        PhmSignalHandler::sigHandler(ignoredSignal);
        EXPECT_EQ(PhmSignalHandler::receivedTerminationSignal, false);
    }

    // loop through all terminate request signals
    for (auto terminationSignal : TerminateSignals_List)
    {
        PhmSignalHandler::receivedTerminationSignal = false;
        PhmSignalHandler::sigHandler(terminationSignal);
        EXPECT_EQ(PhmSignalHandler::receivedTerminationSignal, true);
    }
}

/// @page PhmSignalHandlerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for registerHandler function**
///
/// ============ ======================================================== ===================================
///  Test Step   Description                                                Expected result
/// ============ ======================================================== ===================================
///      1       |  Pass all the signals which are to be registered with  | No error is returned
///              |  sigaction function                                    |
///      2       |  Simulate a failure in sigaction function              | registerHandler()
///              |                                                        | returns FALSE
/// ============ ======================================================== ===================================
///
/// @endverbatim
/// @}
TEST(PhmSignalHandler_UT, registerHandler_Test)
{
    s_mockSigactionSimulateErrorForSignal = SIGWINCH;

    // Normal behaviour of sigaction
    EXPECT_TRUE(PhmSignalHandler::registerHandler());
// No termination
// "__sa_handler_func_t" does not name a type in Linux
#if defined(__QNXNTO__)
    EXPECT_EQ(s_passedSigaction.sa_handler, static_cast<__sa_handler_func_t*>(PhmSignalHandler::sigHandler));
#else
    EXPECT_EQ(s_passedSigaction.sa_handler, static_cast<__sighandler_t>(PhmSignalHandler::sigHandler));
#endif
    EXPECT_EQ(s_passedSigaction.sa_flags, 0);

    // check for simulate sigaction failure while Registering the signal
    const std::vector<int> signalNames{SIGINT, SIGTERM};
    for (const auto signal : signalNames)
    {
        s_mockSigactionSimulateErrorForSignal = signal;
        EXPECT_FALSE(PhmSignalHandler::registerHandler());
    }
}

/// @page PhmSignalHandlerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify registerHandler returns false if sigemptyset fails**
///
/// ============ ======================================================== ===================================
///  Test Step   Description                                                Expected result
/// ============ ======================================================== ===================================
///      1       |  Invoke registerHandler with unsuccessful              | registerHandler()
///              |  sigemptyset call                                      | returns false
/// ============ ======================================================== ===================================
///
/// @endverbatim
/// @}
TEST(PhmSignalHandler_UT, registerHandler_FailingSigemptyset)
{
    s_mockSigEmptySetReturnCode = 1;
    EXPECT_FALSE(PhmSignalHandler::registerHandler());
    s_mockSigEmptySetReturnCode = 0;
}

/// @page PhmSignalHandlerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ignoreTerminationSignals function**
///
/// ============ ======================================================== ===================================
///  Test Step   Description                                                Expected result
/// ============ ======================================================== ===================================
///      1       |  Invoke ignoreTerminationSignals with successful       | ignoreTerminationSignals()
///              |  sigaction function                                    | returns true
///      2       |  Simulate a failure in sigaction function              | ignoreTerminationSignals()
///              |                                                        | returns false
/// ============ ======================================================== ===================================
///
/// @endverbatim
/// @}
TEST(PhmSignalHandler_UT, ignoreTerminationSignals_Test)
{
    // Normal behaviour of sigaction
    s_mockSigactionSimulateErrorForSignal = SIGWINCH;
    EXPECT_TRUE(PhmSignalHandler::ignoreTerminationSignals());

#if defined(__QNXNTO__)
    EXPECT_EQ(s_passedSigaction.sa_handler, static_cast<__sa_handler_func_t*>(SIG_IGN));
#else
    EXPECT_EQ(s_passedSigaction.sa_handler, static_cast<__sighandler_t>(SIG_IGN));
#endif
    EXPECT_EQ(s_passedSigaction.sa_flags, 0);

    // check for simulate sigaction failure while Registering the signal
    const std::vector<int> signalNames{SIGINT, SIGTERM};
    for (const auto signal : signalNames)
    {
        s_mockSigactionSimulateErrorForSignal = signal;
        EXPECT_FALSE(PhmSignalHandler::ignoreTerminationSignals());
    }
}

/// @page PhmSignalHandlerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify ignoreTerminationSignals returns false if sigemptyset fails**
///
/// ============ ======================================================== ===================================
///  Test Step   Description                                                Expected result
/// ============ ======================================================== ===================================
///      1       |  Invoke ignoreTerminationSignals with unsuccessful     | ignoreTerminationSignals()
///              |  sigemptyset call                                      | returns false
/// ============ ======================================================== ===================================
///
/// @endverbatim
/// @}
TEST(PhmSignalHandler_UT, ignoreTerminationSignals_FailingSigemptyset)
{
    s_mockSigEmptySetReturnCode = 1;
    EXPECT_FALSE(PhmSignalHandler::ignoreTerminationSignals());
    s_mockSigEmptySetReturnCode = 0;
}

}  // namespace unittests
}  // namespace tests

// main function of test script
int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
