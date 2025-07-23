//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "mocks/Mock_IAppInstanceWorker.hpp"
#include "mocks/Mock_IFuncGroupStaticDataAccessor.hpp"
#include "mocks/Mock_IFuncGroupNotificator.hpp"
#include "mocks/Mock_ICriticalError.hpp"

#include "function_replacement/Mutex.hpp"

#define private public
#include "fgm/FuncGroup.hpp"
#undef private

#include "fgm/AppInstanceController.hpp"
#include "fgm/FuncGroupContainer.hpp"

namespace exm
{
namespace testing
{

/// @class    FGM_FuncGroup_UT
/// @brief Fixture for unit testing of the FGM_FuncGroup_UT class.
///
/// @page FGM_FuncGroup_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGM_FuncGroup_UT
///      :id: TS_UT_FGM_FuncGroup
///      :status: accepted
///      :tests: SC_EXM_FGM
///
///      **Test Scope**
///
///          This unit test case is to verify the states of the application instance.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FGM_FuncGroup_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FGM_FuncGroup_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FGM_FuncGroup_UT : public ::testing::Test
{
    public:

    FGM_FuncGroup_UT():appInstCtrl(
            appInstanceWorker,
            staticDataAccssr,
            funcGroupContainer,
            reporter),
        funcGroupContainer(
            appInstCtrl,
            staticDataAccssr,
            reporter),
        funcGroup()
    {}

    virtual void SetUp() override
    {

    }

    virtual void TearDown() override
    {

    }

    Mock_IAppInstanceWorker appInstanceWorker;
    Mock_IFuncGroupStaticDataAccessor staticDataAccssr;
    Mock_IFuncGroupNotificator funcGroupNotif;
    ::testing::NiceMock<Mock_ICriticalError> reporter;
    fgm::AppInstanceController appInstCtrl;
    fgm::FuncGroupContainer funcGroupContainer;
    fgm::FuncGroup funcGroup;   // Unit under test
};

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: StartAppInst with invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, InitInvalidParams)
{
    ASSERT_ERR(funcGroup.Init(exm::FuncGroupId::INVALID,&appInstCtrl,&staticDataAccssr,&reporter));
    ASSERT_ERR(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,nullptr,&staticDataAccssr,&reporter));
    ASSERT_ERR(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,nullptr,&reporter));
    ASSERT_ERR(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,nullptr));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: SetState before proper initialization**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, SetStateNotInitialized)
{
    ASSERT_ERR(funcGroup.SetState(exm::FuncGroupStateId::FIRST_VALID_ID,funcGroupNotif));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: AppInstStatusChanged before proper initialization**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AppInstStatusChangedNotInitialized)
{
    funcGroup.AppInstStatusChanged(exm::AppInstId::FIRST_VALID_ID,exm::AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: SetState with failing mutex**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, SetStateMutexFails)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter));
    FailLockingIn(1);
    ASSERT_ERR(funcGroup.SetState(static_cast<exm::FuncGroupStateId>(0U),funcGroupNotif));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: GetState with invalid param**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetStateInvalidParam)
{
    ASSERT_ERR(funcGroup.GetState(nullptr));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: GetState before proper initialization**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetStateNotInitialized)
{
    exm::FuncGroupStateId stateId;
    ASSERT_ERR(funcGroup.GetState(&stateId));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: GetState with failing mutex**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetStateMutexFails)
{
    exm::FuncGroupStateId stateId;
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter));
    FailLockingIn(1);
    ASSERT_ERR(funcGroup.GetState(&stateId));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: AppInstStatusChanged with failing mutex**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AppInstStatusChangedMutexFails)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter));
    FailLockingIn(1);
    funcGroup.AppInstStatusChanged(exm::AppInstId::FIRST_VALID_ID,exm::AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: AppInstStatusChanged with failing HandleAppInstStatusChange**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AppInstStatusChangedHandleAppInstStatusChangeFails)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter));
    funcGroup.currentState = FuncGroupStateId::INTRANSITION;
    funcGroup.AppInstStatusChanged(exm::AppInstId::FIRST_VALID_ID,static_cast<exm::AppInstStatus>(-3), apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: ProcessStateTransition without ongoing transition**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, ProcessStateTransitionNoTransition)
{
    funcGroup.transitionSubState = exm::fgm::FuncGroup::TransitionSubState::NOT_IN_TRANSITION;
    ASSERT_ERR(funcGroup.ProcessStateTransition());
}


/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FillRestartDetailsForApps will fail due to invalid ID**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FillRestartDetailsForAppsFails)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_,::testing::_,::testing::_,::testing::_,::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));
    ASSERT_ERR(funcGroup.FillRestartDetailsForApps(exm::FuncGroupStateId::INVALID));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FillRestartDetailsForApps will get a valid state**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FillRestartDetailsForAppsSuccess)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_,::testing::_,::testing::_,::testing::_,::testing::_))
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::OK));
    ASSERT_OK(funcGroup.FillRestartDetailsForApps(exm::FuncGroupStateId::FIRST_VALID_ID));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FillRestartDetailsForAppsFailsInvalidAppId will fail due to invalid App ID**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FillRestartDetailsForAppsFailsInvalidAppId)
{
    AppInstId newAppInstIds = AppInstId::INVALID;
    uint32_t noOfNewAppInstIds = 1;

    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_,::testing::_,::testing::_,::testing::_,::testing::_))
        .Times(1)
        .WillOnce(::testing::DoAll(
            ::testing::SetArgPointee<2>(newAppInstIds),
            ::testing::SetArgPointee<3>(noOfNewAppInstIds),
            ::testing::Return(StdReturnType::OK)));
    ASSERT_ERR(funcGroup.FillRestartDetailsForApps(exm::FuncGroupStateId::FIRST_VALID_ID));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FillRestartDetailsForApps will get the correct restart attempts**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FillRestartDetailsForAppsSuccessNumberOfRestarts)
{
    AppInstId newAppInstIds = AppInstId::FIRST_VALID_ID;
    uint32_t noOfNewAppInstIds = 1;
    uint32_t expectedNumberOfRestarts = 123;

    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_,::testing::_,::testing::_,::testing::_,::testing::_))
        .Times(1)
        .WillOnce(::testing::DoAll(
            ::testing::SetArgPointee<2>(newAppInstIds),
            ::testing::SetArgPointee<3>(noOfNewAppInstIds),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(staticDataAccssr, GetNumberOfRestartAttempts(::testing::_, ::testing::_))
        .Times(1)
        .WillOnce(::testing::DoAll(
            ::testing::SetArgReferee<1>(expectedNumberOfRestarts),
            ::testing::Return(StdReturnType::OK)));

    ASSERT_OK(funcGroup.FillRestartDetailsForApps(exm::FuncGroupStateId::FIRST_VALID_ID));

    ASSERT_EQ(funcGroup.appInstRestartDetails[static_cast<uint32_t>(AppInstId::FIRST_VALID_ID)].restartsLeft, expectedNumberOfRestarts + 1);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: IsFlaggedForRestart will check the restart flag**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, IsFlaggedForRestart)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 1;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart = true;

    ASSERT_EQ(funcGroup.IsFlaggedForRestart(id), true);

    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart = false;

    ASSERT_EQ(funcGroup.IsFlaggedForRestart(id), false);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FlagForRestart will fail**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FlagForRestartFailsInvalidId)
{
    AppInstId id = AppInstId::INVALID;
    ASSERT_ERR(funcGroup.FlagForRestart(id));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FlagForRestart will fail 0 restarts**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FlagForRestartFails0Restarts)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 0;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart = false;

    ASSERT_ERR(funcGroup.FlagForRestart(id));
    ASSERT_EQ(funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart, false);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FlagForRestart will set the restart flag**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FlagForRestartSuccess)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 1;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart = false;

    ASSERT_OK(funcGroup.FlagForRestart(id));
    ASSERT_EQ(funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart, true);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: UnFlagForRestart will fail**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, UnFlagForRestartFails)
{
    AppInstId id = AppInstId::INVALID;
    ASSERT_ERR(funcGroup.UnFlagForRestart(id));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: UnFlagForRestart will set the restart flag**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, UnFlagForRestartSuccess)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 1;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart = true;

    ASSERT_OK(funcGroup.UnFlagForRestart(id));
    ASSERT_EQ(funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart, false);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: ResetRestartFlags simply resets all restart flags**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, ResetRestartFlags)
{
    funcGroup.ResetRestartFlags();
    for(uint32_t i = 0; i < utils::MAX_PROCESS_PER_FUNC_GROUP_STATE; ++i){
        ASSERT_EQ(funcGroup.appInstRestartDetails[i].willRestart, false);
    }
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: DecreaseAvailableRestarts will decrease number of restarts**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, DecreaseAvailableRestartsSuccessDecrease)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 1;
    ASSERT_OK(funcGroup.DecreaseAvailableRestarts(id));
    ASSERT_EQ(funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft, 0);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: DecreaseAvailableRestarts will return error**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, DecreaseAvailableRestartsBadNumberOfRestarts)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 0;
    ASSERT_ERR(funcGroup.DecreaseAvailableRestarts(id));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: DecreaseAvailableRestarts will return error**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, DecreaseAvailableRestartsInvalidAppId)
{
    AppInstId id = AppInstId::INVALID;
    ASSERT_ERR(funcGroup.DecreaseAvailableRestarts(id));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: RestartIsAvailable will return true**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, RestartIsAvailableCorrectReturnTrue)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 1;
    ASSERT_EQ(funcGroup.RestartIsAvailable(id), true);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: RestartIsAvailable will return false**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, RestartIsAvailableCorrectReturnFalse)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 0;
    ASSERT_EQ(funcGroup.RestartIsAvailable(id), false);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: RestartIsAvailable will return error**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, RestartIsAvailableInvalidAppId)
{
    AppInstId id = AppInstId::INVALID;
    ASSERT_EQ(funcGroup.RestartIsAvailable(id), false);
}


/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: GetAppInstRestartsLeftInvalidAppId will return error**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetAppInstRestartsLeftInvalidAppId)
{
    AppInstId id = AppInstId::INVALID;
    uint32_t restartsLeft;
    ASSERT_ERR(funcGroup.GetAppInstRestartsLeft(id, restartsLeft));
}


/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: GetAppInstRestartsLeftSuccess will return the correct number**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetAppInstRestartsLeftSuccess)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    uint32_t expectedRestartsLeft = 12;
    uint32_t restartsLeft = 0;

    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = expectedRestartsLeft;

    ASSERT_OK(funcGroup.GetAppInstRestartsLeft(id, restartsLeft));
    ASSERT_EQ(restartsLeft, expectedRestartsLeft);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: ProcessStateTransition with failing GetListOfAppInstanceIDs**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, BuildAppInstIdActionsGetListOfAppInstanceIDsFails)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_,::testing::_,::testing::_,::testing::_,::testing::_))
        .Times(2)
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));
    ASSERT_ERR(funcGroup.BuildAppInstIdActions(exm::FuncGroupStateId::FIRST_VALID_ID));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: ProcessStateTransition with exceeding number of old apps**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, BuildAppInstIdActionsNoOfOldAppsExceeds)
{
    uint32_t noOfAppInstIds = exm::fgm::config::noOfSupportedApplicationInstances+1U;
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_,::testing::_,::testing::_,::testing::_,::testing::_))
        .Times(2)
        .WillOnce(
                ::testing::DoAll(
                    ::testing::SetArgPointee<3>(noOfAppInstIds),
                    ::testing::Return(StdReturnType::OK)))
        .WillOnce(::testing::Return(StdReturnType::OK));
    ASSERT_ERR(funcGroup.BuildAppInstIdActions(exm::FuncGroupStateId::FIRST_VALID_ID));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: ProcessStateTransition with exceeding number of new apps**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, BuildAppInstIdActionsNoOfNewAppsExceeds)
{
    uint32_t noOfAppInstIds = exm::fgm::config::noOfSupportedApplicationInstances+1U;
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_,::testing::_,::testing::_,::testing::_,::testing::_))
        .Times(2)
        .WillOnce(::testing::Return(StdReturnType::OK))
        .WillOnce(
                ::testing::DoAll(
                    ::testing::SetArgPointee<3>(noOfAppInstIds),
                    ::testing::Return(StdReturnType::OK)));
    ASSERT_ERR(funcGroup.BuildAppInstIdActions(exm::FuncGroupStateId::FIRST_VALID_ID));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: FinishTransitionIfPossible when actions are still pending**
///
/// @endverbatim
/// @}
///  AppInstanceController_UT: FinishTransitionIfPossible when actions are still pending
TEST_F(FGM_FuncGroup_UT, FinishTransitionIfPossibleWaitForMore)
{
    funcGroup.currentState = FuncGroupStateId::INTRANSITION;
    funcGroup.targetState = FuncGroupStateId::FIRST_VALID_ID;
    funcGroup.appInstanceExpectedActionPairIndex = 1U;
    funcGroup.noOfFulfilledExpectedActionPairs = 0U;
    funcGroup.FinishTransitionIfPossible();
    ASSERT_EQ(funcGroup.currentState,FuncGroupStateId::INTRANSITION);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: IsInitialised without initialized AppInstanceController**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, IsInitialisedAppInstanceControllerNotInitialized)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter));
    funcGroup.appInstanceController = nullptr;
    funcGroup.id = FuncGroupId::FIRST_VALID_ID;
    ASSERT_FALSE(funcGroup.IsInitialised());
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: IsInitialised without initialized ErrorReporter**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, IsInitialisedErrorReporterNotInitialized)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter));
    funcGroup.errorReporter = nullptr;
    funcGroup.id = FuncGroupId::FIRST_VALID_ID;
    ASSERT_FALSE(funcGroup.IsInitialised());
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: MoveExpectationToFront when index is already at front**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, MoveExpectationToFrontAlreadyAtFront)
{
    funcGroup.appInstanceExpectedActionPairIndex = 0U;
    funcGroup.MoveExpectationToFront(0U);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: ExecuteAction with unknown action**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, ExecuteActionUnknownAction)
{
    funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID,&appInstCtrl,&staticDataAccssr,&reporter);
    funcGroup.targetState = FuncGroupStateId::FIRST_VALID_ID;

    funcGroup.appInstanceExpectedActionPairList[0U].action = static_cast<exm::fgm::FuncGroup::AppInstanceAction>(-1U);
    ASSERT_ERR(funcGroup.ExecuteAction(0U));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: FulfillExpectedActionInList with empty list**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FulfillExpectedActionInListEmptyList)
{
    funcGroup.appInstanceExpectedActionPairIndex = 0U;
    exm::fgm::FuncGroup::AppInstanceAction action = exm::fgm::FuncGroup::AppInstanceAction::START;
    ASSERT_ERR(funcGroup.FulfillExpectedActionInList(AppInstId::FIRST_VALID_ID,action));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: FulfillExpectedActionInList with wrong action**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FulfillExpectedActionInListWrongAction)
{
    funcGroup.appInstanceExpectedActionPairIndex = 1U;
    exm::fgm::FuncGroup::AppInstanceAction action = exm::fgm::FuncGroup::AppInstanceAction::START;
    funcGroup.appInstanceExpectedActionPairList[0U].action = exm::fgm::FuncGroup::AppInstanceAction::STOP;
    funcGroup.appInstanceExpectedActionPairList[0U].appInstId = AppInstId::FIRST_VALID_ID;
    ASSERT_ERR(funcGroup.FulfillExpectedActionInList(AppInstId::FIRST_VALID_ID,action));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: AddExpectedActionToList with already existing action**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AddExpectedActionToListActionAlreadyExists)
{
    funcGroup.appInstanceExpectedActionPairIndex = 1U;
    exm::fgm::FuncGroup::AppInstanceAction action = exm::fgm::FuncGroup::AppInstanceAction::START;
    funcGroup.appInstanceExpectedActionPairList[0U].action = exm::fgm::FuncGroup::AppInstanceAction::START;
    funcGroup.appInstanceExpectedActionPairList[0U].appInstId = AppInstId::FIRST_VALID_ID;
    ASSERT_OK(funcGroup.AddExpectedActionToList(AppInstId::FIRST_VALID_ID,action));
}


} // testing
} // exm
