//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     FGM Test Cases for SetState
 *  \copyright Robert Bosch GmbH  201
 *  \author    Christopher Schwager
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */
#include "../../../deliverables/inc/bosch/vrte/exm/StateClientResult.hpp" // SPONGE

#include "fgm/FuncGroupManager.hpp"
#include "fgm/FuncGroupManagerConfig.hpp"
#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"

#include "mocks/Mock_IAppInstanceWorker.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IFuncGroupNotificator.hpp"
#include "mocks/Mock_IFuncGroupStaticDataAccessor.hpp"

#include "helper/FunctionGroupStaticData.hpp"
#include "helper/FunctionStateStaticData.hpp"

#include <pthread.h>
#include <vector>

namespace
{
/*! AppInstId with an Id of 1 */
exm::AppInstId appWithId_1 = static_cast<exm::AppInstId>(1);
/*! AppInstId with an Id of 3 */
exm::AppInstId appWithId_3 = static_cast<exm::AppInstId>(3);
/*! AppInstId with an Id of 7 */
exm::AppInstId appWithId_7 = static_cast<exm::AppInstId>(7);
/*! AppInstId with an Id of 9 */
exm::AppInstId appWithId_9 = static_cast<exm::AppInstId>(9);
/*! AppInstId with an Id of 255 */
exm::AppInstId appWithId_255 = static_cast<exm::AppInstId>(255);
/*! FuncGroupId with an Id of 1 */
exm::FuncGroupId groupWithId_1 = static_cast<exm::FuncGroupId>(1);
/*! FuncGroupId with an Id of 213 */
exm::FuncGroupId groupWithId_213 = static_cast<exm::FuncGroupId>(213);
/*! FuncGroupStateId with an Id of 3 */
exm::FuncGroupStateId stateWithId_3 = static_cast<exm::FuncGroupStateId>(3);
/*! FuncGroupStateId with an Id of 50 */
exm::FuncGroupStateId stateWithId_50 = static_cast<exm::FuncGroupStateId>(50);
}

namespace exm
{
namespace testing
{

/// @class    FGM_SetState_UT
/// @brief Fixture for Functional Group Manager SetState unit testing
///
/// @page FGM_SetState_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGM_SetState_UT
///      :id: TS_UT_FGM_SetState
///      :status: accepted
///
///      **Test Scope**
///
///          This test is focusing on Function Group Manager SetState functionality.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FuncGroupManager_GetState and FGM_SetState_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FGM_SetState_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FGM_SetState_UT : public ::testing::Test
{
public:
    /*! \brief FGM Set State Test Constructor
     *
     */
    FGM_SetState_UT()
        : staticDataAccessor(), appInstanceLauncher(), funcGroupNotificator(), fgm(staticDataAccessor, appInstanceLauncher, errorReporter), appInstanceNotificator(nullptr)
    {
    }

    /*! \brief FGM Set State Test Destructor
     *
     */
    virtual ~FGM_SetState_UT()
    {
        // intentionally left blank
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        // clear member variables
        fgStaticDataList.clear();
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     */
    virtual void TearDown()
    {
    }

    /*! \brief Setup SCL mock to expect the start of an AppInstId
     *
     *  \param[in]      appInstId       Application Instance Id
     *
     *  \return void
     */
    void ExpectStartOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(appInstanceLauncher, StartAppInst(appInstId, ::testing::NotNull())).Times(1).WillOnce(::testing::DoAll(::testing::SaveArg<1>(&appInstanceNotificator), ::testing::Return(StdReturnType::OK)));
    }

    /*! \brief Setup SCL mock to not expect the start of an AppInstId
     *
     *  \param[in]      appInstId       Application Instance Id
     *
     *  \return void
     */
    void ExpectNoStartOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(appInstanceLauncher, StartAppInst(appInstId, ::testing::_)).Times(0);
    }

    /*! \brief Setup SCL mock to expect the stop of an AppInstId
     *
     *  \param[in]      appInstId       Application Instance Id
     *
     *  \return void
     */
    void ExpectStopOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(appInstanceLauncher, StopAppInst(appInstId, ::testing::NotNull())).Times(1).WillOnce(::testing::DoAll(::testing::SaveArg<1>(&appInstanceNotificator), ::testing::Return(StdReturnType::OK)));
    }

    /*! \brief Setup SCL mock to not expect the start of an AppInstId
     *
     *  \param[in]      appInstId       Application Instance Id
     *
     *  \return void
     */
    void ExpectNoStopOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(appInstanceLauncher, StopAppInst(appInstId, ::testing::_)).Times(0);
    }

    /*! \brief Setup FGC mock to expect a state change
     *
     *  \return void
     */
    void ExpectFuncGroupStateChanged(const FuncGroupId& group, const FuncGroupStateId& state, ::bosch::vrte::exm::StateClientResult& cause)
    {
        EXPECT_CALL(funcGroupNotificator, FuncGroupStateChanged(group, state, cause)).Times(1);
    }

    /*! \brief Setup FGC mock to expect a state change
     *
     *  \return void
     */
    void ExpectFuncGroupStateChanged(const FuncGroupId& group, const FuncGroupStateId& state)
    {
        EXPECT_CALL(funcGroupNotificator, FuncGroupStateChanged(group, state)).Times(1);
    }

    /*! \brief Setup FGC mock to expect no state changes
     *
     *  \return void
     */
    void ExpectNoFuncGroupStateChanges()
    {
        EXPECT_CALL(funcGroupNotificator, FuncGroupStateChanged(::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup SCL mock to expect no start of AppInstIds at all
     *
     *  \return void
     */
    void ExpectNoStopOfAppInstId()
    {
        EXPECT_CALL(appInstanceLauncher, StopAppInst(::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup SCL mock to expect no stop of AppInstIds at all
     *
     *  \return void
     */
    void ExpectNoStartOfAppInstId()
    {
        EXPECT_CALL(appInstanceLauncher, StartAppInst(::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup SCL mock to expect no call to it at all
     *
     *  \return void
     */
    void ExpectNoCallToSCL()
    {
        ExpectNoStartOfAppInstId();
        ExpectNoStopOfAppInstId();
    }

    /*! \brief Setup ErrorReporter mock to expect one call.
     *
     *  \return void
     */
    void ExpectFatalError()
    {
        EXPECT_CALL(errorReporter, report(::testing::_)).Times(1);
    }

    /*! \brief Setup ErrorReporter mock to expect no call.
     *
     *  \return void
     */
    void ExpectNoFatalError()
    {
        EXPECT_CALL(errorReporter, report(::testing::_)).Times(0);
    }

    /*! \brief Verify and clear all mock expectations
     *
     *  \return void
     */
    void VerifyAndClearAllExpectations()
    {
        ::testing::Mock::VerifyAndClearExpectations(&staticDataAccessor);
        ::testing::Mock::VerifyAndClearExpectations(&appInstanceLauncher);
        ::testing::Mock::VerifyAndClearExpectations(&funcGroupNotificator);
        ::testing::Mock::VerifyAndClearExpectations(&errorReporter);
    }

    /*! \brief Setup MFE mock using the fgStaticDataList
     *
     *  \return void
     */
    void SetupFgMock()
    {
        uint32_t i;

        // All calls to the mock shall fail if they are not configured
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));

        for (auto& fgStaticData : fgStaticDataList)
        {
            SetupFunctionGroupOffState(fgStaticData.GetFuncGroupId());

            for (i = 0u; i < fgStaticData.GetNumberOfStates(); i++)
            {
                SetupListOfAppIds(fgStaticData.GetFuncGroupId(), fgStaticData.GetStateIdByIndex(i), fgStaticData.GetAppInstIdsByIndex(i), fgStaticData.GetNumberOfAppInstIdsByIndex(i));
            }

            fgStaticData.FillupAppToGroupList(fglist);
        }

        for (auto& listEntry : fglist)
        {
            SetupListOfFuncGroupIds(listEntry.first, listEntry.second);
        }
    }

    /*! \brief REP Interface Mock */
    Mock_ICriticalError errorReporter;
    /*! \brief MFE Interface Mock */
    ::testing::NiceMock<Mock_IFuncGroupStaticDataAccessor> staticDataAccessor;
    /*! \brief SCL Interface Mock */
    ::testing::NiceMock<Mock_IAppInstanceWorker> appInstanceLauncher;
    /*! \brief FGC Interface Mock */
    ::testing::NiceMock<Mock_IFuncGroupNotificator> funcGroupNotificator;
    /*! \brief Component Under Test */
    FuncGroupManager fgm;
    /*! \brief Pointer to instance of AppInstanceLauncherNotificator */
    IAppInstanceWorkerNotificator* appInstanceNotificator;
    /*! \brief List for Function Group Static Data setup of the MFE Mocks */
    std::vector<FunctionGroupStaticData> fgStaticDataList;

private:
    /*! \brief Setup of the FunctionGroupState OFF
     *
     *  \param[in]      group           Id of the FuncGroup
     *
     *  \return void
     */
    void SetupFunctionGroupOffState(const FuncGroupId& group)
    {
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(group, FuncGroupStateId::OFF, ::testing::_, ::testing::NotNull(), ::testing::_)).WillByDefault(::testing::DoAll(::testing::SetArgPointee<3>(0), ::testing::Return(StdReturnType::OK)));
    }

    /*! \brief Setup the AppInstIds of a particular FuncGroupState
     *
     *  \param[in]     group                   Id of the FuncGroup
     *  \param[in]     state                   Id of the FuncGroupState
     *  \param[in]     activeAppInstIds        Pointer to a list of AppInstIds
     *  \param[in]     noOfActiveAppInstIds    Number of AppInstIds in activeAppInstIds
     *
     *  \return void
     */
    void SetupListOfAppIds(const FuncGroupId& group, const FuncGroupStateId& state, const AppInstId* const activeAppInstIds, const uint32_t noOfActiveAppInstIds)
    {
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(group, state, ::testing::NotNull(), ::testing::NotNull(), ::testing::Ge(noOfActiveAppInstIds))).WillByDefault(::testing::DoAll(::testing::SetArrayArgument<2>(activeAppInstIds, activeAppInstIds + noOfActiveAppInstIds), ::testing::SetArgPointee<3>(noOfActiveAppInstIds), ::testing::Return(StdReturnType::OK)));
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
        ON_CALL(staticDataAccessor, GetListOfFuncGroupIdsByAppId(appInstId, ::testing::_)).WillByDefault(::testing::DoAll(::testing::SetArgReferee<1>(fgIds), ::testing::Return(StdReturnType::OK)));
    }

    /*! \brief Associated list of AppInstIds and FuncGroupIds */
    std::vector<std::pair<AppInstId, std::vector<FuncGroupId>>> fglist;
};

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from off to another state**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, OffToAnotherState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Step 1 - Set State

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Step 2 - Notify FGM about application instance status changes

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    VerifyAndClearAllExpectations();

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from any to off state**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, AnyToOffState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Set State to off

    ExpectStopOfAppInstId(appWithId_1);
    ExpectStopOfAppInstId(appWithId_3);
    ExpectStopOfAppInstId(appWithId_7);
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, FuncGroupStateId::OFF, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    ExpectFuncGroupStateChanged(groupWithId_1, FuncGroupStateId::OFF);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from any to another state without need to change the AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, AnyToOtherStateApplicationSetDoesNotChange)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_1, appWithId_3, appWithId_7 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3, fsStatic_stateWithId_50 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to another state

    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from any to another state with need to start additional AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, AnyToOtherStateSomeAdditionalAppStarted)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_1, appWithId_3, appWithId_7, appWithId_255 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3, fsStatic_stateWithId_50 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to another state

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_50);
    ExpectStartOfAppInstId(appWithId_255);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_255, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from any to another state with need to stop some AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, AnyToOtherStateSomeAppStopped)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_1, appWithId_3 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3, fsStatic_stateWithId_50 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to another state

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_50);
    ExpectStopOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Second FunctionGroup shares the complete running AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, AllAppsSharedByFuncGroups)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_1, appWithId_3, appWithId_7 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    FunctionGroupStaticData fgStatic_groupWithId_213(groupWithId_213, { fsStatic_stateWithId_50 });

    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    fgStaticDataList.push_back(fgStatic_groupWithId_213);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Bring another func group into a state which 100% share the AppInstances

    ExpectFuncGroupStateChanged(groupWithId_213, stateWithId_50);
    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 2 - Turn the group off again

    ExpectFuncGroupStateChanged(groupWithId_213, FuncGroupStateId::OFF);
    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, FuncGroupStateId::OFF, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Second FunctionGroup shared some AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SomeAppsSharedByFuncGroups)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_3, appWithId_9 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    FunctionGroupStaticData fgStatic_groupWithId_213(groupWithId_213, { fsStatic_stateWithId_50 });

    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    fgStaticDataList.push_back(fgStatic_groupWithId_213);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Bring another func group into a state which partly shares the AppInstances

    ExpectFuncGroupStateChanged(groupWithId_213, stateWithId_50);
    ExpectNoStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_9);
    ExpectNoStopOfAppInstId();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_9, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 2 - Turn the group off again

    ExpectFuncGroupStateChanged(groupWithId_213, FuncGroupStateId::OFF);
    ExpectStopOfAppInstId(appWithId_9);
    ExpectNoStopOfAppInstId(appWithId_3);
    ExpectNoStartOfAppInstId();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, FuncGroupStateId::OFF, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_9, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Call API using invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, InvalidArguments)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Step 1 - Invalid Function Group Id
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, stateWithId_3, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);
    ExpectNoFatalError();

    rv = fgm.SetState(FuncGroupId::INVALID, stateWithId_3, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 2 - Invalid state
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, stateWithId_3, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, FuncGroupStateId::INVALID, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, FuncGroupStateId::ERROR, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, FuncGroupStateId::CANCELED, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from InTransition to another state without need to change the AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SetNewStateDuringTransitionWithoutNeedToChangeAppSet)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_1, appWithId_3, appWithId_7 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3, fsStatic_stateWithId_50 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into transition

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to another state
    ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::CANCELLED;
    ExpectFuncGroupStateChanged(groupWithId_1, FuncGroupStateId::CANCELED, cause);
    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_50);
    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from InTransition to another state with need to change the AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SetNewStateDuringTransitionWithNeedToChangeAppSet)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_1, appWithId_3, appWithId_9 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3, fsStatic_stateWithId_50 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into transition

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to another state
    ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::CANCELLED;
    ExpectFuncGroupStateChanged(groupWithId_1, FuncGroupStateId::CANCELED, cause);
    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_50);
    ExpectStartOfAppInstId(appWithId_9);
    ExpectStopOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::CANCELLED, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_9, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from InTransition to same state**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SetSameStateDuringTransition)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into transition

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to same state

    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState No transition while already in state**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SetSameState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into the state
    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to same state
    ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::ALREADY_IN_STATE;

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3, cause);
    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Correct order of starting and stopping**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, AppsNotStartedBeforeAllStopped)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_1, appWithId_3, appWithId_9 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3, fsStatic_stateWithId_50 });

    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Change the state and expect that the apps are first stopped

    ExpectNoStartOfAppInstId();
    ExpectStopOfAppInstId(appWithId_7);
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 2 - Notify the status change and expect the start

    ExpectNoStopOfAppInstId();
    ExpectStartOfAppInstId(appWithId_9);
    ExpectNoFuncGroupStateChanges();

    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 3 - Finalize state change

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_50);

    appInstanceNotificator->AppInstStatusChanged(appWithId_9, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Boundary test for supported appInstIds per FuncGroupState**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, BoundarySupportedAppInstIdsPerFuncGroupState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    uint32_t i;
    std::vector<AppInstId> appIds_valid;
    std::vector<AppInstId> appIds_invalid_noOfAppsInState;
    uint32_t noOfSupportedAppInstIdsPerFuncGroup = fgm::config::noOfSupportedApplicationInstances;

    // Mock Setup
    for (i = 0u; i < noOfSupportedAppInstIdsPerFuncGroup; i++)
    {
        appIds_valid.push_back(static_cast<AppInstId>(i + 1));
    }
    appIds_invalid_noOfAppsInState = appIds_valid;
    appIds_invalid_noOfAppsInState.push_back(static_cast<AppInstId>(i + 1));

    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, appIds_valid);
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, appIds_invalid_noOfAppsInState);
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {
                                                                      fsStatic_stateWithId_3,
                                                                      fsStatic_stateWithId_50,
                                                                  });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Step 1 - Set State

    for (i = 0u; i < noOfSupportedAppInstIdsPerFuncGroup; i++)
    {
        ExpectStartOfAppInstId(static_cast<AppInstId>(i + 1));
    }
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 2 - Notify FGM about application instance status changes
    ExpectNoFuncGroupStateChanges();

    for (i = 0u; i < noOfSupportedAppInstIdsPerFuncGroup - 1; i++)
    {
        appInstanceNotificator->AppInstStatusChanged(
            static_cast<AppInstId>(i + 1), AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    }
    VerifyAndClearAllExpectations();

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    appInstanceNotificator->AppInstStatusChanged(static_cast<AppInstId>(i + 1), AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    // Step 3 - Change to a state with too many applications per func group
    ExpectNoFuncGroupStateChanges();
    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Boundary test for supported appInstIds per FuncGroup**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, BoundarySupportedAppInstIdsPerFuncGroup)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    uint32_t i;
    std::vector<AppInstId> appIds_valid;
    std::vector<AppInstId> appIds_invalid_noOfDifferentAppsPerFuncGroup;
    uint32_t noOfSupportedAppInstIdsPerFuncGroup = fgm::config::noOfSupportedApplicationInstances;

    // Mock Setup

    for (i = 0u; i < noOfSupportedAppInstIdsPerFuncGroup; i++)
    {
        appIds_valid.push_back(static_cast<AppInstId>(i + 1));
    }
    appIds_invalid_noOfDifferentAppsPerFuncGroup.push_back(
        static_cast<AppInstId>(i + 1));

    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, appIds_valid);
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, appIds_invalid_noOfDifferentAppsPerFuncGroup);
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3, fsStatic_stateWithId_50 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Step 1 - Set State

    for (i = 0u; i < noOfSupportedAppInstIdsPerFuncGroup; i++)
    {
        ExpectStartOfAppInstId(static_cast<AppInstId>(i + 1));
    }
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 2 - Notify FGM about application instance status changes
    ExpectNoFuncGroupStateChanges();

    for (i = 0u; i < noOfSupportedAppInstIdsPerFuncGroup - 1; i++)
    {
        appInstanceNotificator->AppInstStatusChanged(
            static_cast<AppInstId>(i + 1), AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    }
    VerifyAndClearAllExpectations();

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    appInstanceNotificator->AppInstStatusChanged(static_cast<AppInstId>(i + 1), AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    // Step 3 - Change to a state which introduces more different appInstIds then supported per FuncGroup
    ExpectNoFuncGroupStateChanges();
    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Boundary test for supported FuncGroups**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, BoundarySupportedFuncGroups)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    uint32_t i;
    uint32_t noOfSupportedFuncGroups = fgm::config::noOfSupportedFunctionGroups;

    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1 });

    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_3 });

    // Mock Setup
    for (i = 0u; i < noOfSupportedFuncGroups; i++)
    {
        FunctionGroupStaticData fgStatic_groupWithId(
            static_cast<FuncGroupId>(i + 1),
            { fsStatic_stateWithId_3 });
        fgStaticDataList.push_back(fgStatic_groupWithId);
    }
    FunctionGroupStaticData fgStatic_groupWithId_TooMuch(
        static_cast<FuncGroupId>(i + 1),
        { fsStatic_stateWithId_50 });
    fgStaticDataList.push_back(fgStatic_groupWithId_TooMuch);
    SetupFgMock();

    // Step 1 - Bring maximum supported number of funcGroups into a state
    ExpectStartOfAppInstId(appWithId_1);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    for (i = 1u; i < noOfSupportedFuncGroups; i++)
    {
        rv = fgm.SetState(static_cast<FuncGroupId>(i + 1), stateWithId_3, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);
        VerifyAndClearAllExpectations();
    }

    // Step 2 - Try to set the state of an additional funcGroup
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(static_cast<FuncGroupId>(i + 1), stateWithId_50, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);
    VerifyAndClearAllExpectations();
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from off to another state fails**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SetStateFailsErrorFromApl)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Set State
    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Step 1 - Notify FGM about application instance status changes to error
    ExpectNoFuncGroupStateChanges();

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    VerifyAndClearAllExpectations();

    ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::STARTING_PROCESS_FAILED;
    ExpectFuncGroupStateChanged(groupWithId_1, FuncGroupStateId::ERROR, cause);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::ERROR, apl::IProcess::AppTermState::TERM_FAILURE);

    VerifyAndClearAllExpectations();

    // Step 2 - Recover from the error state by retry
    ExpectStartOfAppInstId(appWithId_3);
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

//TODO: Uncomment this test once fix is available for Problem WI 545520
//
// I can find no mention in Azure of WI 545520.
// Here is the state of the test if run in April 2023.
//
// [ RUN      ] FGM_SetState_UT.SetStateFailsErrorFromAplAndThenSetStateOff
// /_ws/tests/VRTE_UT/fgm_UT/FGM_SetState_UT.cpp:192: Failure
// Actual function call count doesn't match EXPECT_CALL(funcGroupNotificator, FuncGroupStateChanged(group, state))...
//          Expected: to be called once
//            Actual: never called - unsatisfied and active
// /_ws/tests/VRTE_UT/fgm_UT/FGM_SetState_UT.cpp:163: Failure
// Actual function call count doesn't match EXPECT_CALL(appInstanceLauncher, StopAppInst(appInstId, ::testing::NotNull()))...
//          Expected: to be called once
//            Actual: never called - unsatisfied and active
// /_ws/tests/VRTE_UT/fgm_UT/FGM_SetState_UT.cpp:163: Failure
// Actual function call count doesn't match EXPECT_CALL(appInstanceLauncher, StopAppInst(appInstId, ::testing::NotNull()))...
//          Expected: to be called once
//            Actual: never called - unsatisfied and active
// /_ws/tests/VRTE_UT/fgm_UT/FGM_SetState_UT.cpp:163: Failure
// Actual function call count doesn't match EXPECT_CALL(appInstanceLauncher, StopAppInst(appInstId, ::testing::NotNull()))...
//          Expected: to be called once
//            Actual: never called - unsatisfied and active
// [  FAILED  ] FGM_SetState_UT.SetStateFailsErrorFromAplAndThenSetStateOff (3 ms)

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from off to another state**
///
/// @endverbatim
/// @}
// TEST_F(FGM_SetState_UT, SetStateFailsErrorFromAplAndThenSetStateOff)
// {
//     StdReturnType rv = StdReturnType::GENERAL_ERROR;

//     // Mock Setup
//     FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
//     FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
//     fgStaticDataList.push_back(fgStatic_groupWithId_1);
//     SetupFgMock();

//     // Step 1 - Notify FGM about application instance status changes to error
//     {
//         // Pre - Set State
//         ExpectStartOfAppInstId(appWithId_1);
//         ExpectStartOfAppInstId(appWithId_3);
//         ExpectStartOfAppInstId(appWithId_7);
//         ExpectNoFuncGroupStateChanges();
//         ExpectNoFatalError();

//         rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
//         ASSERT_EQ(rv, StdReturnType::OK);

//         ExpectNoFuncGroupStateChanges();
//         appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING);
//         VerifyAndClearAllExpectations();

//         ExpectFuncGroupStateChanged(groupWithId_1, FuncGroupStateId::ERROR);
//         appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::ERROR);
//         VerifyAndClearAllExpectations();

//         // Now we are in an undefined state
//         FuncGroupStateId state = FuncGroupStateId::FIRST_VALID_ID;
//         ASSERT_EQ(StdReturnType::OK, fgm.GetState(groupWithId_1, &state));
//         ASSERT_EQ(state, FuncGroupStateId::ERROR);
//     }

//     // Step 2 - Go to state Off
//     {
//         ExpectStopOfAppInstId(appWithId_1);
//         ExpectStopOfAppInstId(appWithId_3);
//         ExpectStopOfAppInstId(appWithId_7);
//         ExpectFuncGroupStateChanged(groupWithId_1, FuncGroupStateId::OFF);
//         ExpectNoFatalError();

//         rv = fgm.SetState(groupWithId_1, FuncGroupStateId::OFF, funcGroupNotificator);
//         ASSERT_EQ(rv, StdReturnType::OK);

//         appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::TERMINATED);
//         appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::TERMINATED);
//         appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::TERMINATED);
//         VerifyAndClearAllExpectations();
//     }
// }

}
}
