//==============================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

// clang-format off
#include "mockins/pipc/utils/Semaphore.hpp"
// clang-format on
#include "ara/com/com_error_domain.h"
#include "ara/core/core_error_domain.h"
#include "fakes/com/someip/logger/someip_log.hpp"
#include "mockins/ara/core/initialization.h"
#include "mockins/ara/exec/execution_client.h"
#include "mockins/com/someip/gateway/Gateway.hpp"
#include "stubs/ara/log/logger.h"
#include "stubs/ara/runtime.h"
#include "stubs/std/signal.h"

#define signal Stub_signal
#define main tsmain
#include "main.cpp"
#undef main
#undef signal

#include "gtest/gtest.h"
using namespace ::testing;
using namespace ::ara::core;
using namespace ::ara::com;
using namespace ::ara::exec;
using namespace ::com::someip;

namespace com
{
namespace someip
{
namespace testing
{
/// @defgroup Gateway_Main_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Gateway_Main_UT
///     :id: TS_UT_Gateway_Main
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
///     .. doxygengroup:: Gateway_Main_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class Gateway_Main_UT : public ::testing::Test
{
protected:
    Gateway_Main_UT()
    {
        Mock_Signal_ptr                = std::make_unique<Mock_signal>();
        Mock_AraCoreInitialization_ptr = std::make_unique<Mock_AraCoreInitialization>();
        Mock_Gateway_ptr               = std::make_unique<Mock_Gateway>();
        Mock_ExecutionClient_ptr       = std::make_unique<Mock_ExecutionClient>();
    }
};

/// @addtogroup Gateway_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to succeed
///  #. Mock signal(SIGTERM) to succeed
///  #. Mock Initialize to succeed
///  #. Mock Gateway constructor to succeed
///  #. Mock ExecutionClient ReportExecutionState to succeed
///  #. Mock Semaphore wait to call sig_handlerGateway
///  #. Mock Deinitialize to succeed
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 0.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) to be called
///  #. Expect Initialize to be called
///  #. Expect Gateway constructor to be called
///  #. Expect Gateway start, stop, doRegistration and doUnregistration to be called
///  #. Expect Runtime threadSync to be called
///  #. Expect Semaphore wait and post to be called
///  #. Expect ExecutionClient ReportExecutionState to be called
///  #. Expect Deinitialize to be called
///
/// @endverbatim
TEST_F(Gateway_Main_UT, Main_Ok)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerGateway)).WillOnce(Return(sig_handlerGateway));
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerGateway)).WillOnce(Return(sig_handlerGateway));
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(*Mock_Gateway_ptr, construct()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, doRegistration()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, start()).Times(1);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ExecutionState::kRunning))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(stopSignalGateway, wait()).WillOnce([]() { sig_handlerGateway(SIGINT); });
    EXPECT_CALL(stopSignalGateway, post()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, stop()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, doUnregistration()).Times(1);
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync()).Times(1);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).WillOnce(Return(ara::core::Result<void>()));

    EXPECT_EQ(tsmain(0, nullptr), 0);
}

/// @addtogroup Gateway_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main with real IAM.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to succeed
///  #. Mock signal(SIGTERM) to succeed
///  #. Mock Initialize to succeed
///  #. Mock Gateway constructor to succeed
///  #. Mock ExecutionClient ReportExecutionState to succeed
///  #. Mock Semaphore wait to call sig_handlerGateway
///  #. Mock Deinitialize to succeed
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 0.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) to be called
///  #. Expect Initialize to be called
///  #. Expect Gateway constructor to be called
///  #. Expect Gateway start, stop, doRegistration and doUnregistration to be called
///  #. Expect Runtime threadSync to be called
///  #. Expect Semaphore wait and post to be called
///  #. Expect ExecutionClient ReportExecutionState to be called
///  #. Expect Deinitialize to be called
///
/// @endverbatim
TEST_F(Gateway_Main_UT, Main_Ok_Real_Iam)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerGateway)).WillOnce(Return(sig_handlerGateway));
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerGateway)).WillOnce(Return(sig_handlerGateway));
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(*Mock_Gateway_ptr, construct()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, doRegistration()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, start()).Times(1);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ExecutionState::kRunning))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(stopSignalGateway, wait()).WillOnce([]() { sig_handlerGateway(SIGINT); });
    EXPECT_CALL(stopSignalGateway, post()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, stop()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, doUnregistration()).Times(1);
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync()).Times(1);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).WillOnce(Return(ara::core::Result<void>()));

    char* argv[2]{0};
    argv[1] = new char[256]{0};
    strcpy(argv[1], "--use-iam");

    EXPECT_EQ(tsmain(2, argv), 0);

    delete[] argv[1];
}

/// @addtogroup Gateway_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main, fail signal SIGINT.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to fail
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 1.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) not to be called
///  #. Expect Initialize not to be called
///  #. Expect Gateway constructor not to be called
///  #. Expect Gateway start, stop, doRegistration and doUnregistration not to be called
///  #. Expect Runtime threadSync not to be called
///  #. Expect Semaphore wait and post not to be called
///  #. Expect ExecutionClient ReportExecutionState not to be called
///  #. Expect Deinitialize not to be called
///
/// @endverbatim
TEST_F(Gateway_Main_UT, Main_siganlSIGINTFail)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerGateway)).WillOnce(Return(SIG_ERR));

    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerGateway)).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, construct()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, doRegistration()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, start()).Times(0);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ExecutionState::kRunning)).Times(0);
    EXPECT_CALL(stopSignalGateway, wait()).Times(0);
    EXPECT_CALL(stopSignalGateway, post()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, stop()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, doUnregistration()).Times(0);
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).Times(0);

    EXPECT_EQ(tsmain(0, nullptr), 1);
}

/// @addtogroup Gateway_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main, fail signal SIGTERM.**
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
///  #. Expect Initialize not to be called
///  #. Expect Gateway constructor not to be called
///  #. Expect Gateway start, stop, doRegistration and doUnregistration not to be called
///  #. Expect Runtime threadSync not to be called
///  #. Expect Semaphore wait and post not to be called
///  #. Expect ExecutionClient ReportExecutionState not to be called
///  #. Expect Deinitialize not to be called
///
/// @endverbatim
TEST_F(Gateway_Main_UT, Main_siganlSIGTERMFail)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerGateway)).WillOnce(Return(sig_handlerGateway));

    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerGateway)).WillOnce(Return(SIG_ERR));

    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, construct()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, doRegistration()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, start()).Times(0);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ExecutionState::kRunning)).Times(0);
    EXPECT_CALL(stopSignalGateway, wait()).Times(0);
    EXPECT_CALL(stopSignalGateway, post()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, stop()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, doUnregistration()).Times(0);
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).Times(0);

    EXPECT_EQ(tsmain(0, nullptr), 1);
}

/// @addtogroup Gateway_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main, fail Initialize.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to succeed
///  #. Mock signal(SIGTERM) to succeed
///  #. Mock Initialize to fail
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 1.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) to be called
///  #. Expect Initialize to be called
///  #. Expect Gateway constructor not to be called
///  #. Expect Gateway start, stop, doRegistration and doUnregistration not to be called
///  #. Expect Runtime threadSync not to be called
///  #. Expect Semaphore wait and post not to be called
///  #. Expect ExecutionClient ReportExecutionState not to be called
///  #. Expect Deinitialize not to be called
///
/// @endverbatim
TEST_F(Gateway_Main_UT, Main_AraCoreInitializeFail)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerGateway)).WillOnce(Return(sig_handlerGateway));
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerGateway)).WillOnce(Return(sig_handlerGateway));

    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize())
        .WillOnce(Return(ara::core::Result<void>(CoreErrc::kInvalidArgument)));

    EXPECT_CALL(*Mock_Gateway_ptr, construct()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, doRegistration()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, start()).Times(0);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ExecutionState::kRunning)).Times(0);
    EXPECT_CALL(stopSignalGateway, wait()).Times(0);
    EXPECT_CALL(stopSignalGateway, post()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, stop()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, doUnregistration()).Times(0);
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).Times(0);

    EXPECT_EQ(tsmain(0, nullptr), 1);
}

/// @addtogroup Gateway_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main, fail Gateway.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to succeed
///  #. Mock signal(SIGTERM) to succeed
///  #. Mock Initialize to succeed
///  #. Mock Gateway constructor to fail
///  #. Mock Deinitialize to succeed
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 1.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) to be called
///  #. Expect Initialize to be called
///  #. Expect Gateway constructor to be called
///  #. Expect Gateway start, stop, doRegistration and doUnregistration not to be called
///  #. Expect Runtime threadSync not to be called
///  #. Expect Semaphore wait and post not to be called
///  #. Expect ExecutionClient ReportExecutionState not to be called
///  #. Expect Deinitialize to be called
///
/// @endverbatim
TEST_F(Gateway_Main_UT, Main_GatewayFail)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerGateway)).WillOnce(Return(sig_handlerGateway));
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerGateway)).WillOnce(Return(sig_handlerGateway));
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).WillOnce(Return(ara::core::Result<void>()));

    EXPECT_CALL(*Mock_Gateway_ptr, construct())
        .WillOnce(Throw(ara::core::Exception(ComErrc::kInvalidInstanceIdentifierString)));

    EXPECT_CALL(*Mock_Gateway_ptr, doRegistration()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, start()).Times(0);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ExecutionState::kRunning)).Times(0);
    EXPECT_CALL(stopSignalGateway, wait()).Times(0);
    EXPECT_CALL(stopSignalGateway, post()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, stop()).Times(0);
    EXPECT_CALL(*Mock_Gateway_ptr, doUnregistration()).Times(0);
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync()).Times(0);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).WillOnce(Return(ara::core::Result<void>()));

    EXPECT_EQ(tsmain(0, nullptr), 1);
}

/// @addtogroup Gateway_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main, fail ExecutionClient.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to succeed
///  #. Mock signal(SIGTERM) to succeed
///  #. Mock Initialize to succeed
///  #. Mock Gateway constructor to succeed
///  #. Mock ExecutionClient ReportExecutionState to fail
///  #. Mock Semaphore wait to call sig_handlerGateway
///  #. Mock Deinitialize to succeed
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 0.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) to be called
///  #. Expect Initialize to be called
///  #. Expect Gateway constructor to be called
///  #. Expect Gateway start, stop, doRegistration and doUnregistration to be called
///  #. Expect Runtime threadSync to be called
///  #. Expect Semaphore wait and post to be called
///  #. Expect ExecutionClient ReportExecutionState to be called
///  #. Expect Deinitialize to be called
///
/// @endverbatim
TEST_F(Gateway_Main_UT, Main_ExecutionClientFail)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerGateway)).WillOnce(Return(sig_handlerGateway));
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerGateway)).WillOnce(Return(sig_handlerGateway));
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(*Mock_Gateway_ptr, construct()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, doRegistration()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, start()).Times(1);

    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ExecutionState::kRunning))
        .WillOnce(Return(ara::core::Result<void>(CoreErrc::kInvalidArgument)));

    EXPECT_CALL(stopSignalGateway, wait()).WillOnce([]() { sig_handlerGateway(SIGINT); });
    EXPECT_CALL(stopSignalGateway, post()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, stop()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, doUnregistration()).Times(1);
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync()).Times(1);
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize()).WillOnce(Return(ara::core::Result<void>()));

    EXPECT_EQ(tsmain(0, nullptr), 0);
}

/// @addtogroup Gateway_Main_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test main, fail Deinitialize.**
///
/// **Test Steps**
///  #. Mock signal(SIGINT) to succeed
///  #. Mock signal(SIGTERM) to succeed
///  #. Mock Initialize to succeed
///  #. Mock Gateway constructor to succeed
///  #. Mock ExecutionClient ReportExecutionState to succeed
///  #. Mock Semaphore wait to call sig_handlerGateway
///  #. Mock Deinitialize to fail
///  #. Call main
///
/// **Expected Result**
///  #. Expect main to return 1.
///  #. Expect signal(SIGINT) to be called
///  #. Expect signal(SIGTERM) to be called
///  #. Expect Initialize to be called
///  #. Expect Gateway constructor to be called
///  #. Expect Gateway start, stop, doRegistration and doUnregistration to be called
///  #. Expect Runtime threadSync to be called
///  #. Expect Semaphore wait and post to be called
///  #. Expect ExecutionClient ReportExecutionState to be called
///  #. Expect Deinitialize to be called
///
/// @endverbatim
TEST_F(Gateway_Main_UT, Main_AraCoreDeinitializeFail)
{
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGINT, sig_handlerGateway)).WillOnce(Return(sig_handlerGateway));
    EXPECT_CALL(*Mock_Signal_ptr, signal(SIGTERM, sig_handlerGateway)).WillOnce(Return(sig_handlerGateway));
    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Initialize()).WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(*Mock_Gateway_ptr, construct()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, doRegistration()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, start()).Times(1);
    EXPECT_CALL(*Mock_ExecutionClient_ptr, ReportExecutionState(ExecutionState::kRunning))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(stopSignalGateway, wait()).WillOnce([]() { sig_handlerGateway(SIGINT); });
    EXPECT_CALL(stopSignalGateway, post()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, stop()).Times(1);
    EXPECT_CALL(*Mock_Gateway_ptr, doUnregistration()).Times(1);
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync()).Times(1);

    EXPECT_CALL(*Mock_AraCoreInitialization_ptr, Deinitialize())
        .WillOnce(Return(ara::core::Result<void>(CoreErrc::kInvalidArgument)));

    EXPECT_EQ(tsmain(0, nullptr), 1);
}

} // namespace testing
} // namespace someip
} // namespace com
