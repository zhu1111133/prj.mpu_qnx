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
/// @file      MFE_FGC_CT.cpp
/// @brief     Component test for the IFuncGroupUniqueIdTranslator.hpp,
///            IAppInstPropertiesAccessor.hpp, IResourceGroupData.hpp and
///            IEarlyAppAccessor.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Maria Sumedre
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <mutex>
#include <condition_variable>

// > includes for mocks
#include "cfgldr/ConfigGetter.hpp" // this is a mock
#include "cfgldr/FlatBufferParser.hpp" // this is a mock
#include "pipc_sa/pimp/Socket.hpp" // this is a mock
#include "pipc_sa/shmem/MappedPtr.hpp" // this is a mock
#include "Mock_ExmFlatCfg.hpp"
#include "Mock_ICriticalError.hpp"
#include "Mock_IMutex.hpp"
#include "Mock_IConfigLoaderDriver.hpp"
#include "Mock_ISpecialStateTransitionCheck.hpp"
#include "Mock_IFuncGroup.hpp"

// > includes for real classes/objects
#include "mfe/ManifestFrontEnd.hpp"
#include "fgctrl/FuncGroupController.hpp"
#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "utils/PipcChannelSTM.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"
#include "utils/PrimaryConfig.hpp"
// clang-format on

using ::testing::_;
using ::testing::DoAll;
using ::testing::Expectation;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
using ::testing::SetArgReferee;

namespace exm
{

namespace cfgldr
{
std::unique_ptr<ConfigGetter> g_mockConfigGetter;
std::unique_ptr<FlatBufferParser> g_mockFlatBufferParser;
} // namespace cfgldr

namespace testing
{

ACTION_P(SetMockPipcMessageSTM, param)
{
    *static_cast<PipcMessageSTM*>(arg0) = param;
}

class MFE_FGC_CT : public ::testing::Test
{
public:
    MFE_FGC_CT()
    {
        // FlatBufferParser mock pointer for redirecting real method calls to mocks
        exm::cfgldr::g_mockFlatBufferParser = std::make_unique<exm::cfgldr::FlatBufferParser>();

        // ManifestFrontEnd Ctor -> FlatCfgUtils Ctor -> FlatBufferParser unique_ptr instance is created in real code
        // (but will contain the "mocked" type, since the FlatBufferParser mock class has the same name, namespace,
        // include guard, etc. as the real one -> its methods are overloaded and the real calls are redirected to the mocks
        // using the g_mockFlatBufferParser unique_ptr) -> FlatCfgUtils::LoadConfiguration
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, reloadConfigurationMock()).WillOnce(Return(StdReturnType::OK));

        // FlatCfgUtils::LoadConfiguration -> FlatCfgUtils::getGlobalEnvVars
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, isOperationalMock()).WillOnce(Return(StdReturnType::OK));
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getMachineNodeMock()).WillOnce(Return(nullptr));

        // real MFE unique_ptr instance (created as unique_ptr to be able to EXPECT_CALL before its creation)
        manifestFrontEnd = std::make_unique<exm::mfe::ManifestFrontEnd>(mockMutex);

        // real interface to be tested
        fga::IFuncGroupUniqueIdTranslator& funcGroupUniqueIdTranslator(*manifestFrontEnd);

        // Socket mock pointer for redirecting real method calls to mocks
        pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> = std::make_unique<
                pipc_sa::pimp::mock::internal::Mock_Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>>();

        const pipc_sa::utils::StringView name{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};

        // MappedPtr mock pointer for redirecting real method calls to mocks
        pipc_sa::shmem::g_mockMappedPtr<exm::MachineFgData const> =
                std::make_unique<pipc_sa::shmem::mock::internal::Mock_MappedPtr<exm::MachineFgData const>>(name);

        // FuncGroupController Ctor -> NotificationHelper Ctor
        EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), create(_, _))
                .WillOnce(Return(pipc_sa::ReturnCode::kOk));

        // real FGC unique_ptr instance (created as unique_ptr to be able to EXPECT_CALL before its creation)
        funcGroupController = std::make_unique<exm::FuncGroupController>(
                mockFuncGroup, funcGroupUniqueIdTranslator, mockSpecialStateTransitionCheck, mockCriticalError, *manifestFrontEnd);
    }

    ~MFE_FGC_CT()
    {
        funcGroupController = nullptr;
        pipc_sa::shmem::g_mockMappedPtr<exm::MachineFgData const> = nullptr;
        pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> = nullptr;
        manifestFrontEnd = nullptr;
        exm::cfgldr::g_mockFlatBufferParser = nullptr;
    }

    void SetUp() override
    {
        // ConfigGetter mock pointer for redirecting real method calls to mocks (same approach as FlatBufferParser)
        exm::cfgldr::g_mockConfigGetter = std::make_unique<exm::cfgldr::ConfigGetter>(mockConfigLoaderDriver);

        lastExpectCallWasMet = false;
    }

    void TearDown() override
    {
        exm::cfgldr::g_mockConfigGetter = nullptr;
    }

    // mocks
    Mock_ICriticalError mockCriticalError;
    Mock_IMutex mockMutex;
    Mock_IConfigLoaderDriver mockConfigLoaderDriver;
    Mock_IFuncGroup mockFuncGroup;
    Mock_ISpecialStateTransitionCheck mockSpecialStateTransitionCheck;

    const AppInstId appInstId = static_cast<AppInstId>(0);

    // real components
    std::unique_ptr<exm::mfe::ManifestFrontEnd> manifestFrontEnd;
    std::unique_ptr<exm::FuncGroupController> funcGroupController;

    bool lastExpectCallWasMet{false};
    std::uint16_t timeoutInMilliseconds{100};
    std::mutex testMutex;
    std::condition_variable testConditionVar;
};

TEST_F(MFE_FGC_CT, GetFuncGroup_GetFuncGroupId_GetFuncGroupState_GetFuncGroupStateId)
{
    // For blocking the thread until FuncGroupController::routine can process the mocked requests
    std::unique_lock<std::mutex> testLock(testMutex);

    // Register a dummy app instance and a dummy FuncGroup
    exm::ldr::ILoaderRegistrar& reg(*manifestFrontEnd);
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate("/DummyFunctionGroups/DummyMachineFG");
    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate("/DummyFunctionGroups/DummyMachineFG/DummyStartup", fgid);
    (void)fgsid;
    exm::ldr::InstanceIf* instance = reg.getNewInstance("'dummyAppInst'", "/dummy/path");
    instance->init("'dummyAppInst'", "/dummy/path");
    reg.registerInstance(instance);

    // mock PipcMessage with SET_STATE type
    PipcMessageSTM mockSetStateMessage(
            0,
            PipcMessageSTM::MessageType::SET_STATE,
            ::bosch::vrte::exm::StateClientResult::OK,
            "/DummyFunctionGroups/DummyMachineFG",
            "/DummyFunctionGroups/DummyMachineFG/DummyStartup");

    // mock response PipcMessage with the FG id and FG state id assigned to the dummy FuncGroup
    PipcMessageSTM mockResponseMessage(static_cast<int16_t>(fgid), static_cast<int16_t>(fgsid), ::bosch::vrte::exm::StateClientResult::OK);

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages -> FuncGroupRequest::ProcessRequest
    EXPECT_CALL(mockFuncGroup, SetAppPropertiesAccessor(_, _, _)).WillRepeatedly(Return(StdReturnType::OK));
    EXPECT_CALL(mockFuncGroup, SetState(_, _, _)).WillRepeatedly(Return(StdReturnType::OK));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages -> FuncGroupController::HandleStateRequests
    // -> FuncGroupController::HandleSetStateMessage
    EXPECT_CALL((*pipc_sa::shmem::g_mockMappedPtr<exm::MachineFgData const>), open()).WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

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

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // -> FuncGroupController::HandleStateRequests -> FuncGroupController::HandleSetStateMessage
    // -> ManifestFrontEnd::GetFuncGroupId (FuncGroupData::GetFuncGroupId)
    // -> ManifestFrontEnd::GetFuncGroupStateId (FuncGroupData::GetFuncGroupStateId)

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    // -> FuncGroupController::FuncGroupStateChanged -> FuncGroupRequest::FuncGroupStateChanged
    // -> FuncGroupRequest::FuncGroupStateChanged -> FuncGroupRequest::SendSetStateResponse
    // -> ManifestFrontEnd::GetFuncGroup (FuncGroupData::GetFuncGroup)
    // -> ManifestFrontEnd::GetFuncGroupState (FuncGroupData::GetFuncGroupState)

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

TEST_F(MFE_FGC_CT, GetAppInfo)
{
    // For blocking the test thread until FuncGroupController::routine can process the mocked requests
    std::unique_lock<std::mutex> testLock(testMutex);

    // Register a dummy app instance
    exm::ldr::ILoaderRegistrar& reg(*manifestFrontEnd);
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate("/DummyFunctionGroups/DummyMachineFG");
    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate("/DummyFunctionGroups/DummyMachineFG/DummyStartup", fgid);
    (void)fgsid;
    exm::ldr::InstanceIf* instance = reg.getNewInstance("'dummyAppInst'", "/dummy/path");
    instance->init("'dummyAppInst'", "/dummy/path");
    reg.registerInstance(instance);

    // message to be read
    PipcMessageSTM mockGetExecutionErrorMessage(
            0,
            PipcMessageSTM::MessageType::GET_EXECUTION_ERROR,
            ::bosch::vrte::exm::StateClientResult::OK,
            "/DummyFunctionGroups/DummyMachineFG",
            "/DummyFunctionGroups/DummyMachineFG/DummyStartup");

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), connect(_, _))
            .WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::StartWaitingForRequests -> PipcChannelSTM::Init
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), create(_, _))
            .WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    EXPECT_CALL(mockSpecialStateTransitionCheck, CheckTransition(_, _)).WillRepeatedly(Return(msm::SpecialAction::IGNORE_REQUEST));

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
                    .WillOnce(DoAll(SetMockPipcMessageSTM(mockGetExecutionErrorMessage), Return(pipc_sa::ReturnCode::kOk)));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // -> FuncGroupController::HandleStateRequests -> FuncGroupController::HandleGetExecutionErrorMessage
    Expectation getExecutionErrorReturn = EXPECT_CALL(mockFuncGroup, GetExecutionError(_, _))
                                                  .After(handleSetStateMessage)
                                                  .WillOnce(DoAll(SetArgReferee<1>(appInstId), Return(StdReturnType::OK)));

    // . -> FuncGroupController::HandleGetExecutionErrorMessage -> ManifestFrontEnd::GetAppInfo
    EXPECT_CALL(*exm::cfgldr::g_mockConfigGetter, GetAppInfoMock(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // -> FuncGroupController::HandleStateRequests -> FuncGroupController::HandleGetExecutionErrorMessage -> PipcChannelSTM::SendMessage
    Expectation trySendMessage =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), trySend_(_))
                    .After(getExecutionErrorReturn)
                    .WillOnce(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> FuncGroupController::HandleIncomingMessages
    // -> FuncGroupController::HandleStateRequests -> PipcChannelSTM::ReadNextMessage
    Expectation handleStateRequestsDone =
            EXPECT_CALL(
                    (*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryReceive_(_))
                    .After(trySendMessage)
                    .WillOnce(Return(pipc_sa::ReturnCode::kAlreadyInUse));

    // FuncGroupController::routine -> PipcChannelSTM::AnyMessageChanged
    Expectation noMessageChanged =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(handleStateRequestsDone)
                    .WillOnce(Return(pipc_sa::ReturnCode::kQueueEmpty));

    // FuncGroupController::routine -> FuncGroupController::NotificationHelper::ProcessNotifications
    Expectation internClientPeeksResponseMessage =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(noMessageChanged)
                    .WillOnce(Return(pipc_sa::ReturnCode::kQueueEmpty));

    // FuncGroupController::routine -> PipcChannelSTM::WaitForNewData
    Expectation waitForNewDataSecondTime =
            EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), tryPeek_(_))
                    .After(internClientPeeksResponseMessage)
                    .WillOnce(Return(pipc_sa::ReturnCode::kOk));

    // FuncGroupController::routine -> PipcChannelSTM::QueuedMessagesOverflow
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), getOverflowFlag())
            .After(waitForNewDataSecondTime)
            .WillOnce(DoAll(InvokeWithoutArgs([&]() -> void { lastExpectCallWasMet = true; }), Return(true)));

    // from FuncGroupController::~FuncGroupController() and FuncGroupController::NotificationHelper::~NotificationHelper
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), close())
            .WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // method responsible with the start of funcGroupController routine which will trigger a call for ManifestFrontEnd::GetAppInfo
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

TEST_F(MFE_FGC_CT, GetEmProcessConfig)
{
    // from FuncGroupController::~FuncGroupController() and FuncGroupController::NotificationHelper::~NotificationHelper
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), close())
            .WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // Immediately called by ManifestFrontEnd::GetEmProcessConfig
    EXPECT_CALL(*exm::cfgldr::g_mockConfigGetter, GetEmProcessConfigMock(_)).Times(1).WillOnce(Return(StdReturnType::OK));

    cfgldr::EmProcessConfig dummyEmProcessConfig;

    // ManifestFrontEnd::GetEmProcessConfig is not currently called by any other EXM/external component
    // Call it directly here so that a minimal test for the method is performed
    ASSERT_EQ(manifestFrontEnd->GetEmProcessConfig(dummyEmProcessConfig), StdReturnType::OK);
}

TEST_F(MFE_FGC_CT, ResourceGroup_GetOrCreate_ResourceGroup_SetBudget)
{
    // from FuncGroupController::~FuncGroupController() and FuncGroupController::NotificationHelper::~NotificationHelper
    EXPECT_CALL((*pipc_sa::pimp::g_mockSocket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>), close())
            .WillRepeatedly(Return(pipc_sa::ReturnCode::kOk));

    // ManifestFrontEnd::ResourceGroup_GetOrCreate is immediately called by ManifestFrontEnd Ctor
    // ManifestFrontEnd::ResourceGroup_GetOrCreate then calls ResourceGroupData::ResourceGroup_GetOrCreate;
    // the return value is unused, therefore log checking will be used to verify that the method call was successful

    ResourceGroupId rgId{ResourceGroupId::MACHINE_RESOURCEGROUP_ID};
    std::uint8_t minGuarantee{1U};
    std::uint8_t maxBudget{100U};

    // ManifestFrontEnd::ResourceGroup_SetBudget is not currently called by any other EXM/external component
    // Call it directly here so that a minimal test for the method is performed
    // (log checking will also be used to verify that the method call was successful)
    ASSERT_EQ(manifestFrontEnd->ResourceGroup_SetBudget(rgId, minGuarantee, maxBudget), StdReturnType::OK);
}

} // namespace testing
} // namespace exm