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
/// @file      tests/VRTE_UT/timeoutmain_UT/timeoutmain_UT.cpp
/// @brief     Unit test of timeoutmain.cpp
/// @copyright Robert Bosch GmbH 2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <chrono>
#include <stdio.h>

#include "ara/core/mock_abort.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_thread.hpp"
#include "utilities/mock_chrono.hpp"
#define SteadyClock steady_clockMock
#include "bosch/vrte/stm/mock_timeouttypes.hpp"
#include "std/mock_condition_variable.hpp"
#define private public
#define condition_variable Mock_condition_variableDelegate<std::mutex>
#include "bosch/vrte/stm/timeoutmain.cpp"
#undef SteadyClock
#undef private

namespace std
{
CREATE_MOCK_INSTANCE_T(Mock_condition_variable,
                       Mock_condition_variableDelegate,
                       mutex,
                       Mock_condition_variable_mutex_t);
}  // namespace std

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::ReturnRef;

using namespace bosch::vrte::stm;

/// @defgroup CTimeoutmain_Test CTimeoutmain unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CTimeoutmain_UT
///     :id: TS_UNIT_CTimeoutmain_UT
///     :tags: test_boundary
///
///     Tests behavior of CTimeoutMain constructor and class functions
///
/// @endverbatim
class CTimeoutmain_UT : public StateManagementTest
{
public:
    void SetUp() override
    {
        CTimeoutMain::g_CTimeoutMain.reset();
        function_called = false;
    }
    static void g_function()
    {
        function_called = true;
    }
    static bool function_called;
};

bool CTimeoutmain_UT::function_called;

TEST_F(CTimeoutmain_UT, constructorThreadFails)
{
    EXPECT_CALL(*g_mockCThread, start(_)).WillOnce(Return(false));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("cannot start timeout main thread \"name\".")));
    CTimeoutMain main("ref", "name");
}

TEST_F(CTimeoutmain_UT, constructorThreadSuccess)
{
    EXPECT_CALL(*g_mockCThread, start(_)).WillOnce(Return(true));
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, wait(_))
        .WillRepeatedly(Invoke([](std::unique_lock<std::mutex>&) { CTimeoutMain::m_aborted = true; }));
    CTimeoutMain main("ref", "name");
}

TEST_F(CTimeoutmain_UT, constructorThreadSuccessWithLoggin)
{
    EXPECT_CALL(*g_mockCThread, start(_)).WillOnce(Return(true));
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, wait(_))
        .WillRepeatedly(Invoke([](std::unique_lock<std::mutex>&) { CTimeoutMain::m_aborted = true; }));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("timeout main thread \"name\" started.")));
    CTimeoutMain main("ref", "name", true);
}

TEST_F(CTimeoutmain_UT, startAndAbortWithDebug)
{
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("timeout main thread \"name\" started.")));
    EXPECT_CALL(*g_mockCThread, start(_)).WillOnce(Return(true));
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, wait(_))
        .WillRepeatedly(Invoke([](std::unique_lock<std::mutex>&) { CTimeoutMain::m_aborted = true; }));
    CTimeoutMain::init("ref", "name", true);
    auto timeoutmain = CTimeoutMain::getSingleton();
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, notify_one()).Times(1);
    EXPECT_CALL(*g_mockCThread, join()).Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("timeout main thread terminated.")));
    CTimeoutMain::finish();
    // second finish results into an error
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("timeout main thread not started .")));
    CTimeoutMain::finish();
}

TEST_F(CTimeoutmain_UT, addAndRemoveelement)
{
    EXPECT_CALL(*g_mockCThread, start(_)).WillOnce(Return(true));
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, wait(_))
        .WillRepeatedly(Invoke([](std::unique_lock<std::mutex>&) { CTimeoutMain::m_aborted = true; }));
    CTimeoutMain::init("ref", "name");
    auto timeoutmain = CTimeoutMain::getSingleton();
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, notify_one()).Times(3);
    // map is empty
    EXPECT_EQ(0U, CTimeoutMain::g_CTimeoutMain->m_timeoutTable.size());
    auto handle = timeoutmain->start(std::chrono::milliseconds(0U), CTimeoutCallback("", nullptr, false));
    // one entry added
    EXPECT_EQ(1U, CTimeoutMain::g_CTimeoutMain->m_timeoutTable.size());
    EXPECT_CALL(*g_mock_CtimeoutHandle, cmp(_)).WillOnce(Return(-1)).WillOnce(Return(0)).WillOnce(Return(0));
    timeoutmain->abort(handle);
    // element does not fit, still one element in map
    EXPECT_EQ(1U, CTimeoutMain::g_CTimeoutMain->m_timeoutTable.size());
    timeoutmain->abort(handle);
    // element does fit, map is empty again
    EXPECT_EQ(0U, CTimeoutMain::g_CTimeoutMain->m_timeoutTable.size());
    EXPECT_CALL(*g_mockCThread, join()).Times(1);
    CTimeoutMain::finish();
}

TEST_F(CTimeoutmain_UT, waitForNotifyEmptyAndNonEmptyList)
{
    EXPECT_CALL(*g_mockCThread, start(_)).WillOnce(Return(true));
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, wait(_))
        .WillRepeatedly(Invoke([](std::unique_lock<std::mutex>&) { CTimeoutMain::m_aborted = true; }));
    CTimeoutMain::init("ref", "name");

    CTimeoutMain::g_CTimeoutMain->waitForNotify();

    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, notify_one()).Times(1);
    static_cast<void>(
        CTimeoutMain::g_CTimeoutMain->start(std::chrono::milliseconds(1000U), CTimeoutCallback("", nullptr, false)));
    EXPECT_CALL(*g_mock_CtimeoutHandle, getAbsTimePoint())
        .WillOnce(Return(std::chrono::time_point<ara::core::SteadyClock>(std::chrono::milliseconds(1000U))));
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock,
                wait_until(_, std::chrono::time_point<ara::core::SteadyClock>(std::chrono::milliseconds(1000U))))
        .Times(1);
    CTimeoutMain::g_CTimeoutMain->waitForNotify();
}

TEST_F(CTimeoutmain_UT, scheduleCallbacks)
{
    EXPECT_CALL(*g_mockCThread, start(_)).WillOnce(Return(true));
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, wait(_))
        .WillRepeatedly(Invoke([](std::unique_lock<std::mutex>&) { CTimeoutMain::m_aborted = true; }));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("timeout main thread \"name\" started.")));
    CTimeoutMain::init("ref", "name", true);

    // empty list, nothing happens
    EXPECT_CALL(*g_mock_CtimeoutHandle, cmp(_)).WillRepeatedly(Return(0));
    CTimeoutMain::g_CTimeoutMain->scheduleCallbacks();

    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, notify_one()).Times(AnyNumber());
    static_cast<void>(
        CTimeoutMain::g_CTimeoutMain->start(std::chrono::milliseconds(1000U), CTimeoutCallback("", nullptr, false)));
    {
        // timeout not reached, nothing happens
        EXPECT_CALL(*g_MockChronoPtr, now()).WillOnce(Return(0U));
        EXPECT_CALL(*g_mock_CtimeoutHandle, getAbsTimePoint())
            .WillOnce(Return(std::chrono::time_point<ara::core::SteadyClock>(std::chrono::milliseconds(1000U))));
        EXPECT_CALL(*g_mockCLogger,
                    trace(_, _, ::testing::HasSubstr("No callback provided to timeout thread (name: \"Bad\"")));
        CTimeoutMain::g_CTimeoutMain->scheduleCallbacks();
    }
    {
        String bad{"Bad"};
        // timeout reached, but call fails
        EXPECT_CALL(*g_MockChronoPtr, now()).WillOnce(Return(1000U));
        EXPECT_CALL(*g_mock_CtimeoutHandle, getAbsTimePoint())
            .WillOnce(Return(std::chrono::time_point<ara::core::SteadyClock>(std::chrono::milliseconds(1000U))));
        static_cast<void>(CTimeoutMain::g_CTimeoutMain->start(std::chrono::milliseconds(1000U),
                                                              CTimeoutCallback("", nullptr, false)));
        EXPECT_CALL(*g_mock_CtimeoutCallback, getName()).WillOnce(ReturnRef(bad));
        EXPECT_CALL(*g_mock_CtimeoutCallback, getCallBack()).WillOnce(Return(nullptr));
        CTimeoutMain::g_CTimeoutMain->scheduleCallbacks();
    }
    {
        String good{"Good"};
        // timeout reached, call succeeds
        EXPECT_CALL(*g_MockChronoPtr, now()).WillOnce(Return(1000U));
        EXPECT_CALL(*g_mock_CtimeoutHandle, getAbsTimePoint())
            .WillOnce(Return(std::chrono::time_point<ara::core::SteadyClock>(std::chrono::milliseconds(1000U))));
        static_cast<void>(CTimeoutMain::g_CTimeoutMain->start(std::chrono::milliseconds(1000U),
                                                              CTimeoutCallback("", nullptr, false)));
        EXPECT_CALL(*g_mock_CtimeoutCallback, getName()).WillOnce(ReturnRef(good));
        EXPECT_CALL(*g_mock_CtimeoutCallback, doLogging()).WillOnce(Return(true));
        EXPECT_CALL(*g_mock_CtimeoutCallback, getCallBack()).WillOnce(Return(g_function));
        EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("Timeout thread timed out (name: \"Good\"")));
        EXPECT_FALSE(function_called);
        CTimeoutMain::g_CTimeoutMain->scheduleCallbacks();
        EXPECT_TRUE(function_called);
    }
    {
        // timeout reached, now without trace
        EXPECT_CALL(*g_MockChronoPtr, now()).WillOnce(Return(1000U));
        EXPECT_CALL(*g_mock_CtimeoutHandle, getAbsTimePoint())
            .WillOnce(Return(std::chrono::time_point<ara::core::SteadyClock>(std::chrono::milliseconds(1000U))));
        static_cast<void>(CTimeoutMain::g_CTimeoutMain->start(std::chrono::milliseconds(1000U),
                                                              CTimeoutCallback("", nullptr, false)));
        EXPECT_CALL(*g_mock_CtimeoutCallback, doLogging()).WillOnce(Return(false));
        EXPECT_CALL(*g_mock_CtimeoutCallback, getCallBack()).WillOnce(Return(g_function));
        CTimeoutMain::g_CTimeoutMain->scheduleCallbacks();
    }
}

TEST_F(CTimeoutmain_UT, thread)
{
    EXPECT_CALL(*g_mockCThread, start(_)).WillOnce(Return(true));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("timeout main thread \"name\" started.")));
    CTimeoutMain::init("ref", "name", true);

    CTimeoutMain::m_aborted = false;
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, wait(_))
        .WillOnce(Invoke([](std::unique_lock<std::mutex>&) {}))
        .WillOnce(Invoke([](std::unique_lock<std::mutex>&) { CTimeoutMain::m_aborted = true; }));
    CTimeoutMain::g_CTimeoutMain->thread();
}

TEST_F(CTimeoutmain_UT, getUniqueKey)
{
    EXPECT_CALL(*g_mockCThread, start(_)).WillOnce(Return(true));
    EXPECT_CALL(*std::Mock_condition_variableDelegate<std::mutex>::mock, wait(_))
        .WillRepeatedly(Invoke([](std::unique_lock<std::mutex>&) { CTimeoutMain::m_aborted = true; }));
    CTimeoutMain::init("ref", "name");
    for (uint32_t i = 0; i < 100; ++i)
    {
        auto result = CTimeoutMain::g_CTimeoutMain->getUniqueKey();
        EXPECT_EQ(i, result);
    }
}
