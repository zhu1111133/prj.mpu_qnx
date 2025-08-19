//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// \file      TimeoutServerServerLock_UT.cpp
/// \brief     UTILS Test Cases for TimeoutServer feature
/// \copyright Robert Bosch GmbH  2018
/// \author    Adrian Pass

#include "gtest/gtest.h"
#include "utils/TimeoutServer.hpp"
#include "utils/StdReturnType.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include <pthread.h>
#include "TestMacros.hpp"
#include "function_replacement/Mutex.hpp"
#include "function_replacement/Thread.hpp"
#include "function_replacement/Time.hpp"

namespace exm
{
namespace testing
{
static constexpr uint32_t MAXTIMEOUTS = 100;
static constexpr uint32_t POLLING_MS = 200;
/// @brief   Fixture for additional unit testing of TimeoutServer

/// @page TimeoutServerLock_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  TimeoutServerLock_UT
///      :id: TS_UT_TimeoutServerLock
///      :status: accepted
///      :tests: SC_EXM_UTILS
///
///      **Test Scope**
///
///          This unit test case is to verify functionalities of TimeoutServer class where locking fails.
///
///      **Test Design**
///
///          Google test with mocked interfaces for TimeoutServer class.
///
///      **Test cases**
///
///      .. doxygenpage:: TimeoutServerLock_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    TimeoutServerLock_UT
class TimeoutServerLock_UT : public ::testing::Test
{
public:
    utils::TimeoutServer<MAXTIMEOUTS> timeoutServer{ POLLING_MS };
    utils::IThread& thread{ timeoutServer };
    Mock_ITimeoutNotificator notificator;
};

class FakeNotificator : public utils::ITimeoutNotificator
{
public:
    virtual void TimeoutNotification(void*) override {}
};

/// @page TimeoutServerLock_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Routine When Get Time Fails**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServerLock_UT, FailsRoutineWhenGetTimeFails)
{
    FailGetTimeIn(1);
    thread.routine();
}

/// @page TimeoutServerLock_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Routine When Incrementing Expectations Fail Due To The Lock Failing**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServerLock_UT, FailsRoutineWhenIncrementingExpectationsFailDueToTheLockFailing)
{
    // We use a fake notificator instead of a mock here as the mock interferes
    // with the locking failure we are trying to produce as GMock internally
    // uses locks too.
    FakeNotificator fakeNotificator;
    utils::ITimeout* timeout;
    ASSERT_OK(timeoutServer.Start());
    ASSERT_OK(timeoutServer.GetNew(&timeout));
    ASSERT_OK(timeoutServer.cancel());
    ASSERT_OK(timeoutServer.Join());
    ASSERT_NE(timeout, nullptr);
    ASSERT_OK(timeout->Start(0u, fakeNotificator, nullptr));
    FailLockingIn(3);
    thread.routine();
}

/// @page TimeoutServerLock_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Routine When Timeout Check Fails**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServerLock_UT, FailsRoutineWhenTimeoutCheckFails)
{
    utils::ITimeout* timeout;
    ASSERT_OK(timeoutServer.Start());
    ASSERT_OK(timeoutServer.GetNew(&timeout));
    ASSERT_OK(timeoutServer.cancel());
    ASSERT_OK(timeoutServer.Join());
    ASSERT_NE(timeout, nullptr);
    ASSERT_OK(timeout->Start(0u, notificator, nullptr));
    FailLockingIn(1);
    thread.routine();
}

} // namespace testing
} // namespace exm
