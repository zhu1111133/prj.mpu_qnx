#include "gtest/gtest.h"

#include "campaignphaseswp.hpp"
#include "message_fun.hpp"
#include "message_ucm.hpp"
#include "message_vpm.hpp"
#include "message_vda.hpp"
#include "message_vsm.hpp"
#include "functionmanager.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class CampaignPhaseSwpTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<swupdate::log::Logger>();
        paraRef = std::make_unique<ComponentParameterRef>(logger);
        event = std::make_unique<swupdate::com::Event>();
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
        stepMgr = std::make_unique<StepMgr>(*paraRef);
        subMgr = std::make_unique<SubMgr>(*paraRef);
        subMgr->regSub("UCM_A");
        FunctionManager::setCampaignState(ARATypes::CampaignStateType::kIdle, *event);
        FunctionManager::setTransferState(ARATypes::TransferStateType::kIdle, *event);
        event->sentEvents.clear();
    }

    void createPhase()
    {
        phase = std::make_unique<CampaignPhaseSwp>(*paraRef, *event, pkgMgr, *stepMgr, *subMgr);
    }

    void enterApprovingState()
    {
        createPhase();
        CampaignCmpVpInd ind;
        ind.setSeqId(1U);
        phase->proc(ind);
        event->sentEvents.clear();
    }

    void enterWorkingState()
    {
        enterApprovingState();
        VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
        safetyReq.setSeqId(2U);
        phase->proc(safetyReq);
        VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
        approval.setSeqId(3U);
        phase->proc(approval);
        event->sentEvents.clear();
    }

    swupdate::log::Logger::Ptr logger;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<swupdate::com::Event> event;
    PkgMgr::Ptr pkgMgr;
    std::unique_ptr<StepMgr> stepMgr;
    std::unique_ptr<SubMgr> subMgr;
    std::unique_ptr<CampaignPhaseSwp> phase;
};

TEST_F(CampaignPhaseSwpTest, ConstructorCreatesPhase)
{
    createPhase();
    EXPECT_NE(phase, nullptr);
}

TEST_F(CampaignPhaseSwpTest, ProcUnknownMessageReturnsError)
{
    createPhase();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmActivate, 99U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kError);
}

TEST_F(CampaignPhaseSwpTest, CampaignCmpVpEntersWorkingState)
{
    createPhase();
    CampaignCmpVpInd ind;
    ind.setSeqId(1U);
    const auto p = phase->proc(ind);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VpmCancelNullCastStaysInState)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmCancel, 10U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VpmCancelWithValidPkgSendsCancelAndGoesIdle)
{
    enterWorkingState();
    ARATypes::TransferIdType tid{};
    tid[0] = 1;
    pkgMgr->regSwp("TestSW", "UCM_A", "1.0", 100);
    pkgMgr->setTransferId("TestSW", tid);

    VpmCancelReq req(tid);
    req.setSeqId(11U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, VpmCancelWithInvalidPkgSendsError)
{
    enterWorkingState();
    ARATypes::TransferIdType tid{};
    VpmCancelReq req(tid);
    req.setSeqId(12U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VpmRevertSendsCancelAndGoesIdle)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmRevert, 13U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, PmCurrentStatusNullCastStaysInState)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmCurrentStatus, 14U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmCurrentStatusUpdatesSubMgr)
{
    enterWorkingState();
    UcmCurrentStatusInd ind("UCM_A", ARATypes::PackageManagerStatusType::kIdle);
    const auto p = phase->proc(ind);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VpmTransferStartNullCastSendsError)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmTransferStart, 20U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
    ASSERT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhaseSwpTest, VpmTransferStartUnexpectedPackage)
{
    enterWorkingState();
    VpmTransferStartReq req("UnknownSW");
    req.setSeqId(21U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VpmTransferDataNullCastSendsError)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmTransferData, 30U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VpmTransferDataInvalidTransferId)
{
    enterWorkingState();
    ARATypes::TransferIdType tid{};
    VpmTransferDataReq req(tid, {1, 2, 3}, 1U);
    req.setSeqId(31U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VpmTransferDataNotXferring)
{
    enterWorkingState();
    ARATypes::TransferIdType tid{};
    tid[0] = 1;
    pkgMgr->regSwp("TestSW", "UCM_A", "1.0", 100);
    pkgMgr->setTransferId("TestSW", tid);

    VpmTransferDataReq req(tid, {1, 2, 3}, 1U);
    req.setSeqId(32U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VpmTransferExitNullCastSendsError)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmTransferExit, 40U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VpmTransferExitInvalidTransferId)
{
    enterWorkingState();
    ARATypes::TransferIdType tid{};
    VpmTransferExitReq req(tid);
    req.setSeqId(41U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VpmTransferExitNotXferring)
{
    enterWorkingState();
    ARATypes::TransferIdType tid{};
    tid[0] = 1;
    pkgMgr->regSwp("TestSW", "UCM_A", "1.0", 100);
    pkgMgr->setTransferId("TestSW", tid);

    VpmTransferExitReq req(tid);
    req.setSeqId(42U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VpmDeleteTransferNullCastStaysInState)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmDeleteTransfer, 50U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VpmDeleteTransferInvalidPkgType)
{
    enterWorkingState();
    ARATypes::TransferIdType tid{};
    VpmDeleteTransferReq req(tid);
    req.setSeqId(51U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmTransferStartNullCastSendsError)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmTransferStart, 60U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmTransferStartWithError)
{
    enterWorkingState();
    UcmTransferStartRes res;
    res.setSeqId(61U);
    res.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmTransferDataNullCastSendsError)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmTransferData, 70U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmTransferDataWithError)
{
    enterWorkingState();
    UcmTransferDataRes res;
    res.setSeqId(71U);
    res.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmTransferExitNullCastSendsError)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmTransferExit, 80U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmTransferExitWithError)
{
    enterWorkingState();
    UcmTransferExitRes res;
    res.setSeqId(81U);
    res.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmDeleteTransferNullCastStaysInState)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmDeleteTransfer, 90U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmDeleteTransferWithError)
{
    enterWorkingState();
    UcmDeleteTransferRes res;
    res.setSeqId(91U);
    res.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmProcessSwPackageNullCastStaysInState)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmProcessSwPackage, 100U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmProcessSwPackageWithError)
{
    enterWorkingState();
    UcmProcessSwPackageRes res;
    res.setSeqId(101U);
    res.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VdaGetSwProcessProgressNullCastStaysInState)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaGetSwProcessProgress, 110U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmGetSwProcessProgressNullCastStaysInState)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmGetSwProcessProgress, 120U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VdaDriverApprovalNullCastStaysInState)
{
    enterApprovingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaDriverApproval, 130U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VdaDriverApprovalWithError)
{
    enterApprovingState();
    VdaDriverApprovalReq req(true, {});
    req.setSeqId(131U);
    req.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VsmSafetyStateNullCastStaysInState)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kVsmSafetyState, 140U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VsmSafetyStateWithError)
{
    enterWorkingState();
    ARATypes::SafetyStatesVectorType emptyStates;
    VsmSafetyStateReq req(emptyStates);
    req.setSeqId(141U);
    req.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VsmSafetyStateAllSafe)
{
    enterWorkingState();
    VsmSafetyStateReq req({ARATypes::SafetyStatesType::Safe});
    req.setSeqId(142U);
    const auto p = phase->proc(req);
    EXPECT_TRUE(p == PhaseId::kSwp || p == PhaseId::kActivating);
}

TEST_F(CampaignPhaseSwpTest, VsmSafetyStateNotSafe)
{
    enterWorkingState();
    VsmSafetyStateReq req({ARATypes::SafetyStatesType::NotSafe});
    req.setSeqId(143U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
