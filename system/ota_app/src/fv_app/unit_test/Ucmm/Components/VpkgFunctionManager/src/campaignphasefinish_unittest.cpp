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

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
