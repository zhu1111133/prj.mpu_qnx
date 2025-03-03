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
/// @file      tests/VRTE_UT/common_eventloop_UT/eventloop_UT.cpp
/// @brief     Unit tests for STM class CEventLoop
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_thread.hpp"
#include "std/mock_condition_variable.hpp"
#include "std/mock_queue.hpp"
#include "std/mock_this_thread.hpp"

#include <condition_variable>
#include <thread>

#define private public
#define protected public
#define Queue std::Mock_queueDelegate
#define condition_variable Mock_condition_variableDelegate<std::mutex>
#define this_thread Mock_this_threadDelegate
#include "bosch/vrte/stm/eventloop.cpp"
#undef this_thread
#undef condition_variable
#undef Queue
#undef protected
#undef private

using namespace bosch::vrte::stm;

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::ReturnRef;

namespace std
{
CREATE_MOCK_INSTANCE_T(Mock_queue, Mock_queueDelegate, CEventLoop::Event, Mock_queue_eventloop_t);
CREATE_MOCK_INSTANCE_T(Mock_condition_variable,
                       Mock_condition_variableDelegate,
                       mutex,
                       Mock_condition_variable_mutex_t);
}  // namespace std

class EventLoop_Test : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }

protected:
};

TEST_F(EventLoop_Test, Construct_Destruct)
{
    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");
}

TEST_F(EventLoop_Test, start_ThreadAlreadyRunning)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(true));
    eventLoop.start();

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, start_ThreadNotRunning_ThreadStartFails)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
    EXPECT_CALL(*g_mockCThread, start(_)).WillOnce(Return(false));
    eventLoop.start();

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, start_ThreadNotRunning_ThreadStartSuccessful)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    CEventLoop::Event event;
    event.event = EV_EVENT_THREAD_STOP;
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, empty()).WillOnce(Return(false));
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, front()).WillOnce(ReturnRef(event));
    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
    EXPECT_CALL(*g_mockCThread, start(_)).WillOnce(Return(true));
    eventLoop.start();

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, push_queueEmpty_threadNotified)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, size()).WillOnce(Return(0U)).WillOnce(Return(1U));
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, push(Matcher<const CEventLoop::Event&>(_))).Times(1);
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, notify_one()).Times(1);
    eventLoop.push(42, bosch::vrte::stm::String());

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, push_queueAlmostFull_logCreated)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, size())
        .WillOnce(Return(eventLoop.m_queueMaxSize - 1U))
        .WillRepeatedly(Return(eventLoop.m_queueMaxSize));
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, push(Matcher<const CEventLoop::Event&>(_))).Times(1);
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, notify_one()).Times(1);

    EXPECT_CALL(*g_mockCLogger, trace(CLogger::Context::ALL, CLogger::LogLevel::Warn, HasSubstr("queue is full")));
    eventLoop.push(42, bosch::vrte::stm::String());

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, push_queueFullAndThreadNotRunning_logCreated)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, size())
        .WillRepeatedly(Return(eventLoop.m_queueMaxSize));
    EXPECT_CALL(*g_mockCLogger, trace(CLogger::Context::ALL, CLogger::LogLevel::Error,
                                      HasSubstr("and consumer thread is not running")));
    eventLoop.push(42, bosch::vrte::stm::String());

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, push_queueFullAndThreadRunning_WaitingForFreeSlotTimesOut_logCreated)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(true));
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, size())
        .WillRepeatedly(Return(eventLoop.m_queueMaxSize));
    EXPECT_CALL(*std::g_mockthis_thread, sleep_for(_)).Times(AnyNumber());
    EXPECT_CALL(*g_mockCLogger,
                trace(CLogger::Context::ALL, CLogger::LogLevel::Error, HasSubstr("failed: queue is full (timeout: ")));
    eventLoop.push(42, bosch::vrte::stm::String());

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, push_queueFullAndThreadRunning_WorkerThreadFreesSlot_notifies)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(true));
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, size())
        .WillOnce(Return(eventLoop.m_queueMaxSize))
        .WillOnce(Return(eventLoop.m_queueMaxSize - 1U));
    EXPECT_CALL(*std::g_mockthis_thread, sleep_for(_)).Times(AnyNumber());
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, push(Matcher<const CEventLoop::Event&>(_))).Times(1);
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, notify_one()).Times(1);
    eventLoop.push(42, bosch::vrte::stm::String());

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, stop_threadNotRunning)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
    eventLoop.stop();

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

// Providing a comparison operator fro CEventLoop::Event
namespace testing
{
namespace internal
{
bool operator==(const CEventLoop::Event& a, const CEventLoop::Event& b)
{
    return a.event == b.event && a.data == b.data;
}
}  // namespace internal
}  // namespace testing

TEST_F(EventLoop_Test, stop_threadRunning_pushingStopThreadEventToQueue)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(true));
    EXPECT_CALL(
        *std::Mock_queueDelegate<CEventLoop::Event>::mock,
        push(Matcher<const CEventLoop::Event&>(CEventLoop::Event{EV_EVENT_THREAD_STOP, bosch::vrte::stm::String()})))
        .Times(1);
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, notify_one()).Times(1);
    EXPECT_CALL(*g_mockCThread, join()).Times(1);
    eventLoop.stop();

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, ignoreEvents_threadNotRunning)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
    eventLoop.ignoreEvents();

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, ignoreEvents_threadRunning_ignoreEventPushed)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(true));
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, size()).WillRepeatedly(Return(0U));
    EXPECT_CALL(
        *std::Mock_queueDelegate<CEventLoop::Event>::mock,
        push(Matcher<const CEventLoop::Event&>(CEventLoop::Event{EV_EVENT_THREAD_IGNORE, bosch::vrte::stm::String()})))
        .Times(1);
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, notify_one()).Times(1);
    eventLoop.ignoreEvents();

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, nextEventFromQueue_emptyQueue)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, empty()).WillOnce(Return(true));
    CEventLoop::Event event;
    EXPECT_FALSE(eventLoop.nextEventFromQueue(event));

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, nextEventFromQueue_eventInQueue)
{
    CEventLoop eventLoop([](uint64_t, const bosch::vrte::stm::String&) {}, CLogger::Context::ALL, "TestLoop");

    CEventLoop::Event eventInQueue{42, bosch::vrte::stm::String()};
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, empty()).WillOnce(Return(false));
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, front()).WillOnce(ReturnRef(eventInQueue));
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, pop()).Times(1);
    CEventLoop::Event event;
    EXPECT_TRUE(eventLoop.nextEventFromQueue(event));
    EXPECT_EQ(event.event, eventInQueue.event);

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, eventThread_event_callbackCalled)
{
    CEventLoop::Event receivedEvent;
    CEventLoop        eventLoop(
        [&](uint64_t f_event, const bosch::vrte::stm::String& f_data) {
            receivedEvent.event = f_event;
            receivedEvent.data  = f_data;
        },
        CLogger::Context::ALL, "TestLoop");

    CEventLoop::Event eventInQueue{42, bosch::vrte::stm::String("some string")};
    CEventLoop::Event stopEvent{EV_EVENT_THREAD_STOP, bosch::vrte::stm::String()};
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, empty())
        .WillOnce(Return(false))
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, front())
        .WillOnce(ReturnRef(eventInQueue))
        .WillOnce(ReturnRef(stopEvent));
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, pop()).Times(AnyNumber());
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, wait(_, _))
        .WillOnce(Invoke([](std::unique_lock<std::mutex>&, std::function<void()> f_fnc) { f_fnc(); }));
    eventLoop.eventThread();

    EXPECT_EQ(receivedEvent, eventInQueue);

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}

TEST_F(EventLoop_Test, eventThread_ignoreEvent_eventIgnored)
{
    CEventLoop eventLoop(
        [](uint64_t, const bosch::vrte::stm::String&) {
            EXPECT_TRUE(false);  // callback should never be called, because we wanted to ignore the event.
        },
        CLogger::Context::ALL, "TestLoop");

    CEventLoop::Event ignoreEvent{EV_EVENT_THREAD_IGNORE, bosch::vrte::stm::String()};
    CEventLoop::Event eventInQueue{42, bosch::vrte::stm::String("some string")};
    CEventLoop::Event stopEvent{EV_EVENT_THREAD_STOP, bosch::vrte::stm::String()};
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, empty())
        .WillOnce(Return(false))
        .WillOnce(Return(false))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, front())
        .WillOnce(ReturnRef(ignoreEvent))
        .WillOnce(ReturnRef(eventInQueue))
        .WillOnce(ReturnRef(stopEvent));
    EXPECT_CALL(*std::Mock_queueDelegate<CEventLoop::Event>::mock, pop()).Times(AnyNumber());
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, wait(_, _)).Times(1);
    eventLoop.eventThread();

    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
}
