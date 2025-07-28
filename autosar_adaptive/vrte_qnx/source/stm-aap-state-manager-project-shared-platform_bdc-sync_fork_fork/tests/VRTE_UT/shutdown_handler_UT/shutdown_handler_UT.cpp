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
/// @file      tests/VRTE_UT/shutdown_handler_UT/shutdown_handler_UT.cpp
/// @brief     Unit test of shutdown_handler.cpp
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
#include "ara/core/mock_abort.hpp"
#include "ara/core/mock_initialization.hpp"
#include "ara/log/logger.h"
#include "bosch/vrte/stm/heap/mock_tracer.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "std/mock_this_thread.hpp"
#include "utilities/mock_pipe.hpp"

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::StrEq;

using namespace bosch::vrte::stm;

#define main main_ut
#define this_thread Mock_this_threadDelegate
#define private public
#define popen popenMock
#define pclose pcloseMock
#include "extras/apps/shutdown_handler/shutdown_handler.cpp"
#undef private
#undef main
#undef this_thread
#undef popen
#undef pclose

/// @defgroup ShutdownHandler_Test ShutdownHandler unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ShutdownHandler_UT
///     :id: TS_UNIT_ShutdownHandler_UT
///     :tags: test_boundary, test_equi_class
///
///     Tests failure and success scenarios during shutdown.
///
/// @endverbatim
class ShutdownHandler_UT : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*bosch::vrte::stm::g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }
};

TEST_F(ShutdownHandler_UT, main_UT_ara_core_initialize_fails)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    const char* argv[2]{nullptr, "app"};
    EXPECT_EQ(EXIT_FAILURE, main_ut(2, const_cast<char**>(argv)));
}

TEST_F(ShutdownHandler_UT, main_UT_args_no_arg)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    const char* argv[1]{nullptr};
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_EQ(EXIT_SUCCESS, main_ut(1, const_cast<char**>(argv)));
}

TEST_F(ShutdownHandler_UT, main_UT_args_is_minus_s_linux_popen_and_deinitialize_fails)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    const char* argv[2]{nullptr, "-s"};
    EXPECT_CALL(*std::g_mockthis_thread, sleep_for(std::chrono::milliseconds{5000U})).Times(1);
    EXPECT_CALL(*g_MockPipePtr, popen(StrEq("/sbin/shutdown -P now"), StrEq("r"))).WillOnce(Return(nullptr));
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    EXPECT_EQ(EXIT_FAILURE, main_ut(2, const_cast<char**>(argv)));
}

TEST_F(ShutdownHandler_UT, main_UT_args_is_minus_s_linux_popen_succes)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    const char* argv[3]{nullptr, "-s", "bla"};
    EXPECT_CALL(*std::g_mockthis_thread, sleep_for(std::chrono::milliseconds{5000U})).Times(1);
    EXPECT_CALL(*g_MockPipePtr, popen(StrEq("/sbin/shutdown -P now"), StrEq("r"))).WillOnce(Return(stdout));
    EXPECT_CALL(*g_MockPipePtr, pclose(stdout)).WillOnce(Return(0)); /* pclose is not checked */
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_EQ(EXIT_SUCCESS, main_ut(3, const_cast<char**>(argv)));
}

TEST_F(ShutdownHandler_UT, main_UT_args_is_minus_s_qnx_popen_and_deinitialize_fails)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    const char* argv[3]{nullptr, "-s", "-qnx"};
    EXPECT_CALL(*std::g_mockthis_thread, sleep_for(std::chrono::milliseconds{5000U})).Times(1);
    EXPECT_CALL(*g_MockPipePtr, popen(StrEq("/sbin/shutdown -S system -b"), StrEq("r"))).WillOnce(Return(nullptr));
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    EXPECT_EQ(EXIT_FAILURE, main_ut(3, const_cast<char**>(argv)));
}

TEST_F(ShutdownHandler_UT, main_UT_args_is_minus_s_qnx_popen_succes)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    const char* argv[3]{nullptr, "-s", "-qnx"};
    EXPECT_CALL(*std::g_mockthis_thread, sleep_for(std::chrono::milliseconds{5000U})).Times(1);
    EXPECT_CALL(*g_MockPipePtr, popen(StrEq("/sbin/shutdown -S system -b"), StrEq("r"))).WillOnce(Return(stdout));
    EXPECT_CALL(*g_MockPipePtr, pclose(stdout)).WillOnce(Return(0)); /* pclose is not checked */
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_EQ(EXIT_SUCCESS, main_ut(3, const_cast<char**>(argv)));
}

TEST_F(ShutdownHandler_UT, main_UT_args_is_minus_r_linux_popen_and_deinitialize_fails)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    const char* argv[2]{nullptr, "-r"};
    EXPECT_CALL(*std::g_mockthis_thread, sleep_for(std::chrono::milliseconds{5000U})).Times(1);
    EXPECT_CALL(*g_MockPipePtr, popen(StrEq("/sbin/shutdown -r now"), StrEq("r"))).WillOnce(Return(nullptr));
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    EXPECT_EQ(EXIT_FAILURE, main_ut(2, const_cast<char**>(argv)));
}

TEST_F(ShutdownHandler_UT, main_UT_args_is_minus_r_linux_popen_succes)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    const char* argv[3]{nullptr, "-r", "bla"};
    EXPECT_CALL(*std::g_mockthis_thread, sleep_for(std::chrono::milliseconds{5000U})).Times(1);
    EXPECT_CALL(*g_MockPipePtr, popen(StrEq("/sbin/shutdown -r now"), StrEq("r"))).WillOnce(Return(stdout));
    EXPECT_CALL(*g_MockPipePtr, pclose(stdout)).WillOnce(Return(0)); /* pclose is not checked */
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_EQ(EXIT_SUCCESS, main_ut(3, const_cast<char**>(argv)));
}

TEST_F(ShutdownHandler_UT, main_UT_args_is_minus_r_qnx_popen_and_deinitialize_fails)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    const char* argv[3]{nullptr, "-r", "-qnx"};
    EXPECT_CALL(*std::g_mockthis_thread, sleep_for(std::chrono::milliseconds{5000U})).Times(1);
    EXPECT_CALL(*g_MockPipePtr, popen(StrEq("/sbin/shutdown -S reboot"), StrEq("r"))).WillOnce(Return(nullptr));
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    EXPECT_EQ(EXIT_FAILURE, main_ut(3, const_cast<char**>(argv)));
}

TEST_F(ShutdownHandler_UT, main_UT_args_is_minus_r_qnx_popen_succes)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    const char* argv[3]{nullptr, "-r", "-qnx"};
    EXPECT_CALL(*std::g_mockthis_thread, sleep_for(std::chrono::milliseconds{5000U})).Times(1);
    EXPECT_CALL(*g_MockPipePtr, popen(StrEq("/sbin/shutdown -S reboot"), StrEq("r"))).WillOnce(Return(stdout));
    EXPECT_CALL(*g_MockPipePtr, pclose(stdout)).WillOnce(Return(0)); /* pclose is not checked */
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_EQ(EXIT_SUCCESS, main_ut(3, const_cast<char**>(argv)));
}
