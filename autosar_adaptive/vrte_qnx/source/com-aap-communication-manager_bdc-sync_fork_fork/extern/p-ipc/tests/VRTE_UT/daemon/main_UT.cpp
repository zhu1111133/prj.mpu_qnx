//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Regular includes
#include <gtest/gtest.h>

// Stubs
#include "stubs/Stub_Daemon.hpp"
#include "stubs/Stub_Semaphore.hpp"
#include "stubs/Stub_signal.hpp"

// Unit under Test

#define signal Stub_signal
#define main mainUt
#define Daemon StubDaemon
#define Semaphore StubSemaphore
#include "main.cpp"
#undef Semaphore
#undef Daemon
#undef main
#undef signal

using namespace ::testing;
namespace test
{
namespace daemon_ut
{
class main_UT : public ::testing::Test
{
protected:
    main_UT()
    {
        Mock_Signal_ptr = std::make_unique<Mock_signal>();
    }
};

// clang-format off
/// @defgroup main_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: main_UT
///     :id: TS_UT_main
///     :status: accepted
///     :tests: SC_PIPC_DAEMON
///     :tags: test_interface
///
///     **Test Design**
///
///         Call main and check the results.
///
///     .. doxygengroup:: Main_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on

// clang-format off
/// @addtogroup Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call main function in case of success**
///
/// **Test Steps**
///     #. Call main.
///     #. Check if it works well.
///
/// **Expected Result**
///     #. myDaemon.start is called.
///     #. stopSignal.wait is called.
///     #. stopSignal.post is called.
///     #. myDaemon.stop is called.
///     #. The result is 0.
///
/// @endverbatim
// clang-format on
TEST_F(main_UT, success_case)
{
    EXPECT_EQ(mainUt(), 0);
}

// clang-format off
/// @addtogroup Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call main function in case of fail**
///
/// **Test Steps**
///     #. Call main.
///     #. Check if it works well.
///
/// **Expected Result**
///     #. myDaemon.start is called and throw is occurred.
///     #. The result is 1.
///
/// @endverbatim
// clang-format on
TEST_F(main_UT, fail_case)
{
    EXPECT_EQ(mainUt(), 1);
}

// clang-format off
/// @addtogroup Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call main function with failure on installing signal handlers**
///
/// **Test Steps**
///     #. Call main twice:
///         #. First with error on installing SIGINT handler
///         #. Second with error on installing SIGTERM handler
///
///     #. In each case, check that the return code is set appropiate.
///
/// **Expected Result**
///     #. In the cases above, main will return 1.
///
/// @endverbatim
// clang-format on

TEST_F(main_UT, fail_case_signal_handlers)
{
    // first: call with SIGINT error
    {
        EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sigint_handler)).WillOnce(Return(SIG_ERR));
        EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sigint_handler)).Times(0);
        EXPECT_EQ(mainUt(), 1);
    }

    // second: call with SIGTERM error
    {
        EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sigint_handler)).WillOnce(Return(sigint_handler));
        EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sigint_handler)).WillOnce(Return(SIG_ERR));
        EXPECT_EQ(mainUt(), 1);
    }
}

} // namespace daemon_ut
} // namespace test
