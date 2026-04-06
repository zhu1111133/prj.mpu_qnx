#include "gtest/gtest.h"

#include "campaignphaseactivate.hpp"
#include "message_vda.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

Bool g_vpkgOpenResult = true;

TEST(CampaignPhaseActivateTest, ProgressRequestReturnsActivatingAndRespondsToVda)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    CampaignPhaseActivate phase(paraRef, event, pkgMgr, stepMgr, subMgr);
    VdaGetSwProcessProgressReq req;

    const auto before = event.sentEvents.size();
    const auto phaseId = phase.proc(req);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    ASSERT_EQ(event.sentEvents.size(), before + 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, swupdate::com::EventId::EventVdaProvider);
}

TEST(CampaignPhaseActivateTest, ActivateFailureKeepsActivatingPhaseAndReturnsErrorResponse)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    swupdate::com::Event event;
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);

    CampaignPhaseActivate phase(paraRef, event, pkgMgr, stepMgr, subMgr);

    g_vpkgOpenResult = false;
    swupdate::com::Message req(swupdate::com::MsgId::kVpmActivate, 33U);
    const auto phaseId = phase.proc(req);
    g_vpkgOpenResult = true;

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    ASSERT_FALSE(event.sentEvents.empty());
    EXPECT_EQ(event.sentEvents.back().eventId, swupdate::com::EventId::EventUcmmProvider);
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
