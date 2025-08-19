//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// \file      APL_Timeout_UT.cpp
/// \brief     apl/Timeout Unit Test Cases
/// \copyright Robert Bosch GmbH  2018
///

#include "apl/Timeout.hpp"
#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "gtest/gtest.h"

namespace exm
{
namespace testing
{
using ::testing::DoAll;
/// @brief Fixture for apl/Timeout Unit Test Cases

/// @page APL_Timeout_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APL_Timeout_UT
///      :id: TS_UT_APL_Timeout
///      :status: accepted
///      :tests: SC_EXM_APL
///
///      **Test Scope**
///
///           This unit test case is to verify the starting and ending of the process.
///
///      **Test Design**
///
///          Google test with individual instances of the apl::Timeout object in each test.
///
///      **Test cases**
///
///      .. doxygenpage:: APL_Timeout_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for InitializeFails**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, InitializeFails)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;

    EXPECT_CALL(server_mock, GetNew(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock),
            ::testing::Return(StdReturnType::FATAL_ERROR)));

    apl::Timeout timeout;
    timeout.SetReportingFlag(false);

    ASSERT_NE(timeout.Initialize(server_mock), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for StartStartingFails**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, StartStartingFails)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = true;

    EXPECT_CALL(server_mock, GetNew(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);
    ASSERT_NE(
        timeout.Start_StartingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for StartStoppingFails**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, StartStoppingFails)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = true;

    EXPECT_CALL(server_mock, GetNew(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);
    ASSERT_NE(
        timeout.Start_StoppingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for CancelFails**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, CancelFails)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = true;

    EXPECT_CALL(server_mock, GetNew(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, Cancel())
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);

    ASSERT_EQ(
        timeout.Start_StartingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);

    ASSERT_NE(timeout.Cancel(), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for InitializeStartStartingAndCancelReportingProcess**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, InitializeStartStartingAndCancelReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = true;

    EXPECT_CALL(server_mock, GetNew(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, Cancel()).Times(1);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);

    // re-call it to chekc that GetNew() won't be called
    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);

    ////// start starting and cancel ///////////////////
    ASSERT_EQ(
        timeout.Start_StartingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);

    ASSERT_EQ(timeout.Cancel(), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for InitializeStartStartingAndCancelNonReportingProcess**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, InitializeStartStartingAndCancelNonReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = false;

    EXPECT_CALL(server_mock, GetNew(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull())).Times(0);
    EXPECT_CALL(timeout_mock, Cancel()).Times(0);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);

    // re-call it to chekc that GetNew() won't be called
    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);

    ASSERT_EQ(
        timeout.Start_StartingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);

    ASSERT_EQ(timeout.Cancel(), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for InitializeStartStoppingAndCancelReportingProcess**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, InitializeStartStoppingAndCancelReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = true;

    EXPECT_CALL(server_mock, GetNew(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, Cancel()).Times(1);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);

    // re-call it to chekc that GetNew() won't be called
    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);

    ////// start starting and cancel ///////////////////
    ASSERT_EQ(
        timeout.Start_StoppingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);

    ASSERT_EQ(timeout.Cancel(), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for InitializeStartStoppingAndCancelNonReportingProcess**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, InitializeStartStoppingAndCancelNonReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = false;

    EXPECT_CALL(server_mock, GetNew(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, Cancel()).Times(1);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);

    // re-call it to chekc that GetNew() won't be called
    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);

    ASSERT_EQ(
        timeout.Start_StoppingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);

    ASSERT_EQ(timeout.Cancel(), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for InitializeStartStoppingAndExpireReportingProcess**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, InitializeStartStoppingAndExpireReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = true;

    EXPECT_CALL(server_mock, GetNew(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, Cancel()).Times(0);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);

    // re-call it to chekc that GetNew() won't be called
    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);

    ////// start starting and cancel ///////////////////
    ASSERT_EQ(
        timeout.Start_StoppingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);

    timeout.TimeoutExpired();

    ASSERT_EQ(timeout.Cancel(), StdReturnType::OK);
}
}
}