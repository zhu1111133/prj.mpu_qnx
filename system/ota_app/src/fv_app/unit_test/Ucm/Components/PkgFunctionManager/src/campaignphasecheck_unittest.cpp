#include <memory>

#include "campaignphasecheck.hpp"
#include "message_ucm.hpp"
#include "gtest/gtest.h"

namespace {

using bosch::bsw::ucm::CampaignPhaseCheck;
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::PhaseId;
using bosch::bsw::ucm::PkgMgr;
using bosch::bsw::ucm::UcmActivateReq;
using bosch::bsw::ucm::UcmRevertProcessedSwPackagesReq;
using bosch::bsw::ucm::UcmRollbackReq;
using bosch::bsw::ucm::UcmTransferStartReq;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

class CampaignPhaseCheckTest : public ::testing::Test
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

TEST_F(CampaignPhaseCheckTest, TransferStartIsForwardedAndMovesToSwp)
{
    CampaignPhaseCheck phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq req;

    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kSwp);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventFunctionManager);
    EXPECT_EQ(event.sentEvents.back().message->getMsgId(), MsgId::kPmTransferStart);
}

TEST_F(CampaignPhaseCheckTest, ActivateIsForwardedAndMovesToActivating)
{
    CampaignPhaseCheck phase(*paraRef, event, pkgMgr);
    UcmActivateReq req;

    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kActivating);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventFunctionManager);
    EXPECT_EQ(event.sentEvents.back().message->getMsgId(), MsgId::kPmActivate);
}

TEST_F(CampaignPhaseCheckTest, RevertIsForwardedAndMovesToReverting)
{
    CampaignPhaseCheck phase(*paraRef, event, pkgMgr);
    UcmRevertProcessedSwPackagesReq req;

    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kReverting);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventFunctionManager);
    EXPECT_EQ(event.sentEvents.back().message->getMsgId(), MsgId::kPmRevertProcessedSwPackages);
}

TEST_F(CampaignPhaseCheckTest, RollbackIsForwardedAndMovesToReverting)
{
    CampaignPhaseCheck phase(*paraRef, event, pkgMgr);
    UcmRollbackReq req;

    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kReverting);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventFunctionManager);
    EXPECT_EQ(event.sentEvents.back().message->getMsgId(), MsgId::kPmRollback);
}

TEST_F(CampaignPhaseCheckTest, UnknownMessageFallsBackToError)
{
    CampaignPhaseCheck phase(*paraRef, event, pkgMgr);
    Message req(MsgId::kPmFinish, 3U);

    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kError);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventFunctionManager);
}

TEST_F(CampaignPhaseCheckTest, ErrorOnNonRequestDoesNotSendResponse)
{
    CampaignPhaseCheck phase(*paraRef, event, pkgMgr);

    using bosch::bsw::swupdate::com::MessageInfo;
    using bosch::bsw::swupdate::com::MsgType;
    Message req(MessageInfo(MsgType::kPrcRes, MsgId::kPmFinish),
                bosch::bsw::swupdate::com::ErrorCode::Ok,
                EventId::EventFunctionManager,
                8U);

    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kError);
}

TEST_F(CampaignPhaseCheckTest, ActivateMovesToActivating)
{
    CampaignPhaseCheck phase(*paraRef, event, pkgMgr);
    UcmActivateReq req;

    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kActivating);
}

}  // namespace
