//================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------
// \copyright (c) 2020-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//================================================================================

#include "bosch/vrte/saf/common/PhmSignalHandler.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest-spi.h"
#include "gtest/gtest.h"
#include "posix/MockSignalLibrary.hpp"

using namespace bosch::vrte::saf::common;

namespace tests
{
namespace unittests
{

// clang-format off
/// @brief Unit Test for sigHandler function of PhmSignalHandler
///
/// @page PhmSignalHandlerUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: PhmSignalHandler_UT
///     :id: TS_CT_TS_UT_PHMSIGNALHANDLER
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_COMMON
///     :tags:
///         test_equi_class,
///         test_boundary,
///         no_test_req_based,
///         test_interface,
///         test_fault_inj
///
///     **Test Scope**
///
///         Verify the functional behavior of PhmSignalHandler on a class level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for csignal functions.
///
///      **Test Method Rationales**
///
///        +----------------------------+-----------------+----------------------------------+-------------------------------------------------------------------+
///        | Function                   | Test Method     | Type,Partition,Values            | Test case reference                                               |
///        +----------------------------+-----------------+----------------------------------+-------------------------------------------------------------------+
///        | sigHandler(signo)          | Equivalence,    | | - Signal                       | | `VerifySigHandler`_                                             |
///        |                            | Boundary,       | |   - termination signals        | |                                                                 |
///        |                            | Interface       | |   - non-termination signals    | |                                                                 |
///        |                            |                 | |   - min: integer min           | |                                                                 |
///        |                            |                 | |   - max: integer max           | |                                                                 |
///        +----------------------------+-----------------+----------------------------------+-------------------------------------------------------------------+
///        | registerHandler()          | Equivalence,    | | - Signal                       | |                                                                 |
///        |                            | Interface,      | |   - termination signals        | | `VerifyRegisterHandlerPositiveTest`_                            |
///        |                            | Fault Injection | |   - non-termination signals    | | `VerifyRegisterHandlerPositiveTest`_                            |
///        |                            |                 | |   - Error: failing sigemptyset | | `VerifyRegisterHandlerNegativeTestFailingSigEmptySet`_          |
///        |                            |                 | |   - Error: failing sigaction   | | `VerifyRegisterHandlerNegativeTestFailingSigAction`_            |
///        +----------------------------+-----------------+----------------------------------+-------------------------------------------------------------------+
///        | ignoreTerminationSignals() | Equivalence,    | | - Signal                       | |                                                                 |
///        |                            | Interface,      | |   - termination signals        | | `VerifyIgnoreTerminationSignalsPositiveTest`_                   |
///        |                            | Fault Injection | |   - non-termination signals    | | `VerifyIgnoreTerminationSignalsPositiveTest`_                   |
///        |                            |                 | |   - Error: failing sigemptyset | | `VerifyIgnoreTerminationSignalsNegativeTestFailingSigEmptySet`_ |
///        |                            |                 | |   - Error: failing sigaction   | | `VerifyIgnoreTerminationSignalsNegativeTestFailingSigAction`_   |
///        +----------------------------+-----------------+----------------------------------+-------------------------------------------------------------------+
///
///        .. note::
///
///            - As there are no dedicated requirements for this data structure, requirements based testing method is not applicable.
///            - Termination signals refer to SIGTERM and SIGINT.
///            - Non-termination signals may be dependent on OS and refer to other signals such as SIGWINCH. Please refer 
///              OS documentation for further details.
///
///     **Test cases**
///
///     .. doxygenpage:: PhmSignalHandlerUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on
namespace
{
std::vector<int> terminateSignals{SIGINT, SIGTERM};
#if defined(__QNXNTO__)
std::vector<int> ignoredSignals{/*defined signals*/
                                SIGHUP, SIGQUIT, SIGILL, SIGTRAP, SIGIOT, SIGABRT, SIGEMT, SIGDEADLK, SIGFPE, SIGKILL,
                                SIGBUS, SIGSEGV, SIGSYS, SIGPIPE, SIGCHLD, SIGPWR, SIGWINCH, SIGURG, SIGSTOP, SIGTSTP,
                                SIGCONT, SIGTTIN, SIGTTOU, SIGXCPU, SIGXFSZ, SIGUSR1, SIGUSR2, SIGALRM, SIGIO, SIGPROF,
                                SIGVTALRM,
                                /*boundary*/
                                INT_MIN, INT_MAX};
#else
std::vector<int> ignoredSignals{/*defined signals*/
                                SIGHUP, SIGQUIT, SIGILL, SIGTRAP, SIGIOT, SIGABRT, SIGFPE, SIGKILL, SIGBUS, SIGSEGV,
                                SIGSYS, SIGPIPE, SIGCHLD, SIGPWR, SIGWINCH, SIGURG, SIGSTOP, SIGTSTP, SIGCONT, SIGTTIN,
                                SIGTTOU, SIGXCPU, SIGXFSZ, SIGUSR1, SIGUSR2, SIGALRM, SIGIO, SIGPROF, SIGVTALRM,
                                /*boundary*/
                                INT_MIN, INT_MAX};
#endif
}  // namespace

class PhmSignalHandler_UT : public ::testing::Test
{
public:
    PhmSignalHandler_UT()
    {
    }
    void SetUp() override
    {
        // reset mocks before new tests
        s_mockSigactionSimulateErrorForSignal = -1;
        s_mockSigEmptySetReturnCode = 0;
    }
    void TearDown() override
    {
    }
    ~PhmSignalHandler_UT()
    {
    }
};

class PhmSignalHandler_UT_parameterized
    : public ::testing::WithParamInterface<std::tuple<std::string, std::vector<int>, bool>>,
      public PhmSignalHandler_UT
{
};

INSTANTIATE_TEST_SUITE_P(PhmSignalHandlerTests, PhmSignalHandler_UT_parameterized,
                         testing::Values(std::make_tuple(/*testname*/ "IgnoredSignals", /*inputSignals*/ ignoredSignals,
                                                         /*isTerminated*/ false),
                                         std::make_tuple(/*testname*/ "TerminateSignals",
                                                         /*inputSignals*/ terminateSignals, /*isTerminated*/ true)),
                         [](const ::testing::TestParamInfo<PhmSignalHandler_UT_parameterized::ParamType>& info) {
                             return std::get<0>(info.param);
                         });

/// @page PhmSignalHandlerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifySigHandler`
///
/// ========== ================================================================ ======================================
/// Test Step   Description                                                      Expected result
/// ========== ================================================================ ======================================
///   RUN 1    | Pass all signals which don't request rb-phmd termination       | PhmSignalHandler::
///            |                                                                | receivedTerminationSignal is not set
///   RUN 2    | Pass all signals which request rb-phmd termination             | PhmSignalHandler::
///            |                                                                | receivedTerminationSignal is set
/// ========== ================================================================ ======================================
///
/// @endverbatim
/// @}
TEST_P(PhmSignalHandler_UT_parameterized, VerifySigHandler)
{
    auto& testSignals{std::get<1>(GetParam())};
    auto isTerminationSignal{std::get<2>(GetParam())};

    for (auto testSignal : testSignals)
    {
        PhmSignalHandler::receivedTerminationSignal = false;  // reset before test
        PhmSignalHandler::sigHandler(testSignal);
        EXPECT_EQ(PhmSignalHandler::receivedTerminationSignal, isTerminationSignal);
    }
}

/// @page PhmSignalHandlerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyRegisterHandlerPositiveTest`
///
/// ============ ======================================================== ===================================
///  Test Step   Description                                                Expected result
/// ============ ======================================================== ===================================
///      1       | Simulate successful sigaction and sigemptyset calls.   | registerHandler() returns TRUE
///              | Call registerHandler().                                |
/// ============ ======================================================== ===================================
///
/// @endverbatim
/// @}
TEST_F(PhmSignalHandler_UT, VerifyRegisterHandlerPositiveTest)
{
    // 1
    EXPECT_TRUE(PhmSignalHandler::registerHandler());

    // "__sa_handler_func_t" does not name a type in Linux
#if defined(__QNXNTO__)
    EXPECT_EQ(s_passedSigaction.sa_handler, static_cast<__sa_handler_func_t*>(PhmSignalHandler::sigHandler));
#else
    EXPECT_EQ(s_passedSigaction.sa_handler, static_cast<__sighandler_t>(PhmSignalHandler::sigHandler));
#endif
    EXPECT_EQ(s_passedSigaction.sa_flags, 0);
}

/// @page PhmSignalHandlerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyRegisterHandlerNegativeTestFailingSigAction`
///
/// ========== =============================================================== ===================================
/// Test Step   Description                                                     Expected result
/// ========== =============================================================== ===================================
///   RUN 1    | Pass all signals which don't request rb-phmd termination.     | registerHandler() returns TRUE.
///            | Simulate a failure in sigaction function.                     | Error has no impact.
///   RUN 2    | Pass all signals which request rb-phmd termination.           | registerHandler() returns FALSE.
///            | Simulate a failure in sigaction function.                     |
/// ========== =============================================================== ===================================
///
/// @endverbatim
/// @}
TEST_P(PhmSignalHandler_UT_parameterized, VerifyRegisterHandlerNegativeTestFailingSigAction)
{
    auto& testSignals{std::get<1>(GetParam())};
    auto isTerminationSignal{std::get<2>(GetParam())};

    for (const auto testSignal : testSignals)
    {
        s_mockSigactionSimulateErrorForSignal = testSignal;
        if (isTerminationSignal)
        {
            EXPECT_FALSE(PhmSignalHandler::registerHandler());
        }
        else
        {
            EXPECT_TRUE(PhmSignalHandler::registerHandler());
        }

        // "__sa_handler_func_t" does not name a type in Linux
#if defined(__QNXNTO__)
        EXPECT_EQ(s_passedSigaction.sa_handler, static_cast<__sa_handler_func_t*>(PhmSignalHandler::sigHandler));
#else
        EXPECT_EQ(s_passedSigaction.sa_handler, static_cast<__sighandler_t>(PhmSignalHandler::sigHandler));
#endif
        EXPECT_EQ(s_passedSigaction.sa_flags, 0);
    }
}

/// @page PhmSignalHandlerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyRegisterHandlerNegativeTestFailingSigEmptySet`
///
/// ============ ======================================================== ===================================
///  Test Step   Description                                                Expected result
/// ============ ======================================================== ===================================
///      1       | Invoke registerHandler with unsuccessful               | registerHandler() returns FALSE.
///              | sigemptyset call                                       |
/// ============ ======================================================== ===================================
///
/// @endverbatim
/// @}
TEST_F(PhmSignalHandler_UT, VerifyRegisterHandlerNegativeTestFailingSigEmptySet)
{
    s_mockSigEmptySetReturnCode = 1;
    EXPECT_FALSE(PhmSignalHandler::registerHandler());
}

/// @page PhmSignalHandlerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyIgnoreTerminationSignalsPositiveTest`
///
/// ============ ======================================================== ===================================
///  Test Step   Description                                                Expected result
/// ============ ======================================================== ===================================
///      1       | Simulate successful sigaction and sigemptyset calls.   | ignoreTerminationSignals()
///              | Call ignoreTerminationSignals().                       | returns TRUE
/// ============ ======================================================== ===================================
///
/// @endverbatim
/// @}
TEST_F(PhmSignalHandler_UT, VerifyIgnoreTerminationSignalsPositiveTest)
{
    EXPECT_TRUE(PhmSignalHandler::ignoreTerminationSignals());

    // "__sa_handler_func_t" does not name a type in Linux
#if defined(__QNXNTO__)
    EXPECT_EQ(s_passedSigaction.sa_handler, static_cast<__sa_handler_func_t*>(SIG_IGN));
#else
    EXPECT_EQ(s_passedSigaction.sa_handler, static_cast<__sighandler_t>(SIG_IGN));
#endif
    EXPECT_EQ(s_passedSigaction.sa_flags, 0);
}

/// @page PhmSignalHandlerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyIgnoreTerminationSignalsNegativeTestFailingSigAction`
///
/// ========== =============================================================== ====================================
/// Test Step   Description                                                     Expected result
/// ========== =============================================================== ====================================
///   RUN 1    | Pass all signals which don't request rb-phmd termination.     | ignoreTerminationSignals()
///            | Simulate a failure in sigaction function.                     | returns TRUE. Error has no impact.
///   RUN 2    | Pass all signals which request rb-phmd termination.           | ignoreTerminationSignals()
///            | Simulate a failure in sigaction function.                     | returns FALSE.
/// ========== =============================================================== ====================================
///
/// @endverbatim
/// @}
TEST_P(PhmSignalHandler_UT_parameterized, VerifyIgnoreTerminationSignalsNegativeTestFailingSigAction)
{
    auto& testSignals{std::get<1>(GetParam())};
    auto isTerminationSignal{std::get<2>(GetParam())};

    for (const auto testSignal : testSignals)
    {
        s_mockSigactionSimulateErrorForSignal = testSignal;
        if (isTerminationSignal)
        {
            EXPECT_FALSE(PhmSignalHandler::ignoreTerminationSignals());
        }
        else
        {
            EXPECT_TRUE(PhmSignalHandler::ignoreTerminationSignals());
        }

        // "__sa_handler_func_t" does not name a type in Linux
#if defined(__QNXNTO__)
        EXPECT_EQ(s_passedSigaction.sa_handler, static_cast<__sa_handler_func_t*>(SIG_IGN));
#else
        EXPECT_EQ(s_passedSigaction.sa_handler, static_cast<__sighandler_t>(SIG_IGN));
#endif
        EXPECT_EQ(s_passedSigaction.sa_flags, 0);
    }
}

/// @page PhmSignalHandlerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyIgnoreTerminationSignalsNegativeTestFailingSigEmptySet`
///
/// ============ ======================================================== ===================================
///  Test Step   Description                                                Expected result
/// ============ ======================================================== ===================================
///      1       | Invoke registerHandler with unsuccessful               | ignoreTerminationSignals()
///              | sigemptyset call                                       | returns FALSE.
/// ============ ======================================================== ===================================
///
/// @endverbatim
/// @}
TEST_F(PhmSignalHandler_UT, VerifyIgnoreTerminationSignalsNegativeTestFailingSigEmptySet)
{
    s_mockSigEmptySetReturnCode = 1;
    EXPECT_FALSE(PhmSignalHandler::ignoreTerminationSignals());
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
