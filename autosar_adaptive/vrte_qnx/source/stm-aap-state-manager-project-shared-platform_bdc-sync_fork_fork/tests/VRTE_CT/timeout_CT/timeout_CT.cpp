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
/// @file      tests/VRTE_CT/timeout_CT/timeout_CT.cpp
/// @brief     Component tests for timeout system.
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// stm_generic
#include "bosch/vrte/stm/simple_stringstream.hpp"
#include "bosch/vrte/stm/timeout.hpp"
#include "bosch/vrte/stm/timeoutmain.hpp"
#include "bosch/vrte/stm/timeouttypes.hpp"

// Mocks

#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <atomic>
#include <thread>

using namespace bosch::vrte::stm;
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArgReferee;

static const unsigned int MAX_TIMEOUTS             = 200U;
static const unsigned int MAX_TIMEOUTS_MULTITHREAD = 1000U;

/// @brief Persistency Test class
class Ctimeout_Test : public ::testing::Test
{
protected:
public:
    static void SetUpTestCase()
    {
        CTimeoutMain::init("ref", "CtimeoutMainThread", false);
    }
    static void TearDownTestCase()
    {
        CTimeoutMain::finish();
    }

    void SetUp() override
    {
        m_counter  = 0U;
        m_counter2 = 0U;
    }

    static std::atomic<uint32_t> m_counter;
    static std::atomic<uint32_t> m_counter2;

    static void callback_increment()
    {
        ++m_counter;
    }
    static void callback_increment_with_check()
    {
        if (m_counter >= MAX_TIMEOUTS / 2U)
        {
            ++m_counter2;
        }
    }
    static std::mutex              m_waitMutex;
    static std::condition_variable m_condition;
    static void                    multithread_func()
    {
        std::unique_lock<std::mutex> guard{m_waitMutex};
        ++m_counter2;
        m_condition.wait(guard);
        for (uint32_t i = 0U; i < MAX_TIMEOUTS_MULTITHREAD / 10U; ++i)
        {
            // intentially memory leak.
            // if "timeout" is deleted too early, it is aborted
            auto timeout = new CTimeout("multithread", false);
            timeout->start(std::chrono::milliseconds(50U), callback_increment);
        }
    }

protected:
};

std::atomic<uint32_t>   Ctimeout_Test::m_counter;
std::atomic<uint32_t>   Ctimeout_Test::m_counter2;
std::mutex              Ctimeout_Test::m_waitMutex;
std::condition_variable Ctimeout_Test::m_condition;

TEST_F(Ctimeout_Test, max_timeouts_no_miss)
{
    std::shared_ptr<CTimeout> timeouts[MAX_TIMEOUTS];
    for (uint32_t i = 0U; i < MAX_TIMEOUTS; ++i)
    {
        SimpleStringStream<100U> name;
        name << "timeout" << i;
        timeouts[i] = std::make_shared<CTimeout>(name.c_str(), false);
        timeouts[i]->start(std::chrono::milliseconds(10U), callback_increment);
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(20U));
    EXPECT_EQ(m_counter, MAX_TIMEOUTS);
}

TEST_F(Ctimeout_Test, max_timeouts_half_aborted)
{
    std::shared_ptr<CTimeout> timeouts[MAX_TIMEOUTS];
    for (uint32_t i = 0U; i < MAX_TIMEOUTS; ++i)
    {
        SimpleStringStream<100U> name;
        name << "timeout" << i;
        timeouts[i] = std::make_shared<CTimeout>(name.c_str(), false);
        timeouts[i]->start(std::chrono::milliseconds(50U), callback_increment);
    }
    for (uint32_t i = 0U; i < MAX_TIMEOUTS; i += 2)
    {
        timeouts[i]->abort();
    }
    // give aborted timeouts a chance to be called
    std::this_thread::sleep_for(std::chrono::milliseconds(MAX_TIMEOUTS));
    EXPECT_EQ(m_counter, MAX_TIMEOUTS / 2U);
}

TEST_F(Ctimeout_Test, max_half_timeouts_passes_other_max_half)
{
    std::shared_ptr<CTimeout> timeouts[MAX_TIMEOUTS];
    for (uint32_t i = 0U; i < MAX_TIMEOUTS; ++i)
    {
        SimpleStringStream<100U> name;
        name << "timeout" << i;
        timeouts[i] = std::make_shared<CTimeout>(name.c_str(), false);
        if (i < MAX_TIMEOUTS / 2U)
        {
            // the first MAX_TIMEOUTS/2U callbacks count only up if the second half of MAX_TIMEOUTS has expired before
            timeouts[i]->start(std::chrono::milliseconds(50U), callback_increment_with_check);
        }
        else
        {
            timeouts[i]->start(std::chrono::milliseconds(10U), callback_increment);
        }
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(MAX_TIMEOUTS));
    EXPECT_EQ(m_counter, MAX_TIMEOUTS / 2U);
    EXPECT_EQ(m_counter2, MAX_TIMEOUTS / 2U);
}

TEST_F(Ctimeout_Test, timeout_enable_in_callback)
{
    CTimeout timeout("timeout", false);
    timeout.start(std::chrono::milliseconds(10U),
                  [&timeout]() { timeout.start(std::chrono::milliseconds(10U), callback_increment); });
    std::this_thread::sleep_for(std::chrono::milliseconds(30U));
    EXPECT_EQ(m_counter, 1U);
}

TEST_F(Ctimeout_Test, multithread)
{
    CTimeout    timeout("timeout", false);
    std::thread t0(multithread_func);
    std::thread t1(multithread_func);
    std::thread t2(multithread_func);
    std::thread t3(multithread_func);
    std::thread t4(multithread_func);
    std::thread t5(multithread_func);
    std::thread t6(multithread_func);
    std::thread t7(multithread_func);
    std::thread t8(multithread_func);
    std::thread t9(multithread_func);
    // wait until all thread reached the point of waiting for m_condition
    while (m_counter2 != 10U)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(300U));
    }
    // sleep one additional ms to ensure that all threads reached that point
    std::this_thread::sleep_for(std::chrono::milliseconds(300U));
 
    m_condition.notify_all();
    t0.join();
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();
    t6.join();
    t7.join();
    t8.join();
    t9.join();
    // no timeout called now
    EXPECT_EQ(m_counter, 0U);
    std::this_thread::sleep_for(std::chrono::milliseconds(100U));
    // all timeouts called now
    EXPECT_EQ(m_counter, MAX_TIMEOUTS_MULTITHREAD);
}
