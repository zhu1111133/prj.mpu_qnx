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

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
