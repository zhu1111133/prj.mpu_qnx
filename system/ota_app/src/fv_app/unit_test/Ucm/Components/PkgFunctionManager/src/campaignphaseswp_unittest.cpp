#include <memory>

#include "campaignphaseswp.hpp"
#include "message_ucm.hpp"
#include "gtest/gtest.h"

namespace {

using bosch::bsw::ucm::CampaignPhaseSwp;
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::PhaseId;
using bosch::bsw::ucm::PkgMgr;
using bosch::bsw::ucm::UcmTransferExitReq;
using bosch::bsw::ucm::UcmTransferStartReq;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

class CampaignPhaseSwpTest : public ::testing::Test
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

TEST_F(CampaignPhaseSwpTest, UnknownMessageFallsBackToError)
{
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    Message req(MsgId::kPmActivate, 5U);

    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kError);
    ASSERT_GE(event.sentEvents.size(), 2U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventFunctionManager);
}

TEST_F(CampaignPhaseSwpTest, TransferStartRespondsAndStaysInSwp)
{
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq req;

    const auto before = event.sentEvents.size();
    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kSwp);
    ASSERT_GE(event.sentEvents.size(), before + 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventUcmProvider);
    EXPECT_EQ(event.sentEvents.back().message->getMsgId(), MsgId::kPmTransferStart);
}

TEST_F(CampaignPhaseSwpTest, TransferExitMovesToUpdating)
{
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq startReq;
    UcmTransferExitReq exitReq;

    (void)phase.proc(startReq);
    const auto nextPhase = phase.proc(exitReq);

    EXPECT_EQ(nextPhase, PhaseId::kUpdating);
    ASSERT_FALSE(event.sentEvents.empty());
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventUcmProvider);
    EXPECT_EQ(event.sentEvents.back().message->getMsgId(), MsgId::kPmTransferExit);
}

}  // namespace
