//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/common_thread_std_UT/thread_std_UT.cpp
/// @brief     Unit tests for STM class CThread (using std::thread)
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

#define STM_LOG_CONTEXT ALL
#include "bosch/vrte/stm/mock_logging.hpp"
#include "mock_pthread.hpp"
#include "std/mock_thread.hpp"

#define thread Mock_threadDelegate
#define pthread_setname_np Mock_pthread_setname_np
#include "bosch/vrte/stm/thread_std.cpp"
#undef pthread_setname_np
#undef thread

using namespace bosch::vrte::stm;

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::HasSubstr;
using ::testing::Return;
using ::testing::StrEq;

class Thread_Std_Test : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }

protected:
};

TEST_F(Thread_Std_Test, start_doLogging)
{
    CThread thread("Ref", "Name", true);

    EXPECT_CALL(*std::g_mockthread, joinable()).WillOnce(Return(false));
    EXPECT_CALL(*std::g_mockthread, native_handle()).WillOnce(Return(0));
    EXPECT_CALL(*g_mockpthread, pthread_setname_np(0, StrEq("Name"))).WillOnce(Return(0));
    thread.start([]() {});
}

TEST_F(Thread_Std_Test, start_noLogging)
{
    CThread thread("Ref", "Name", false);

    EXPECT_CALL(*std::g_mockthread, native_handle()).WillOnce(Return(0));
    EXPECT_CALL(*g_mockpthread, pthread_setname_np(0, StrEq("Name"))).WillOnce(Return(0));
    thread.start([]() {});

    EXPECT_CALL(*std::g_mockthread, joinable()).WillOnce(Return(false));
}

TEST_F(Thread_Std_Test, start_secondTime)
{
    CThread thread("Ref", "Name", true);

    EXPECT_CALL(*std::g_mockthread, native_handle()).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(*g_mockpthread, pthread_setname_np(0, StrEq("Name"))).WillRepeatedly(Return(0));
    thread.start([]() {});
    thread.start([]() {});

    EXPECT_CALL(*std::g_mockthread, joinable()).WillOnce(Return(false));
}

TEST_F(Thread_Std_Test, start_setnameFails_warningTrace)
{
    CThread thread("Ref", "Name", true);

    EXPECT_CALL(*std::g_mockthread, native_handle()).WillOnce(Return(0));
    EXPECT_CALL(*g_mockpthread, pthread_setname_np(0, StrEq("Name"))).WillOnce(Return(ERANGE));

    EXPECT_CALL(*g_mockCLogger,
                trace(CLogger::Context::ALL, CLogger::LogLevel::Warn, HasSubstr("Unable to set thread name")));
    thread.start([]() {});

    EXPECT_CALL(*std::g_mockthread, joinable()).WillOnce(Return(false));
}

TEST_F(Thread_Std_Test, isRunning)
{
    CThread thread("Ref", "Name", true);

    EXPECT_FALSE(thread.isRunning());

    EXPECT_CALL(*std::g_mockthread, native_handle()).WillOnce(Return(0));
    EXPECT_CALL(*g_mockpthread, pthread_setname_np(0, StrEq("Name"))).WillOnce(Return(0));
    thread.start([]() {});

    EXPECT_CALL(*std::g_mockthread, joinable()).WillOnce(Return(true));
    EXPECT_TRUE(thread.isRunning());

    EXPECT_CALL(*std::g_mockthread, joinable()).WillOnce(Return(false));
    EXPECT_FALSE(thread.isRunning());

    EXPECT_CALL(*std::g_mockthread, joinable()).WillOnce(Return(true));
    EXPECT_CALL(*std::g_mockthread, join());
    thread.join();

    EXPECT_CALL(*std::g_mockthread, joinable()).WillOnce(Return(false));
    EXPECT_FALSE(thread.isRunning());

    EXPECT_CALL(*std::g_mockthread, joinable()).WillOnce(Return(false));
}

TEST_F(Thread_Std_Test, join_notStarted)
{
    CThread thread("Ref", "Name", true);
    thread.join();
}
