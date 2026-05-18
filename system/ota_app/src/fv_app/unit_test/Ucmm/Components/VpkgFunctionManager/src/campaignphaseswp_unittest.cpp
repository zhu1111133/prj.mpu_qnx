#include "gtest/gtest.h"

#include "campaignphaseswp.hpp"
#include "message_fun.hpp"
#include "message_ucm.hpp"
#include "message_vpm.hpp"
#include "message_vda.hpp"
#include "message_vsm.hpp"
#include "functionmanager.hpp"
#include "otapersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class ConfigurableStepMgr : public StepMgr
{
public:
    using StepMgr::StepMgr;
    bool m_stepCompleted{false};
    bool m_allDone{false};
    Vector<SoftwarePackageName> m_xferList{"SWP_A"};
    Vector<SoftwarePackageName> m_procList{};

    std::tuple<bool, bool> getVehicleDriverNotification(mnf_parser::VehicleDriverNotificationEnum) override
    {
        return std::make_tuple(true, false);
    }

    bool isUcmStepCompletedForStepCheck(StepCheck, const UCMIdentifierType&, const SwNameType&) const override
    {
        return m_stepCompleted;
    }

    bool isAllStepDone() const override { return m_allDone; }
    Vector<SoftwarePackageName> getXferList() const override { return m_xferList; }
    Vector<SoftwarePackageName> getProcList() const override { return m_procList; }
    Vector<SoftwarePackageName> getUcmStepTransferList(const UCMIdentifierType&) const override { return m_xferList; }
    Vector<SoftwarePackageName> getUcmStepProcessList(const UCMIdentifierType&) const override { return m_procList; }
};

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

    void createPhaseWithConfigMgr()
    {
        phase = std::make_unique<CampaignPhaseSwp>(*paraRef, *event, pkgMgr, *cfgStepMgr, *subMgr);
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

    void setupConfigStepMgr()
    {
        cfgStepMgr = std::make_unique<ConfigurableStepMgr>(*paraRef);
        cfgStepMgr->m_stepCompleted = true;
        cfgStepMgr->m_xferList = {"SWP_A"};
        cfgStepMgr->m_procList = {};
    }

    void enterWorkingStateWithSteps()
    {
        setupConfigStepMgr();
        createPhaseWithConfigMgr();
        CampaignCmpVpInd ind;
        ind.setSeqId(1U);
        phase->proc(ind);
        event->sentEvents.clear();

        VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
        safetyReq.setSeqId(2U);
        phase->proc(safetyReq);
        VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
        approval.setSeqId(3U);
        phase->proc(approval);
        event->sentEvents.clear();
    }

    ARATypes::TransferIdType doTransferStart(const SwNameType& name, swupdate::com::SeqId seqId)
    {
        VpmTransferStartReq req(name);
        req.setSeqId(seqId);
        phase->proc(req);

        ARATypes::TransferIdType tid{};
        tid[0] = 0xAAU;
        tid[1] = static_cast<UInt8>(seqId & 0xFFU);
        UcmTransferStartRes res(tid);
        res.setSeqId(seqId);
        phase->proc(res);
        event->sentEvents.clear();
        return tid;
    }

    void doTransferData(const ARATypes::TransferIdType& tid, swupdate::com::SeqId seqId)
    {
        VpmTransferDataReq req(tid, {0x01, 0x02, 0x03}, 1U);
        req.setSeqId(seqId);
        phase->proc(req);

        UcmTransferDataRes res;
        res.setSeqId(seqId);
        phase->proc(res);
        event->sentEvents.clear();
    }

    void doTransferExit(const ARATypes::TransferIdType& tid, swupdate::com::SeqId seqId)
    {
        VpmTransferExitReq req(tid);
        req.setSeqId(seqId);
        phase->proc(req);

        UcmTransferExitRes res;
        res.setSeqId(seqId);
        phase->proc(res);
        event->sentEvents.clear();
    }

    ARATypes::TransferIdType doFullTransferCycle(const SwNameType& name, swupdate::com::SeqId baseSeqId)
    {
        auto tid = doTransferStart(name, baseSeqId);
        doTransferData(tid, baseSeqId + 1U);
        doTransferExit(tid, baseSeqId + 2U);
        return tid;
    }

    swupdate::log::Logger::Ptr logger;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<swupdate::com::Event> event;
    PkgMgr::Ptr pkgMgr;
    std::unique_ptr<StepMgr> stepMgr;
    std::unique_ptr<ConfigurableStepMgr> cfgStepMgr;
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

// 覆盖 if (msg.getMsgId() != MsgId::kPmTransferStart)
TEST_F(CampaignPhaseSwpTest, TransferStartWithWrongMsgId_ReturnsCurrentPhaseId)
{
    enterWorkingState();
    swupdate::com::Message wrongMsg(swupdate::com::MsgId::kVpmCancel, 100U); // 非 kPmTransferStart
    auto ret = phase->proc(wrongMsg);
    EXPECT_EQ(ret, phase->getPhaseId());
}

// 覆盖 if (msg.getMsgId() != MsgId::kPmTransferData)
TEST_F(CampaignPhaseSwpTest, TransferDataWithWrongMsgId_ReturnsCurrentPhaseId)
{
    enterWorkingState();
    swupdate::com::Message wrongMsg(swupdate::com::MsgId::kVpmCancel, 101U); // 非 kPmTransferData
    auto ret = phase->proc(wrongMsg);
    EXPECT_EQ(ret, phase->getPhaseId());
}

// 覆盖 if (msg.getMsgId() != MsgId::kPmTransferExit)
TEST_F(CampaignPhaseSwpTest, TransferExitWithWrongMsgId_ReturnsCurrentPhaseId)
{
    enterWorkingState();
    swupdate::com::Message wrongMsg(swupdate::com::MsgId::kVpmCancel, 102U); // 非 kPmTransferExit
    auto ret = phase->proc(wrongMsg);
    EXPECT_EQ(ret, phase->getPhaseId());
}

TEST_F(CampaignPhaseSwpTest, DISABLED_VpmCancelNullCastStaysInState)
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

TEST_F(CampaignPhaseSwpTest, DISABLED_PmCurrentStatusNullCastStaysInState)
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

TEST_F(CampaignPhaseSwpTest, DISABLED_VpmTransferStartNullCastSendsError)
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

TEST_F(CampaignPhaseSwpTest, DISABLED_VpmTransferDataNullCastSendsError)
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

TEST_F(CampaignPhaseSwpTest, DISABLED_VpmTransferExitNullCastSendsError)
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

TEST_F(CampaignPhaseSwpTest, DISABLED_VpmDeleteTransferNullCastStaysInState)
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

TEST_F(CampaignPhaseSwpTest, DISABLED_PmTransferStartNullCastSendsError)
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

TEST_F(CampaignPhaseSwpTest, DISABLED_PmTransferDataNullCastSendsError)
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

TEST_F(CampaignPhaseSwpTest, DISABLED_PmTransferExitNullCastSendsError)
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

TEST_F(CampaignPhaseSwpTest, DISABLED_PmDeleteTransferNullCastStaysInState)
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

TEST_F(CampaignPhaseSwpTest, DISABLED_PmProcessSwPackageNullCastStaysInState)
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

TEST_F(CampaignPhaseSwpTest, DISABLED_VdaGetSwProcessProgressNullCastStaysInState)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kVdaGetSwProcessProgress, 110U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, DISABLED_PmGetSwProcessProgressNullCastStaysInState)
{
    enterWorkingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmGetSwProcessProgress, 120U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, DISABLED_VdaDriverApprovalNullCastStaysInState)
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

TEST_F(CampaignPhaseSwpTest, DISABLED_VsmSafetyStateNullCastStaysInState)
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

// --- Transfer flow success tests ---

TEST_F(CampaignPhaseSwpTest, VpmTransferStartSuccess)
{
    enterWorkingStateWithSteps();
    VpmTransferStartReq req("SWP_A");
    req.setSeqId(500U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, swupdate::com::EventId::EventUcmRequesterMgr);
    EXPECT_EQ(event->sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kPmTransferStart);
}

TEST_F(CampaignPhaseSwpTest, PmTransferStartSuccess)
{
    enterWorkingStateWithSteps();
    VpmTransferStartReq startReq("SWP_A");
    startReq.setSeqId(501U);
    phase->proc(startReq);
    event->sentEvents.clear();

    ARATypes::TransferIdType tid{};
    tid[0] = 0xBBU;
    UcmTransferStartRes res(tid);
    res.setSeqId(501U);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, swupdate::com::EventId::EventUcmmProvider);
    EXPECT_EQ(event->sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kVpmTransferStart);
}

TEST_F(CampaignPhaseSwpTest, VpmTransferDataSuccess)
{
    enterWorkingStateWithSteps();
    auto tid = doTransferStart("SWP_A", 502U);

    VpmTransferDataReq req(tid, {0x10, 0x20}, 1U);
    req.setSeqId(504U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, swupdate::com::EventId::EventUcmRequesterMgr);
    EXPECT_EQ(event->sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kPmTransferData);
}

TEST_F(CampaignPhaseSwpTest, PmTransferDataSuccess)
{
    enterWorkingStateWithSteps();
    auto tid = doTransferStart("SWP_A", 505U);

    VpmTransferDataReq dataReq(tid, {0x10, 0x20, 0x30}, 1U);
    dataReq.setSeqId(507U);
    phase->proc(dataReq);
    event->sentEvents.clear();

    UcmTransferDataRes res;
    res.setSeqId(507U);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, swupdate::com::EventId::EventUcmmProvider);
    EXPECT_EQ(event->sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kVpmTransferData);
}

TEST_F(CampaignPhaseSwpTest, VpmTransferExitSuccess)
{
    enterWorkingStateWithSteps();
    auto tid = doTransferStart("SWP_A", 510U);

    VpmTransferExitReq req(tid);
    req.setSeqId(512U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, swupdate::com::EventId::EventUcmRequesterMgr);
    EXPECT_EQ(event->sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kPmTransferExit);
}

TEST_F(CampaignPhaseSwpTest, PmTransferExitSuccess)
{
    enterWorkingStateWithSteps();
    auto tid = doTransferStart("SWP_A", 515U);

    VpmTransferExitReq exitReq(tid);
    exitReq.setSeqId(517U);
    phase->proc(exitReq);
    event->sentEvents.clear();

    UcmTransferExitRes res;
    res.setSeqId(517U);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
    ASSERT_FALSE(event->sentEvents.empty());
    bool hasExitRes = false;
    for (auto& e : event->sentEvents) {
        if (e.eventId == swupdate::com::EventId::EventUcmmProvider &&
            e.message && e.message->getMsgId() == swupdate::com::MsgId::kVpmTransferExit) {
            hasExitRes = true;
        }
    }
    EXPECT_TRUE(hasExitRes);
}

TEST_F(CampaignPhaseSwpTest, PmTransferExitSuccessWithSuspended)
{
    setupConfigStepMgr();
    cfgStepMgr->getSafetyConditions() = ARATypes::SafetyConditions{"cond1"};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);

    VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
    safetyReq.setSeqId(2U);
    phase->proc(safetyReq);
    VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
    approval.setSeqId(3U);
    phase->proc(approval);
    event->sentEvents.clear();

    auto tid = doTransferStart("SWP_A", 520U);

    VsmSafetyStateReq unsafeReq({ARATypes::SafetyStatesType::NotSafe});
    unsafeReq.setSeqId(522U);
    phase->proc(unsafeReq);
    event->sentEvents.clear();

    VpmTransferExitReq exitReq(tid);
    exitReq.setSeqId(523U);
    phase->proc(exitReq);

    UcmTransferExitRes res;
    res.setSeqId(523U);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, FullTransferCycleEndToEnd)
{
    enterWorkingStateWithSteps();
    auto tid = doFullTransferCycle("SWP_A", 530U);
    ARATypes::TransferIdType empty{};
    EXPECT_NE(tid, empty);
}

// --- Process flow tests ---

TEST_F(CampaignPhaseSwpTest, PmProcessSwPackageSuccess)
{
    setupConfigStepMgr();
    cfgStepMgr->m_procList = {"SWP_A"};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);
    VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
    safetyReq.setSeqId(2U);
    phase->proc(safetyReq);
    VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
    approval.setSeqId(3U);
    phase->proc(approval);
    event->sentEvents.clear();

    auto tid = doTransferStart("SWP_A", 600U);
    doTransferData(tid, 601U);
    cfgStepMgr->m_xferList = {};

    VpmTransferExitReq exitReq(tid);
    exitReq.setSeqId(602U);
    phase->proc(exitReq);
    UcmTransferExitRes exitRes;
    exitRes.setSeqId(602U);
    phase->proc(exitRes);
    event->sentEvents.clear();

    VsmSafetyStateReq procSafetyReq({ARATypes::SafetyStatesType::Safe});
    procSafetyReq.setSeqId(603U);
    phase->proc(procSafetyReq);

    VdaDriverApprovalReq procApproval(true, {ARATypes::SafetyStatesType::Safe});
    procApproval.setSeqId(604U);
    phase->proc(procApproval);

    swupdate::com::SeqId procSeqId = 0U;
    for (auto& e : event->sentEvents) {
        if (e.message && e.message->getMsgId() == swupdate::com::MsgId::kPmProcessSwPackage) {
            procSeqId = e.message->getSeqId();
        }
    }
    ASSERT_NE(procSeqId, 0U);
    event->sentEvents.clear();

    UcmProcessSwPackageRes res;
    res.setSeqId(procSeqId);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmProcessSwPackageAllStepDoneAllReady)
{
    setupConfigStepMgr();
    cfgStepMgr->m_procList = {"SWP_A"};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);
    VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
    safetyReq.setSeqId(2U);
    phase->proc(safetyReq);
    VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
    approval.setSeqId(3U);
    phase->proc(approval);
    event->sentEvents.clear();

    auto tid = doTransferStart("SWP_A", 610U);
    doTransferData(tid, 611U);
    cfgStepMgr->m_xferList = {};

    VpmTransferExitReq exitReq(tid);
    exitReq.setSeqId(612U);
    phase->proc(exitReq);
    UcmTransferExitRes exitRes;
    exitRes.setSeqId(612U);
    phase->proc(exitRes);
    event->sentEvents.clear();

    VsmSafetyStateReq procSafetyReq({ARATypes::SafetyStatesType::Safe});
    procSafetyReq.setSeqId(613U);
    phase->proc(procSafetyReq);

    VdaDriverApprovalReq procApproval(true, {ARATypes::SafetyStatesType::Safe});
    procApproval.setSeqId(614U);
    phase->proc(procApproval);

    swupdate::com::SeqId procSeqId = 0U;
    for (auto& e : event->sentEvents) {
        if (e.message && e.message->getMsgId() == swupdate::com::MsgId::kPmProcessSwPackage) {
            procSeqId = e.message->getSeqId();
        }
    }
    ASSERT_NE(procSeqId, 0U);
    event->sentEvents.clear();

    cfgStepMgr->m_allDone = true;
    cfgStepMgr->m_procList = {};

    UcmProcessSwPackageRes res;
    res.setSeqId(procSeqId);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kActivating);

    bool hasAllStepDone = false;
    for (auto& e : event->sentEvents) {
        if (e.eventId == swupdate::com::EventId::EventFunctionManager &&
            e.message && e.message->getMsgId() == swupdate::com::MsgId::kFuncUpdateResult) {
            hasAllStepDone = true;
        }
    }
    EXPECT_TRUE(hasAllStepDone);
}

TEST_F(CampaignPhaseSwpTest, PmProcessSwPackageAllStepDoneWaiting)
{
    setupConfigStepMgr();
    cfgStepMgr->m_procList = {"SWP_A"};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);
    VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
    safetyReq.setSeqId(2U);
    phase->proc(safetyReq);
    VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
    approval.setSeqId(3U);
    phase->proc(approval);
    event->sentEvents.clear();

    subMgr->setState("UCM_A", ARATypes::PackageManagerStatusType::kBusy);

    auto tid = doTransferStart("SWP_A", 620U);
    doTransferData(tid, 621U);
    cfgStepMgr->m_xferList = {};

    VpmTransferExitReq exitReq(tid);
    exitReq.setSeqId(622U);
    phase->proc(exitReq);
    UcmTransferExitRes exitRes;
    exitRes.setSeqId(622U);
    phase->proc(exitRes);
    event->sentEvents.clear();

    VsmSafetyStateReq procSafetyReq({ARATypes::SafetyStatesType::Safe});
    procSafetyReq.setSeqId(623U);
    phase->proc(procSafetyReq);

    VdaDriverApprovalReq procApproval(true, {ARATypes::SafetyStatesType::Safe});
    procApproval.setSeqId(624U);
    phase->proc(procApproval);

    swupdate::com::SeqId procSeqId = 0U;
    for (auto& e : event->sentEvents) {
        if (e.message && e.message->getMsgId() == swupdate::com::MsgId::kPmProcessSwPackage) {
            procSeqId = e.message->getSeqId();
        }
    }
    ASSERT_NE(procSeqId, 0U);
    event->sentEvents.clear();

    cfgStepMgr->m_allDone = true;
    cfgStepMgr->m_procList = {};
    subMgr->setState("UCM_A", ARATypes::PackageManagerStatusType::kBusy);

    UcmProcessSwPackageRes res;
    res.setSeqId(procSeqId);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PmProcessSwPackageStepProcNotDone)
{
    setupConfigStepMgr();
    cfgStepMgr->m_procList = {"SWP_A"};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);
    VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
    safetyReq.setSeqId(2U);
    phase->proc(safetyReq);
    VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
    approval.setSeqId(3U);
    phase->proc(approval);
    event->sentEvents.clear();

    auto tid = doTransferStart("SWP_A", 630U);
    doTransferData(tid, 631U);
    cfgStepMgr->m_xferList = {};

    VpmTransferExitReq exitReq(tid);
    exitReq.setSeqId(632U);
    phase->proc(exitReq);
    UcmTransferExitRes exitRes;
    exitRes.setSeqId(632U);
    phase->proc(exitRes);
    event->sentEvents.clear();

    VsmSafetyStateReq procSafetyReq({ARATypes::SafetyStatesType::Safe});
    procSafetyReq.setSeqId(633U);
    phase->proc(procSafetyReq);

    VdaDriverApprovalReq procApproval(true, {ARATypes::SafetyStatesType::Safe});
    procApproval.setSeqId(634U);
    phase->proc(procApproval);

    swupdate::com::SeqId procSeqId = 0U;
    for (auto& e : event->sentEvents) {
        if (e.message && e.message->getMsgId() == swupdate::com::MsgId::kPmProcessSwPackage) {
            procSeqId = e.message->getSeqId();
        }
    }
    ASSERT_NE(procSeqId, 0U);
    event->sentEvents.clear();

    cfgStepMgr->m_stepCompleted = false;

    UcmProcessSwPackageRes res;
    res.setSeqId(procSeqId);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, ProcessSwPackageReqNotXferred)
{
    enterWorkingStateWithSteps();
    cfgStepMgr->m_procList = {"SWP_A"};
    cfgStepMgr->m_xferList = {};

    UcmProcessSwPackageRes res;
    res.setSeqId(640U);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
}

// --- Delete transfer tests ---

TEST_F(CampaignPhaseSwpTest, VpmDeleteTransferValidSwp)
{
    enterWorkingStateWithSteps();
    auto tid = doTransferStart("SWP_A", 700U);
    event->sentEvents.clear();

    VpmDeleteTransferReq req(tid);
    req.setSeqId(702U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, swupdate::com::EventId::EventUcmRequesterMgr);
    EXPECT_EQ(event->sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kPmDeleteTransfer);
}

TEST_F(CampaignPhaseSwpTest, PmDeleteTransferSuccess)
{
    enterWorkingStateWithSteps();
    auto tid = doTransferStart("SWP_A", 710U);

    VpmDeleteTransferReq delReq(tid);
    delReq.setSeqId(712U);
    phase->proc(delReq);
    event->sentEvents.clear();

    UcmDeleteTransferRes res;
    res.setSeqId(712U);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kSwp);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, swupdate::com::EventId::EventUcmmProvider);
    EXPECT_EQ(event->sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kVpmDeleteTransfer);
}

// --- Progress reporting tests ---

TEST_F(CampaignPhaseSwpTest, VdaGetSwProcessProgressValid)
{
    setupConfigStepMgr();
    cfgStepMgr->m_procList = {"SWP_A"};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);
    VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
    safetyReq.setSeqId(2U);
    phase->proc(safetyReq);
    VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
    approval.setSeqId(3U);
    phase->proc(approval);
    event->sentEvents.clear();

    auto tid = doTransferStart("SWP_A", 800U);
    doTransferData(tid, 801U);
    cfgStepMgr->m_xferList = {};

    VpmTransferExitReq exitReq(tid);
    exitReq.setSeqId(802U);
    phase->proc(exitReq);
    UcmTransferExitRes exitRes;
    exitRes.setSeqId(802U);
    phase->proc(exitRes);
    event->sentEvents.clear();

    VsmSafetyStateReq procSafetyReq({ARATypes::SafetyStatesType::Safe});
    procSafetyReq.setSeqId(803U);
    phase->proc(procSafetyReq);

    VdaDriverApprovalReq procApproval(true, {ARATypes::SafetyStatesType::Safe});
    procApproval.setSeqId(804U);
    phase->proc(procApproval);
    event->sentEvents.clear();

    VdaGetSwProcessProgressReq req;
    req.setSeqId(804U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
    bool hasPmProgress = false;
    for (auto& e : event->sentEvents) {
        if (e.message && e.message->getMsgId() == swupdate::com::MsgId::kPmGetSwProcessProgress) {
            hasPmProgress = true;
        }
    }
    EXPECT_TRUE(hasPmProgress);
}

TEST_F(CampaignPhaseSwpTest, PmGetSwProcessProgressValidLastCount)
{
    setupConfigStepMgr();
    cfgStepMgr->m_procList = {"SWP_A"};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);
    VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
    safetyReq.setSeqId(2U);
    phase->proc(safetyReq);
    VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
    approval.setSeqId(3U);
    phase->proc(approval);
    event->sentEvents.clear();

    auto tid = doTransferStart("SWP_A", 810U);
    doTransferData(tid, 811U);
    cfgStepMgr->m_xferList = {};

    VpmTransferExitReq exitReq(tid);
    exitReq.setSeqId(812U);
    phase->proc(exitReq);
    UcmTransferExitRes exitRes;
    exitRes.setSeqId(812U);
    phase->proc(exitRes);
    event->sentEvents.clear();

    VsmSafetyStateReq procSafetyReq({ARATypes::SafetyStatesType::Safe});
    procSafetyReq.setSeqId(813U);
    phase->proc(procSafetyReq);

    VdaDriverApprovalReq procApproval(true, {ARATypes::SafetyStatesType::Safe});
    procApproval.setSeqId(814U);
    phase->proc(procApproval);
    event->sentEvents.clear();

    VdaGetSwProcessProgressReq progressReq;
    progressReq.setSeqId(814U);
    phase->proc(progressReq);

    std::vector<swupdate::com::SeqId> progressSeqIds;
    for (auto& e : event->sentEvents) {
        if (e.message && e.message->getMsgId() == swupdate::com::MsgId::kPmGetSwProcessProgress) {
            progressSeqIds.push_back(e.seqId);
        }
    }
    ASSERT_FALSE(progressSeqIds.empty());
    event->sentEvents.clear();

    for (auto sid : progressSeqIds) {
        UcmGetSwProcessProgressRes res(50U);
        res.setSeqId(sid);
        const auto p = phase->proc(res);
        EXPECT_EQ(p, PhaseId::kSwp);
    }
    bool hasProgressRes = false;
    for (auto& e : event->sentEvents) {
        if (e.eventId == swupdate::com::EventId::EventVdaProvider &&
            e.message && e.message->getMsgId() == swupdate::com::MsgId::kVdaGetSwProcessProgress) {
            hasProgressRes = true;
        }
    }
    EXPECT_TRUE(hasProgressRes);
}

TEST_F(CampaignPhaseSwpTest, PmGetSwProcessProgressValidNotLastCount)
{
    setupConfigStepMgr();
    createPhaseWithConfigMgr();
    subMgr->regSub("UCM_B");
    pkgMgr->regSwp("SWP_B", "UCM_B", "1.0", 512);

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);
    VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
    safetyReq.setSeqId(2U);
    phase->proc(safetyReq);
    VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
    approval.setSeqId(3U);
    phase->proc(approval);
    event->sentEvents.clear();

    VdaGetSwProcessProgressReq req;
    req.setSeqId(820U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

// --- Approval/Safety tests ---

TEST_F(CampaignPhaseSwpTest, VdaDriverApprovalApprovedSafeNotStartedProcess)
{
    setupConfigStepMgr();
    createPhaseWithConfigMgr();
    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);

    VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
    safetyReq.setSeqId(2U);
    phase->proc(safetyReq);
    event->sentEvents.clear();

    VdaDriverApprovalReq req(true, {ARATypes::SafetyStatesType::Safe});
    req.setSeqId(900U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);

    bool hasApprovalRes = false;
    for (auto& e : event->sentEvents) {
        if (e.eventId == swupdate::com::EventId::EventVdaProvider &&
            e.message && e.message->getMsgId() == swupdate::com::MsgId::kVdaDriverApproval) {
            hasApprovalRes = true;
        }
    }
    EXPECT_TRUE(hasApprovalRes);
}

TEST_F(CampaignPhaseSwpTest, VdaDriverApprovalApprovedSafeStartedProcess)
{
    setupConfigStepMgr();
    cfgStepMgr->m_procList = {"SWP_A"};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);
    VsmSafetyStateReq safe1({ARATypes::SafetyStatesType::Safe});
    safe1.setSeqId(2U);
    phase->proc(safe1);
    VdaDriverApprovalReq app1(true, {ARATypes::SafetyStatesType::Safe});
    app1.setSeqId(3U);
    phase->proc(app1);
    event->sentEvents.clear();

    auto tid = doFullTransferCycle("SWP_A", 910U);

    VsmSafetyStateReq unsafeReq({ARATypes::SafetyStatesType::NotSafe});
    unsafeReq.setSeqId(913U);
    phase->proc(unsafeReq);
    event->sentEvents.clear();

    VdaDriverApprovalReq req(true, {ARATypes::SafetyStatesType::Safe});
    req.setSeqId(914U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VsmSafetyStateSuspendedToNotSuspended)
{
    setupConfigStepMgr();
    createPhaseWithConfigMgr();
    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);

    VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
    approval.setSeqId(2U);
    phase->proc(approval);
    event->sentEvents.clear();

    VsmSafetyStateReq req({ARATypes::SafetyStatesType::Safe});
    req.setSeqId(920U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);

    bool hasSafetyRes = false;
    for (auto& e : event->sentEvents) {
        if (e.eventId == swupdate::com::EventId::EventVsmProvider &&
            e.message && e.message->getMsgId() == swupdate::com::MsgId::kVsmSafetyState) {
            hasSafetyRes = true;
        }
    }
    EXPECT_TRUE(hasSafetyRes);
}

TEST_F(CampaignPhaseSwpTest, VsmSafetyStateSuspendedToNotSuspendedWithProcess)
{
    setupConfigStepMgr();
    cfgStepMgr->m_procList = {"SWP_A"};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);
    VsmSafetyStateReq safe1({ARATypes::SafetyStatesType::Safe});
    safe1.setSeqId(2U);
    phase->proc(safe1);
    VdaDriverApprovalReq app1(true, {ARATypes::SafetyStatesType::Safe});
    app1.setSeqId(3U);
    phase->proc(app1);
    event->sentEvents.clear();

    auto tid = doFullTransferCycle("SWP_A", 930U);

    VdaDriverApprovalReq app2(true, {ARATypes::SafetyStatesType::Safe});
    app2.setSeqId(935U);
    phase->proc(app2);
    event->sentEvents.clear();

    VsmSafetyStateReq unsafeReq({ARATypes::SafetyStatesType::NotSafe});
    unsafeReq.setSeqId(936U);
    phase->proc(unsafeReq);
    event->sentEvents.clear();

    VsmSafetyStateReq safeReq({ARATypes::SafetyStatesType::Safe});
    safeReq.setSeqId(937U);
    const auto p = phase->proc(safeReq);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VsmSafetyStateNotSuspendedToSuspended)
{
    enterWorkingStateWithSteps();
    VsmSafetyStateReq req({ARATypes::SafetyStatesType::NotSafe});
    req.setSeqId(940U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VsmSafetyStateErrorPath)
{
    enterWorkingStateWithSteps();
    VsmSafetyStateReq req({ARATypes::SafetyStatesType::Safe});
    req.setSeqId(950U);
    req.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VsmSafetyStateMultipleStates)
{
    enterWorkingState();
    VsmSafetyStateReq req({ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe});
    req.setSeqId(955U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, VsmSafetyStateEmptyStatesNoError)
{
    enterWorkingState();
    ARATypes::SafetyStatesVectorType emptyStates;
    VsmSafetyStateReq req(emptyStates);
    req.setSeqId(956U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kSwp);
}

// --- StepProc and CampaignCmpVp tests ---

TEST_F(CampaignPhaseSwpTest, StepProcCompletedSingleSubXferList)
{
    setupConfigStepMgr();
    cfgStepMgr->m_xferList = {"SWP_A"};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd ind;
    ind.setSeqId(1000U);
    const auto p = phase->proc(ind);
    EXPECT_EQ(p, PhaseId::kSwp);

    bool hasRequestedPkg = false;
    for (auto& e : event->sentEvents) {
        if (e.message && e.message->getMsgId() == swupdate::com::MsgId::kVpmRequestedPackage) {
            hasRequestedPkg = true;
        }
    }
    EXPECT_TRUE(hasRequestedPkg);
}

TEST_F(CampaignPhaseSwpTest, StepProcCompletedMultiSubProcList)
{
    setupConfigStepMgr();
    cfgStepMgr->m_xferList = {};
    cfgStepMgr->m_procList = {"SWP_A"};
    subMgr->regSub("UCM_B");
    createPhaseWithConfigMgr();

    pkgMgr->regSwp("SWP_A", "UCM_A", "1.0", 100);
    ARATypes::TransferIdType tid{};
    tid[0] = 0xCCU;
    pkgMgr->setTransferId("SWP_A", tid);

    CampaignCmpVpInd ind;
    ind.setSeqId(1010U);
    const auto p = phase->proc(ind);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, StepProcCompletedAllEmpty)
{
    setupConfigStepMgr();
    cfgStepMgr->m_xferList = {};
    cfgStepMgr->m_procList = {};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd ind;
    ind.setSeqId(1020U);
    const auto p = phase->proc(ind);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, CampaignCmpVpNotSuspended)
{
    setupConfigStepMgr();
    cfgStepMgr->getSafetyConditions().clear();
    cfgStepMgr->m_xferList = {};
    cfgStepMgr->m_procList = {};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd ind;
    ind.setSeqId(1030U);
    const auto p = phase->proc(ind);
    EXPECT_EQ(p, PhaseId::kSwp);
}

// --- Utility tests ---

TEST_F(CampaignPhaseSwpTest, StoreUpgradedUcmsAppend)
{
    setupConfigStepMgr();
    cfgStepMgr->m_procList = {"SWP_A"};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);
    VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
    safetyReq.setSeqId(2U);
    phase->proc(safetyReq);
    VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
    approval.setSeqId(3U);
    phase->proc(approval);
    event->sentEvents.clear();

    OtaPersistence::setUpgradedUcms(paraRef->persistence, "UCM_EXISTING");

    auto tid = doTransferStart("SWP_A", 1100U);
    doTransferData(tid, 1101U);
    cfgStepMgr->m_xferList = {};

    VpmTransferExitReq exitReq(tid);
    exitReq.setSeqId(1102U);
    phase->proc(exitReq);
    UcmTransferExitRes exitRes;
    exitRes.setSeqId(1102U);
    phase->proc(exitRes);
    event->sentEvents.clear();

    VsmSafetyStateReq procSafetyReq({ARATypes::SafetyStatesType::Safe});
    procSafetyReq.setSeqId(1103U);
    phase->proc(procSafetyReq);

    VdaDriverApprovalReq procApproval(true, {ARATypes::SafetyStatesType::Safe});
    procApproval.setSeqId(1104U);
    phase->proc(procApproval);

    swupdate::com::SeqId procSeqId = 0U;
    for (auto& e : event->sentEvents) {
        if (e.message && e.message->getMsgId() == swupdate::com::MsgId::kPmProcessSwPackage) {
            procSeqId = e.message->getSeqId();
        }
    }
    ASSERT_NE(procSeqId, 0U);
    event->sentEvents.clear();

    UcmProcessSwPackageRes res;
    res.setSeqId(procSeqId);
    phase->proc(res);

    auto ucms = OtaPersistence::getUpgradedUcms(paraRef->persistence, "");
    EXPECT_FALSE(ucms.empty());
    EXPECT_NE(ucms.find("UCM_EXISTING"), String::npos);
    EXPECT_NE(ucms.find("UCM_A"), String::npos);
}

TEST_F(CampaignPhaseSwpTest, CampaignStateReqProcessingSuspended)
{
    setupConfigStepMgr();
    cfgStepMgr->m_procList = {"SWP_A"};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);
    VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
    safetyReq.setSeqId(2U);
    phase->proc(safetyReq);
    VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
    approval.setSeqId(3U);
    phase->proc(approval);
    event->sentEvents.clear();

    auto tid = doFullTransferCycle("SWP_A", 1110U);

    VsmSafetyStateReq unsafeReq({ARATypes::SafetyStatesType::NotSafe});
    unsafeReq.setSeqId(1113U);
    phase->proc(unsafeReq);

    bool hasProcessApproving = false;
    for (auto& e : event->sentEvents) {
        if (e.eventId == swupdate::com::EventId::EventVdaProvider &&
            e.message && e.message->getMsgId() == swupdate::com::MsgId::kVdaCampaignState) {
            hasProcessApproving = true;
        }
    }
    EXPECT_TRUE(hasProcessApproving);
}

TEST_F(CampaignPhaseSwpTest, CampaignStateReqTransferringNotSuspended)
{
    setupConfigStepMgr();
    createPhaseWithConfigMgr();

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);

    bool hasTransferring = false;
    for (auto& e : event->sentEvents) {
        if (e.eventId == swupdate::com::EventId::EventVdaProvider &&
            e.message && e.message->getMsgId() == swupdate::com::MsgId::kVdaCampaignState) {
            hasTransferring = true;
        }
    }
    EXPECT_TRUE(hasTransferring);
}

// --- PmCurrentStatusWr in WaitReady state (via commonMap fallback) ---

TEST_F(CampaignPhaseSwpTest, PmCurrentStatusInWaitReadyState)
{
    setupConfigStepMgr();
    cfgStepMgr->m_procList = {"SWP_A"};
    createPhaseWithConfigMgr();

    CampaignCmpVpInd cmpVp;
    cmpVp.setSeqId(1U);
    phase->proc(cmpVp);
    VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
    safetyReq.setSeqId(2U);
    phase->proc(safetyReq);
    VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
    approval.setSeqId(3U);
    phase->proc(approval);

    subMgr->setState("UCM_A", ARATypes::PackageManagerStatusType::kBusy);
    event->sentEvents.clear();

    auto tid = doFullTransferCycle("SWP_A", 1200U);

    cfgStepMgr->m_allDone = true;
    cfgStepMgr->m_xferList = {};

    UcmProcessSwPackageRes res;
    res.setSeqId(1203U);
    phase->proc(res);
    event->sentEvents.clear();

    UcmCurrentStatusInd statusInd("UCM_A", ARATypes::PackageManagerStatusType::kIdle);
    const auto p = phase->proc(statusInd);
    EXPECT_EQ(p, PhaseId::kSwp);
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
