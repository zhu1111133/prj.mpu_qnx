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
/// @file      tests/VRTE_UT/common_thread_exm_UT/thread_exm_UT.cpp
/// @brief     Unit tests for STM class CThread (using exm::utils::Thread)
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT ALL

#include "bosch/vrte/exm/mock_thread.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"

#include "bosch/vrte/stm/thread_exm.cpp"

#include <gtest/gtest.h>

using namespace bosch::vrte::stm;

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::HasSubstr;
using ::testing::Return;
using ::testing::StrEq;

class Thread_Exm_Test : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }

protected:
};

TEST_F(Thread_Exm_Test, start_doLogging_threadCreated)
{
    CThread thread("Ref", "Name", true);
    EXPECT_CALL(*bosch::vrte::exm::g_mockThread, assertion()).WillOnce(Return(::exm::StdReturnType::OK));
    EXPECT_CALL(*bosch::vrte::exm::g_mockThread, join()).WillOnce(Return(::exm::StdReturnType::OK));
    thread.start([]() {});
}

TEST_F(Thread_Exm_Test, start_noLogging_threadCreated)
{
    CThread thread("Ref", "Name", false);
    EXPECT_CALL(*bosch::vrte::exm::g_mockThread, assertion()).WillOnce(Return(::exm::StdReturnType::OK));
    EXPECT_CALL(*bosch::vrte::exm::g_mockThread, join()).WillOnce(Return(::exm::StdReturnType::OK));
    thread.start([]() {});
}

TEST_F(Thread_Exm_Test, isRunning)
{
    CThread thread("Ref", "Name", true);

    EXPECT_FALSE(thread.isRunning());

    EXPECT_CALL(*bosch::vrte::exm::g_mockThread, assertion()).WillOnce(Return(::exm::StdReturnType::OK));
    thread.start([]() {});

    EXPECT_TRUE(thread.isRunning());

    EXPECT_CALL(*bosch::vrte::exm::g_mockThread, join()).WillOnce(Return(::exm::StdReturnType::OK));
    thread.join();

    EXPECT_FALSE(thread.isRunning());
}

TEST_F(Thread_Exm_Test, join_noPimpl)
{
    CThread thread("Ref", "Name", true);
    EXPECT_CALL(*bosch::vrte::exm::g_mockThread, join()).Times(0);
    thread.join();
}

TEST_F(Thread_Exm_Test, join_threadJoinFails_errorTrace)
{
    CThread thread("Ref", "Name", true);

    EXPECT_CALL(*bosch::vrte::exm::g_mockThread, assertion()).WillOnce(Return(::exm::StdReturnType::OK));
    thread.start([]() {});

    EXPECT_CALL(*bosch::vrte::exm::g_mockThread, join()).WillOnce(Return(::exm::StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(*g_mockCLogger, trace(CLogger::Context::ALL, CLogger::LogLevel::Error, HasSubstr("was not joined")));

    thread.join();
}
