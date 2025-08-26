//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/common_timeoutthread/timeoutthread_UT.cpp
/// @brief     Unit tests for STM class CTimeoutThread.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CTimeoutThread class.</ts_dd>

#include "bosch/vrte/stm/mock_logging.h"
#include "bosch/vrte/stm/timeoutthread.hpp"

#include <gtest/gtest.h>

#include <chrono>
#include <condition_variable>
#include <mutex>

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::testing;

class TimeoutThread_Test : public ::testing::Test
{
protected:
};

TEST_F(TimeoutThread_Test, start__abortImmediately__noTimeout_DLTlogOnDebugLevelWithSpeakingMessageIsPrinted)
{
    bool timedout = false;

    CCaptureTraces traces;

    {
        CTimeoutThread thread("ref", "name");
        thread.start(std::chrono::milliseconds(100), [&]() { timedout = true; });
        thread.abort();
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    EXPECT_FALSE(timedout);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug, "Timeout thread aborted (name: \"name\")."));
}

TEST_F(TimeoutThread_Test,
       start__abortImmediatelyWithNoLogging__noTimeout_DLTlogOnDebugLevelWithSpeakingMessageIsNotPrinted)
{
    bool timedout = false;

    CCaptureTraces traces;

    {
        CTimeoutThread thread("ref", "name", false);
        thread.start(std::chrono::milliseconds(100), [&]() { timedout = true; });
        thread.abort();
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    EXPECT_FALSE(timedout);

    EXPECT_FALSE(traces.contains(CLogger::LogLevel::Debug, "Timeout thread aborted (name: \"name\")."));
}

/// <dt>Description</dt><dd>Create a timeout thread immediately after another one has already been started.</dd>
/// <dt>Expected result</dt><dd>Thread does only timeout once.</dd>
TEST_F(TimeoutThread_Test, startImmediately_alreadyRunning_noTimeout)
{
    int timedout = 0;

    {
        CTimeoutThread thread("ref", "name");
        ASSERT_TRUE(thread.start(std::chrono::milliseconds(100), [&]() { timedout++; }));
        ASSERT_FALSE(thread.start(std::chrono::milliseconds(100), [&]() { timedout++; }));
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

/// <dt>Description</dt><dd>Create a timeout thread and abort it shortly after.</dd>
/// <dt>Expected result</dt><dd>Thread does not time out.</dd>
TEST_F(TimeoutThread_Test, start_abortAfterHalfTime_noTimeout)
{
    CTimeoutThread thread("ref", "name");

    bool timedout{false};
    thread.start(std::chrono::milliseconds(200), [&]() { timedout = true; });
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    thread.abort();

    EXPECT_FALSE(timedout);
}

/// <dt>Description</dt><dd>Create a timeout thread and abort it after the timeout threshold.</dd>
/// <dt>Expected result</dt><dd>Thread still times out.</dd>
TEST_F(TimeoutThread_Test, start_abortAfterDoubleTime_timeout)
{
    CTimeoutThread thread("ref", "name");

    std::mutex              mutex;
    std::condition_variable condition;

    bool timedout{false};
    thread.start(std::chrono::milliseconds(10), [&]() {
        std::unique_lock<std::mutex> lock(mutex);
        timedout = true;
        condition.notify_one();
    });

    {
        std::unique_lock<std::mutex> lock(mutex);
        EXPECT_TRUE(condition.wait_for(lock, std::chrono::seconds(5), [&timedout]() { return timedout; }));
    }

    thread.abort();

    EXPECT_TRUE(timedout);
}

TEST_F(TimeoutThread_Test, start__noAbort__timeout_DLTlogOnDebugLevelWithSpeakingMessageIsPrinted)
{
    std::mutex              mutex;
    std::condition_variable condition;
    CCaptureTraces          traces;

    bool timedout{false};

    {
        CTimeoutThread thread("ref", "name");
        thread.start(std::chrono::milliseconds(10), [&]() {
            std::unique_lock<std::mutex> lock(mutex);
            timedout = true;
            condition.notify_one();
        });

        std::unique_lock<std::mutex> lock(mutex);
        EXPECT_TRUE(condition.wait_for(lock, std::chrono::seconds(5), [&timedout]() { return timedout; }));
    }

    EXPECT_TRUE(timedout);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug, "Timeout thread started (timeout: 10 ms, name: \"name\")."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug, "Timeout thread timed out (name: \"name\")."));
}

TEST_F(TimeoutThread_Test, start__noAbortWithNoLogging__timeout_DLTlogOnDebugLevelWithSpeakingMessageIsNotPrinted)
{
    std::mutex              mutex;
    std::condition_variable condition;
    CCaptureTraces          traces;

    bool timedout{false};

    {
        CTimeoutThread thread("ref", "name", false);
        thread.start(std::chrono::milliseconds(10), [&]() {
            std::unique_lock<std::mutex> lock(mutex);
            timedout = true;
            condition.notify_one();
        });

        std::unique_lock<std::mutex> lock(mutex);
        EXPECT_TRUE(condition.wait_for(lock, std::chrono::seconds(5), [&timedout]() { return timedout; }));
    }

    EXPECT_TRUE(timedout);

    EXPECT_FALSE(traces.contains(CLogger::LogLevel::Debug, "Timeout thread started (timeout: 10 ms, name: \"name\")."));
    EXPECT_FALSE(traces.contains(CLogger::LogLevel::Debug, "Timeout thread timed out (name: \"name\")."));
}

/// <dt>Description</dt><dd>Create a timeout thread and destroy the object.</dd>
/// <dt>Expected result</dt><dd>Thread does not time out.</dd>
TEST_F(TimeoutThread_Test, start_destroyAfterStart_noTimeout)
{
    bool timedout{false};
    {
        CTimeoutThread thread("ref", "name");
        thread.start(std::chrono::milliseconds(100), [&]() { timedout = true; });
    }

    EXPECT_FALSE(timedout);
}

/// <dt>Description</dt><dd>Create and destroy object without starting a thread.</dd>
/// <dt>Expected result</dt><dd>No error.</dd>
TEST_F(TimeoutThread_Test, start_abortWithoutStart_noTimeout)
{
    CTimeoutThread thread("ref", "name");
    thread.abort();
}

/// <dt>Description</dt><dd>Create a timeout thread with an invalid (nullptr) callback method.</dd>
/// <dt>Expected result</dt><dd>Timeout produces an error trace.</dd>
TEST_F(TimeoutThread_Test, start_nullptrCallback_errorTrace)
{
    CCaptureTraces traces;
    CTimeoutThread thread("ref", "name");
    thread.start(std::chrono::milliseconds(10), nullptr);

    bool traceFound{false};
    for (int i = 0; i < 100 && !traceFound; ++i)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        traceFound = traces.contains(CLogger::LogLevel::Error, "No callback provided");
    }

    EXPECT_TRUE(traceFound);
}

/// <dt>Description</dt><dd>Calling abort() from within the callback context.</dd>
/// <dt>Expected result</dt><dd>No crash</dd>
TEST_F(TimeoutThread_Test, abort_fromCallback_noCrash)
{
    std::mutex              mutex;
    std::condition_variable condition;
    bool                    done{false};
    CTimeoutThread          thread("ref", "name");
    thread.start(std::chrono::milliseconds(10), [&]() {
        thread.abort();
        std::unique_lock<std::mutex> lock(mutex);
        done = true;
        condition.notify_one();
    });
    std::unique_lock<std::mutex> lock(mutex);
    EXPECT_TRUE(condition.wait_for(lock, std::chrono::seconds(5), [&done]() { return done; }));
}

/// <dt>Description</dt><dd>Start thread after the previous one timed out.</dd>
/// <dt>Expected result</dt><dd>Second thread is started and times out as well.</dd>
TEST_F(TimeoutThread_Test, start_previouslyTimedOut_timesOut)
{
    std::mutex              mutex;
    std::condition_variable condition;
    bool                    timedout1 = false;
    bool                    timedout2 = false;
    {
        CTimeoutThread thread("ref", "name");
        thread.start(std::chrono::milliseconds(10), [&]() {
            std::unique_lock<std::mutex> lock(mutex);
            timedout1 = true;
            condition.notify_one();
        });
        std::unique_lock<std::mutex> lock(mutex);
        EXPECT_TRUE(condition.wait_for(lock, std::chrono::seconds(5), [&timedout1]() { return timedout1; }));

        thread.start(std::chrono::milliseconds(10), [&]() {
            std::unique_lock<std::mutex> lock(mutex);
            timedout2 = true;
            condition.notify_one();
        });
        EXPECT_TRUE(condition.wait_for(lock, std::chrono::seconds(5), [&timedout2]() { return timedout2; }));
    }

    EXPECT_TRUE(timedout1);
    EXPECT_TRUE(timedout2);  // @todo
}
