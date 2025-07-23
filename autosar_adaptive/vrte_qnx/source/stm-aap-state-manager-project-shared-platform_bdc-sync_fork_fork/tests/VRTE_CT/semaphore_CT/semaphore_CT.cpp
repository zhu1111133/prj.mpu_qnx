//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/timeout_CT/timeout_CT.cpp
/// @brief     Component tests for semaphores system.
/// @copyright Robert Bosch GmbH 2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// stm_generic
#define private public
#include "bosch/vrte/stm/semaphore.hpp"
#undef private

// Mocks

#include <atomic>
#include <chrono>
#include <thread>

using namespace bosch::vrte::stm;
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArgReferee;

using namespace std::chrono_literals;

/// @brief Persistency Test class
class Semaphore_Test : public ::testing::Test
{
protected:
public:
    static void SetUpTestCase() {}
    static void TearDownTestCase() {}

    void SetUp() override
    {
        m_counter = 0U;
        m_stop    = false;
    }

    static std::atomic<uint32_t> m_counter;
    static std::atomic<bool>     m_stop;

    static void release_semaphore()
    {
        std::this_thread::sleep_for(100ms);
        ++m_counter;
        m_semaphore.release();
    }
    static void acquire_semaphore()
    {
        m_semaphore.acquire();
        ++m_counter;
    }
    static void disturb_thread()
    {
        while (!m_stop)
        {
            m_semaphore.m_condition.notify_all();
        }
    }
    static bosch::vrte::stm::Semaphore m_semaphore;
};

std::atomic<uint32_t>       Semaphore_Test::m_counter;
std::atomic<bool>           Semaphore_Test::m_stop;
bosch::vrte::stm::Semaphore Semaphore_Test::m_semaphore;

TEST_F(Semaphore_Test, acquire_without_timeout)
{
    std::thread t(release_semaphore);
    EXPECT_EQ(0U, m_counter);
    m_semaphore.acquire();
    EXPECT_EQ(1U, m_counter);
    t.join();
}

TEST_F(Semaphore_Test, acquire_with_timeout)
{
    std::thread t(release_semaphore);
    EXPECT_EQ(0U, m_counter);
    EXPECT_FALSE(m_semaphore.acquire(50ms));
    EXPECT_EQ(0U, m_counter);
    EXPECT_TRUE(m_semaphore.acquire(100ms));
    EXPECT_EQ(1U, m_counter);
    t.join();
}

TEST_F(Semaphore_Test, acquire_with_timeout_multiple_release_threads)
{
    std::thread t1(release_semaphore);
    std::thread t2(release_semaphore);
    std::thread t3(release_semaphore);
    std::thread t4(release_semaphore);
    std::thread t5(release_semaphore);
    EXPECT_EQ(0U, m_counter);
    for (auto i = 0; i < 5; ++i)
    {
        EXPECT_TRUE(m_semaphore.acquire(150ms));
    }
    EXPECT_EQ(5U, m_counter);
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();
}

TEST_F(Semaphore_Test, multiple_threads_acquire_one_release)
{
    std::thread t1(acquire_semaphore);
    std::thread t2(acquire_semaphore);
    std::thread t3(acquire_semaphore);
    std::thread t4(acquire_semaphore);
    std::thread t5(acquire_semaphore);
    EXPECT_EQ(0U, m_counter);
    for (auto i = 0; i < 5; ++i)
    {
        m_semaphore.release();
    }
    m_stop = true;
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();
    EXPECT_EQ(5U, m_counter);
}

TEST_F(Semaphore_Test, acquire_with_timeout_multiple_release_threads_with_disturber)
{
    std::thread t1(release_semaphore);
    std::thread t2(release_semaphore);
    std::thread t3(release_semaphore);
    std::thread t4(release_semaphore);
    std::thread t5(release_semaphore);
    std::thread t(disturb_thread);
    EXPECT_EQ(0U, m_counter);
    for (auto i = 0; i < 5; ++i)
    {
        EXPECT_TRUE(m_semaphore.acquire(150ms));
    }
    EXPECT_EQ(5U, m_counter);
    m_stop = true;
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();
    t.join();
}

TEST_F(Semaphore_Test, multiple_threads_acquire_one_release_with_disturber)
{
    std::thread t1(acquire_semaphore);
    std::thread t2(acquire_semaphore);
    std::thread t3(acquire_semaphore);
    std::thread t4(acquire_semaphore);
    std::thread t5(acquire_semaphore);
    std::thread t(disturb_thread);
    std::this_thread::sleep_for(50ms);
    EXPECT_EQ(0U, m_counter);
    for (auto i = 0; i < 5; ++i)
    {
        m_semaphore.release();
    }
    m_stop = true;
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();
    t.join();
    EXPECT_EQ(5U, m_counter);
}
