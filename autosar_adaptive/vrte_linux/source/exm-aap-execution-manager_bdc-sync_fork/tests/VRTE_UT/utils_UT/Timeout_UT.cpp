//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// \file      Timeout_UT.cpp
/// \brief     UTILS Test Cases for Timeout feature
/// \copyright Robert Bosch GmbH  2019
/// \author    Arnaud Riess

#include "gtest/gtest.h"
#include "utils/Timeout.hpp"
#include "utils/StdReturnType.hpp"
#include <pthread.h>
#include "TestMacros.hpp"
#include "function_replacement/Time.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServices.hpp"

namespace exm
{
namespace testing
{
/// @brief   Fixture for unit testing of Timeout

/// @page Timeout_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  Timeout_UT
///      :id: TS_UT_Timeout
///      :status: accepted
///      :tests: SC_EXM_UTILS
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of Timeout class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for Timeout class.
///
///      **Test cases**
///
///      .. doxygenpage:: Timeout_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    Timeout_UT
class Timeout_UT : public ::testing::Test
{
public:
    utils::Timeout timeout;
    Mock_ITimeoutServices services;
    Mock_ITimeoutNotificator notificator;
    utils::ITimeoutController& controller{ timeout };

    void init() { controller.init(services); }
};

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Start If Timeout Is Not Initialized**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsStartIfTimeoutIsNotInitialized)
{
    EXPECT_ERR(timeout.Start(10u, notificator, nullptr));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Start When Locking Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsStartWhenLockingFails)
{
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(timeout.Start(10u, notificator, nullptr));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Start When Get Time Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsStartWhenGetTimeFails)
{
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(services, Unlock()).WillOnce(::testing::Return(StdReturnType::OK));
    FailGetTimeIn(1);
    EXPECT_ERR(timeout.Start(10u, notificator, nullptr));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Start When Unlocking Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsStartWhenUnlockingFails)
{
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(services, Unlock()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(timeout.Start(10u, notificator, nullptr));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Start When Interrupting Server Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsStartWhenInterruptingServerFails)
{
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(services, Unlock()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(services, InterruptServer())
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(timeout.Start(10u, notificator, nullptr));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Cancel If Timeout Is Not Initialized**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsCancelIfTimeoutIsNotInitialized) { EXPECT_ERR(timeout.Cancel()); }

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Cancel When Locking Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsCancelWhenLockingFails)
{
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(timeout.Cancel());
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Cancel When Unlocking Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsCancelWhenUnlockingFails)
{
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(services, Unlock()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(timeout.Cancel());
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Check If Timeout Is Not Initialized**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsCheckIfTimeoutIsNotInitialized)
{
    utils::Time now;
    utils::Time min_abs_time;
    EXPECT_ERR(controller.Check(now, min_abs_time));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Check When Locking Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsCheckWhenLockingFails)
{
    utils::Time now;
    utils::Time min_abs_time;
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(controller.Check(now, min_abs_time));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Check When Unlocking Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsCheckWhenUnlockingFails)
{
    utils::Time now;
    utils::Time min_abs_time;
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(services, Unlock()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(controller.Check(now, min_abs_time));
}

} // namespace testing
} // namespace exm
