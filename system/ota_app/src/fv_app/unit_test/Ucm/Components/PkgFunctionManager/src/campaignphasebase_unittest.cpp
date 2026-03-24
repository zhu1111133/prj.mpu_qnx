#include <memory>

#include "campaignphasebase.hpp"
#include "gtest/gtest.h"

namespace {

using bosch::bsw::ucm::CampaignPhaseBase;
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::PhaseId;
using bosch::bsw::ucm::PkgMgr;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::com::MessageInfo;
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::com::MsgType;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

class CampaignPhaseBaseProbe : public CampaignPhaseBase
{
public:
    CampaignPhaseBaseProbe(const ComponentParameterRef& paraRef,
                           PhaseId phaseId,
                           Event& event,
                           PkgMgr::Ptr& pkgMgr)
        : CampaignPhaseBase(paraRef, phaseId, event, pkgMgr)
    {
    }

    using CampaignPhaseBase::Error;

    PhaseId proc(Message&) override
    {
        return getPhaseId();
    }
};

class CampaignPhaseBaseTest : public ::testing::Test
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

TEST_F(CampaignPhaseBaseTest, GetPhaseIdReturnsCtorPhase)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kCheck, event, pkgMgr);

    Message msg;
    EXPECT_EQ(probe.proc(msg), PhaseId::kCheck);
}

TEST_F(CampaignPhaseBaseTest, ErrorOnRequestSendsResponseAndReturnsError)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kCheck, event, pkgMgr);
    Message req(MessageInfo(MsgType::kPrcReq, MsgId::kPmActivate),
                bosch::bsw::swupdate::com::ErrorCode::Ok,
                EventId::EventFunctionManager,
                7U);

    const auto phase = probe.Error(req);

    EXPECT_EQ(phase, PhaseId::kError);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents[0].seqId, 7U);
    EXPECT_EQ(event.sentEvents[0].eventId, EventId::EventFunctionManager);
}

}  // namespace
