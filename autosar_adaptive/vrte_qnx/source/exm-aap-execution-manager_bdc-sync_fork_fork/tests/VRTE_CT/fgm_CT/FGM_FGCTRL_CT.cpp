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
/// @file      FGM_FGCTRL_CT.cpp
/// @brief     Component test for the IFuncGroup.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Cristian Filip
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <mutex>
#include <condition_variable>

// > includes for mocks
#include "pipc_sa/pimp/Socket.hpp" // this is a mock
#include "pipc_sa/shmem/MappedPtr.hpp" // this is a mock
#include "Mock_IAppInstPropertiesAccessor.hpp"
#include "Mock_ICriticalError.hpp"
#include "Mock_IFuncGroupUniqueIdTranslator.hpp"
#include "Mock_ISpecialStateTransitionCheck.hpp"
#include "Mock_IFuncGroupStaticDataAccessor.hpp"
#include "Mock_IAppInstanceWorker.hpp"
#include "Mock_ITimeoutServer.hpp"
#include "Mock_ITimeout.hpp"

// > includes for real classes/objects
#include "em/StartupStateStarter.hpp"
#include "fgctrl/FuncGroupController.hpp"
#include "fgm/FuncGroupManager.hpp"
#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "utils/Expectations.hpp"
#include "utils/PipcChannelSTM.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/DaemonMemoryPool.hpp"
// clang-format on

using ::testing::_;
using ::testing::DoAll;
using ::testing::Expectation;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
using ::testing::SetArgReferee;

namespace exm
{

namespace testing
{

ACTION_P(SetMockPipcMessageSTM, param)
{
    *static_cast<PipcMessageSTM*>(arg0) = param;
}

class FGM_FGCTRL_CT : public ::testing::Test
{
public:
    FGM_FGCTRL_CT() : startupStateStarter(expectationsVar, FGM_FGCTRL_CT::mockCriticalError, mockPropertiesAccessor)
    {
        // Socket mock pointer for redirecting real method calls to mocks
        pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> = std::make_unique<
                pipc_sa::pimp::mock::internal::Mock_Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>>();

        const pipc_sa::utils::StringView name{"MachineFgData"};

        // MappedPtr mock pointer for redirecting real method calls to mocks
        pipc_sa::shmem::g_mockMappedPtr<exm::MachineFgData const> =
                std::make_unique<pipc_sa::shmem::mock::internal::Mock_MappedPtr<exm::MachineFgData const>>(name);

        // FuncGroupController Ctor -> NotificationHelper Ctor
        EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), create(_, _))
                .WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

        // real FGC unique_ptr instance (created as unique_ptr to be able to EXPECT_CALL before its creation)
        funcGroupController = std::make_unique<exm::FuncGroupController>(
                *FGM_FGCTRL_CT::funcGroupManager,
                mockIFuncGroupUniqueIdTranslator,
                mockSpecialStateTransitionCheck,
                FGM_FGCTRL_CT::mockCriticalError,
                mockPropertiesAccessor);
    }

    ~FGM_FGCTRL_CT()
    {
        funcGroupController = nullptr;
        pipc_sa::shmem::g_mockMappedPtr<exm::MachineFgData const> = nullptr;
        pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> = nullptr;
    }

    void SetUp() override
    {
        lastExpectCallWasMet = false;
    }

    void TearDown() override {}

    static void SetUpTestSuite()
    {
        exm::utils::InitDaemonMemoryPool();

        // real FGM unique_ptr instance (created here to avoid double free or corruption error)
        FGM_FGCTRL_CT::funcGroupManager = std::make_unique<exm::FuncGroupManager>(
                FGM_FGCTRL_CT::mockStaticDataAccessor, FGM_FGCTRL_CT::mockAppInstanceWorker, FGM_FGCTRL_CT::mockCriticalError);
    }

    static void TearDownTestSuite()
    {
        exm::utils::DeInitDaemonMemoryPool();
        FGM_FGCTRL_CT::funcGroupManager = nullptr;
    }

    // mocks
    static Mock_ICriticalError mockCriticalError;
    Mock_ISpecialStateTransitionCheck mockSpecialStateTransitionCheck;
    Mock_IFuncGroupUniqueIdTranslator mockIFuncGroupUniqueIdTranslator;
    Mock_IAppInstPropertiesAccessor mockPropertiesAccessor;
    static Mock_IFuncGroupStaticDataAccessor mockStaticDataAccessor;
    static Mock_IAppInstanceWorker mockAppInstanceWorker;
    Mock_ITimeoutServer mockTimeoutServer;
    Mock_ITimeout mockTimeout;

    // real components
    std::unique_ptr<exm::FuncGroupController> funcGroupController;
    static std::unique_ptr<exm::FuncGroupManager> funcGroupManager;
    exm::em::StartupStateStarter startupStateStarter;

    // helper variables
    utils::Expectations expectationsVar;
    bool lastExpectCallWasMet{false};
    std::uint16_t timeoutInMilliseconds{100};
    std::mutex testMutex;
    std::condition_variable testConditionVar;
};

// Initializations for static variables from test fixture class
Mock_ICriticalError FGM_FGCTRL_CT::mockCriticalError;
Mock_IFuncGroupStaticDataAccessor FGM_FGCTRL_CT::mockStaticDataAccessor;
Mock_IAppInstanceWorker FGM_FGCTRL_CT::mockAppInstanceWorker;
std::unique_ptr<exm::FuncGroupManager> FGM_FGCTRL_CT::funcGroupManager;

TEST_F(FGM_FGCTRL_CT, GetState_GetExecutionError_SetAppPropertiesAccessor_SetState)
{
    // For blocking the thread until FuncGroupController::routine can process the mocked requests
    std::unique_lock<std::mutex> testLock(testMutex);

    // StartupStateStarter::StartTransition
    EXPECT_CALL((*pipc_sa::shmem::g_mockMappedPtr<exm::MachineFgData const>), operatorArrow_()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL((*pipc_sa::shmem::g_mockMappedPtr<exm::MachineFgData const>), open()).WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // StartupStateStarter::StartTransition
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupId(_)).WillOnce(Return(static_cast<FuncGroupId>(0)));
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupStateId(_, _)).WillOnce(Return(FuncGroupStateId::ERROR));

    // StartupStateStarter::StartTransition -> FuncGroupManager::SetAppPropertiesAccessor
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroup(_, _)).WillRepeatedly(Return(StdReturnType::OK));

    // StartupStateStarter::StartTransition -> FuncGroupManager::SetAppPropertiesAccessor
    // -> FuncGroupContainer::GetFuncGroupInstance -> FuncGroupContainer::CreateNewFunctionGroup
    // -> FuncGroup::Init
    // and
    // StartupStateStarter::StartTransition -> FuncGroupManager::SetState -> FuncGroup::SetState
    // -> FuncGroup::InitiateStateTransitionTo -> FuncGroup::FillRestartDetailsForApps and
    // FuncGroup::BuildAppInstIdActions
    EXPECT_CALL(FGM_FGCTRL_CT::mockStaticDataAccessor, GetListOfAppInstanceIDs(_, _, _, _, _)).WillRepeatedly(Return(StdReturnType::OK));

    // StartupStateStarter::StartTransition
    EXPECT_CALL(mockTimeoutServer, GetNew(_)).WillOnce(DoAll(SetArgReferee<0>(&mockTimeout), Return(StdReturnType::OK)));
    EXPECT_CALL(mockTimeout, Start(_, _, _)).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockTimeout, Cancel()).WillOnce(Return(StdReturnType::OK));

    // ---------------------------------------------------------------------------------------------------------------------------
    // StartupStateStarter::StartTransition will trigger FuncGroupManager::SetAppPropertiesAccessor and FuncGroupManager::SetState

    // StartupStateStarter::StartTransition is also needed so that the correct FG state ID (FuncGroupStateId::ERROR) is retrieved
    // when the mocked GET_EXECUTION_ERROR message is received (after the mocked SET_STATE message);
    // it's also needed in order for the FuncGroup to be correctly configured
    // ---------------------------------------------------------------------------------------------------------------------------
    ASSERT_EQ(
            startupStateStarter.StartTransition(
                    mockTimeoutServer, mockIFuncGroupUniqueIdTranslator, *FGM_FGCTRL_CT::funcGroupManager, timeoutInMilliseconds),
            StdReturnType::OK);

    // mocked PipcMessage with SET_STATE type
    // needed for retrieving a valid FG request when processing the GET_EXECUTION_ERROR message later
    PipcMessageSTM mockSetStateMessage(
            0,
            PipcMessageSTM::MessageType::SET_STATE,
            ::bosch::vrte::exm::StateClientResult::OK,
            "/DummyFunctionGroups/DummyMachineFG",
            "/DummyFunctionGroups/DummyMachineFG/DummyStartup");

    // mocked PipcMessage with GET_EXECUTION_ERROR type
    PipcMessageSTM mockGetExecutionErrorMessage(
            0,
            PipcMessageSTM::MessageType::GET_EXECUTION_ERROR,
            ::bosch::vrte::exm::StateClientResult::IN_ERROR_STATE,
            "/DummyFunctionGroups/DummyMachineFG",
            "/DummyFunctionGroups/DummyMachineFG/DummyStartup");

    // mocked response PipcMessage with the FG id and FG state id assigned to the dummy FuncGroup
    PipcMessageSTM mockResponseMessage(
            static_cast<int16_t>(FuncGroupId::FIRST_VALID_ID),
            static_cast<int16_t>(FuncGroupStateId::FIRST_VALID_ID),
            ::bosch::vrte::exm::StateClientResult::IN_ERROR_STATE);

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // -> FuncGroupRequest::ProcessRequest -> FuncGroupManager::SetState
    // -> FuncGroup::SetState -> FuncGroup::InitiateStateTransitionTo -> FuncGroup::FillRestartDetailsForApps
    // and FuncGroup::BuildAppInstIdActions
    EXPECT_CALL(FGM_FGCTRL_CT::mockStaticDataAccessor, GetListOfAppInstanceIDs(_, _, _, _, _)).WillRepeatedly(Return(StdReturnType::OK));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // -> FuncGroupRequest::ProcessRequest -> FuncGroupManager::SetState
    // -> FuncGroup::SetState -> FuncGroup::InitiateStateTransitionTo -> FuncGroup::BuildAppInstIdActions
    EXPECT_CALL(FGM_FGCTRL_CT::mockStaticDataAccessor, GetListOfAllAppInstanceIDs(_, _, _, _)).WillRepeatedly(Return(StdReturnType::OK));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // -> FuncGroupController::HandleStateRequests -> FuncGroupController::HandleGetExecutionErrorMessage
    EXPECT_CALL(mockPropertiesAccessor, GetAppInfo(_, _)).WillOnce(Return(StdReturnType::OK));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages -> FuncGroupController::HandleStateRequests
    // -> FuncGroupController::HandleSetStateMessage and FuncGroupController::HandleGetExecutionErrorMessage
    EXPECT_CALL((*pipc_sa::shmem::g_mockMappedPtr<exm::MachineFgData const>), open()).WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupId(_)).WillRepeatedly(Return(static_cast<FuncGroupId>(0)));
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupStateId(_, _)).WillOnce(Return(FuncGroupStateId::FIRST_VALID_ID));

    // FuncGroupController Dtor -> NotificationHelper Dtor
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), close())
            .WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), connect(_, _))
            .WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::StartWaitingForRequests -> PipcChannelSTM::Init
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), create(_, _))
            .WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    EXPECT_CALL(mockSpecialStateTransitionCheck, CheckTransition(_, _)).WillRepeatedly(Return(msm::SpecialAction::NOTHING_SPECIAL));

    // FuncGroupController::routine -> PipcChannelSTM::WaitForNewData
    Expectation waitForNewDataFirstTime =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .WillOnce(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> PipcChannelSTM::QueuedMessagesOverflow
    Expectation noMessageQueueOverflow =
            EXPECT_CALL(
                    (*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), getOverflowFlag())
                    .After(waitForNewDataFirstTime)
                    .WillOnce(Return(false));

    // FuncGroupController::routine -> PipcChannelSTM::AnyMessageChanged
    Expectation messageChanged =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(noMessageQueueOverflow)
                    .WillOnce(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // -> FuncGroupController::HandleStateRequests -> PipcChannelSTM::ReadNextMessage
    Expectation handleSetStateMessage =
            EXPECT_CALL(
                    (*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryReceive_(_))
                    .After(messageChanged)
                    .WillOnce(DoAll(SetMockPipcMessageSTM(mockSetStateMessage), Return(pipc_sa::ReturnCode::kOk)));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // -> FuncGroupController::HandleStateRequests -> PipcChannelSTM::ReadNextMessage
    Expectation handleGetExecutionErrorMessage =
            EXPECT_CALL(
                    (*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryReceive_(_))
                    .After(handleSetStateMessage)
                    .WillOnce(DoAll(SetMockPipcMessageSTM(mockGetExecutionErrorMessage), Return(pipc_sa::ReturnCode::kOk)));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // -> FuncGroupController::HandleStateRequests -> PipcChannelSTM::ReadNextMessage
    Expectation handleStateRequestsDone =
            EXPECT_CALL(
                    (*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryReceive_(_))
                    .After(handleGetExecutionErrorMessage)
                    .WillOnce(Return(pipc_sa::ReturnCode::kQueueEmpty));

    // FuncGroupController::routine -> PipcChannelSTM::AnyMessageChanged
    Expectation noMessageChanged =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(handleStateRequestsDone)
                    .WillOnce(Return(pipc_sa::ReturnCode::kQueueEmpty));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    Expectation internClientPeeksResponseMessage =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(noMessageChanged)
                    .WillOnce(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    Expectation internClientReceivesResponseMessage =
            EXPECT_CALL(
                    (*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryReceive_(_))
                    .After(internClientPeeksResponseMessage)
                    .WillOnce(DoAll(SetMockPipcMessageSTM(mockResponseMessage), Return(pipc_sa::ReturnCode::kOk)));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    // -> FuncGroupController::FuncGroupStateChanged -> FuncGroupRequest::FuncGroupStateChanged
    // -> FuncGroupRequest::FuncGroupStateChanged -> FuncGroupRequest::SendSetStateResponse
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroup(_, _)).WillRepeatedly(Return(StdReturnType::OK));
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupState(_, _, _)).WillOnce(Return(StdReturnType::OK));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // -> FuncGroupController::HandleStateRequests -> FuncGroupController::HandleGetExecutionErrorMessage
    // -> PipcChannelSTM::SendMessage
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), trySend_(_))
            .WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    Expectation internClientPeeksQueueEmpty =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(internClientReceivesResponseMessage)
                    .WillOnce(Return(pipc_sa::ReturnCode::kQueueEmpty));

    // FuncGroupController::routine -> PipcChannelSTM::WaitForNewData
    Expectation waitForNewDataSecondTime =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(internClientPeeksQueueEmpty)
                    .WillOnce(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> PipcChannelSTM::QueuedMessagesOverflow
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), getOverflowFlag())
            .After(waitForNewDataSecondTime)
            .WillOnce(DoAll(InvokeWithoutArgs([&]() -> void { lastExpectCallWasMet = true; }), Return(true)));

    // ----------------------------------------------------------------------------------------------------------------------------
    // FuncGroupController::StartWaitingForRequests will trigger FuncGroupManager::GetState and FuncGroupManager::GetExecutionError

    // FuncGroupController::StartWaitingForRequests -> FuncGroupController::routine
    // -> FuncGroupController::HandleIncomingMessages -> FuncGroupController::HandleStateRequests
    // -> FuncGroupController::HandleGetExecutionErrorMessage -> FuncGroupManager::GetExecutionError
    // -> FuncGroupManager::GetState
    // ----------------------------------------------------------------------------------------------------------------------------
    ASSERT_EQ(StdReturnType::OK, funcGroupController->StartWaitingForRequests());

    // Let FuncGroupController::routine process the mocked requests
    // (without wait_for, the test ends very quickly and goes to the test fixture dtor,
    // where the real objects are destroyed; this happens in parallel with FuncGroupController::routine,
    // which can lead to segmentation faults inside the routine since the needed objects are destroyed
    // too soon, therefore we try to block the test thread until the last EXPECT_CALL was met;
    // there's also no need to call Cancel/Join on the FuncGroupController object,
    // since the routine exits on its own due to QueuedMessagesOverflow being set to return true on an
    // EXPECT_CALL above, and then Cancel and Join are both called in
    // the FuncGroupController dtor when the object is destroyed in the test fixture dtor)
    if (!testConditionVar.wait_for(testLock, std::chrono::milliseconds(timeoutInMilliseconds), [&] { return lastExpectCallWasMet; }))
    {
        ASSERT_TRUE(false) << "Timeout occurred before the last EXPECT_CALL was met.";
    }
}

TEST_F(FGM_FGCTRL_CT, SetMachineFGStartupResult_GetMachineFGStartupErrorCause)
{
    // For blocking the thread until FuncGroupController::routine can process the mocked requests
    std::unique_lock<std::mutex> testLock(testMutex);

    // StartupStateStarter::StartTransition
    EXPECT_CALL((*pipc_sa::shmem::g_mockMappedPtr<exm::MachineFgData const>), operatorArrow_()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL((*pipc_sa::shmem::g_mockMappedPtr<exm::MachineFgData const>), open()).WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // StartupStateStarter::StartTransition
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupId(_)).WillOnce(Return(static_cast<FuncGroupId>(0)));
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupStateId(_, _)).WillOnce(Return(FuncGroupStateId::ERROR));

    // StartupStateStarter::StartTransition -> FuncGroupManager::SetAppPropertiesAccessor
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroup(_, _)).WillRepeatedly(Return(StdReturnType::OK));

    // StartupStateStarter::StartTransition -> FuncGroupManager::SetAppPropertiesAccessor
    // -> FuncGroupContainer::GetFuncGroupInstance -> FuncGroupContainer::CreateNewFunctionGroup
    // -> FuncGroup::Init
    // and
    // StartupStateStarter::StartTransition -> FuncGroupManager::SetState -> FuncGroup::SetState
    // -> FuncGroup::InitiateStateTransitionTo -> FuncGroup::FillRestartDetailsForApps and
    // FuncGroup::BuildAppInstIdActions
    EXPECT_CALL(FGM_FGCTRL_CT::mockStaticDataAccessor, GetListOfAppInstanceIDs(_, _, _, _, _)).WillRepeatedly(Return(StdReturnType::OK));

    // StartupStateStarter::StartTransition
    EXPECT_CALL(mockTimeoutServer, GetNew(_)).WillOnce(DoAll(SetArgReferee<0>(&mockTimeout), Return(StdReturnType::OK)));
    EXPECT_CALL(mockTimeout, Start(_, _, _)).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockTimeout, Cancel()).WillOnce(Return(StdReturnType::OK));

    // StartupStateStarter::StartTransition is needed in order for the FuncGroup to be correctly configured
    ASSERT_EQ(
            startupStateStarter.StartTransition(
                    mockTimeoutServer, mockIFuncGroupUniqueIdTranslator, *FGM_FGCTRL_CT::funcGroupManager, timeoutInMilliseconds),
            StdReturnType::OK);

    // ---------------------------------------------------------------------------------------------------------------------------
    // StartupStateStarter::SetMachineFGStartupResult will trigger FuncGroupManager::SetMachineFGStartupResult

    // StartupStateStarter::SetMachineFGStartupResult is also needed so that later, when
    // FuncGroupController::StartWaitingForRequests will trigger FuncGroupManager::GetMachineFGStartupErrorCause,
    // GetMachineFGStartupErrorCause will be able to correctly retrieve information about the initial state transition
    // ---------------------------------------------------------------------------------------------------------------------------
    ASSERT_EQ(startupStateStarter.SetMachineFGStartupResult(*FGM_FGCTRL_CT::funcGroupManager), StdReturnType::OK);

    // mocked PipcMessage with GET_STATE type
    PipcMessageSTM mockGetStateMessage(
            0,
            PipcMessageSTM::MessageType::GET_STATE,
            ::bosch::vrte::exm::StateClientResult::INVALID_MESSAGE,
            "/DummyFunctionGroups/DummyMachineFG",
            "/DummyFunctionGroups/DummyMachineFG/DummyStartup");

    // mocked response PipcMessage with the FG id and FG state id assigned to the dummy FuncGroup
    PipcMessageSTM mockResponseMessage(
            static_cast<int16_t>(FuncGroupId::FIRST_VALID_ID),
            static_cast<int16_t>(FuncGroupStateId::FIRST_VALID_ID),
            ::bosch::vrte::exm::StateClientResult::INVALID_MESSAGE);

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages -> FuncGroupController::HandleStateRequests
    // -> FuncGroupController::HandleGetStateMessage
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupId(_)).Times(1).WillOnce(Return(static_cast<FuncGroupId>(0)));

    // FuncGroupController Dtor -> NotificationHelper Dtor
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), close())
            .WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), connect(_, _))
            .WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::StartWaitingForRequests -> PipcChannelSTM::Init
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), create(_, _))
            .WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    EXPECT_CALL(mockSpecialStateTransitionCheck, CheckTransition(_, _)).WillRepeatedly(Return(msm::SpecialAction::NOTHING_SPECIAL));

    // FuncGroupController::routine -> PipcChannelSTM::WaitForNewData
    Expectation waitForNewDataFirstTime =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .WillOnce(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> PipcChannelSTM::QueuedMessagesOverflow
    Expectation noMessageQueueOverflow =
            EXPECT_CALL(
                    (*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), getOverflowFlag())
                    .After(waitForNewDataFirstTime)
                    .WillOnce(Return(false));

    // FuncGroupController::routine -> PipcChannelSTM::AnyMessageChanged
    Expectation messageChanged =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(noMessageQueueOverflow)
                    .WillOnce(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // -> FuncGroupController::HandleStateRequests -> PipcChannelSTM::ReadNextMessage
    Expectation handleGetStateMessage =
            EXPECT_CALL(
                    (*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryReceive_(_))
                    .After(messageChanged)
                    .WillOnce(DoAll(SetMockPipcMessageSTM(mockGetStateMessage), Return(pipc_sa::ReturnCode::kOk)));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // -> FuncGroupController::HandleStateRequests -> PipcChannelSTM::ReadNextMessage
    Expectation handleStateRequestsDone =
            EXPECT_CALL(
                    (*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryReceive_(_))
                    .After(handleGetStateMessage)
                    .WillOnce(Return(pipc_sa::ReturnCode::kQueueEmpty));

    // FuncGroupController::routine -> PipcChannelSTM::AnyMessageChanged
    Expectation noMessageChanged =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(handleStateRequestsDone)
                    .WillOnce(Return(pipc_sa::ReturnCode::kQueueEmpty));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    Expectation internClientPeeksResponseMessage =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(noMessageChanged)
                    .WillOnce(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    Expectation internClientReceivesResponseMessage =
            EXPECT_CALL(
                    (*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryReceive_(_))
                    .After(internClientPeeksResponseMessage)
                    .WillOnce(DoAll(SetMockPipcMessageSTM(mockResponseMessage), Return(pipc_sa::ReturnCode::kOk)));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // FuncGroupController::HandleStateRequests -> FuncGroupController::HandleGetStateMessage
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), trySend_(_))
            .WillOnce(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    Expectation internClientPeeksQueueEmpty =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(internClientReceivesResponseMessage)
                    .WillOnce(Return(pipc_sa::ReturnCode::kQueueEmpty));

    // FuncGroupController::routine -> PipcChannelSTM::WaitForNewData
    Expectation waitForNewDataSecondTime =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(internClientPeeksQueueEmpty)
                    .WillOnce(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> PipcChannelSTM::QueuedMessagesOverflow
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), getOverflowFlag())
            .After(waitForNewDataSecondTime)
            .WillOnce(DoAll(InvokeWithoutArgs([&]() -> void { lastExpectCallWasMet = true; }), Return(true)));

    // ---------------------------------------------------------------------------------------------------------
    // FuncGroupController::StartWaitingForRequests will trigger FuncGroupManager::GetMachineFGStartupErrorCause

    // FuncGroupController::StartWaitingForRequests -> FuncGroupController::routine
    // -> FuncGroupController::HandleIncomingMessages -> FuncGroupController::HandleStateRequests
    // -> FuncGroupController::HandleGetStateMessage -> FuncGroupManager::GetMachineFGStartupErrorCause
    // ---------------------------------------------------------------------------------------------------------
    ASSERT_EQ(StdReturnType::OK, funcGroupController->StartWaitingForRequests());

    // Let FuncGroupController::routine process the mocked requests
    // (same reasoning as the previous test case)
    if (!testConditionVar.wait_for(testLock, std::chrono::milliseconds(timeoutInMilliseconds), [&] { return lastExpectCallWasMet; }))
    {
        ASSERT_TRUE(false) << "Timeout occurred before the last EXPECT_CALL was met.";
    }
}

} // namespace testing
} // namespace exm
