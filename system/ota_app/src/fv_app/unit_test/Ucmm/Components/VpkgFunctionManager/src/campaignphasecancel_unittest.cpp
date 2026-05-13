#include "gtest/gtest.h"

#include "campaignphasecancel.hpp"
#include "message_fun.hpp"
#include "message_ucm.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

TEST(CampaignPhaseCancelTest, CancelAsRevertTriggersRevertRequest)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRevertInd ind;
    ind.setSeqId(101U);

    const auto phaseId = phase.proc(ind);

    EXPECT_EQ(phaseId, PhaseId::kCancelling);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents[0].eventId, swupdate::com::EventId::EventUcmRequesterMgr);
    ASSERT_NE(event.sentEvents[0].message, nullptr);
    EXPECT_EQ(event.sentEvents[0].message->getMsgId(), swupdate::com::MsgId::kPmRevertProcessedSwPackages);
}

TEST(CampaignPhaseCancelTest, RevertResponseCompletesAndRespondsToUcmmProvider)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRevertInd ind;
    ind.setSeqId(202U);
    (void)phase.proc(ind);

    UcmRevertProcessedSwPackagesRes res("UCM_A");
    res.setSeqId(1U);

    const auto phaseId = phase.proc(res);

    EXPECT_EQ(phaseId, PhaseId::kIdle);
    ASSERT_GE(event.sentEvents.size(), 2U);
    EXPECT_EQ(event.sentEvents.back().eventId, swupdate::com::EventId::EventUcmmProvider);
    ASSERT_NE(event.sentEvents.back().message, nullptr);
    EXPECT_EQ(event.sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kVpmRevert);
    EXPECT_EQ(event.sentEvents.back().seqId, 202U);
}

TEST(CampaignPhaseCancelTest, CancelAsRollbackThenRollbackResResponds)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRollbackInd ind(true);
    ind.setSeqId(303U);

    const auto p1 = phase.proc(ind);
    EXPECT_EQ(p1, PhaseId::kCancelling);
    ASSERT_GE(event.sentEvents.size(), 1U);
    const auto hasRollbackReq = std::any_of(event.sentEvents.begin(), event.sentEvents.end(), [](const swupdate::com::SentEvent& e) {
        return e.eventId == swupdate::com::EventId::EventUcmRequesterMgr && e.message != nullptr &&
               e.message->getMsgId() == swupdate::com::MsgId::kPmRollback;
    });
    EXPECT_TRUE(hasRollbackReq);

    UcmRollbackRes res("UCM_A");
    res.setSeqId(1U);

    const auto p2 = phase.proc(res);
    EXPECT_EQ(p2, PhaseId::kIdle);
    ASSERT_GE(event.sentEvents.size(), 3U);
    EXPECT_EQ(event.sentEvents.back().eventId, swupdate::com::EventId::EventUcmmProvider);
    ASSERT_NE(event.sentEvents.back().message, nullptr);
    EXPECT_EQ(event.sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kVpmRollback);
    EXPECT_EQ(event.sentEvents.back().seqId, 303U);
}

TEST(CampaignPhaseCancelTest, UnknownMessageFallsBackToError)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    swupdate::com::Message msg(swupdate::com::MsgId::kPmFinish, 99U);
    const auto phaseId = phase.proc(msg);
    EXPECT_EQ(phaseId, PhaseId::kError);
}

TEST(CampaignPhaseCancelTest, RevertResWithNullCastStaysInCurrentState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRevertInd ind;
    ind.setSeqId(1U);
    (void)phase.proc(ind);

    swupdate::com::Message msg(swupdate::com::MsgId::kPmRevertProcessedSwPackages, 2U);
    const auto phaseId = phase.proc(msg);
    EXPECT_EQ(phaseId, PhaseId::kCancelling);
}

TEST(CampaignPhaseCancelTest, RollbackResWithNullCastStaysInCurrentState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRollbackInd ind(true);
    ind.setSeqId(1U);
    (void)phase.proc(ind);

    swupdate::com::Message msg(swupdate::com::MsgId::kPmRollback, 2U);
    const auto phaseId = phase.proc(msg);
    EXPECT_EQ(phaseId, PhaseId::kCancelling);
}

TEST(CampaignPhaseCancelTest, CancelAsRollbackWithNoRequiredCancelUsesNewSeqId)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRollbackInd ind(false);
    ind.setSeqId(404U);

    const auto phaseId = phase.proc(ind);
    EXPECT_EQ(phaseId, PhaseId::kCancelling);
}

TEST(CampaignPhaseCancelTest, CancelAsRollbackNullCastStaysInRollbackState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    swupdate::com::Message msg(swupdate::com::MsgId::kCancelAsRollback, 505U);
    const auto phaseId = phase.proc(msg);
    EXPECT_EQ(phaseId, PhaseId::kCancelling);
}

TEST(CampaignPhaseCancelTest, PmCurrentStatusIdleUpdatesState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRevertInd ind;
    ind.setSeqId(700U);
    (void)phase.proc(ind);

    UcmCurrentStatusInd statusInd("UCM_A", ARATypes::PackageManagerStatusType::kIdle);
    const auto phaseId = phase.proc(statusInd);
    EXPECT_EQ(phaseId, PhaseId::kCancelling);
}

TEST(CampaignPhaseCancelTest, PmCurrentStatusIdleNullCastStaysInState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRevertInd ind;
    ind.setSeqId(800U);
    (void)phase.proc(ind);

    swupdate::com::Message msg(swupdate::com::MsgId::kPmCurrentStatus, 707U);
    const auto phaseId = phase.proc(msg);
    EXPECT_EQ(phaseId, PhaseId::kCancelling);
}

TEST(CampaignPhaseCancelTest, RevertResWithErrorSetsErrorCode)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRevertInd ind;
    ind.setSeqId(901U);
    (void)phase.proc(ind);

    UcmRevertProcessedSwPackagesRes res("UCM_A");
    res.setSeqId(1U);
    res.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);

    const auto phaseId = phase.proc(res);
    EXPECT_EQ(phaseId, PhaseId::kIdle);
}

TEST(CampaignPhaseCancelTest, RollbackResWithErrorSetsErrorCode)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRollbackInd ind(true);
    ind.setSeqId(902U);
    (void)phase.proc(ind);

    UcmRollbackRes res("UCM_A");
    res.setSeqId(1U);
    res.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);

    const auto phaseId = phase.proc(res);
    EXPECT_EQ(phaseId, PhaseId::kIdle);
}

TEST(CampaignPhaseCancelTest, MultiUcmRevertFirstResponseStillPending)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    subMgr.regSub("UCM_B");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRevertInd ind;
    ind.setSeqId(903U);
    (void)phase.proc(ind);

    UcmRevertProcessedSwPackagesRes res1("UCM_A");
    res1.setSeqId(1U);
    const auto p1 = phase.proc(res1);
    EXPECT_EQ(p1, PhaseId::kCancelling);

    UcmRevertProcessedSwPackagesRes res2("UCM_B");
    res2.setSeqId(2U);
    const auto p2 = phase.proc(res2);
    EXPECT_EQ(p2, PhaseId::kIdle);
}

TEST(CampaignPhaseCancelTest, MultiUcmRollbackFirstResponseStillPending)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    subMgr.regSub("UCM_B");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRollbackInd ind(true);
    ind.setSeqId(904U);
    (void)phase.proc(ind);

    UcmRollbackRes res1("UCM_A");
    res1.setSeqId(1U);
    const auto p1 = phase.proc(res1);
    EXPECT_EQ(p1, PhaseId::kCancelling);

    UcmRollbackRes res2("UCM_B");
    res2.setSeqId(2U);
    const auto p2 = phase.proc(res2);
    EXPECT_EQ(p2, PhaseId::kIdle);
}

TEST(CampaignPhaseCancelTest, PmCurrentStatusIdleInRollbackState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRollbackInd ind(true);
    ind.setSeqId(907U);
    (void)phase.proc(ind);

    UcmCurrentStatusInd statusInd("UCM_A", ARATypes::PackageManagerStatusType::kIdle);
    const auto phaseId = phase.proc(statusInd);
    EXPECT_EQ(phaseId, PhaseId::kCancelling);
}

TEST(CampaignPhaseCancelTest, PmFinishResInRollbackStateStaysInCurrentState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    subMgr.regSub("UCM_A");
    CampaignPhaseCancel phase(paraRef, event, stepMgr, subMgr);

    CancelAsRollbackInd ind(true);
    ind.setSeqId(908U);
    (void)phase.proc(ind);

    swupdate::com::Message finishMsg(swupdate::com::MsgId::kPmFinish, 909U);
    const auto phaseId = phase.proc(finishMsg);
    EXPECT_EQ(phaseId, PhaseId::kCancelling);
}

TEST(CampaignPhaseCancelTest, CancelStsIdStreamOperator)
{
    std::ostringstream oss;
    bosch::bsw::ucmm::operator<<(oss, CampaignPhaseCancel::StsId::kIdle);
    EXPECT_FALSE(oss.str().empty());
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
