//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      FGM_EM_CT.cpp
/// @brief     Component test for the IFuncGroupNotificator.hpp and
///            AppInstanceController.hpp
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denisa Tichindelean
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "Mock_IAppInstanceWorker.hpp"
#include "Mock_IAppInstPropertiesAccessor.hpp"
#include "Mock_ICriticalError.hpp"
#include "Mock_Expectations.hpp"
#include "Mock_IFuncGroupStaticDataAccessor.hpp"
#include "Mock_IMutex.hpp"
#include "Mock_ITimeout.hpp"
#include "Mock_ITimeoutServer.hpp"

#define private public
#include "fgm/FuncGroup.hpp"
#include "fgm/FuncGroupContainer.hpp"
#include "em/StartupStateStarter.hpp"
#undef private

#include "utils/StdReturnType.hpp"
// clang-format on

using ::testing::_;
using ::testing::Return;

namespace exm
{

namespace testing
{

class FGM_EM_CT : public ::testing::Test
{
public:
    FGM_EM_CT()
            : appInstanceController(mockAppInstanceWorker, mockStaticDataAccessor, funcGroupContainer, mockCriticalError),
              funcGroupContainer(appInstanceController, mockStaticDataAccessor, mockCriticalError),
              startupStateStarter(mockExpectations, mockCriticalError, mockPropAccessor)
    {

        funcGroup = std::make_unique<exm::fgm::FuncGroup>();
    }

    ~FGM_EM_CT()
    {
        funcGroup = nullptr;
    }

    void SetUp() override
    {
        // from FuncGroup::Init
        EXPECT_CALL(mockStaticDataAccessor, GetListOfAppInstanceIDs(_, _, _, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));

        // call FuncGroup::Init which initializes the FuncGroup
        ASSERT_EQ(
                StdReturnType::OK,
                funcGroup->Init(
                        exm::FuncGroupId::FIRST_VALID_ID,
                        &appInstanceController,
                        &mockStaticDataAccessor,
                        &mockCriticalError,
                        funcGroupContainer.m_socket));

        // needed in order to facilitate the execution result
        startupStateStarter.machineStateId = FuncGroupId::FIRST_VALID_ID;
        startupStateStarter.startupStateId = FuncGroupStateId::INTRANSITION;
        startupStateStarter.timeout = &mockTimeout;
    }

    void TearDown() override {}

    // mocks
    Mock_IAppInstanceWorker mockAppInstanceWorker;
    Mock_IFuncGroupStaticDataAccessor mockStaticDataAccessor;
    Mock_IAppInstPropertiesAccessor mockPropAccessor;
    ::testing::NiceMock<Mock_ICriticalError> mockCriticalError;
    Mock_Expectations mockExpectations;
    Mock_ITimeoutServer mockTimeoutServer;
    Mock_ITimeout mockTimeout;

    // real components
    exm::fgm::AppInstanceController appInstanceController;
    fgm::FuncGroupContainer funcGroupContainer;
    exm::em::StartupStateStarter startupStateStarter;
    std::unique_ptr<exm::fgm::FuncGroup> funcGroup;
};

TEST_F(FGM_EM_CT, StartAppInst_StopAppInst)
{
    // _________ first call for FuncGroup::HandleAppInstStatusChange ___________

    // needed in order to facilitate the execution result
    funcGroup->currentState = FuncGroupStateId::INTRANSITION;
    funcGroup->transitionSubState = exm::fgm::FuncGroup::TransitionSubState::WAIT_STOP_APP_IDS;
    funcGroup->appInstRestartDetails[0].willRestart = true;
    funcGroup->appInstRestartDetails[0].restartsLeft = 1;
    funcGroup->appInstanceExpectedActionPairIndex = 1;
    funcGroup->appInstanceExpectedActionPairList[0].appInstId = exm::AppInstId::FIRST_VALID_ID;
    funcGroup->appInstanceExpectedActionPairList[0].action = exm::fgm::FuncGroup::AppInstanceAction::STOP;

    // FuncGroup::HandleAppInstStatusChange -> AppInstanceController::StartAppInst ->
    // AppInstanceController::GetOrCreateIndexOfAppInstCounter -> AppInstanceController::CreateAppInstCounter
    EXPECT_CALL(mockStaticDataAccessor, GetNumberOfRestartAttempts(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));

    // FuncGroup::HandleAppInstStatusChange -> AppInstanceController::StartAppInst
    EXPECT_CALL(mockAppInstanceWorker, StartAppInst(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));

    // This first call of FuncGroup::HandleAppInstStatusChange is used for testing AppInstanceController::StartAppInst.
    // Taking into consideration the given parameters, FuncGroup::HandleAppInstStatusChange will take the branch with
    // AppInstStatus::TERMINATED case. This will trigger the AppInstanceController::StartAppInst call.
    // Both methods are successfully executed.
    ASSERT_EQ(
            StdReturnType::OK,
            funcGroup->HandleAppInstStatusChange(
                    exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS));

    // _________ second call for FuncGroup::HandleAppInstStatusChange ___________

    // needed in order to facilitate the execution result
    funcGroup->currentState = FuncGroupStateId::INTRANSITION;
    funcGroup->appInstRestartDetails[0].restartsLeft = 2;

    // FuncGroup::HandleAppInstStatusChange -> AppInstanceController::StopAppInst
    EXPECT_CALL(mockAppInstanceWorker, StopAppInst(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));

    // This second call of FuncGroup::HandleAppInstStatusChange is used for testing AppInstanceController::StopAppInst.
    // Taking into consideration the given parameters, FuncGroup::HandleAppInstStatusChange will take the branch with
    // AppInstStatus::ERROR case. This will trigger the AppInstanceController::StopAppInst call.
    // Both methods are successfully executed.
    ASSERT_EQ(
            StdReturnType::OK,
            funcGroup->HandleAppInstStatusChange(
                    exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::ERROR, apl::IProcess::AppTermState::TERM_SUCCESS));
}

TEST_F(FGM_EM_CT, StartCheckingForUnexpectedTermination)
{
    // needed in order to facilitate the execution result
    funcGroup->currentState = FuncGroupStateId::INTRANSITION;
    funcGroup->transitionSubState = exm::fgm::FuncGroup::TransitionSubState::WAIT_START_APP_IDS;
    funcGroup->appInstanceExpectedActionPairIndex = 1;
    funcGroup->appInstanceExpectedActionPairList[0].appInstId = exm::AppInstId::FIRST_VALID_ID;
    funcGroup->appInstanceExpectedActionPairList[0].action = exm::fgm::FuncGroup::AppInstanceAction::START;

    // FuncGroup::HandleAppInstStatusChange -> AppInstanceController::StartCheckingForUnexpectedTermination
    EXPECT_CALL(mockAppInstanceWorker, StartCheckingForUnexpectedTermination(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));

    // This call of FuncGroup::HandleAppInstStatusChange is used for testing AppInstanceController::StartCheckingForUnexpectedTermination.
    // Taking into consideration the given parameters, FuncGroup::HandleAppInstStatusChange will take the branch with
    // AppInstStatus::RUNNING case. This will trigger the
    // AppInstanceController::StartCheckingForUnexpectedTermination call. Both methods are successfully executed.
    ASSERT_EQ(
            StdReturnType::OK,
            funcGroup->HandleAppInstStatusChange(
                    exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS));
}

#if 0 // Will be re-enabled in Defect 72597
TEST_F(FGM_EM_CT, FuncGroupStateChanged_when_notifyAboutTransitionToSameState)
{
    // needed in order to facilitate the execution result
    funcGroup->currentState = FuncGroupStateId::INTRANSITION;
    funcGroup->notifyAboutTransitionToSameState =
            true; // set this to true so that StartupStateStarter::FuncGroupStateChanged(_,_) is possible
    funcGroup->lastFuncGroupNotificator = &startupStateStarter;
    funcGroup->transitionSubState = exm::fgm::FuncGroup::TransitionSubState::WAIT_START_APP_IDS;
    funcGroup->appInstanceExpectedActionPairIndex = 1;
    funcGroup->appInstanceExpectedActionPairList[0].appInstId = exm::AppInstId::FIRST_VALID_ID;
    funcGroup->appInstanceExpectedActionPairList[0].action = exm::fgm::FuncGroup::AppInstanceAction::START;

    // FuncGroup::AppInstStatusChanged -> FuncGroup::HandleAppInstStatusChange ->
    // AppInstanceController::StartCheckingForUnexpectedTermination
    EXPECT_CALL(mockAppInstanceWorker, StartCheckingForUnexpectedTermination(_, _)).WillOnce(Return(StdReturnType::OK));

    // FuncGroup::AppInstStatusChanged -> FuncGroup::NotifyExistingStateChanges -> StartupStateStarter::FuncGroupStateChanged
    EXPECT_CALL(mockTimeout, Cancel()).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockExpectations, BroadcastOneCall()).Times(1).WillOnce(Return(StdReturnType::OK));

    // This call of FuncGroup::AppInstStatusChanged is used for testing StartupStateStarter::FuncGroupStateChanged(_,_).
    // The flow would be the following: FuncGroup::AppInstStatusChanged -> FuncGroup::NotifyExistingStateChanges ->
    // StartupStateStarter::FuncGroupStateChanged. Both, FuncGroup::AppInstStatusChanged and StartupStateStarter::FuncGroupStateChanged(_,_)
    // are successfully executed.
    funcGroup->AppInstStatusChanged(exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}
#endif

TEST_F(FGM_EM_CT, FuncGroupStateChanged_when_notifyAboutStateChange)
{
    // needed in order to facilitate the execution result
    funcGroup->currentState = FuncGroupStateId::INTRANSITION;
    funcGroup->notifyAboutStateChange = true; // set this to true so that StartupStateStarter::FuncGroupStateChanged(_,_,_) is possible
    funcGroup->transitionErrorCause = bosch::vrte::exm::StateClientResult::ALREADY_IN_STATE;
    funcGroup->currentFuncGroupNotificator = &startupStateStarter;
    funcGroup->transitionSubState = exm::fgm::FuncGroup::TransitionSubState::WAIT_START_APP_IDS;
    funcGroup->appInstanceExpectedActionPairIndex = 1;
    funcGroup->appInstanceExpectedActionPairList[0].appInstId = exm::AppInstId::FIRST_VALID_ID;
    funcGroup->appInstanceExpectedActionPairList[0].action = exm::fgm::FuncGroup::AppInstanceAction::START;

    // FuncGroup::AppInstStatusChanged -> FuncGroup::HandleAppInstStatusChange ->
    // AppInstanceController::StartCheckingForUnexpectedTermination
    EXPECT_CALL(mockAppInstanceWorker, StartCheckingForUnexpectedTermination(_, _)).WillOnce(Return(StdReturnType::OK));

    // FuncGroup::AppInstStatusChanged -> FuncGroup::NotifyExistingStateChanges -> StartupStateStarter::FuncGroupStateChanged
    EXPECT_CALL(mockTimeout, Cancel()).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockExpectations, BroadcastOneCall()).Times(1).WillOnce(Return(StdReturnType::OK));

    // This call of FuncGroup::AppInstStatusChanged is used for testing StartupStateStarter::FuncGroupStateChanged(_,_,_).
    // The flow would be the following: FuncGroup::AppInstStatusChanged -> FuncGroup::NotifyExistingStateChanges ->
    // StartupStateStarter::FuncGroupStateChanged. Both, FuncGroup::AppInstStatusChanged and
    // StartupStateStarter::FuncGroupStateChanged(_,_,_) are successfully executed.
    funcGroup->AppInstStatusChanged(exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

} // namespace testing
} // namespace exm