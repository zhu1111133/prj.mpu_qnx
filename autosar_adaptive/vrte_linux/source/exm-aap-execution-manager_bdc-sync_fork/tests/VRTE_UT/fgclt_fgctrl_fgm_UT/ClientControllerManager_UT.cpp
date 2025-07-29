//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ClientControllerManager_UT.cpp
/// @brief     Declaration/Definition of ClientControllerManager_UT
/// @author    baetz
//=============================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include <errno.h>
#include <limits.h>
#include <map>
#include <pthread.h>
#include <string.h>
#include <time.h>
#include <vector>

#include "fgclt/FuncGroupClientConfig.hpp"
#include "log/Debug.hpp"
#include "utils/EnVariables.hpp"

#include "bosch/vrte/exm/StateClient.hpp"
#include "fgclt/FuncGroupClient.hpp"
#include "fgctrl/FuncGroupController.hpp"
#include "fgm/FuncGroupManager.hpp"

#include "helper/FunctionGroupStaticData.hpp"
#include "helper/FunctionStateStaticData.hpp"

#include "ExpectationsWrapper.hpp"
#include "gmock_extra_action.hpp"
#include "mocks/Mock_IAppInstanceWorker.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IFuncGroupNotificator.hpp"
#include "mocks/Mock_IFuncGroupStaticDataAccessor.hpp"
#include "mocks/Mock_IFuncGroupUniqueIdTranslator.hpp"
#include "mocks/Mock_ISpecialStateTransitionCheck.hpp"
#include "mocks/Mock_IStateClientNotificator.hpp"
#include "mocks/Mock_IAppInstPropertiesAccessor.hpp"

namespace exm
{

namespace testing
{
using ::testing::DoAll;

/// @page ClientControllerManager_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ClientControllerManager_UT
///      :id: TS_UT_ClientControllerManager
///      :status: accepted
///      :tests:
///         SC_EXM_FGCLT,
///         SC_EXM_FGCTRL,
///         SC_EXM_FGM
///
///      **Test Scope**
///
///          - Test class to test StateClient (FGClient) and FGController/FGManager interaction in a single process.
///          - From a set-up perspective, this is a combination of the component tests for FGClient (FGCLT) and FGManager(FGM).
///          - Executed is a subset of the FGClient tests.
///          - Running in one process and tread has the advantage of easier synchronization between the StM and ExM activities.
///          - The state_client_process component test provides a dedicated test for interaction in separate processes.
///
///      **Test Design**
///
///          Google test with mocked interfaces for ClientControllerManager_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: ClientControllerManager_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
///
/// @class ClientControllerManager_UT
/// @brief Test class to test StateClient (FGClient) and FGController/FGManager interaction in a single process.
///
/// From a set-up perspective, this is a combination of the component tests for FGClient (FGCLT) and FGManager(FGM).
/// Executed is a subset of the FGClient tests.
/// Running in one process and tread has the advantage of easier synchronization between the StM and ExM activities.
/// The state_client_process component test provides a dedicated test for interaction in separate processes.
class ClientControllerManager_UT : public ::testing::Test
{
public:
    ClientControllerManager_UT()
        : stateClient(), controller(fgm, translator, itranscheck, errorReporter, propAccessor), fgm(staticDataAccessor, appInstanceLauncher, errorReporter), appInstanceNotificator(nullptr)
    {
        // All calls to the mock shall fail if they are not configured
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));
        ON_CALL(appInstanceLauncher, StartAppInst(::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));

        ON_CALL(itranscheck, CheckTransition(::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(msm::SpecialAction::NOTHING_SPECIAL));
        group1_Name.TrySetStr("FuncGroup1");
        group213_Name.TrySetStr("FuncGroupTwoHundredAndThirteeen");
        state3_Name.TrySetStr("FuncGroupState3");
        state50_Name.TrySetStr("FuncGroupState/With/Identifier/Fifty/And/A/Longer/Name/That/Looks/Like/A/Path");
    }

    void SetUp()
    {
        //Create pipes
        int rv = -1;
        if (fds_1[0] < 0 || fds_1[1] < 0)
        {
            rv = pipe(fds_1);
            ASSERT_EQ(rv, 0);

            DEBUG_INFO_F("Created pipe: Read/Write: %d / %d", fds_1[0], fds_1[1]);
        }
        if (fds_2[0] < 0 || fds_2[1] < 0)
        {
            rv = pipe(fds_2);
            ASSERT_EQ(rv, 0);

            DEBUG_INFO_F("Created pipe: Read/Write: %d / %d", fds_2[0], fds_2[1]);
        }
        //Set pipes on exm side
        int fdList[2];
        fdList[0] = fds_2[0];
        fdList[1] = fds_1[1];
        int pipefd[2];
        rv = pipe(pipefd);
        ASSERT_EQ(rv, 0);
        internalPipe.read_fd = pipefd[0];
        internalPipe.write_fd = pipefd[1];
        //Initialize component under test, single client only.
        StdReturnType result = controller.StartWaitingForRequests(fdList, 1, internalPipe);
        ASSERT_EQ(result, StdReturnType::OK);
        //Set env vars to read from StateClient
        //Reserve buffer for int string, unint64 is about 10^18, so 20 chars should be sufficient with margin.
        char fdBuffer[20];
        rv = sprintf(fdBuffer, "%d", fds_1[0]);
        ASSERT_GT(rv, 0);
        //Set the env var. Overwriting old value should not be necessary.
        rv = setenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR, fdBuffer, 0);
        ASSERT_EQ(rv, 0);

        rv = sprintf(fdBuffer, "%d", fds_2[1]);
        ASSERT_GT(rv, 0);
        //Set the env var. Overwriting old value should not be necessary.
        rv = setenv(utils::CLIENT_SEND_PIPE_ENV_VAR, fdBuffer, 0);
        ASSERT_EQ(rv, 0);

        //Right now, test does not expect any fatal errors.
        ExpectNoFatalError();
    }

    void TearDown()
    {
        controller.Cancel();
        controller.Join();
        int rv = close(internalPipe.read_fd);
        EXPECT_EQ(rv, 0);
        rv = close(internalPipe.write_fd);
        EXPECT_EQ(rv, 0);
    }

    bosch::vrte::exm::StateClient stateClient; //!< Component under test
    FuncGroupController controller;            ///< Component under test
    FuncGroupManager fgm;                      ///< Component under test

    Mock_IFuncGroupUniqueIdTranslator translator;
    ::testing::NiceMock<Mock_ISpecialStateTransitionCheck> itranscheck;
    Mock_ICriticalError errorReporter;
    ::testing::NiceMock<Mock_IFuncGroupStaticDataAccessor> staticDataAccessor;
    Mock_IAppInstanceWorker appInstanceLauncher;
    Mock_IFuncGroupNotificator funcGroupNotificator;
    Mock_IStateClientNotificator notifier;
    Mock_IAppInstPropertiesAccessor propAccessor;

    /// @brief Pointer to instance of AppInstanceLauncherNotificator
    IAppInstanceWorkerNotificator* appInstanceNotificator;
    /// @brief List for Function Group Static Data setup of the MFE Mocks
    std::map<FuncGroupId, FunctionGroupStaticData> fgStaticDataList;

    ExpectationsWrapper stateClientNotificationWaiter;
    ExpectationsWrapper applicationLaunchCallWaiter;

    static constexpr const uint64_t LONG_BREAK_NS = 50000000;
    static constexpr const uint64_t SHORT_BREAK_NS = 3000000;

    exm::AppInstId appWithId_1 = static_cast<exm::AppInstId>(1);
    ; ///< AppInstId with an Id of 1
    exm::AppInstId appWithId_3 = static_cast<exm::AppInstId>(3);
    ; ///< AppInstId with an Id of 3
    exm::AppInstId appWithId_7 = static_cast<exm::AppInstId>(7);
    ; ///< AppInstId with an Id of 7
    exm::AppInstId appWithId_9 = static_cast<exm::AppInstId>(9);
    ;                                                                ///< AppInstId with an Id of 9
    exm::AppInstId appWithId_255 = static_cast<exm::AppInstId>(255); ///< AppInstId with an Id of 255

    FuncGroupId group1_Id = static_cast<FuncGroupId>(1);     ///< Definition of a FG ID for testing purposes.
    FuncGroupId group213_Id = static_cast<FuncGroupId>(213); ///< Definition of a FG ID for testing purposes.

    fga::FuncGroupName group1_Name;
    fga::FuncGroupName group213_Name;

    FuncGroupStateId state3_Id = static_cast<FuncGroupStateId>(3);   ///< Definition of a FG State ID for testing purposes.
    FuncGroupStateId state50_Id = static_cast<FuncGroupStateId>(50); ///< Definition of a FG State ID for testing purposes.

    fga::FuncGroupStateName state3_Name;
    fga::FuncGroupStateName state50_Name;

protected:
    /// \brief File descriptor to set up pipe for communication.
    static int fds_1[2];
    /// \brief File descriptor to set up pipe for communication.
    static int fds_2[2];

    utils::Pipe internalPipe; ///< Internal Pipe used within FGCTRL.

    void ExpectSetStateNotification(bosch::vrte::exm::StateClientResult expectedResult, int nrOfCalls)
    {
        stateClientNotificationWaiter.IncrementExpectationsBy(nrOfCalls);
        EXPECT_CALL(notifier, SetStatePartFinished(::testing::_, ::testing::_, ::testing::_)).Times(::testing::AtLeast(nrOfCalls));
        EXPECT_CALL(notifier, SetStateFinished(expectedResult, ::testing::_)).Times(nrOfCalls).WillRepeatedly(::testing::InvokeWithoutArgs(&stateClientNotificationWaiter, &ExpectationsWrapper::SignalOneCall));
    }

    void ExpectGetStateNotification(bosch::vrte::exm::StateClientResult expectedResult, int nrOfCalls)
    {
        stateClientNotificationWaiter.IncrementExpectationsBy(nrOfCalls);
        EXPECT_CALL(notifier, GetStateFinished(expectedResult, ::testing::NotNull(), ::testing::Le(utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME))).Times(nrOfCalls).WillRepeatedly(::testing::InvokeWithoutArgs(&stateClientNotificationWaiter, &ExpectationsWrapper::SignalOneCall));
    }

    void WaitForNotifications()
    {
        stateClientNotificationWaiter.StartWaiting(60000);
    }

    void WaitForApplicationLaunchCalls()
    {
        applicationLaunchCallWaiter.StartWaiting(60000);
    }

    void WaitForTimeInterval()
    {
        timespec sleepTime { 0, LONG_BREAK_NS };
        clock_nanosleep(CLOCK_MONOTONIC, 0, &sleepTime, nullptr);
    }

    void WaitForShortTimeInterval()
    {
        timespec sleepTime { 0, SHORT_BREAK_NS };
        clock_nanosleep(CLOCK_MONOTONIC, 0, &sleepTime, nullptr);
    }

    void ExpectNoFatalError()
    {
        EXPECT_CALL(errorReporter, report(::testing::_)).Times(0);
    }

    void ExpectStateTransitionFromOff(fga::FuncGroupName& groupName, FuncGroupId group, fga::FuncGroupStateName& stateNameTo, FuncGroupStateId stateIdTo)
    {
        ExpectSetStateTranslations(groupName, group, stateNameTo, stateIdTo);
        auto iter = fgStaticDataList.find(group);
        if (iter == fgStaticDataList.end())
        {
            FAIL() << "ExpectStateTransitionFromOff: FG not configured!";
        }
        auto stateIter = iter->second._stateConfig.find(stateIdTo);
        if (iter == fgStaticDataList.end())
        {
            FAIL() << "ExpectStateTransitionFromOff: FG State not configured!";
        }

        for (auto appId : stateIter->second._appInstIds)
        {
            ExpectStartOfAppInstId(appId);
        }
    }

    void ExpectSetStateTranslations(fga::FuncGroupName& groupName, FuncGroupId group, fga::FuncGroupStateName& stateName, FuncGroupStateId state)
    {
        // FuncGroup
        EXPECT_CALL(translator, GetFuncGroup(group, ::testing::_))
            .Times(1)
            .WillRepeatedly(
                DoAll(
                    ::testing::SetArgReferee<1>(groupName),
                    ::testing::Return(StdReturnType::OK)));

        // FuncGroupState
        EXPECT_CALL(translator, GetFuncGroupState(group, state, ::testing::_))
            .Times(1)
            .WillRepeatedly(
                DoAll(
                    ::testing::SetArgReferee<2>(stateName),
                    ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(translator, GetFuncGroupId(::testing::StrEq(groupName.AsStr()))).WillOnce(::testing::Return(group));
        EXPECT_CALL(translator, GetFuncGroupStateId(group, ::testing::StrEq(stateName.AsStr()))).WillOnce(::testing::Return(state));
    }

    void ExpectGetStateTranslations(fga::FuncGroupName& groupName, FuncGroupId group, fga::FuncGroupStateName& fgStateName, FuncGroupStateId stateToReturn, uint32_t nrOfTimes = 1)
    {
        EXPECT_CALL(translator, GetFuncGroupId(::testing::StrEq(groupName.AsStr()))).Times(nrOfTimes).WillRepeatedly(::testing::Return(group));
// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
/*
        EXPECT_CALL(translator, GetFuncGroupState(group, stateToReturn, ::testing::_))
            .Times(nrOfTimes)
            .WillRepeatedly(
                DoAll(
                    ::testing::SetArgReferee<2>(fgStateName),
                    ::testing::Return(StdReturnType::OK)));
*/
    }

    /// @brief Setup Launcher mock to expect the start of an AppInstId
    ///
    /// @param[in]      appInstId       Application Instance Id
    void ExpectStartOfAppInstId(const AppInstId appInstId)
    {
        EXPECT_CALL(appInstanceLauncher, StartAppInst(appInstId, ::testing::NotNull())).Times(1).WillOnce(::testing::DoAll(::testing::SaveArg<1>(&appInstanceNotificator), ::testing::InvokeWithoutArgs(&applicationLaunchCallWaiter, &ExpectationsWrapper::SignalOneCall), ::testing::Return(StdReturnType::OK)));
        applicationLaunchCallWaiter.IncrementExpectationsBy(1);
    }

    /// @brief Setup Launcher mock to expect the stop of an AppInstId
    ///
    /// @param[in]      appInstId       Application Instance Id
    void ExpectStopOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(appInstanceLauncher, StopAppInst(appInstId, ::testing::NotNull())).Times(1).WillOnce(::testing::DoAll(::testing::SaveArg<1>(&appInstanceNotificator), ::testing::InvokeWithoutArgs(&applicationLaunchCallWaiter, &ExpectationsWrapper::SignalOneCall), ::testing::Return(StdReturnType::OK)));
        applicationLaunchCallWaiter.IncrementExpectationsBy(1);
    }

    /// @brief Setup MFE mock using the fgStaticDataList
    void SetupFGDataInMFE()
    {
        for (auto& fgStaticData : fgStaticDataList)
        {
            SetupFunctionGroupOffState(fgStaticData.first);

            for (auto iterator : fgStaticData.second._stateConfig)
            {
                FunctionStateStaticData& data = fgStaticDataList.at(
                                                                    fgStaticData.first)
                                                    ._stateConfig.at(iterator.first);
                SetupListOfAppIds(fgStaticData.first, iterator.first, data.GetAppInstIds(), data.GetNumberOfAppInstIds());
            }

            fgStaticData.second.FillupAppToGroupList(fglist);
        }

        for (auto& listEntry : fglist)
        {
            SetupListOfFuncGroupIds(listEntry.first, listEntry.second);
        }
    }

    void BringGroupFromOffToState(fga::FuncGroupName& groupName, FuncGroupId group, fga::FuncGroupStateName& stateNameTo, FuncGroupStateId stateIdTo)
    {
        ExpectStateTransitionFromOff(groupName, group, stateNameTo, stateIdTo);

        ExpectSetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);

        bosch::vrte::exm::StateClientResult result = stateClient.SetState(groupName.AsStr(), stateNameTo.AsStr(), notifier);

        ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

        // Step 2 - Notify FGM about application instance status changes
        WaitForApplicationLaunchCalls();
        ASSERT_NE(appInstanceNotificator, nullptr);
        //Get applications to launch. .at() will throw an exception if group or state does not exist.
        FunctionStateStaticData& data = fgStaticDataList.at(group)._stateConfig.at(stateIdTo);
        for (auto appId : data._appInstIds)
        {
            appInstanceNotificator->AppInstStatusChanged(appId, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
        }
        WaitForNotifications();
        //Short time wait is necessary here and in all following tests to
        //avoid a "race condition" in FuncGroupJob to affect tests
        //which execute in fast succession. (A job may not be freed yet at the
        //beginning of the next test, see comment in FuncGroupJob.cpp, l. 251).
        WaitForShortTimeInterval();
    }

    void DoDefaultMFESetup()
    {
        // Mock Setup
        {
            FunctionStateStaticData fsStatic_stateWithId_3(
                { appWithId_1, appWithId_3, appWithId_7 });
            FunctionStateStaticData fsStatic_stateWithId_50(
                { appWithId_1, appWithId_7, appWithId_9 });
            FunctionGroupStaticData fgStatic_groupWithId_1(group1_Id, { { state3_Id, fsStatic_stateWithId_3 }, { state50_Id, fsStatic_stateWithId_50 } });
            fgStaticDataList.insert(
                { group1_Id, fgStatic_groupWithId_1 });
        }
        {
            FunctionStateStaticData fsStatic_stateWithId_3(
                { appWithId_9, appWithId_255 });
            FunctionGroupStaticData fgStatic_groupWithId_213(group213_Id, { { state3_Id, fsStatic_stateWithId_3 } });
            fgStaticDataList.insert(
                { group213_Id, fgStatic_groupWithId_213 });
        }

        SetupFGDataInMFE();

        // FGM InitialStateResult Setup
        fgm.SetMachineFGStartupResult(group1_Id, bosch::vrte::exm::StateClientResult::OK);
        fgm.SetMachineFGStartupResult(group213_Id, bosch::vrte::exm::StateClientResult::OK);
    }

private:
    /// @brief Setup of the FunctionGroupState OFF
    /// @param[in]      group           Id of the FuncGroup
    void SetupFunctionGroupOffState(const FuncGroupId& group)
    {
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(group, FuncGroupStateId::OFF, ::testing::_, ::testing::NotNull(), ::testing::_)).WillByDefault(DoAll(::testing::SetArgPointee<3>(0), ::testing::Return(StdReturnType::OK)));
    }

    /// @brief Setup the AppInstIds of a particular FuncGroupState
    ///
    /// @param[in]     group                   Id of the FuncGroup
    /// @param[in]     state                   Id of the FuncGroupState
    /// @param[in]     activeAppInstIds        Pointer to a list of AppInstIds
    /// @param[in]     noOfActiveAppInstIds    Number of AppInstIds in activeAppInstIds
    ///
    /// @return void
    ///
    void SetupListOfAppIds(const FuncGroupId& group, const FuncGroupStateId& state, const AppInstId* const activeAppInstIds, const uint32_t noOfActiveAppInstIds)
    {
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(group, state, ::testing::NotNull(), ::testing::NotNull(), ::testing::Ge(noOfActiveAppInstIds))).WillByDefault(DoAll(::testing::SetArrayArgument<2>(activeAppInstIds, activeAppInstIds + noOfActiveAppInstIds), ::testing::SetArgPointee<3>(noOfActiveAppInstIds), ::testing::Return(StdReturnType::OK)));
    }

    /*! \brief Setup the list of FuncGroupIds associated with a AppInstId
     *
     *  \param[in]     appInstId           Id of the AppInstId
     *  \param[in]     funcGroupIdList     Vector of FuncGroupIds
     *
     *  \return void
     */
    void SetupListOfFuncGroupIds(const AppInstId& appInstId, std::vector<FuncGroupId>& fgIdlist)
    {
        FuncGroupIds fgIds;
        for (auto& fgId : fgIdlist)
        {
            ASSERT_OK(fgIds.try_push_back(fgId));
        }
        ON_CALL(staticDataAccessor, GetListOfFuncGroupIdsByAppId(appInstId, ::testing::_)).WillByDefault(DoAll(::testing::SetArgReferee<1>(fgIds), ::testing::Return(StdReturnType::OK)));
    }

    /// @brief Associated list of AppInstIds and FuncGroupIds
    std::vector<std::pair<AppInstId, std::vector<FuncGroupId>>> fglist;
};

int exm::testing::ClientControllerManager_UT::fds_1[2] = { -1 };
int exm::testing::ClientControllerManager_UT::fds_2[2] = { -1 };

/// @page ClientControllerManager_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of SetState functionality**
///
/// @endverbatim
/// @}
TEST_F(ClientControllerManager_UT, SetStateBasic)
{
    // Mock Setup
    DoDefaultMFESetup();

    BringGroupFromOffToState(group1_Name, group1_Id, state3_Name, state3_Id);
}

/// @page ClientControllerManager_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of GetState functionality**
///
/// @endverbatim
/// @}
TEST_F(ClientControllerManager_UT, GetStateBasic)
{
    // Mock Setup
    DoDefaultMFESetup();

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = { 0 };

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);
    fga::FuncGroupStateName fgStateOff;
    fgStateOff.TrySetStr("Off");
    ExpectGetStateTranslations(group1_Name, group1_Id, fgStateOff, FuncGroupStateId::OFF);

    bosch::vrte::exm::StateClientResult result = stateClient.GetState(group1_Name.AsStr(), fgStateBuffer, sizeof(fgStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    WaitForNotifications();
// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
//    int strTest = strcmp(fgStateBuffer, fgStateOff.AsStr());
//    ASSERT_EQ(strTest, 0);
    WaitForShortTimeInterval();
}

/// @page ClientControllerManager_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of GetState functionality when group is not off**
///
/// @endverbatim
/// @}
TEST_F(ClientControllerManager_UT, GetStateBasicNotOff)
{
    // Mock Setup
    DoDefaultMFESetup();
    BringGroupFromOffToState(group1_Name, group1_Id, state3_Name, state3_Id);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = { 0 };

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);
    ExpectGetStateTranslations(group1_Name, group1_Id, state3_Name, state3_Id);

    bosch::vrte::exm::StateClientResult result = stateClient.GetState(group1_Name.AsStr(), fgStateBuffer, sizeof(fgStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    WaitForNotifications();
// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
//    int strTest = strcmp(fgStateBuffer, state3_Name.AsStr());
//    ASSERT_EQ(strTest, 0);
    WaitForShortTimeInterval();
}

/// @page ClientControllerManager_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of GetState call with timeout functionality**
///
/// @endverbatim
/// @}
TEST_F(ClientControllerManager_UT, GetStateTimeout)
{
    // Mock Setup
    DoDefaultMFESetup();
    const uint32_t overallTimeoutMs = 500;
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = { 0 };

    EXPECT_CALL(translator, GetFuncGroup(group1_Id, ::testing::_))
        .Times(1)
        .WillRepeatedly(
            DoAll(
                ::testing::SetArgReferee<1>(group1_Name),
                ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(translator, GetFuncGroupId(::testing::StrEq(group1_Name.AsStr()))).WillRepeatedly(::testing::Return(group1_Id));
    EXPECT_CALL(translator, GetFuncGroupStateId(group1_Id, ::testing::StrEq(state3_Name.AsStr()))).WillOnce(::testing::Return(state3_Id));

    EXPECT_CALL(translator, GetFuncGroupState(group1_Id, state3_Id, ::testing::_))
// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
        .Times(1)
//        .Times(2)
        .WillRepeatedly(
            DoAll(
                ::testing::SetArgReferee<2>(state3_Name),
                ::testing::Return(StdReturnType::OK)));
    //Get applications to launch. .at() will throw an exception if group or state does not exist.
    FunctionStateStaticData& data = fgStaticDataList.at(group1_Id)._stateConfig.at(state3_Id);
    for (auto appId : data._appInstIds)
    {
        ExpectStartOfAppInstId(appId);
    }

    ExpectSetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);

    bosch::vrte::exm::StateClientResult result = stateClient.SetState(group1_Name.AsStr(), state3_Name.AsStr(), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    //Wait for transition start
    WaitForApplicationLaunchCalls();
    ASSERT_NE(appInstanceNotificator, nullptr);

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);
    //Call GetState in between
    result = stateClient.GetState(group1_Name.AsStr(), fgStateBuffer, sizeof(fgStateBuffer), notifier, overallTimeoutMs);

    for (auto appId : data._appInstIds)
    {
        appInstanceNotificator->AppInstStatusChanged(appId, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    }
    WaitForNotifications();

// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
//    int strTest = strcmp(fgStateBuffer, state3_Name.AsStr());
//    ASSERT_EQ(strTest, 0);
    WaitForShortTimeInterval();
}

/// @page ClientControllerManager_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful GetState call, but returned state string is longer than buffer**
///
/// @endverbatim
/// @}
TEST_F(ClientControllerManager_UT, LongResponse)
{
    // Mock Setup
    DoDefaultMFESetup();
    BringGroupFromOffToState(group1_Name, group1_Id, state50_Name, state50_Id);
    char fgStateBuffer[32] = { 0 };

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);
    ExpectGetStateTranslations(group1_Name, group1_Id, state50_Name, state50_Id);

    bosch::vrte::exm::StateClientResult result = stateClient.GetState(group1_Name.AsStr(), fgStateBuffer, sizeof(fgStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    WaitForNotifications();
    //Response will be truncated, therefore this test fails.
// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
//    int strTest = strcmp(fgStateBuffer, state50_Name.AsStr());
//    ASSERT_NE(strTest, 0);
    WaitForShortTimeInterval();
}

/// @page ClientControllerManager_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Get and SetState calls with invalid inputs**
///
/// @endverbatim
/// @}
TEST_F(ClientControllerManager_UT, InvalidInput)
{
    // Mock Setup
    DoDefaultMFESetup();
    //nullptr on set state.
    bosch::vrte::exm::StateClientResult result = stateClient.SetState(nullptr, "State1", notifier);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    result = stateClient.SetState(group1_Name.AsStr(), nullptr, notifier);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = { 0 };
    result = stateClient.GetState(nullptr, fgStateBuffer, sizeof(fgStateBuffer), notifier);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    result = stateClient.GetState(group1_Name.AsStr(), nullptr, sizeof(fgStateBuffer), notifier);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    result = stateClient.GetState(group1_Name.AsStr(), fgStateBuffer, 0, notifier);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    result = stateClient.GetState(group1_Name.AsStr(), fgStateBuffer, sizeof(fgStateBuffer), notifier, 0);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);
    WaitForShortTimeInterval();
}

/// @page ClientControllerManager_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke multiple set state requests in parallel. Don't do for same FG, as this depends on timing**
///
/// @endverbatim
/// @}
TEST_F(ClientControllerManager_UT, MultipleSetStateRequests)
{
    // Mock Setup
    DoDefaultMFESetup();

    //Send maximum allowed number of requests.
    bosch::vrte::exm::StateClientResult result = bosch::vrte::exm::StateClientResult::FAILED;

    //Set up expectations. Only one will succeed.
    ExpectStateTransitionFromOff(group1_Name, group1_Id, state3_Name, state3_Id);
    FunctionStateStaticData& data1 = fgStaticDataList.at(group1_Id)._stateConfig.at(state3_Id);

    ExpectStateTransitionFromOff(group213_Name, group213_Id, state3_Name, state3_Id);
    FunctionStateStaticData& data2 = fgStaticDataList.at(group213_Id)._stateConfig.at(state3_Id);

    ExpectSetStateNotification(bosch::vrte::exm::StateClientResult::OK, 2);

    result = stateClient.SetState(group1_Name.AsStr(), state3_Name.AsStr(), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    result = stateClient.SetState(group213_Name.AsStr(), state3_Name.AsStr(), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    WaitForApplicationLaunchCalls();
    ASSERT_NE(appInstanceNotificator, nullptr);
    for (AppInstId appId : data1._appInstIds)
    {
        appInstanceNotificator->AppInstStatusChanged(appId, AppInstStatus::RUNNING,  apl::IProcess::AppTermState::TERM_SUCCESS);
    }
    for (AppInstId appId : data2._appInstIds)
    {
        appInstanceNotificator->AppInstStatusChanged(appId, AppInstStatus::RUNNING,  apl::IProcess::AppTermState::TERM_SUCCESS);
    }
    WaitForNotifications();
    WaitForShortTimeInterval();
}

/// @page ClientControllerManager_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke multiple get state requests in parallel up to the job limit**
///
/// @endverbatim
/// @}
TEST_F(ClientControllerManager_UT, MultipleGetStateRequests)
{
    // Mock Setup
    DoDefaultMFESetup();
    BringGroupFromOffToState(group1_Name, group1_Id, state3_Name, state3_Id);

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, fgclt::config::maxNrOfParallelJobs);
    ExpectGetStateTranslations(group1_Name, group1_Id, state3_Name, state3_Id, fgclt::config::maxNrOfParallelJobs);

    bosch::vrte::exm::StateClientResult result = bosch::vrte::exm::StateClientResult::FAILED;
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = { 0 };

    //Send maximum allowed number of requests.
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
         count++)
    {
        result = stateClient.GetState(group1_Name.AsStr(), fgStateBuffer, sizeof(fgStateBuffer), notifier);
        ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    }

    WaitForNotifications();
// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
//    int strTest = strcmp(fgStateBuffer, state3_Name.AsStr());
//    ASSERT_EQ(strTest, 0);
    WaitForShortTimeInterval();
}

} // namespace testing
} // namespace exm
