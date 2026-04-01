#include <memory>

#include "campaignphasereverting.hpp"
#include "message_fun.hpp"
#include "message_ucm.hpp"
#include "gtest/gtest.h"

namespace {

using bosch::bsw::ucm::CampaignPhaseReverting;
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::PhaseId;
using bosch::bsw::ucm::PkgMgr;
using bosch::bsw::ucm::UcmGetUpgradeResultReq;
using bosch::bsw::ucm::UcmRollbackReq;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

class CampaignPhaseRevertingTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persistence);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
    }

    Event event;
    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    PkgMgr::Ptr pkgMgr;
};

TEST_F(CampaignPhaseRevertingTest, UnknownMessageFallsBackToError)
{
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    Message req(MsgId::kPmActivate, 9U);

    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kError);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventFunctionManager);
}

TEST_F(CampaignPhaseRevertingTest, GetUpgradeResultRespondsFromUcmProvider)
{
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmGetUpgradeResultReq req;

    const auto before = event.sentEvents.size();
    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kReverting);
    ASSERT_EQ(event.sentEvents.size(), before + 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventUcmProvider);
}

TEST_F(CampaignPhaseRevertingTest, RollbackTriggersProviderAndStaysReverting)
{
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmRollbackReq req;

    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kReverting);
    ASSERT_GE(event.sentEvents.size(), 2U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventDriveUpdaterProvider);
}

}  // namespace
