//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/common_eventloop/eventloop_UT.cpp
/// @brief     Unit tests for STM class CEventLoop
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CEventLoop class.</ts_dd>

#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/logging.hpp"

#include <gtest/gtest.h>

#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

using namespace bosch::vrte::stm;

class EventLoop_Test : public ::testing::Test
{
public:
protected:
    void SetUp() override
    {
        callback.func = [this](uint64_t f_event, const std::string& f_data) {
            callback.events.push_back(f_event);
            callback.data.push_back(f_data);
            callback.threadId = std::this_thread::get_id();
            callback.called++;
            callback.condition.notify_one();
        };

        events = std::make_unique<CEventLoop>(callback.func, CLogger::Context::ALL, "Test");
    }

    void waitForCallback(int calls = 1)
    {
        std::unique_lock<std::mutex> guard(callback.mutex);
        EXPECT_TRUE(
            callback.condition.wait_for(guard, std::chrono::seconds(5), [&] { return callback.called >= calls; }));
    }

    struct
    {
        CEventLoop::callback_t   func;
        std::vector<uint64_t>    events;
        std::vector<std::string> data;
        std::mutex               mutex;
        std::condition_variable  condition;
        std::thread::id          threadId;
        int                      called = 0;
    } callback;

    std::unique_ptr<CEventLoop> events;
};

/// <dt>Description</dt><dd>Push an event onto the event loop queue.</dd>
/// <dt>Expected result</dt><dd>Event has been forwarded to the callback function.</dd>
TEST_F(EventLoop_Test, push_singleEvent_callbackCalledFromDifferentThread)
{
    uint64_t    event = EV_ID_VERSION | 42UL;
    std::string data  = "my-data";

    events->start();
    events->push(event, data);

    waitForCallback();

    EXPECT_EQ(event, callback.events[0]);
    EXPECT_EQ(data, callback.data[0]);
    EXPECT_NE(std::this_thread::get_id(), callback.threadId);
}

/// <dt>Description</dt><dd>Push an event to the event loop queue before start() has been called.</dd>
/// <dt>Expected result</dt><dd>The event is still beeing forwarded to the callback function eventually.</dd>
TEST_F(EventLoop_Test, push_startCalledAfterwards_callbackCalled)
{
    uint64_t    event = EV_ID_VERSION | 42UL;
    std::string data  = "my-data";

    events->push(event, data);
    events->start();

    waitForCallback();

    EXPECT_EQ(event, callback.events[0]);
    EXPECT_EQ(data, callback.data[0]);
}

/// <dt>Description</dt><dd>Push event after the event loop has been stopped and restarted.</dd>
/// <dt>Expected result</dt><dd>Event is forwarded to callback function.</dd>
TEST_F(EventLoop_Test, push_threadRestarted_callbackNotCalled)
{
    uint64_t    event1 = EV_ID_VERSION | 42UL;
    uint64_t    event2 = EV_ID_VERSION | 43UL;
    std::string data   = "my-data";

    events->start();
    events->push(event1, data);

    waitForCallback();
    EXPECT_EQ(event1, callback.events[0]);
    EXPECT_EQ(data, callback.data[0]);

    events->stop();
    events->start();
    events->push(event2, data);

    waitForCallback(2);

    EXPECT_EQ(event1, callback.events[0]);
    EXPECT_EQ(data, callback.data[0]);
    EXPECT_EQ(event2, callback.events[1]);
    EXPECT_EQ(data, callback.data[1]);
}

/// <dt>Description</dt><dd>Push event to an already full queue and trigger the push timeout.</dd>
/// <dt>Expected result</dt><dd>An error trace is generated.</dd>
TEST_F(EventLoop_Test, push_queueFullThreadRunningWithTimeout_errorTrace)
{
    CLogger::LogLevel   level       = CLogger::LogLevel::Off;
    CLogger::callback_t logCallback = [&](CLogger::Context, CLogger::LogLevel f_level, const std::string& /*f_msg*/) {
        level = f_level;
    };

    CEventLoop::callback_t cb = [this](uint64_t /*f_event*/, const std::string& /*f_data*/) {
        // sleep for longer than the eventloop timeout.
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    };

    events = std::make_unique<CEventLoop>(cb, CLogger::Context::ALL, "Test", std::chrono::milliseconds(50), 2);

    // Switch to custom logging callback.
    CLogger::callback_t oldLogCallback = CLogger::GetCallback();
    CLogger::LogLevel   minLogLevel    = CLogger::GetMinLogLevel();
    CLogger::Init(logCallback, minLogLevel);

    events->start();
    events->push(42);
    events->push(43);
    events->push(44);
    events->push(45);
    events->push(46);

    // We expect the last log message to be an error.
    EXPECT_EQ(level, CLogger::LogLevel::Error);

    // Restore logging callback.
    CLogger::Init(oldLogCallback, minLogLevel);
}

/// <dt>Description</dt><dd>Push an event to an already queue that can be worked on before the push timout is hit.</dd>
/// <dt>Expected result</dt><dd>No error trace generated.</dd>
TEST_F(EventLoop_Test, push_queueFullThreadRunningWithoutTimeout_errorTrace)
{
    CLogger::callback_t oldLogCallback = CLogger::GetCallback();
    CLogger::LogLevel   minLogLevel    = CLogger::GetMinLogLevel();

    CLogger::LogLevel   level       = CLogger::LogLevel::Off;
    CLogger::callback_t logCallback = [&](CLogger::Context, CLogger::LogLevel f_level,
                                          const std::string& /*f_message*/) { level = f_level; };

    CEventLoop::callback_t cb = [&](uint64_t /*f_event*/, const std::string& /*f_data*/) {
        // sleep for less than the eventloop timeout.
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        callback.called++;
        callback.condition.notify_one();
    };

    events = std::make_unique<CEventLoop>(cb, CLogger::Context::ALL, "Test", std::chrono::milliseconds(900), 3);

    CLogger::Init(logCallback, minLogLevel);

    uint64_t event = EV_ID_VERSION | 42UL;

    events->start();
    events->push(event);
    events->push(event);
    events->push(event);
    events->push(event);

    waitForCallback(2);

    EXPECT_NE(level, CLogger::LogLevel::Error);

    // Restore logger
    CLogger::Init(oldLogCallback, minLogLevel);
}

/// <dt>Description</dt><dd>Push event to an already full queue with no thread running.</dd>
/// <dt>Expected result</dt><dd>Error trace generated.</dd>
TEST_F(EventLoop_Test, push_queueFullThreadNotRunning_errorTrace)
{
    CLogger::callback_t oldLogCallback = CLogger::GetCallback();
    CLogger::LogLevel   minLogLevel    = CLogger::GetMinLogLevel();

    CLogger::LogLevel   level       = CLogger::LogLevel::Off;
    CLogger::callback_t logCallback = [&](CLogger::Context, CLogger::LogLevel f_level, const std::string&) {
        level = f_level;
    };

    events =
        std::make_unique<CEventLoop>(callback.func, CLogger::Context::ALL, "Test", std::chrono::milliseconds(100), 3);

    CLogger::Init(logCallback, minLogLevel);

    uint64_t event = EV_ID_VERSION | 42UL;

    events->push(event);
    events->push(event);
    events->push(event);
    events->push(event);

    EXPECT_EQ(level, CLogger::LogLevel::Error);

    // Restore logger
    CLogger::Init(oldLogCallback, minLogLevel);
}

/// <dt>Description</dt><dd>Push event to an event loop that is set to ignore events.</dd>
/// <dt>Expected result</dt><dd>Event is beeing ignored.</dd>
TEST_F(EventLoop_Test, push_ignoreEventsCalled_ignoringEvents)
{
    uint64_t    event1 = EV_ID_VERSION | 42UL;
    uint64_t    event2 = EV_ID_VERSION | 43UL;
    std::string data   = "my-data";

    events->start();
    events->push(event1, data);

    waitForCallback();
    EXPECT_EQ(event1, callback.events[0]);
    EXPECT_EQ(data, callback.data[0]);

    events->ignoreEvents();

    events->push(event2, data);
    events->push(event2, data);
    events->push(event2, data);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    EXPECT_EQ(1, callback.events.size());
}

/// <dt>Description</dt><dd>Call start() a second time.</dd>
/// <dt>Expected result</dt><dd>Events are beeing processes as if start() was only called once.</dd>
TEST_F(EventLoop_Test, start_alreadyCalled_stillWorking)
{
    uint64_t    event1 = EV_ID_VERSION | 42UL;
    uint64_t    event2 = EV_ID_VERSION | 42UL;
    std::string data   = "my-data";

    events->start();
    events->push(event1, data);

    waitForCallback();

    events->start();
    events->push(event2, data);

    waitForCallback(2);

    EXPECT_EQ(2, callback.events.size());
    EXPECT_EQ(event1, callback.events[0]);
    EXPECT_EQ(event2, callback.events[1]);
    EXPECT_EQ(data, callback.data[0]);
    EXPECT_EQ(data, callback.data[1]);
    EXPECT_NE(std::this_thread::get_id(), callback.threadId);
}

/// <dt>Description</dt><dd>Calling ignoreEvents() on an already stopped thread.</dd>
/// <dt>Expected result</dt><dd>ignoreEvents() can handle that case without doing harm.</dd>
TEST_F(EventLoop_Test, ignoreEvents_alreadyStopped_notCrashing)
{
    uint64_t    event1 = EV_ID_VERSION | 42UL;
    std::string data   = "my-data";

    events->start();
    events->push(event1, data);

    waitForCallback();
    EXPECT_EQ(event1, callback.events[0]);
    EXPECT_EQ(data, callback.data[0]);

    events->stop();
    events->ignoreEvents();
}
