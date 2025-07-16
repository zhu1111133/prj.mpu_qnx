//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/utils/Semaphore.hpp"
//
#include "mockins/ara/core/initialization.h"
#include "mockins/ara/exec/execution_client.h"
#include "mockins/ara/iam/iam.hpp"
#include "mockins/daemon/AraOnPipcDaemon.hpp"

// other includes
#include "ara/com/com_error_domain.h"
#include "ara/core/core_error_domain.h"
#include "stubs/ara/log/logger.h"
#include "stubs/std/signal.h"

#include <gtest/gtest.h>

#define signal Stub_signal
#define main mainUt
#include "main.cpp"
#undef signal
#undef main

using namespace ::testing;
using namespace ::ara::core;
using namespace ::ara::exec;

namespace com
{
namespace daemon
{
namespace testing
{
/// @defgroup AraOnPipcDaemon_Main_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: AraOnPipcDaemon_Main_UT
///     :id: TS_UT_AraOnPipcDaemon_Main
///     :status: accepted
///     :tests: SC_COM_SIPGW_GATEWAY
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of main.
///
///     **Test Design**
///
///         Call the main function.
///
///     .. doxygengroup:: AraOnPipcDaemon_Main_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class Daemon_Main_UT : public ::testing::Test
{
protected:
    Daemon_Main_UT()
    {
        Mock_Signal_ptr                = std::make_unique<Mock_signal>();
        Mock_AraCoreInitialization_ptr = std::make_unique<ara::core::mock::Mock_AraCoreInitialization>();
        Mock_AraOnPipcDaemon_ptr       = std::make_unique<com::daemon::mock::Mock_AraOnPipcDaemon>(nullptr);
        Mock_ExecutionClient_ptr       = std::make_unique<ara::exec::mock::Mock_ExecutionClient>();
    }
};

/// @addtogroup AraOnPipcDaemon_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to succeed
///  #. Mock signal(SIGTERM) to succeed
///  #. Mock Semaphore post to be called once
///  #. Mock Initialize to succeed
///  #. Mock construct to be called once
///  #. Mock ExecutionClient ReportExecutionState to succeed
///  #. Mock AraOnPipcDaemon start to be called once
///  #. Mock Semaphore wait to call sig_handlerGateway
///  #. Mock AraOnPipcDaemon stop to be called once
///  #. Mock Deinitialize to succeed
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 0.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) to be called
///  #. Expect AraOnPipcDaemon start, stop to be called
///  #. Expect Semaphore wait and post to be called
///  #. Expect ExecutionClient ReportExecutionState to be called
///  #. Expect Deinitialize to be called
///
/// @endverbatim
TEST_F(Daemon_Main_UT, Main_Ok)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerDaemon)).WillOnce(Return(sig_handlerDaemon));
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerDaemon)).WillOnce(Return(sig_handlerDaemon));
    EXPECT_CALL(stopSignalDaemon, post()).Times(1);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, construct()).Times(1);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, start()).Times(1);
    EXPECT_CALL(stopSignalDaemon, wait()).WillOnce([]() { sig_handlerDaemon(SIGINT); });
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, stop()).Times(1);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).WillOnce(Return(ara::core::Result<void>()));
    EXPECT_EQ(mainUt(0, nullptr), 0);
}

/// @addtogroup AraOnPipcDaemon_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main with real Iam.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to succeed
///  #. Mock signal(SIGTERM) to succeed
///  #. Mock Semaphore post to be called once
///  #. Mock Initialize to succeed
///  #. Mock construct to be called once
///  #. Mock ExecutionClient ReportExecutionState to succeed
///  #. Mock AraOnPipcDaemon start to be called once
///  #. Mock Semaphore wait to call sig_handlerGateway
///  #. Mock AraOnPipcDaemon stop to be called once
///  #. Mock Deinitialize to succeed
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 0.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) to be called
///  #. Expect AraOnPipcDaemon start, stop to be called
///  #. Expect Semaphore wait and post to be called
///  #. Expect ExecutionClient ReportExecutionState to be called
///  #. Expect Deinitialize to be called
///
/// @endverbatim
TEST_F(Daemon_Main_UT, Main_Ok_Real_Iam)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerDaemon)).WillOnce(Return(sig_handlerDaemon));
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerDaemon)).WillOnce(Return(sig_handlerDaemon));
    EXPECT_CALL(stopSignalDaemon, post()).Times(1);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, construct()).Times(1);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, start()).Times(1);
    EXPECT_CALL(stopSignalDaemon, wait()).WillOnce([]() { sig_handlerDaemon(SIGINT); });
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, stop()).Times(1);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).WillOnce(Return(ara::core::Result<void>()));
    char* argv[2]{0};
    argv[1] = new char[256]{0};
    strcpy(argv[1], "--use-iam");
    EXPECT_EQ(mainUt(2, argv), 0);

    delete[] argv[1];
}

/// @addtogroup AraOnPipcDaemon_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main fail SIGINT.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to fail
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 1.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) not to be called
///  #. Expect AraOnPipcDaemon start, stop not to be called
///  #. Expect Semaphore wait and post not to be called
///  #. Expect ExecutionClient ReportExecutionState not to be called
///  #. Expect Deinitialize not to be called
///
/// @endverbatim
TEST_F(Daemon_Main_UT, Main_SIGINT_Err)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerDaemon)).WillOnce(Return(SIG_ERR));

    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerDaemon)).Times(0);
    EXPECT_CALL(stopSignalDaemon, post()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).Times(0);
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, construct()).Times(0);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ara::exec::ExecutionState::kRunning)).Times(0);
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, start()).Times(0);
    EXPECT_CALL(stopSignalDaemon, wait()).Times(0);
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, stop()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).Times(0);

    EXPECT_EQ(mainUt(0, nullptr), 1);
}

/// @addtogroup AraOnPipcDaemon_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main fail SIGTERM.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to succeed
///  #. Mock signal(SIGTERM) to fail
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 1.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) to be called
///  #. Expect AraOnPipcDaemon start, stop not to be called
///  #. Expect Semaphore wait and post not to be called
///  #. Expect ExecutionClient ReportExecutionState not to be called
///  #. Expect Deinitialize not to be called
///
/// @endverbatim
TEST_F(Daemon_Main_UT, Main_SIGTERM_Err)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerDaemon)).WillOnce(Return(sig_handlerDaemon));
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerDaemon)).WillOnce(Return(SIG_ERR));

    EXPECT_CALL(stopSignalDaemon, post()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).Times(0);
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, construct()).Times(0);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ara::exec::ExecutionState::kRunning)).Times(0);
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, start()).Times(0);
    EXPECT_CALL(stopSignalDaemon, wait()).Times(0);
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, stop()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).Times(0);

    EXPECT_EQ(mainUt(0, nullptr), 1);
}

/// @addtogroup AraOnPipcDaemon_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main Initialize fail.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to succeed
///  #. Mock signal(SIGTERM) to succeed
///  #. Mock Semaphore post to be called once
///  #. Mock Initialize to fail
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 1.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) to be called
///  #. Expect AraOnPipcDaemon start, stop not to be called
///  #. Expect Semaphore wait and post not to be called
///  #. Expect ExecutionClient ReportExecutionState not to be called
///  #. Expect Deinitialize not to be called
///
/// @endverbatim
TEST_F(Daemon_Main_UT, Main_Initialize_Err)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerDaemon)).WillOnce(Return(sig_handlerDaemon));
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerDaemon)).WillOnce(Return(sig_handlerDaemon));
    EXPECT_CALL(stopSignalDaemon, post()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize())
        .WillOnce(Return(ara::core::Result<void>(CoreErrc::kInvalidArgument)));

    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, construct()).Times(0);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ara::exec::ExecutionState::kRunning)).Times(0);
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, start()).Times(0);
    EXPECT_CALL(stopSignalDaemon, wait()).Times(0);
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, stop()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).Times(0);

    EXPECT_EQ(mainUt(0, nullptr), 1);
}

/// @addtogroup AraOnPipcDaemon_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main ReportExecutionState fail.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to succeed
///  #. Mock signal(SIGTERM) to succeed
///  #. Mock Semaphore post to be called once
///  #. Mock Initialize to succeed
///  #. Mock construct to be called once
///  #. Mock ExecutionClient ReportExecutionState to fail
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 0.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) to be called
///  #. Expect AraOnPipcDaemon start, stop to be called
///  #. Expect Semaphore wait and post to be called
///  #. Expect ExecutionClient ReportExecutionState to be called
///  #. Expect Deinitialize to be called
///
/// @endverbatim
TEST_F(Daemon_Main_UT, Main_ReportExecutionState_Err)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerDaemon)).WillOnce(Return(sig_handlerDaemon));
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerDaemon)).WillOnce(Return(sig_handlerDaemon));
    EXPECT_CALL(stopSignalDaemon, post()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, construct()).Times(1);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .WillOnce(Return(ara::core::Result<void>(CoreErrc::kInvalidArgument)));
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, start()).Times(1);
    EXPECT_CALL(stopSignalDaemon, wait()).Times(1);
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, stop()).Times(1);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).WillOnce(Return(ara::core::Result<void>()));
    EXPECT_EQ(mainUt(0, nullptr), 0);
}

/// @addtogroup AraOnPipcDaemon_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main Deinitialize fail.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to succeed
///  #. Mock signal(SIGTERM) to succeed
///  #. Mock Semaphore post to be called once
///  #. Mock Initialize to succeed
///  #. Mock construct to be called once
///  #. Mock ExecutionClient ReportExecutionState to succeed
///  #. Mock AraOnPipcDaemon start to be called once
///  #. Mock Semaphore wait to call sig_handlerGateway
///  #. Mock AraOnPipcDaemon stop to be called once
///  #. Mock Deinitialize to fail
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 1.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) to be called
///  #. Expect AraOnPipcDaemon start, stop to be called
///  #. Expect Semaphore wait and post to be called
///  #. Expect ExecutionClient ReportExecutionState to be called
///  #. Expect Deinitialize to be called
///
/// @endverbatim
TEST_F(Daemon_Main_UT, Main_Deinitialize_Err)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerDaemon)).WillOnce(Return(sig_handlerDaemon));
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerDaemon)).WillOnce(Return(sig_handlerDaemon));
    EXPECT_CALL(stopSignalDaemon, post()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, construct()).Times(1);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, start()).Times(1);
    EXPECT_CALL(stopSignalDaemon, wait()).Times(1);
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, stop()).Times(1);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize())
        .WillOnce(Return(ara::core::Result<void>(CoreErrc::kInvalidArgument)));
    EXPECT_EQ(mainUt(0, nullptr), 1);
}

/// @addtogroup AraOnPipcDaemon_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main catch exception.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to succeed
///  #. Mock signal(SIGTERM) to succeed
///  #. Mock Semaphore post to be called once
///  #. Mock Initialize to succeed
///  #. Mock construct to throw exception
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 1.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) to be called
///  #. Expect AraOnPipcDaemon start, stop not to be called
///  #. Expect Semaphore wait and post not to be called
///  #. Expect ExecutionClient ReportExecutionState not to be called
///  #. Expect Deinitialize not to be called
///  #. Expect catch the thrown exception
///
/// @endverbatim
TEST_F(Daemon_Main_UT, Main_Exception_Err)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerDaemon)).WillOnce(Return(sig_handlerDaemon));
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerDaemon)).WillOnce(Return(sig_handlerDaemon));
    EXPECT_CALL(stopSignalDaemon, post()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, construct()).WillOnce(Throw(1));
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ara::exec::ExecutionState::kRunning)).Times(0);
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, start()).Times(0);
    EXPECT_CALL(stopSignalDaemon, wait()).Times(0);
    EXPECT_CALL(*Mock_AraOnPipcDaemon_ptr, stop()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).Times(0);

    EXPECT_EQ(mainUt(0, nullptr), 1);
}

} // namespace testing
} // namespace daemon
} // namespace com
