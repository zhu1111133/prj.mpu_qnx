//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#include "signal.h"
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <thread>
#include "StubThread.h"

#define main target_main
#define thread Stub_thread
#include <NetworkManager.cpp>
#undef thread
#undef main

using namespace ::testing;
using ::testing::_;
using namespace nm;

// Flag that control the return value of ReportExecutionState()
bool ara::exec::ExecutionClient::m_ReportExecutionStateWillReturnError = false;

void activeKillSwitch()
{
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    // Enable killSwitch
    signalHandler(SIGTERM);
}

void deactiveKillSwitch()
{
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // Not enable killSwitch
    signalHandler(SIGILL);
}

TEST(NetworkManagerUT, main_success)
{
    // Preparing for target invocation
    EXPECT_CALL(sigemptyset, apply_internal()).WillOnce(Return(0));
    EXPECT_CALL(sigaction, apply_internal()).WillRepeatedly(Return(0));
    EXPECT_CALL(ara::core::Initialize, apply_internal()).WillOnce(Return(ara::core::Result<void>::FromValue()));
    ara::Runtime::Runtime runtime;
    EXPECT_CALL(ara::Runtime::GetInstance, apply_internal()).WillOnce(ReturnRef(runtime));
    EXPECT_CALL(s_configManager, loadConfigFile()).WillOnce(Return(true));
    EXPECT_CALL(ara::core::Deinitialize, apply_internal()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Create a thread to not enable killSwitch
    std::thread deactive_kill_switch(deactiveKillSwitch);

    // Create a thread to enable killSwitch
    std::thread active_kill_switch(activeKillSwitch);

    // Call the target method
    EXPECT_EQ(0, target_main());
    deactive_kill_switch.join();
    active_kill_switch.join();
}

TEST(NetworkManagerUT, main_shallAraCoreInitializeFailed)
{
    EXPECT_CALL(sigemptyset, apply_internal()).WillOnce(Return(0));
    EXPECT_CALL(sigaction, apply_internal()).WillRepeatedly(Return(0));
    EXPECT_CALL(ara::core::Initialize, apply_internal()).WillOnce(Return(
        ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    // Call the target method
    EXPECT_EQ(1, target_main());
}

TEST(NetworkManagerUT, main_shallRegisterSignalFailedReasonSigint)
{
    EXPECT_CALL(sigemptyset, apply_internal()).WillOnce(Return(0));

    // Return -1 on sigaction(SIGINT) in registerSignal()
    EXPECT_CALL(sigaction, apply_internal()).WillOnce(Return(-1)).WillOnce(Return(0));

    EXPECT_CALL(ara::core::Initialize, apply_internal()).WillOnce(Return(ara::core::Result<void>::FromValue()));
    ara::Runtime::Runtime runtime;
    EXPECT_CALL(ara::Runtime::GetInstance, apply_internal()).WillOnce(ReturnRef(runtime));
    EXPECT_CALL(s_configManager, loadConfigFile()).WillOnce(Return(false));
    EXPECT_CALL(ara::core::Deinitialize, apply_internal()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Call the target method
    EXPECT_EQ(1, target_main());
}

TEST(NetworkManagerUT, main_shallRegisterSignalFailedReasonSigterm)
{
    EXPECT_CALL(sigemptyset, apply_internal()).WillOnce(Return(0));

    // Return -1 on sigaction(SIGTERM) in registerSignal()
    EXPECT_CALL(sigaction, apply_internal()).WillOnce(Return(0)).WillOnce(Return(-1));

    EXPECT_CALL(ara::core::Initialize, apply_internal()).WillOnce(Return(ara::core::Result<void>::FromValue()));
    ara::Runtime::Runtime runtime;
    EXPECT_CALL(ara::Runtime::GetInstance, apply_internal()).WillOnce(ReturnRef(runtime));
    EXPECT_CALL(s_configManager, loadConfigFile()).WillOnce(Return(false));
    EXPECT_CALL(ara::core::Deinitialize, apply_internal()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Call the target method
    EXPECT_EQ(1, target_main());
}

TEST(NetworkManagerUT, main_shallRegisterSignalFailedReasonSigintAndSigterm)
{
    EXPECT_CALL(sigemptyset, apply_internal()).WillOnce(Return(0));

    // Returns -1 on sigaction(SIGINT and SIGTERM) in registerSignal()
    EXPECT_CALL(sigaction, apply_internal()).WillRepeatedly(Return(-1));

    EXPECT_CALL(ara::core::Initialize, apply_internal()).WillOnce(Return(ara::core::Result<void>::FromValue()));
    ara::Runtime::Runtime runtime;
    EXPECT_CALL(ara::Runtime::GetInstance, apply_internal()).WillOnce(ReturnRef(runtime));
    EXPECT_CALL(s_configManager, loadConfigFile()).WillOnce(Return(false));
    EXPECT_CALL(ara::core::Deinitialize, apply_internal()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Call the target method
    EXPECT_EQ(1, target_main());
}

TEST(NetworkManagerUT, main_shallLoadConfigFileFailed)
{
    EXPECT_CALL(sigemptyset, apply_internal()).WillOnce(Return(0));
    EXPECT_CALL(sigaction, apply_internal()).WillRepeatedly(Return(0));
    EXPECT_CALL(ara::core::Initialize, apply_internal()).WillOnce(Return(ara::core::Result<void>::FromValue()));
    ara::Runtime::Runtime runtime;
    EXPECT_CALL(ara::Runtime::GetInstance, apply_internal()).WillOnce(ReturnRef(runtime));
    EXPECT_CALL(s_configManager, loadConfigFile()).WillOnce(Return(false));
    EXPECT_CALL(ara::core::Deinitialize, apply_internal()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Call the target method
    EXPECT_EQ(1, target_main());
}

TEST(NetworkManagerUT, main_shallReportExecutionStateFailed)
{
    // Set the flag true so that ReportExecutionState() fails
    ara::exec::ExecutionClient::m_ReportExecutionStateWillReturnError = true;

    EXPECT_CALL(sigemptyset, apply_internal()).WillOnce(Return(0));
    EXPECT_CALL(sigaction, apply_internal()).WillRepeatedly(Return(0));
    EXPECT_CALL(ara::core::Initialize, apply_internal()).WillOnce(Return(ara::core::Result<void>::FromValue()));
    ara::Runtime::Runtime runtime;
    EXPECT_CALL(ara::Runtime::GetInstance, apply_internal()).WillOnce(ReturnRef(runtime));
    EXPECT_CALL(s_configManager, loadConfigFile()).WillOnce(Return(true));
    EXPECT_CALL(ara::core::Deinitialize, apply_internal()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Call the target method
    EXPECT_EQ(0, target_main());
}

TEST(NetworkManagerUT, main_shallAraCoreDeinitializeFailed)
{
    EXPECT_CALL(sigemptyset, apply_internal()).WillOnce(Return(0));
    EXPECT_CALL(sigaction, apply_internal()).WillRepeatedly(Return(0));
    EXPECT_CALL(ara::core::Initialize, apply_internal()).WillOnce(Return(ara::core::Result<void>::FromValue()));
    ara::Runtime::Runtime runtime;
    EXPECT_CALL(ara::Runtime::GetInstance, apply_internal()).WillOnce(ReturnRef(runtime));
    EXPECT_CALL(s_configManager, loadConfigFile()).WillOnce(Return(false));
    EXPECT_CALL(ara::core::Deinitialize, apply_internal()).WillOnce(Return(
        ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    // Call the target method
    EXPECT_EQ(1, target_main());
}

void cleanup()
{
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleMock(&argc, argv);
    auto ret = RUN_ALL_TESTS();
    cleanup();
    return ret;
}
