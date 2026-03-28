#include "gtest/gtest.h"

#include "campaignphasebase.hpp"
#include "message_ucm.hpp"
#include "message_vda.hpp"
#include "message_vpm.hpp"
#include "message_vsm.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class TestCampaignPhaseBase final : public CampaignPhaseBase
{
public:
    TestCampaignPhaseBase(ComponentParameterRef& paraRef, Event& event, StepMgr& stepMgr, SubMgr& subMgr)
        : CampaignPhaseBase(paraRef, PhaseId::kActivating, event, stepMgr, subMgr)
    {
    }

    PhaseId proc(Message&) override
    {
        return getPhaseId();
    }

    PhaseId callError(const Message& msg) const
    {
        return Error(msg);
    }
};

TEST(CampaignPhaseBaseTest, ErrorOnRequestSendsResponseAndReturnsError)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    Message req(swupdate::com::MsgId::kVpmActivate, 7U);

    const auto phaseId = base.callError(req);

    EXPECT_EQ(phaseId, PhaseId::kError);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().seqId, 7U);
    EXPECT_EQ(event.sentEvents.back().eventId, swupdate::com::EventId::EventFunctionManager);
    ASSERT_NE(event.sentEvents.back().message, nullptr);
    EXPECT_EQ(event.sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kVpmActivate);
}

TEST(CampaignPhaseBaseTest, ErrorOnResponseDoesNotSendEvent)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    Message res(swupdate::com::MessageInfo(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmActivate),
                swupdate::com::ErrorCode::Ok,
                swupdate::com::EventId::EventVdaProvider,
                9U);

    const auto phaseId = base.callError(res);

    EXPECT_EQ(phaseId, PhaseId::kError);
    EXPECT_TRUE(event.sentEvents.empty());
}

TEST(CampaignPhaseBaseTest, ApprovalRequiredReqSendsToVdaProvider)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    base.approvalRequiredReq(true);

    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, swupdate::com::EventId::EventVdaProvider);
    ASSERT_NE(event.sentEvents.back().message, nullptr);
    EXPECT_EQ(event.sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kVdaApprovalRequired);
}

TEST(CampaignPhaseBaseTest, SafetyConditionsReqSendsToThreeProviders)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    ARATypes::SafetyConditionsVectorType conds{"condA", "condB"};

    base.safetyConditionsReq(std::move(conds));

    ASSERT_EQ(event.sentEvents.size(), 3U);
    EXPECT_EQ(event.sentEvents[0].eventId, swupdate::com::EventId::EventUcmmProvider);
    EXPECT_EQ(event.sentEvents[1].eventId, swupdate::com::EventId::EventVdaProvider);
    EXPECT_EQ(event.sentEvents[2].eventId, swupdate::com::EventId::EventUcmmProvider);
}

TEST(CampaignPhaseBaseTest, VpmGetUpgradeResultForwardsToRequesterMgr)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    Message req(swupdate::com::MsgId::kVpmGetUpgradeResult, 21U);

    const auto phaseId = base.vpmGetUpgradeResult(req);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, swupdate::com::EventId::EventUcmRequester1);
}

TEST(CampaignPhaseBaseTest, PmGetUpgradeResultResSendsToUcmmProvider)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    UcmGetUpgradeResultRes res(ARATypes::UpgradeResultsType{1U, 2U});
    res.setSeqId(31U);

    const auto phaseId = base.pmGetUpgradeResult(res);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, swupdate::com::EventId::EventUcmmProvider);
    ASSERT_NE(event.sentEvents.back().message, nullptr);
    EXPECT_EQ(event.sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kVpmGetUpgradeResult);
}

TEST(CampaignPhaseBaseTest, VpmGetCampaignHistoryReqForwardsToRequesterMgr)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    VpmGetCampaignHistoryReq req(100U, 200U);
    req.setSeqId(41U);

    const auto phaseId = base.vpmGetCampaignHistory(req);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, swupdate::com::EventId::EventUcmRequester1);
    ASSERT_NE(event.sentEvents.back().message, nullptr);
    EXPECT_EQ(event.sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kPmGetHistory);
}

TEST(CampaignPhaseBaseTest, PmGetCampaignHistoryResSendsToUcmmProvider)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    UcmGetHistoryRes res(ARATypes::CampaignHistoryType{111U, 222U});
    res.setSeqId(51U);

    const auto phaseId = base.pmGetCampaignHistory(res);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, swupdate::com::EventId::EventUcmmProvider);
    ASSERT_NE(event.sentEvents.back().message, nullptr);
    EXPECT_EQ(event.sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kVpmGetCampaignHistory);
}

TEST(CampaignPhaseBaseTest, VdaGetSwProcessProgressResponds)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    Message req(swupdate::com::MsgId::kVdaGetSwProcessProgress, 61U);

    const auto phaseId = base.vdaGetSwProcessProgress(req);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, swupdate::com::EventId::EventVdaProvider);
}

TEST(CampaignPhaseBaseTest, PmGetUpgradeResultNullCastStaysInPhase)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    Message msg(swupdate::com::MsgId::kPmGetUpgradeResult, 71U);

    const auto phaseId = base.pmGetUpgradeResult(msg);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    EXPECT_TRUE(event.sentEvents.empty());
}

TEST(CampaignPhaseBaseTest, PmGetCampaignHistoryNullCastStaysInPhase)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    Message msg(swupdate::com::MsgId::kPmGetHistory, 81U);

    const auto phaseId = base.pmGetCampaignHistory(msg);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    EXPECT_TRUE(event.sentEvents.empty());
}

TEST(CampaignPhaseBaseTest, VpmGetCampaignHistoryNullCastStaysInPhase)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    Message msg(swupdate::com::MsgId::kVpmGetCampaignHistory, 91U);

    const auto phaseId = base.vpmGetCampaignHistory(msg);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    EXPECT_TRUE(event.sentEvents.empty());
}

TEST(CampaignPhaseBaseTest, PmGetUpgradeResultWithErrorStaysInPhase)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    Message msg(swupdate::com::MessageInfo(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmGetUpgradeResult),
                swupdate::com::ErrorCode::OperationNotPermitted);
    msg.setSeqId(72U);

    const auto phaseId = base.pmGetUpgradeResult(msg);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
}

TEST(CampaignPhaseBaseTest, PmGetCampaignHistoryWithErrorStaysInPhase)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    TestCampaignPhaseBase base(paraRef, event, stepMgr, subMgr);
    Message msg(swupdate::com::MessageInfo(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmGetHistory),
                swupdate::com::ErrorCode::OperationNotPermitted);
    msg.setSeqId(82U);

    const auto phaseId = base.pmGetCampaignHistory(msg);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
