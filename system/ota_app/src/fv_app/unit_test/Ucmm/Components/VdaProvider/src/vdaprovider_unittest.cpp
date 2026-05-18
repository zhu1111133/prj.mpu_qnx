#include "gtest/gtest.h"

#include "vdaprovider.hpp"
#include "message_vda.hpp"
#include "message_vsm.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class VdaProviderTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<swupdate::log::Logger>();
        paraRef = std::make_unique<ComponentParameterRef>(logger);
        event = std::make_shared<swupdate::com::Event>();
        provider = std::make_unique<VdaProvider>(*paraRef, event,
            ara::com::InstanceIdentifier("1"),
            ara::com::MethodCallProcessingMode::kEvent);
    }

    swupdate::com::SeqId lastSeqId() const
    {
        return event->sentEvents.back().message->getSeqId();
    }

    swupdate::log::Logger::Ptr logger;
    std::unique_ptr<ComponentParameterRef> paraRef;
    swupdate::com::Event::Ptr event;
    std::unique_ptr<VdaProvider> provider;
};

// ---------------------------------------------------------------------------
// Construction / start / stop
// ---------------------------------------------------------------------------

TEST_F(VdaProviderTest, CanConstructProvider)
{
    ASSERT_NE(provider, nullptr);
}

TEST_F(VdaProviderTest, StartStopDoesNotThrow)
{
    EXPECT_NO_THROW(provider->start());
    EXPECT_NO_THROW(provider->stop());
}

// ---------------------------------------------------------------------------
// Skeleton methods — each creates a promise and sends an event
// ---------------------------------------------------------------------------

TEST_F(VdaProviderTest, AllowCampaignReturns)
{
    auto f = provider->AllowCampaign();
    SUCCEED();
}

TEST_F(VdaProviderTest, CancelCampaignReturns)
{
    auto f = provider->CancelCampaign(true);
    SUCCEED();
}

TEST_F(VdaProviderTest, DriverApprovalReturns)
{
    SafetyStatesVectorType states{SafetyStatesType::Safe};
    auto f = provider->DriverApproval(true, states);
    SUCCEED();
}

TEST_F(VdaProviderTest, GetCampaignHistoryReturns)
{
    auto f = provider->GetCampaignHistory(0U, 100U);
    SUCCEED();
}

TEST_F(VdaProviderTest, GetSwClusterDescriptionReturns)
{
    auto f = provider->GetSwClusterDescription();
    SUCCEED();
}

TEST_F(VdaProviderTest, GetSwPackageDescriptionReturns)
{
    auto f = provider->GetSwPackageDescription();
    SUCCEED();
}

TEST_F(VdaProviderTest, GetSwTransferProgressReturns)
{
    auto f = provider->GetSwTransferProgress();
    SUCCEED();
}

TEST_F(VdaProviderTest, GetSwProcessProgressReturns)
{
    auto f = provider->GetSwProcessProgress();
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Response handler callback tests — valid (non-error) path
// ---------------------------------------------------------------------------

TEST_F(VdaProviderTest, ResCancelCampaignValid)
{
    auto f = provider->CancelCampaign(true);
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaCancelCampaign, seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaCancelCampaign, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResAllowCampaignValid)
{
    auto f = provider->AllowCampaign();
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaAllowCampaign, seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaAllowCampaign, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResDriverApprovalValid)
{
    SafetyStatesVectorType states{SafetyStatesType::Safe};
    auto f = provider->DriverApproval(true, states);
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaDriverApproval, seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaDriverApproval, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetCampaignHistoryValid)
{
    auto f = provider->GetCampaignHistory(0U, 100U);
    auto seqId = lastSeqId();
    VdaGetCampaignHistoryRes res;
    res.setSeqId(seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaGetCampaignHistory, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwClusterDescriptionValid)
{
    auto f = provider->GetSwClusterDescription();
    auto seqId = lastSeqId();
    VdaGetSwClusterDescriptionRes res;
    res.setSeqId(seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwClusterDescription, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwPackageDescriptionValid)
{
    auto f = provider->GetSwPackageDescription();
    auto seqId = lastSeqId();
    VdaGetSwPackageDescriptionRes res;
    res.setSeqId(seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwPackageDescription, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwTransferProgressValid)
{
    auto f = provider->GetSwTransferProgress();
    auto seqId = lastSeqId();
    VdaGetSwTransferProgressRes res(50U);
    res.setSeqId(seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwTransferProgress, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwProcessProgressValid)
{
    auto f = provider->GetSwProcessProgress();
    auto seqId = lastSeqId();
    VdaGetSwProcessProgressRes res(75U);
    res.setSeqId(seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwProcessProgress, res);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Response handler callback tests — error path
// ---------------------------------------------------------------------------

TEST_F(VdaProviderTest, ResCancelCampaignError)
{
    auto f = provider->CancelCampaign(false);
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaCancelCampaign, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaCancelCampaign, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResAllowCampaignError)
{
    auto f = provider->AllowCampaign();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaAllowCampaign, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaAllowCampaign, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetCampaignHistoryError)
{
    auto f = provider->GetCampaignHistory(0U, 100U);
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaGetCampaignHistory, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaGetCampaignHistory, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwClusterDescriptionError)
{
    auto f = provider->GetSwClusterDescription();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaGetSwClusterDescription, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwClusterDescription, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwPackageDescriptionError)
{
    auto f = provider->GetSwPackageDescription();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaGetSwPackageDescription, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwPackageDescription, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwTransferProgressError)
{
    auto f = provider->GetSwTransferProgress();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaGetSwTransferProgress, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwTransferProgress, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwProcessProgressError)
{
    auto f = provider->GetSwProcessProgress();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaGetSwProcessProgress, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwProcessProgress, msg);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Dynamic cast failure paths for response handlers with typed Res messages
// (dispatch a base Message instead of the proper VdaXxxRes subclass)
// ---------------------------------------------------------------------------

TEST_F(VdaProviderTest, ResGetCampaignHistoryBadCast)
{
    auto f = provider->GetCampaignHistory(0U, 100U);
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaGetCampaignHistory, seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaGetCampaignHistory, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwClusterDescriptionBadCast)
{
    auto f = provider->GetSwClusterDescription();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaGetSwClusterDescription, seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwClusterDescription, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwPackageDescriptionBadCast)
{
    auto f = provider->GetSwPackageDescription();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaGetSwPackageDescription, seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwPackageDescription, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwTransferProgressBadCast)
{
    auto f = provider->GetSwTransferProgress();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaGetSwTransferProgress, seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwTransferProgress, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwProcessProgressBadCast)
{
    auto f = provider->GetSwProcessProgress();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaGetSwProcessProgress, seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwProcessProgress, msg);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Field setter callback tests — dispatch-based, no promise
// ---------------------------------------------------------------------------

TEST_F(VdaProviderTest, SetApprovalRequiredTrue)
{
    VdaApprovalRequiredReq req(true);
    provider->dispatch(swupdate::com::MsgId::kVdaApprovalRequired, req);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetApprovalRequiredFalse)
{
    VdaApprovalRequiredReq req(false);
    provider->dispatch(swupdate::com::MsgId::kVdaApprovalRequired, req);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetApprovalRequiredBadCast)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaApprovalRequired);
    provider->dispatch(swupdate::com::MsgId::kVdaApprovalRequired, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetCampaignStateIdle)
{
    VdaCampaignStateReq req(ARATypes::CampaignStateType::kIdle);
    provider->dispatch(swupdate::com::MsgId::kVdaCampaignState, req);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetCampaignStateVehicleChecking)
{
    VdaCampaignStateReq req(ARATypes::CampaignStateType::kVehicleChecking);
    provider->dispatch(swupdate::com::MsgId::kVdaCampaignState, req);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetCampaignStateTransferApproving)
{
    VdaCampaignStateReq req(ARATypes::CampaignStateType::kTransferApproving);
    provider->dispatch(swupdate::com::MsgId::kVdaCampaignState, req);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetCampaignStateProcessApproving)
{
    VdaCampaignStateReq req(ARATypes::CampaignStateType::kProcessApproving);
    provider->dispatch(swupdate::com::MsgId::kVdaCampaignState, req);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetCampaignStateActivateApproving)
{
    VdaCampaignStateReq req(ARATypes::CampaignStateType::kActivateApproving);
    provider->dispatch(swupdate::com::MsgId::kVdaCampaignState, req);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetCampaignStateBadCast)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaCampaignState);
    provider->dispatch(swupdate::com::MsgId::kVdaCampaignState, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetSafetyConditionsValid)
{
    ARATypes::SafetyConditionsVectorType conds{"cond1", "cond2"};
    VdaSafetyConditionsReq req(conds);
    provider->dispatch(swupdate::com::MsgId::kVdaSafetyConditions, req);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetSafetyConditionsEmpty)
{
    VdaSafetyConditionsReq req;
    provider->dispatch(swupdate::com::MsgId::kVdaSafetyConditions, req);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetSafetyConditionsSingle)
{
    ARATypes::SafetyConditionsVectorType conds{"onlyCond"};
    VdaSafetyConditionsReq req(conds);
    provider->dispatch(swupdate::com::MsgId::kVdaSafetyConditions, req);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetSafetyConditionsBadCast)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaSafetyConditions);
    provider->dispatch(swupdate::com::MsgId::kVdaSafetyConditions, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetSafetyStateValid)
{
    ARATypes::SafetyStatesVectorType states{ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::NotSafe};
    VsmSafetyStateReq req(states);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, req);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetSafetyStateNotSupported)
{
    ARATypes::SafetyStatesVectorType states{ARATypes::SafetyStatesType::NotSupported};
    VsmSafetyStateReq req(states);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, req);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetSafetyStateEmpty)
{
    VsmSafetyStateReq req;
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, req);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetSafetyStateBadCast)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVsmSafetyState);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, msg);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Multiple skeleton calls in sequence to exercise counter / map interactions
// ---------------------------------------------------------------------------

TEST_F(VdaProviderTest, MultipleGetSwProcessProgressCalls)
{
    auto f1 = provider->GetSwProcessProgress();
    auto seqId1 = lastSeqId();
    VdaGetSwProcessProgressRes res1(10U);
    res1.setSeqId(seqId1);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwProcessProgress, res1);

    auto f2 = provider->GetSwProcessProgress();
    auto seqId2 = lastSeqId();
    VdaGetSwProcessProgressRes res2(90U);
    res2.setSeqId(seqId2);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwProcessProgress, res2);
    SUCCEED();
}

TEST_F(VdaProviderTest, MultipleGetSwTransferProgressCalls)
{
    auto f1 = provider->GetSwTransferProgress();
    auto seqId1 = lastSeqId();
    VdaGetSwTransferProgressRes res1(0U);
    res1.setSeqId(seqId1);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwTransferProgress, res1);

    auto f2 = provider->GetSwTransferProgress();
    auto seqId2 = lastSeqId();
    VdaGetSwTransferProgressRes res2(100U);
    res2.setSeqId(seqId2);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwTransferProgress, res2);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Start then exercise — realistic lifecycle
// ---------------------------------------------------------------------------

TEST_F(VdaProviderTest, StartThenAllowCampaignThenStop)
{
    provider->start();

    auto f = provider->AllowCampaign();
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaAllowCampaign, seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaAllowCampaign, res);

    provider->stop();
    SUCCEED();
}

TEST_F(VdaProviderTest, StartThenCancelCampaignThenStop)
{
    provider->start();

    auto f = provider->CancelCampaign(true);
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaCancelCampaign, seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaCancelCampaign, res);

    provider->stop();
    SUCCEED();
}

TEST_F(VdaProviderTest, SetCampaignStateThenGetHistory)
{
    VdaCampaignStateReq stateReq(ARATypes::CampaignStateType::kIdle);
    provider->dispatch(swupdate::com::MsgId::kVdaCampaignState, stateReq);

    auto f = provider->GetCampaignHistory(0U, 100U);
    auto seqId = lastSeqId();
    VdaGetCampaignHistoryRes res;
    res.setSeqId(seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaGetCampaignHistory, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, SetSafetyThenGetDescriptions)
{
    ARATypes::SafetyConditionsVectorType conds{"parkBrake"};
    VdaSafetyConditionsReq condReq(conds);
    provider->dispatch(swupdate::com::MsgId::kVdaSafetyConditions, condReq);

    ARATypes::SafetyStatesVectorType states{ARATypes::SafetyStatesType::Safe};
    VsmSafetyStateReq stateReq(states);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, stateReq);

    auto f = provider->GetSwClusterDescription();
    auto seqId = lastSeqId();
    VdaGetSwClusterDescriptionRes res;
    res.setSeqId(seqId);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwClusterDescription, res);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Destructor exception handling — exercise catch blocks
// ---------------------------------------------------------------------------

TEST_F(VdaProviderTest, DestructorHandlesStdException)
{
    auto p = std::make_unique<VdaProvider>(*paraRef, event,
        ara::com::InstanceIdentifier("1"),
        ara::com::MethodCallProcessingMode::kEvent);
    swupdate::log::g_logThrowMode() = 1;
    p.reset();
    swupdate::log::g_logThrowMode() = 0;
    SUCCEED();
}

TEST_F(VdaProviderTest, DestructorHandlesUnknownException)
{
    auto p = std::make_unique<VdaProvider>(*paraRef, event,
        ara::com::InstanceIdentifier("1"),
        ara::com::MethodCallProcessingMode::kEvent);
    swupdate::log::g_logThrowMode() = 2;
    p.reset();
    swupdate::log::g_logThrowMode() = 0;
    SUCCEED();
}

// ---------------------------------------------------------------------------
// NoPromise dispatch tests — response dispatched without matching promise
// ---------------------------------------------------------------------------

TEST_F(VdaProviderTest, ResCancelCampaignNoPromise)
{
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaCancelCampaign, 999U);
    provider->dispatch(swupdate::com::MsgId::kVdaCancelCampaign, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResCancelCampaignErrorNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaCancelCampaign, 999U);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaCancelCampaign, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResAllowCampaignNoPromise)
{
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaAllowCampaign, 999U);
    provider->dispatch(swupdate::com::MsgId::kVdaAllowCampaign, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResAllowCampaignErrorNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaAllowCampaign, 999U);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaAllowCampaign, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetCampaignHistoryNoPromise)
{
    VdaGetCampaignHistoryRes res;
    res.setSeqId(999U);
    provider->dispatch(swupdate::com::MsgId::kVdaGetCampaignHistory, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetCampaignHistoryErrorNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaGetCampaignHistory, 999U);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaGetCampaignHistory, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwClusterDescriptionNoPromise)
{
    VdaGetSwClusterDescriptionRes res;
    res.setSeqId(999U);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwClusterDescription, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwClusterDescriptionErrorNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaGetSwClusterDescription, 999U);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwClusterDescription, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwPackageDescriptionNoPromise)
{
    VdaGetSwPackageDescriptionRes res;
    res.setSeqId(999U);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwPackageDescription, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwPackageDescriptionErrorNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaGetSwPackageDescription, 999U);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwPackageDescription, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwTransferProgressNoPromise)
{
    VdaGetSwTransferProgressRes res(0U);
    res.setSeqId(999U);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwTransferProgress, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwTransferProgressErrorNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaGetSwTransferProgress, 999U);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwTransferProgress, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwProcessProgressNoPromise)
{
    VdaGetSwProcessProgressRes res(0U);
    res.setSeqId(999U);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwProcessProgress, res);
    SUCCEED();
}

TEST_F(VdaProviderTest, ResGetSwProcessProgressErrorNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaGetSwProcessProgress, 999U);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVdaGetSwProcessProgress, msg);
    SUCCEED();
}

TEST_F(VdaProviderTest, DriverApprovalMultipleStates)
{
    SafetyStatesVectorType states{SafetyStatesType::Safe, SafetyStatesType::NotSafe, SafetyStatesType::NotSupported};
    auto f = provider->DriverApproval(true, states);
    SUCCEED();
}

TEST_F(VdaProviderTest, DriverApprovalEmptyStates)
{
    SafetyStatesVectorType emptyStates{};
    auto f = provider->DriverApproval(false, emptyStates);
    SUCCEED();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
