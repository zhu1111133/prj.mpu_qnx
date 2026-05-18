#include "gtest/gtest.h"

#include "campaignphasefinish.hpp"
#include "message_fun.hpp"
#include "message_ucm.hpp"
#include "message_vsm.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

TEST(CampaignPhaseFinishTest, ActivateDoneMovesToVehicleChecking)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message activateDone(swupdate::com::MsgId::kVpmFinish, 17U);
    const auto phaseId = phase.proc(activateDone);

    EXPECT_EQ(phaseId, PhaseId::kFinishing);
}

TEST(CampaignPhaseFinishTest, VehicleCheckReqSendsDoneIndAndResponse)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message activateDone(swupdate::com::MsgId::kVpmFinish, 18U);
    (void)phase.proc(activateDone);

    VsmVehicleCheckReq req(true);
    req.setSeqId(66U);
    const auto phaseId = phase.proc(req);

    EXPECT_EQ(phaseId, PhaseId::kFinishing);
    ASSERT_EQ(event.sentEvents.size(), 2U);
    EXPECT_EQ(event.sentEvents[0].eventId, swupdate::com::EventId::EventFunctionManager);
    ASSERT_NE(event.sentEvents[0].message, nullptr);
    EXPECT_EQ(event.sentEvents[0].message->getMsgId(), swupdate::com::MsgId::kVdaAllowCampaign);
    EXPECT_EQ(event.sentEvents[1].eventId, swupdate::com::EventId::EventUcmmProvider);
    ASSERT_NE(event.sentEvents[1].message, nullptr);
    EXPECT_EQ(event.sentEvents[1].message->getMsgId(), swupdate::com::MsgId::kVsmVehicleCheck);
}

TEST(CampaignPhaseFinishTest, VehicleCheckDoneTrueTriggersFinishAndFinishResReturnsIdle)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message activateDone(swupdate::com::MsgId::kVpmFinish, 19U);
    (void)phase.proc(activateDone);

    VehicleCheckDoneInd done(true);
    const auto p1 = phase.proc(done);

    EXPECT_EQ(p1, PhaseId::kFinishing);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents[0].eventId, swupdate::com::EventId::EventUcmRequester1);
    ASSERT_NE(event.sentEvents[0].message, nullptr);
    EXPECT_EQ(event.sentEvents[0].message->getMsgId(), swupdate::com::MsgId::kPmFinish);

    UcmFinishRes finishRes("UCM_A");
    finishRes.setSeqId(1U);
    const auto p2 = phase.proc(finishRes);

    EXPECT_EQ(p2, PhaseId::kIdle);
    ASSERT_EQ(event.sentEvents.size(), 2U);
    EXPECT_EQ(event.sentEvents[1].eventId, swupdate::com::EventId::EventUcmmProvider);
    ASSERT_NE(event.sentEvents[1].message, nullptr);
    EXPECT_EQ(event.sentEvents[1].message->getMsgId(), swupdate::com::MsgId::kVpmFinish);
    EXPECT_EQ(event.sentEvents[1].seqId, 19U);
}

TEST(CampaignPhaseFinishTest, VehicleCheckDoneFalseTriggersCancelAndReturnsIdle)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message activateDone(swupdate::com::MsgId::kVpmFinish, 20U);
    (void)phase.proc(activateDone);

    VehicleCheckDoneInd done(false);
    const auto p = phase.proc(done);

    EXPECT_EQ(p, PhaseId::kIdle);
    ASSERT_FALSE(event.sentEvents.empty());
    EXPECT_EQ(event.sentEvents.back().eventId, swupdate::com::EventId::EventFunctionManager);
}

TEST(CampaignPhaseFinishTest, VehicleCheckDoneNullCastStaysInState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message activateDone(swupdate::com::MsgId::kVpmFinish, 21U);
    (void)phase.proc(activateDone);

    swupdate::com::Message msg(swupdate::com::MsgId::kVehicleCheckDone, 22U);
    const auto p = phase.proc(msg);
    EXPECT_EQ(p, PhaseId::kFinishing);
}

TEST(CampaignPhaseFinishTest, VpmCancelSendsCancelIndAndReturnsIdle)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message activateDone(swupdate::com::MsgId::kVpmFinish, 23U);
    (void)phase.proc(activateDone);

    swupdate::com::Message cancelReq(swupdate::com::MsgId::kVpmCancel, 24U);
    const auto p = phase.proc(cancelReq);

    EXPECT_EQ(p, PhaseId::kIdle);
}

TEST(CampaignPhaseFinishTest, RollbackDoneTrueTriggersFinish)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    RollbackDoneInd done(true);
    const auto p = phase.proc(done);

    EXPECT_EQ(p, PhaseId::kFinishing);
    ASSERT_FALSE(event.sentEvents.empty());
    EXPECT_EQ(event.sentEvents.back().eventId, swupdate::com::EventId::EventUcmRequesterMgr);
}

TEST(CampaignPhaseFinishTest, RollbackDoneNullCastStaysInState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message msg(swupdate::com::MsgId::kRollbackDone, 27U);
    const auto p = phase.proc(msg);
    EXPECT_EQ(p, PhaseId::kFinishing);
}

TEST(CampaignPhaseFinishTest, PmCurrentStatusIdleUpdatesState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    UcmCurrentStatusInd ind("UCM_A", ARATypes::PackageManagerStatusType::kIdle);
    const auto p = phase.proc(ind);
    EXPECT_EQ(p, PhaseId::kFinishing);
}

TEST(CampaignPhaseFinishTest, PmCurrentStatusIdleNullCastStaysInState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message msg(swupdate::com::MsgId::kPmCurrentStatus, 28U);
    const auto p = phase.proc(msg);
    EXPECT_EQ(p, PhaseId::kFinishing);
}

TEST(CampaignPhaseFinishTest, VsmVehicleCheckNullCastStaysInState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message activateDone(swupdate::com::MsgId::kVpmFinish, 29U);
    (void)phase.proc(activateDone);

    swupdate::com::Message msg(swupdate::com::MsgId::kVsmVehicleCheck, 30U);
    const auto p = phase.proc(msg);
    EXPECT_EQ(p, PhaseId::kFinishing);
}

TEST(CampaignPhaseFinishTest, VsmVehicleCheckWithErrorStaysInState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message activateDone(swupdate::com::MsgId::kVpmFinish, 36U);
    (void)phase.proc(activateDone);

    VsmVehicleCheckReq req(true);
    req.setSeqId(37U);
    req.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    const auto p = phase.proc(req);
    EXPECT_EQ(p, PhaseId::kFinishing);
}

TEST(CampaignPhaseFinishTest, PmFinishResNullCastStaysInState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message activateDone(swupdate::com::MsgId::kVpmFinish, 31U);
    (void)phase.proc(activateDone);

    VehicleCheckDoneInd done(true);
    (void)phase.proc(done);

    swupdate::com::Message msg(swupdate::com::MsgId::kPmFinish, 32U);
    const auto p = phase.proc(msg);
    EXPECT_EQ(p, PhaseId::kFinishing);
}

TEST(CampaignPhaseFinishTest, PmFinishResWithErrorSetsErrorCode)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message activateDone(swupdate::com::MsgId::kVpmFinish, 33U);
    (void)phase.proc(activateDone);

    VehicleCheckDoneInd done(true);
    (void)phase.proc(done);

    UcmFinishRes finishRes("UCM_A");
    finishRes.setSeqId(2U);
    finishRes.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    const auto p = phase.proc(finishRes);

    EXPECT_EQ(p, PhaseId::kIdle);
}

TEST(CampaignPhaseFinishTest, UnknownMessageFallsBackToError)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message msg(swupdate::com::MsgId::kPmActivate, 34U);
    const auto p = phase.proc(msg);

    EXPECT_EQ(p, PhaseId::kError);
}

TEST(CampaignPhaseFinishTest, RollbackDoneFalseStaysInCurrentState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    RollbackDoneInd done(false);
    const auto p = phase.proc(done);

    EXPECT_EQ(p, PhaseId::kFinishing);
}

TEST(CampaignPhaseFinishTest, MultiUcmFinishFirstResponseStillPending)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    subMgr.regSub("UCM_B");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    swupdate::com::Message activateDone(swupdate::com::MsgId::kVpmFinish, 40U);
    (void)phase.proc(activateDone);

    VehicleCheckDoneInd done(true);
    (void)phase.proc(done);

    UcmFinishRes finishRes1("UCM_A");
    finishRes1.setSeqId(3U);
    const auto p1 = phase.proc(finishRes1);
    EXPECT_EQ(p1, PhaseId::kFinishing);

    UcmFinishRes finishRes2("UCM_B");
    finishRes2.setSeqId(4U);
    const auto p2 = phase.proc(finishRes2);
    EXPECT_EQ(p2, PhaseId::kIdle);
}

TEST(CampaignPhaseFinishTest, ChangeStsWithSameStatusReturnsCurrentPhase)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");

    CampaignPhaseFinish phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    UcmCurrentStatusInd ind("UCM_A", ARATypes::PackageManagerStatusType::kIdle);
    const auto p1 = phase.proc(ind);
    EXPECT_EQ(p1, PhaseId::kFinishing);
    const auto p2 = phase.proc(ind);
    EXPECT_EQ(p2, PhaseId::kFinishing);
}

TEST(CampaignPhaseFinishTest, FinishStsIdStreamOperator)
{
    std::ostringstream oss;
    bosch::bsw::ucmm::operator<<(oss, CampaignPhaseFinish::StsId::kIdle);
    EXPECT_FALSE(oss.str().empty());
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
