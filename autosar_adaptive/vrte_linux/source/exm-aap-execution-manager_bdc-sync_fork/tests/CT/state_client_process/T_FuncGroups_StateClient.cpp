//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      T_FuncGroups_StateClient.cpp
/// @brief     Declaration/Definition of T_FuncGroups_StateClient
/// @author    baetz
//=============================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"
// #include "ValidateVersionInfo.hpp"

#include <pthread.h>
#include <string.h>
#include <time.h>
#include <limits.h>
#include <errno.h>
#include <vector>
#include <map>

#include "fgclt/FuncGroupClientConfig.hpp"
#include "log/Debug.hpp"
#include "fga/FuncGroupName.hpp"
#include "bosch/vrte/exm/StateClient.hpp"
#include "VersionInfo_LibrbStateClient.h"

#include "mocks/Mock_IStateClientNotificator.hpp"
#include "ExpectationsWrapper.hpp"

#include "MFE_Data.hpp"

namespace exm
{

namespace testing
{

/// @brief StateClient side test class to test StateClient (FGClient) and FGController/FGManager interaction in dedicated processes.
///
/// Issues several requests and expects certain responses to these requests from ExM side.
/// Interacts with FuncGroups_FGMSide, which must run before this calls is executed as a child process.

/// @page STATE_CLIENT_CompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: StateClient side test class to test StateClient (FGClient) and FGController/FGManager interaction in dedicated processes.
///      :id: TS_COMPONENT_STATE_CLIENT
///      :status: accepted
///      :tests: SC_EXM_STATE_CLIENT
/// 
///      **Test Scope**
/// 
///          This component test is focusing on the State Client.
/// 
///      **Test Design**
/// 
///          The following test was used without modification:
///             - State Client
///
/// 
///      **Test cases**
/// 
///      .. doxygenpage:: State_Client_Testcases
///         :project: exm_aap_execution_manager
/// 
/// @endverbatim
/// @}
class FuncGroups_StateClientSide: public ::testing::Test
{
public:
    FuncGroups_StateClientSide() :
            stateClient()
    {
        group1_Name.TrySetStr(GROUP1_NAME);
        group213_Name.TrySetStr(GROUP213_NAME);
    }

    void SetUp()
    {
    }

    void TearDown()
    {
    }

    bosch::vrte::exm::StateClient stateClient; //!< Component under test

    Mock_IStateClientNotificator notifier;

    ExpectationsWrapper stateClientNotificationWaiter;

    static constexpr const uint64_t SHORT_BREAK_NS = 3000000;
    fga::FuncGroupName group1_Name;
    fga::FuncGroupName group213_Name;

protected:

    void ExpectSetStateNotification(bosch::vrte::exm::StateClientResult expectedResult, int nrOfCalls, const char* funcGroup, const char* funcGroupState)
    {
        stateClientNotificationWaiter.IncrementExpectationsBy(nrOfCalls);
        EXPECT_CALL(notifier, SetStatePartFinished(::testing::_, ::testing::StrEq(funcGroup), ::testing::StrEq(funcGroupState))).Times(::testing::AtLeast(nrOfCalls));
        EXPECT_CALL(notifier, SetStateFinished(expectedResult, ::testing::_)).Times(nrOfCalls).WillRepeatedly(
                ::testing::InvokeWithoutArgs(&stateClientNotificationWaiter,
                        &ExpectationsWrapper::SignalOneCall));
    }

    void ExpectGetStateNotification(bosch::vrte::exm::StateClientResult expectedResult,
            int nrOfCalls)
    {
        stateClientNotificationWaiter.IncrementExpectationsBy(nrOfCalls);
        EXPECT_CALL(notifier, GetStateFinished(expectedResult,::testing::NotNull(),
                        ::testing::Le(utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME) )).Times(
                nrOfCalls).WillRepeatedly(
                ::testing::InvokeWithoutArgs(&stateClientNotificationWaiter,
                        &ExpectationsWrapper::SignalOneCall));
    }
    void WaitForNotifications()
    {
        stateClientNotificationWaiter.StartWaiting(60000);
    }

    void WaitForShortTimeInterval()
    {
        timespec sleepTime
        { 0, SHORT_BREAK_NS };
        clock_nanosleep(CLOCK_MONOTONIC, 0, &sleepTime, nullptr);
    }

    void TryToReachState(const char* groupName, const char* stateNameTo)
    {
        ExpectSetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1, groupName, stateNameTo);
        bosch::vrte::exm::StateClientResult result = stateClient.SetState(groupName, stateNameTo,
                notifier);
        ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

        WaitForNotifications();
        //Short time wait is necessary here and in all following tests to
        //avoid a "race condition" in FuncGroupJob to affect tests
        //which execute in fast succession. (A job may not be freed yet at the
        //beginning of the next test, see comment in FuncGroupJob.cpp, l. 251).
        WaitForShortTimeInterval();
    }

    void TryToReachStateBulkRequest(const bosch::vrte::exm::IStateClient::TransitionRequests requests)
    {
        // Set ExpectSetStateNotification() for each item in bulk request, currently just ONE
        for(auto r=requests.cbegin(); r!=requests.cend(); ++r) {
            ExpectSetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1, r->funcGroupName, r->funcGroupStateName);
        }

        bosch::vrte::exm::StateClientResult result = stateClient.SetState(requests, notifier);
        ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

        WaitForNotifications();
        //Short time wait is necessary here and in all following tests to
        //avoid a "race condition" in FuncGroupJob to affect tests
        //which execute in fast succession. (A job may not be freed yet at the
        //beginning of the next test, see comment in FuncGroupJob.cpp, l. 251).
        WaitForShortTimeInterval();
    }

};


// Test commented to exclude rapidjson files from coverage
// TEST_F(FuncGroups_StateClientSide, CheckVersion)
// {
//     printf("ara::exec Versioning Info: %s\n", VersionInfo_LibrbStateClient());
//     ValidateVersionInfo(VersionInfo_LibrbStateClient());
// }

/// \test Basic test of GetState functionality when FG is in OFF state.
/// @page State_Client_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of GetState functionality when FG is in OFF state.**
///                                                                                                           
/// @endverbatim
/// @}
TEST_F(FuncGroups_StateClientSide, GetStateBasicOff)
{
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);

    bosch::vrte::exm::StateClientResult result = stateClient.GetState(group1_Name.AsStr(), fgStateBuffer,
            sizeof(fgStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    WaitForNotifications();
    int strTest = strcmp(fgStateBuffer, "Off");
    ASSERT_EQ(strTest, 0);
    WaitForShortTimeInterval();
}

/// @page State_Client_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of SetState functionality**
///                                                                                                           
/// @endverbatim
/// @}
/// \test Basic test of SetState functionality
TEST_F(FuncGroups_StateClientSide, SetStateBasic)
{
    TryToReachState(group1_Name.AsStr(), state3_Name);
}

/// @page State_Client_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of GetState functionality. FGM is running continuously, so state is still state3.**
///                                                                                                           
/// @endverbatim
/// @}
/// \test Basic test of GetState functionality. FGM is running continuously, so state is still state3.
TEST_F(FuncGroups_StateClientSide, GetStateBasic)
{
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);

    bosch::vrte::exm::StateClientResult result = stateClient.GetState(group1_Name.AsStr(), fgStateBuffer,
            sizeof(fgStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    WaitForNotifications();
    int strTest = strcmp(fgStateBuffer, state3_Name);
    ASSERT_EQ(strTest, 0);
    WaitForShortTimeInterval();
}

/// @page State_Client_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of SetState functionality**
///                                                                                                           
/// @endverbatim
/// @}
/// \test Basic test of SetState functionality
TEST_F(FuncGroups_StateClientSide, SetStateBasicOff)
{
    TryToReachState(group1_Name.AsStr(), "Off");
}

/// @page State_Client_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of GetState functionality when FG is in OFF state.**
///                                                                                                           
/// @endverbatim
/// @}
/// \test Basic test of GetState functionality when FG is in OFF state.
TEST_F(FuncGroups_StateClientSide, GetStateBasicOff2)
{
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);

    bosch::vrte::exm::StateClientResult result = stateClient.GetState(group1_Name.AsStr(), fgStateBuffer,
            sizeof(fgStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    WaitForNotifications();
    int strTest = strcmp(fgStateBuffer, "Off");
    ASSERT_EQ(strTest, 0);
    WaitForShortTimeInterval();
}

/// @page State_Client_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bulk request test of SetState functionality**
///                                                                                                           
/// @endverbatim
/// @}
/// \test Bulk request test of SetState functionality
TEST_F(FuncGroups_StateClientSide, SetStateBulkRequest)
{
    bosch::vrte::exm::FuncGroupTransition transTo_fg1_state3 = bosch::vrte::exm::FuncGroupTransition(group1_Name.AsStr(), state3_Name);
    bosch::vrte::exm::IStateClient::TransitionRequests requests;

    ASSERT_OK(requests.try_push_back(transTo_fg1_state3));

    TryToReachStateBulkRequest(requests);
}

/// @page State_Client_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of GetState functionality. FGM is running continuously, so state is still state3.**
///                                                                                                           
/// @endverbatim
/// @}
/// \test Basic test of GetState functionality. FGM is running continuously, so state is still state3.
TEST_F(FuncGroups_StateClientSide, GetStateBasic2)
{
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);

    bosch::vrte::exm::StateClientResult result = stateClient.GetState(group1_Name.AsStr(), fgStateBuffer,
            sizeof(fgStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    WaitForNotifications();
    int strTest = strcmp(fgStateBuffer, state3_Name);
    ASSERT_EQ(strTest, 0);
    WaitForShortTimeInterval();
}

}// namespace testing

}  // namespace exm
