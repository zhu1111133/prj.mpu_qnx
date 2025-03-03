//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/dummapp_UT/dummy_UT.cpp
/// @brief     Unit test of dummapp.cpp
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#include <csignal>
#include <thread>
#include <tuple>

#include <cstdint>
#include <gtest/gtest.h>

#include "ara/core/core_error_domain.h"
#include "ara/core/initialization.h"
#include "ara/exec/mock_execution_client.hpp"
#ifdef CM_ACTIVATED
#include "bosch/vrte/stm/cm/mock_componentmanager.hpp"
#include "bosch/vrte/stm/cm/mock_componentmanagerproject.hpp"
#endif
#include "ara/core/mock_abort.hpp"
#include "ara/core/mock_initialization.hpp"
#include "ara/log/logger.h"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_timeout.hpp"
#include "bosch/vrte/stm/sh/mock_alivesupervision.hpp"
#include "bosch/vrte/stm/sh/mock_supervisionhandler.hpp"
#include "bosch/vrte/stm/sh/mock_supervisionhandlerproject.hpp"
#include "std/mock_this_thread.hpp"
#include "utilities/mock_signal.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Return;

using namespace bosch::vrte::stm;

#define STM_LOG_CONTEXT ALL
#define LOG_INFO                                                                                                       \
    ::bosch::vrte::stm::CLogger({::bosch::vrte::stm::CLogger::LogLevel::Info,                                          \
                                 ::bosch::vrte::stm::CLogger::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __func__}) \
        .getStream

#define LOG_FATAL LOG_INFO
#define LOG_ERROR LOG_INFO
#define LOG_WARN LOG_INFO
#define LOG_DEBUG LOG_INFO
#define LOG_VERBOSE LOG_INFO

#define main main_ut
#define sigaction sigactionMock
#define sigemptyset sigemptysetMock
#define this_thread Mock_this_threadDelegate
#define private public
#include "extras/apps/dummy_app/dummyapp.cpp"
#undef private
#undef main
#undef sigaction
#undef sigemptyset
#undef this_thread

class DummyApp_UT : public StateManagementTest
{
public:
    void SetUp() override
    {
        g_dummy_app_stop = false;
        EXPECT_CALL(*bosch::vrte::stm::g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }
};

TEST_F(DummyApp_UT, signalHandler)
{
    EXPECT_FALSE(g_dummy_app_stop);
    // check complete signal range from 0 to SIGRTMAX
    for (int i = 0; i < SIGRTMAX; ++i)
    {
        g_dummy_app_stop = false;
        s_signal_handler(i);
        if (i == SIGTERM)
        {
            EXPECT_TRUE(g_dummy_app_stop);
        }
        else
        {
            EXPECT_FALSE(g_dummy_app_stop);
        }
    }
}

TEST_F(DummyApp_UT, s_dummy_app_catch_signals)
{
    EXPECT_CALL(*g_MockSignalPtr, sigemptyset(_)).WillOnce(Return(-1));
    EXPECT_EQ(s_dummy_app_catch_signals(), EXIT_FAILURE);

    EXPECT_CALL(*g_MockSignalPtr, sigemptyset(_)).WillOnce(Return(0));
    EXPECT_CALL(*g_MockSignalPtr, sigaction(_, _, _)).WillOnce(Return(-1));
    EXPECT_EQ(s_dummy_app_catch_signals(), EXIT_FAILURE);

    EXPECT_CALL(*g_MockSignalPtr, sigemptyset(_)).WillOnce(Return(0));
    EXPECT_CALL(*g_MockSignalPtr, sigaction(_, _, _)).WillOnce(Return(0));
    EXPECT_EQ(s_dummy_app_catch_signals(), EXIT_SUCCESS);
}

TEST_F(DummyApp_UT, main_UT_s_dummy_app_catch_signals_fails)
{
    EXPECT_CALL(*g_MockSignalPtr, sigemptyset(_)).WillRepeatedly(Return(-1));
    EXPECT_EQ(EXIT_FAILURE, main_ut(0, nullptr));
    EXPECT_EQ(EXIT_FAILURE, main_ut(1, nullptr));
    const char* argv[2]{nullptr, "app"};
    EXPECT_EQ(EXIT_FAILURE, main_ut(2, const_cast<char**>(argv)));
}

TEST_F(DummyApp_UT, main_UT_ara_core_initialize_fails)
{
    EXPECT_CALL(*g_MockSignalPtr, sigemptyset(_)).WillOnce(Return(0));
    EXPECT_CALL(*g_MockSignalPtr, sigaction(_, _, _)).WillOnce(Return(0));

    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    const char* argv[2]{nullptr, "app"};
    EXPECT_EQ(EXIT_FAILURE, main_ut(2, const_cast<char**>(argv)));
}

TEST_F(DummyApp_UT, main_UT_delay_startup_report_and_deinitialize_fails)
{
    EXPECT_CALL(*g_MockSignalPtr, sigemptyset(_)).WillOnce(Return(0));
    EXPECT_CALL(*g_MockSignalPtr, sigaction(_, _, _)).WillOnce(Return(0));

    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    const char* argv[3]{nullptr, "app", "1234"};
    EXPECT_CALL(*std::g_mockthis_thread, sleep_for(std::chrono::milliseconds{1234U}))
        .WillOnce(Invoke([](const std::chrono::milliseconds&) { g_dummy_app_stop = true; }));
    EXPECT_CALL(*ara::exec::g_executionClientMockPtr, ReportExecutionState(_))
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    EXPECT_EQ(EXIT_FAILURE, main_ut(3, const_cast<char**>(argv)));
}

TEST_F(DummyApp_UT, main_UT_no_delay_startup_report_and_deinitialize_success)
{
    EXPECT_CALL(*g_MockSignalPtr, sigemptyset(_)).WillOnce(Return(0));
    EXPECT_CALL(*g_MockSignalPtr, sigaction(_, _, _)).WillOnce(Return(0));

    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    const char* argv[2]{nullptr, "app"};
    EXPECT_CALL(*std::g_mockthis_thread, sleep_for(_)).WillOnce(Invoke([](const std::chrono::milliseconds&) {
        g_dummy_app_stop = true;
    }));
    EXPECT_CALL(*ara::exec::g_executionClientMockPtr, ReportExecutionState(_))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_EQ(EXIT_SUCCESS, main_ut(2, const_cast<char**>(argv)));
}
