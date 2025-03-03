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
/// @file      tests/VRTE_UT/timeouttypes_UT/timeouttypes_UT.cpp
/// @brief     Unit test of timeouttypes.cpp
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#include <chrono>

#include "ara/core/mock_abort.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "utilities/mock_conditional_variable.hpp"

#define condition_variable Mockcondition_variable_delegatee
#define private public
#include "bosch/vrte/stm/semaphore.cpp"
#undef private

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Return;

using namespace bosch::vrte::stm;

class Semaphore_UT : public StateManagementTest
{
public:
};

TEST_F(Semaphore_UT, constructors)
{
    Semaphore sem;
    EXPECT_EQ(0, sem.m_count);
    Semaphore sem1(1);
    EXPECT_EQ(1, sem1.m_count);
}

TEST_F(Semaphore_UT, acquire_no_block)
{
    Semaphore sem(1);
    sem.acquire();
    EXPECT_EQ(0, sem.m_count);
}

TEST_F(Semaphore_UT, acquire_block)
{
    Semaphore sem(0);
    EXPECT_CALL(*std::g_Mockcondition_variablePtr, wait()).Times(1).WillOnce(Invoke([&]() { sem.m_count++; }));
    sem.acquire();
    EXPECT_EQ(0, sem.m_count);
}

TEST_F(Semaphore_UT, acquire_block_with_timeout)
{
    Semaphore sem(0);
    EXPECT_CALL(*std::g_Mockcondition_variablePtr, timeout()).WillOnce(Return(false)).WillOnce(Invoke([&]() {
        sem.m_count++;
        return false;
    }));
    EXPECT_TRUE(sem.acquire(std::chrono::seconds(10)));
    EXPECT_EQ(0, sem.m_count);
}

TEST_F(Semaphore_UT, acquire_block_with_timeout_failes)
{
    Semaphore sem(0);
    EXPECT_CALL(*std::g_Mockcondition_variablePtr, timeout()).WillOnce(Return(true));
    EXPECT_FALSE(sem.acquire(std::chrono::seconds(10)));
    EXPECT_EQ(0, sem.m_count);
}

TEST_F(Semaphore_UT, release)
{
    Semaphore sem(0);
    EXPECT_CALL(*std::g_Mockcondition_variablePtr, notify_one()).Times(1);
    sem.release();
    EXPECT_EQ(1, sem.m_count);
}
