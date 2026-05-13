#include "gtest/gtest.h"

#include "ucmmprovider.hpp"
#include "message_vpm.hpp"
#include "message_vsm.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class UcmmProviderTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        event = std::make_shared<swupdate::com::Event>();
        logger = std::make_shared<swupdate::log::Logger>();
        persistence = std::make_shared<swupdate::per::Persistence>();
        dataMgr.reset();

        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        provider = std::make_unique<UCMMProvider>(*paraRef,
                                                  event,
                                                  ara::com::InstanceIdentifier("1"),
                                                  ara::com::MethodCallProcessingMode::kEvent);
    }

    swupdate::com::SeqId lastSeqId() const
    {
        return event->sentEvents.back().message->getSeqId();
    }

    swupdate::com::Event::Ptr event;
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<UCMMProvider> provider;
};

TEST_F(UcmmProviderTest, CanConstructProvider)
{
    ASSERT_NE(provider, nullptr);
}

TEST_F(UcmmProviderTest, StartStopDoesNotThrow)
{
    EXPECT_NO_THROW(provider->start());
    EXPECT_NO_THROW(provider->stop());
}

TEST_F(UcmmProviderTest, SwPackageInventoryReturns)
{
    SwNameVersionVectorType input{};
    auto f = provider->SwPackageInventory(input);
    SUCCEED();
}

TEST_F(UcmmProviderTest, GetSwClusterInfoReturns)
{
    auto f = provider->GetSwClusterInfo();
    SUCCEED();
}

TEST_F(UcmmProviderTest, GetSwPackagesReturns)
{
    auto f = provider->GetSwPackages();
    SUCCEED();
}

TEST_F(UcmmProviderTest, TransferVehiclePackageReturns)
{
    auto f = provider->TransferVehiclePackage(1024U);
    SUCCEED();
}

TEST_F(UcmmProviderTest, TransferStartReturns)
{
    SwNameType name = "TestPkg";
    auto f = provider->TransferStart(name);
    SUCCEED();
}

TEST_F(UcmmProviderTest, TransferDataReturns)
{
    TransferIdType tid{};
    ByteVectorType data{1, 2, 3};
    auto f = provider->TransferData(tid, data, 1U);
    SUCCEED();
}

TEST_F(UcmmProviderTest, TransferExitReturns)
{
    TransferIdType tid{};
    auto f = provider->TransferExit(tid);
    SUCCEED();
}

TEST_F(UcmmProviderTest, DeleteTransferReturns)
{
    TransferIdType tid{};
    auto f = provider->DeleteTransfer(tid);
    SUCCEED();
}

TEST_F(UcmmProviderTest, CancelReturns)
{
    TransferIdType tid{};
    auto f = provider->Cancel(tid);
    SUCCEED();
}

TEST_F(UcmmProviderTest, GetCampaignHistoryReturns)
{
    auto f = provider->GetCampaignHistory(0U, 100U);
    SUCCEED();
}

TEST_F(UcmmProviderTest, AllowCampaignReturns)
{
    auto f = provider->AllowCampaign();
    SUCCEED();
}

TEST_F(UcmmProviderTest, CancelCampaignReturns)
{
    auto f = provider->CancelCampaign(true);
    SUCCEED();
}

TEST_F(UcmmProviderTest, GetUpgradeResultReturns)
{
    auto f = provider->GetUpgradeResult();
    SUCCEED();
}

TEST_F(UcmmProviderTest, ActivateReturns)
{
    auto f = provider->Activate();
    SUCCEED();
}

TEST_F(UcmmProviderTest, FinishReturns)
{
    auto f = provider->Finish();
    SUCCEED();
}

TEST_F(UcmmProviderTest, RevertReturns)
{
    auto f = provider->Revert();
    SUCCEED();
}

TEST_F(UcmmProviderTest, RollbackReturns)
{
    auto f = provider->Rollback();
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferStartViaEvent)
{
    provider->start();
    VpmTransferStartRes res;
    res.setSeqId(1U);
    event->recvQueue.push(std::make_unique<VpmTransferStartRes>(res));
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferVehiclePackageViaEvent)
{
    provider->start();
    VpmTransferVehiclePackageRes res;
    res.setSeqId(2U);
    event->recvQueue.push(std::make_unique<VpmTransferVehiclePackageRes>(res));
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Response handler callback tests — valid (non-error) path
// ---------------------------------------------------------------------------

TEST_F(UcmmProviderTest, ResTransferStartValid)
{
    auto f = provider->TransferStart("TestPkg");
    auto seqId = lastSeqId();
    VpmTransferStartRes res;
    res.setSeqId(seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferStart, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferVehiclePackageValid)
{
    auto f = provider->TransferVehiclePackage(1024U);
    auto seqId = lastSeqId();
    VpmTransferVehiclePackageRes res;
    res.setSeqId(seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferVehiclePackage, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferDataValid)
{
    TransferIdType tid{};
    ByteVectorType data{1, 2, 3};
    auto f = provider->TransferData(tid, data, 1U);
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmTransferData, seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferData, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferExitValid)
{
    TransferIdType tid{};
    auto f = provider->TransferExit(tid);
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmTransferExit, seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferExit, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResGetCampaignHistoryValid)
{
    auto f = provider->GetCampaignHistory(0U, 100U);
    auto seqId = lastSeqId();
    VpmGetCampaignHistoryRes res;
    res.setSeqId(seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmGetCampaignHistory, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResGetUpgradeResultValid)
{
    auto f = provider->GetUpgradeResult();
    auto seqId = lastSeqId();
    VpmGetUpgradeResultRes res;
    res.setSeqId(seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmGetUpgradeResult, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResActivateValid)
{
    auto f = provider->Activate();
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmActivate, seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmActivate, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResFinishValid)
{
    auto f = provider->Finish();
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmFinish, seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmFinish, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResRevertValid)
{
    auto f = provider->Revert();
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmRevert, seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmRevert, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResRollbackValid)
{
    auto f = provider->Rollback();
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmRollback, seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmRollback, res);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Response handler callback tests — error path
// ---------------------------------------------------------------------------

TEST_F(UcmmProviderTest, ResTransferStartError)
{
    auto f = provider->TransferStart("TestPkg");
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmTransferStart, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferStart, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferVehiclePackageError)
{
    auto f = provider->TransferVehiclePackage(1024U);
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmTransferVehiclePackage, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferVehiclePackage, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferDataError)
{
    TransferIdType tid{};
    ByteVectorType data{1, 2, 3};
    auto f = provider->TransferData(tid, data, 1U);
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmTransferData, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::TransferFailed);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferData, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferExitError)
{
    TransferIdType tid{};
    auto f = provider->TransferExit(tid);
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmTransferExit, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferExit, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResGetCampaignHistoryError)
{
    auto f = provider->GetCampaignHistory(0U, 100U);
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmGetCampaignHistory, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVpmGetCampaignHistory, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResGetUpgradeResultError)
{
    auto f = provider->GetUpgradeResult();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmGetUpgradeResult, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVpmGetUpgradeResult, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResActivateError)
{
    auto f = provider->Activate();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmActivate, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::ActivationFailed);
    provider->dispatch(swupdate::com::MsgId::kVpmActivate, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResFinishError)
{
    auto f = provider->Finish();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmFinish, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVpmFinish, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResRevertError)
{
    auto f = provider->Revert();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmRevert, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::RevertFailed);
    provider->dispatch(swupdate::com::MsgId::kVpmRevert, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResRollbackError)
{
    auto f = provider->Rollback();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmRollback, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::RollbackFailed);
    provider->dispatch(swupdate::com::MsgId::kVpmRollback, msg);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Field handler callback tests (dispatch-based, no promise)
// ---------------------------------------------------------------------------

TEST_F(UcmmProviderTest, ResSetTransferStateValid)
{
    VpmTransferStateReq req(TransferStateType::kTransferring);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferState, req);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResSetTransferStateIdle)
{
    VpmTransferStateReq req(TransferStateType::kIdle);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferState, req);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResSetTransferStateSyncing)
{
    VpmTransferStateReq req(TransferStateType::kSyncing);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferState, req);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResSetTransferStateUpdating)
{
    VpmTransferStateReq req(TransferStateType::kUpdating);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferState, req);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResSetTransferStateCancelling)
{
    VpmTransferStateReq req(TransferStateType::kCancelling);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferState, req);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResSetTransferStateBadCast)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmTransferState);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferState, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResSetRequestedPackageValid)
{
    SwNameVersionType pkg;
    pkg.Name = "TestPackage";
    pkg.Version = "1.0.0";
    VpmRequestedPackageReq req(pkg);
    provider->dispatch(swupdate::com::MsgId::kVpmRequestedPackage, req);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResSetRequestedPackageBadCast)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmRequestedPackage);
    provider->dispatch(swupdate::com::MsgId::kVpmRequestedPackage, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ReqSetSafetyStateValid)
{
    SafetyStatesVectorType states{"safe", "ready"};
    VsmSafetyStateReq req(states);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, req);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ReqSetSafetyStateBadCast)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVsmSafetyState);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ReqSetSafetyConditionsValid)
{
    SafetyConditionsVectorType conds{"cond1", "cond2"};
    VpmSafetyConditionsReq req(conds);
    provider->dispatch(swupdate::com::MsgId::kVpmSafetyConditions, req);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ReqSetSafetyConditionsBadCast)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmSafetyConditions);
    provider->dispatch(swupdate::com::MsgId::kVpmSafetyConditions, msg);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Dynamic cast failure paths for response handlers with typed Res messages
// ---------------------------------------------------------------------------

TEST_F(UcmmProviderTest, ResTransferStartBadCast)
{
    auto f = provider->TransferStart("TestPkg");
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmTransferStart, seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferStart, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferVehiclePackageBadCast)
{
    auto f = provider->TransferVehiclePackage(1024U);
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmTransferVehiclePackage, seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferVehiclePackage, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResGetUpgradeResultBadCast)
{
    auto f = provider->GetUpgradeResult();
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmGetUpgradeResult, seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmGetUpgradeResult, msg);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Destructor exception handling — exercise catch blocks
// ---------------------------------------------------------------------------

TEST_F(UcmmProviderTest, DestructorHandlesStdException)
{
    auto p = std::make_unique<UCMMProvider>(*paraRef, event,
        ara::com::InstanceIdentifier("1"),
        ara::com::MethodCallProcessingMode::kEvent);
    swupdate::log::g_logThrowMode() = 1;
    p.reset();
    swupdate::log::g_logThrowMode() = 0;
    SUCCEED();
}

TEST_F(UcmmProviderTest, DestructorHandlesUnknownException)
{
    auto p = std::make_unique<UCMMProvider>(*paraRef, event,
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

TEST_F(UcmmProviderTest, ResTransferStartNoPromise)
{
    VpmTransferStartRes res;
    res.setSeqId(999U);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferStart, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferStartErrorNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmTransferStart, 999U);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferStart, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferVehiclePackageNoPromise)
{
    VpmTransferVehiclePackageRes res;
    res.setSeqId(999U);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferVehiclePackage, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferVehiclePackageErrorNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmTransferVehiclePackage, 999U);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferVehiclePackage, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferDataNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmTransferData, 999U);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferData, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferExitNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmTransferExit, 999U);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferExit, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResGetCampaignHistoryNoPromise)
{
    VpmGetCampaignHistoryRes res;
    res.setSeqId(999U);
    provider->dispatch(swupdate::com::MsgId::kVpmGetCampaignHistory, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResGetCampaignHistoryErrorNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmGetCampaignHistory, 999U);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVpmGetCampaignHistory, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResGetCampaignHistorySuccess)
{
    auto f = provider->GetCampaignHistory(0U, 100U);
    auto seqId = lastSeqId();
    VpmGetCampaignHistoryRes res;
    res.setSeqId(seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmGetCampaignHistory, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResGetUpgradeResultNoPromise)
{
    VpmGetUpgradeResultRes res;
    res.setSeqId(999U);
    provider->dispatch(swupdate::com::MsgId::kVpmGetUpgradeResult, res);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResGetUpgradeResultErrorNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmGetUpgradeResult, 999U);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVpmGetUpgradeResult, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResActivateNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmActivate, 999U);
    provider->dispatch(swupdate::com::MsgId::kVpmActivate, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResFinishNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmFinish, 999U);
    provider->dispatch(swupdate::com::MsgId::kVpmFinish, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResRevertNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmRevert, 999U);
    provider->dispatch(swupdate::com::MsgId::kVpmRevert, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResRollbackNoPromise)
{
    swupdate::com::Message msg(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmRollback, 999U);
    provider->dispatch(swupdate::com::MsgId::kVpmRollback, msg);
    SUCCEED();
}

TEST_F(UcmmProviderTest, SetTransferStateDefault)
{
    auto state = static_cast<TransferStateType>(255U);
    VpmTransferStateReq req(state);
    provider->dispatch(swupdate::com::MsgId::kVpmTransferState, req);
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResGetCampaignHistoryWithNonEmptyHistory)
{
    auto f = provider->GetCampaignHistory(0U, 100U);
    auto seqId = lastSeqId();

    ara::ucm::vpkgmgr::CampaignHistoryType history;
    history.HistoryVector.HistoryVector.push_back({0U});
    history.HistoryVector.HistoryVector.push_back({42U});

    VpmGetCampaignHistoryRes res(history);
    res.setSeqId(seqId);
    provider->dispatch(swupdate::com::MsgId::kVpmGetCampaignHistory, res);
    SUCCEED();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
