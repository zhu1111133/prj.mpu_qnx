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
/// @file      FGCTRL_FGClient_CT.cpp
/// @brief     Component test for the IFuncGroupNotificator.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denisa Tichindelean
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
#include "Mock_IFuncGroup.hpp"
#include "Mock_IFuncGroupUniqueIdTranslator.hpp"
#include "Mock_ISpecialStateTransitionCheck.hpp"

// > includes for real classes/objects
#include "fgctrl/FuncGroupController.hpp"
#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "utils/PipcChannelSTM.hpp"
#include "utils/StdReturnType.hpp"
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

class FGCTRL_FGClient_CT : public ::testing::Test
{
public:
    FGCTRL_FGClient_CT()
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
                .WillOnce(Return(pipc_sa::ReturnCode::kOk));

        // real FGC unique_ptr instance (created as unique_ptr to be able to EXPECT_CALL before its creation)
        funcGroupController = std::make_unique<exm::FuncGroupController>(
                mockFuncGroup,
                mockIFuncGroupUniqueIdTranslator,
                mockSpecialStateTransitionCheck,
                mockCriticalError,
                mockPropertiesAccessor);
    }

    ~FGCTRL_FGClient_CT()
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

    // mocks
    Mock_ICriticalError mockCriticalError;
    Mock_IFuncGroup mockFuncGroup;
    Mock_ISpecialStateTransitionCheck mockSpecialStateTransitionCheck;
    Mock_IFuncGroupUniqueIdTranslator mockIFuncGroupUniqueIdTranslator;
    Mock_IAppInstPropertiesAccessor mockPropertiesAccessor;

    // real component
    std::unique_ptr<exm::FuncGroupController> funcGroupController;

    bool lastExpectCallWasMet{false};
    std::uint16_t timeoutInMilliseconds{100};
    std::mutex testMutex;
    std::condition_variable testConditionVar;
};

TEST_F(FGCTRL_FGClient_CT, FuncGroupStateChanged_with_two_params_And_SendMessage)
{
    // For blocking the thread until FuncGroupController::routine can process the mocked requests
    std::unique_lock<std::mutex> testLock(testMutex);

    // mock PipcMessage with SET_STATE type
    PipcMessageSTM mockSetStateMessage(
            0,
            PipcMessageSTM::MessageType::SET_STATE,
            ::bosch::vrte::exm::StateClientResult::OK,
            "/DummyFunctionGroups/DummyMachineFG",
            "/DummyFunctionGroups/DummyMachineFG/DummyStartup");

    // mock response PipcMessage with the FG id and FG state id assigned to the dummy FuncGroup
    PipcMessageSTM mockResponseMessage(
            static_cast<int16_t>(FuncGroupId::FIRST_VALID_ID),
            static_cast<int16_t>(FuncGroupStateId::FIRST_VALID_ID),
            ::bosch::vrte::exm::StateClientResult::OK);

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages -> FuncGroupRequest::ProcessRequest
    EXPECT_CALL(mockFuncGroup, SetAppPropertiesAccessor(_, _, _)).WillRepeatedly(Return(StdReturnType::OK));
    EXPECT_CALL(mockFuncGroup, SetState(_, _, _)).WillRepeatedly(Return(StdReturnType::OK));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages -> FuncGroupController::HandleStateRequests
    // -> FuncGroupController::HandleSetStateMessage
    EXPECT_CALL((*pipc_sa::shmem::g_mockMappedPtr<exm::MachineFgData const>), open()).WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupId(_)).Times(1).WillOnce(Return(static_cast<FuncGroupId>(0)));
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupStateId(_, _))
            .Times(1)
            .WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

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
    Expectation handleStateRequestsDone =
            EXPECT_CALL(
                    (*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryReceive_(_))
                    .After(handleSetStateMessage)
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
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroup(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupState(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    // -> FuncGroupController::FuncGroupStateChanged -> FuncGroupRequest::FuncGroupStateChanged
    // -> FuncGroupRequest::FuncGroupStateChanged -> FuncGroupRequest::SendSetStateResponse -> PipcChannelSTM::SendMessage
    Expectation funcGroupRequestSendsResponse =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), trySend_(_))
                    .After(internClientReceivesResponseMessage)
                    .WillOnce(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    Expectation internClientPeeksQueueEmpty =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(funcGroupRequestSendsResponse)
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

    // ______________________________________________________________________________________________________________________
    // FuncGroupController::StartWaitingForRequests method call will trigger FuncGroupController::FuncGroupStateChanged(_, _)
    // and PipcChannelSTM::SendMessage - the methods needed to be tested

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    // -> FuncGroupController::FuncGroupStateChanged -> FuncGroupRequest::FuncGroupStateChanged
    // -> FuncGroupRequest::FuncGroupStateChanged -> FuncGroupRequest::SendSetStateResponse
    // -> PipcChannelSTM::SendMessage
    // ______________________________________________________________________________________________________________________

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

TEST_F(FGCTRL_FGClient_CT, FuncGroupStateChanged_with_three_params)
{
    // For blocking the thread until FuncGroupController::routine can process the mocked requests
    std::unique_lock<std::mutex> testLock(testMutex);

    // mock PipcMessage with SET_STATE type
    PipcMessageSTM mockSetStateMessage(
            0,
            PipcMessageSTM::MessageType::SET_STATE,
            ::bosch::vrte::exm::StateClientResult::INVALID_MESSAGE,
            "/DummyFunctionGroups/DummyMachineFG",
            "/DummyFunctionGroups/DummyMachineFG/DummyStartup");

    // mock response PipcMessage with the FG id and FG state id assigned to the dummy FuncGroup
    PipcMessageSTM mockResponseMessage(
            static_cast<int16_t>(FuncGroupId::FIRST_VALID_ID),
            static_cast<int16_t>(FuncGroupStateId::FIRST_VALID_ID),
            ::bosch::vrte::exm::StateClientResult::INVALID_MESSAGE);

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages -> FuncGroupRequest::ProcessRequest
    EXPECT_CALL(mockFuncGroup, SetAppPropertiesAccessor(_, _, _)).WillRepeatedly(Return(StdReturnType::OK));
    EXPECT_CALL(mockFuncGroup, SetState(_, _, _)).WillRepeatedly(Return(StdReturnType::OK));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages -> FuncGroupController::HandleStateRequests
    // -> FuncGroupController::HandleSetStateMessage
    EXPECT_CALL((*pipc_sa::shmem::g_mockMappedPtr<exm::MachineFgData const>), open()).WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupId(_)).Times(1).WillOnce(Return(static_cast<FuncGroupId>(0)));
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupStateId(_, _))
            .Times(1)
            .WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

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
    Expectation handleStateRequestsDone =
            EXPECT_CALL(
                    (*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryReceive_(_))
                    .After(handleSetStateMessage)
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
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroup(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockIFuncGroupUniqueIdTranslator, GetFuncGroupState(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    // -> FuncGroupController::FuncGroupStateChanged -> FuncGroupRequest::FuncGroupStateChanged
    // -> FuncGroupRequest::FuncGroupStateChanged -> FuncGroupRequest::SendSetStateResponse -> PipcChannelSTM::SendMessage
    Expectation funcGroupRequestSendsResponse =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), trySend_(_))
                    .After(internClientReceivesResponseMessage)
                    .WillOnce(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    Expectation internClientPeeksQueueEmpty =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(funcGroupRequestSendsResponse)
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

    // __________________________________________________________________________________________________________________________
    // FuncGroupController::StartWaitingForRequests method call will trigger FuncGroupController::FuncGroupStateChanged(_, _, _)
    // - the method needed to be tested

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    // -> FuncGroupController::FuncGroupStateChanged -> FuncGroupRequest::FuncGroupStateChanged
    // -> FuncGroupRequest::FuncGroupStateChanged -> FuncGroupRequest::SendSetStateResponse
    // -> PipcChannelSTM::SendMessage
    // __________________________________________________________________________________________________________________________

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

} // namespace testing
} // namespace exm