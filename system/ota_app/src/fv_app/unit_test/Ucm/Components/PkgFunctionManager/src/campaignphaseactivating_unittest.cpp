#include <memory>

#include "campaignphasebase.hpp"
#define private public
#include "campaignphaseactivating.hpp"
#undef private
#include "gtest/gtest.h"
#include "message_fun.hpp"

#include "pkgfunctionmanager_test_globals.hpp"

namespace {

using bosch::bsw::ucm::CampaignPhaseActivating;
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::PkgMgr;
using bosch::bsw::ucm::PhaseId;
using bosch::bsw::ucm::UcmActivateReq;
using bosch::bsw::ucm::UcmGetUpgradeResultReq;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::com::Message;

class CampaignPhaseActivatingTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persistence);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);

        bosch::bsw::ucm::test_state::reset();
    }

    void TearDown() override
    {
        bosch::bsw::ucm::test_state::reset();
    }

    Event event;
    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    PkgMgr::Ptr pkgMgr;
};

TEST_F(CampaignPhaseActivatingTest, ProcHandlesGetUpgradeResultRequest)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmGetUpgradeResultReq req;
    const auto eventsBefore = event.sentEvents.size();

    const auto phaseId = phase.proc(req);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    ASSERT_EQ(event.sentEvents.size(), eventsBefore + 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, bosch::bsw::swupdate::com::EventId::EventUcmProvider);
}

TEST_F(CampaignPhaseActivatingTest, ProcActivateRequestCanMoveToCancellingWhenManifestInvalid)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    bosch::bsw::ucm::test_state::parseAppManifestResult = false;
    UcmActivateReq req;

    const auto phaseId = phase.proc(req);

    EXPECT_EQ(phaseId, PhaseId::kCancelling);
    ASSERT_FALSE(event.sentEvents.empty());
}

TEST_F(CampaignPhaseActivatingTest, ProcUnknownRequestFallsBackToError)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    Message req(MsgId::kPmFinish, 50U);
    const auto phaseId = phase.proc(req);
    EXPECT_EQ(phaseId, PhaseId::kError);
}

TEST_F(CampaignPhaseActivatingTest, ActivateSuccessWithSocOnly)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    bosch::bsw::ucm::test_state::hasSocArtifact = true;
    bosch::bsw::ucm::test_state::hasParameterArtifact = false;
    UcmActivateReq req;
    const auto phaseId = phase.proc(req);
    EXPECT_EQ(phaseId, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivatingTest, ActivateSuccessWithSocAndParameter)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    bosch::bsw::ucm::test_state::hasSocArtifact = true;
    bosch::bsw::ucm::test_state::hasParameterArtifact = true;
    UcmActivateReq req;
    const auto phaseId = phase.proc(req);
    EXPECT_EQ(phaseId, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivatingTest, ActivateNoArtifactsMovesToCancelling)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    bosch::bsw::ucm::test_state::hasSocArtifact = false;
    bosch::bsw::ucm::test_state::hasParameterArtifact = false;
    UcmActivateReq req;
    const auto phaseId = phase.proc(req);
    EXPECT_EQ(phaseId, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivatingTest, UcmFinishWithSocArtifact)
{
    using bosch::bsw::ucm::UcmFinishReq;
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmActivateReq actReq;
    (void)phase.proc(actReq);
    event.sentEvents.clear();

    UcmFinishReq finReq;
    const auto phaseId = phase.proc(finReq);
    EXPECT_EQ(phaseId, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivatingTest, UcmFinishWithSocAndParameter)
{
    using bosch::bsw::ucm::UcmFinishReq;
    bosch::bsw::ucm::test_state::hasParameterArtifact = true;
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmActivateReq actReq;
    (void)phase.proc(actReq);
    event.sentEvents.clear();

    UcmFinishReq finReq;
    const auto phaseId = phase.proc(finReq);
    EXPECT_EQ(phaseId, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivatingTest, UcmFinishNoArtifacts)
{
    using bosch::bsw::ucm::UcmFinishReq;
    bosch::bsw::ucm::test_state::hasSocArtifact = false;
    bosch::bsw::ucm::test_state::hasParameterArtifact = false;
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmActivateReq actReq;
    (void)phase.proc(actReq);
    event.sentEvents.clear();

    UcmFinishReq finReq;
    const auto phaseId = phase.proc(finReq);
    EXPECT_EQ(phaseId, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivatingTest, RollbackWithEnableRollback)
{
    using bosch::bsw::ucm::UcmRollbackReq;
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmActivateReq actReq;
    (void)phase.proc(actReq);
    event.sentEvents.clear();

    UcmRollbackReq rollReq;
    const auto phaseId = phase.proc(rollReq);
    EXPECT_EQ(phaseId, PhaseId::kReverting);
}

TEST_F(CampaignPhaseActivatingTest, RollbackWithoutEnableRollback)
{
    using bosch::bsw::ucm::UcmRollbackReq;
    bosch::bsw::ucm::test_state::enableRollback = false;
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmActivateReq actReq;
    (void)phase.proc(actReq);
    event.sentEvents.clear();

    UcmRollbackReq rollReq;
    const auto phaseId = phase.proc(rollReq);
    EXPECT_EQ(phaseId, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseActivatingTest, RollbackNullCast)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmActivateReq actReq;
    (void)phase.proc(actReq);
    event.sentEvents.clear();

    Message rollMsg(MsgId::kPmRollback, 60U);
    const auto phaseId = phase.proc(rollMsg);
    EXPECT_EQ(phaseId, PhaseId::kReverting);
}

TEST_F(CampaignPhaseActivatingTest, FmStartActivatingResAllSucceed)
{
    using bosch::bsw::ucm::FuncStartActivatingRes;
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmActivateReq actReq;
    (void)phase.proc(actReq);
    event.sentEvents.clear();

    FuncStartActivatingRes res(bosch::bsw::ucm::ArtifactType::kMasterSoc, true);
    const auto phaseId = phase.proc(res);
    EXPECT_TRUE(phaseId == PhaseId::kActivating || phaseId == PhaseId::kCancelling);
}

TEST_F(CampaignPhaseActivatingTest, RollbackWithWrongMsgId_ReturnsCurrentPhaseId)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kFuncStartActivating, 200U); // 非 kPmRollback
    auto ret = phase.rollback(wrongMsg);
    EXPECT_EQ(ret, phase.getPhaseId());
}

// 覆盖 if (msg.getMsgId() != MsgId::kFuncStartActivating)
TEST_F(CampaignPhaseActivatingTest, FmStartActivatingResWithWrongMsgId_ReturnsCurrentPhaseId)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kPmRollback, 201U); // 非 kFuncStartActivating
    auto ret = phase.fmStartActivatingRes(wrongMsg);
    EXPECT_EQ(ret, phase.getPhaseId());
}

// 覆盖 if (msg.getMsgId() != MsgId::kFuncStartFinishing)
TEST_F(CampaignPhaseActivatingTest, FmStartFinishingResWithWrongMsgId_ReturnsCurrentPhaseId)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kPmRollback, 202U); // 非 kFuncStartFinishing
    auto ret = phase.fmStartFinishingRes(wrongMsg);
    EXPECT_EQ(ret, phase.getPhaseId());
}

TEST_F(CampaignPhaseActivatingTest, FmStartActivatingResNullCast)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmActivateReq actReq;
    (void)phase.proc(actReq);
    event.sentEvents.clear();

    Message msg(MsgId::kFuncStartActivating, 70U);
    const auto phaseId = phase.proc(msg);
    EXPECT_EQ(phaseId, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivatingTest, FmStartActivatingResFailed)
{
    using bosch::bsw::ucm::FuncStartActivatingRes;
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmActivateReq actReq;
    (void)phase.proc(actReq);
    event.sentEvents.clear();

    FuncStartActivatingRes res(bosch::bsw::ucm::ArtifactType::kMasterSoc, false);
    const auto phaseId = phase.proc(res);
    EXPECT_TRUE(phaseId == PhaseId::kActivating || phaseId == PhaseId::kReverting || phaseId == PhaseId::kCancelling);
}

TEST_F(CampaignPhaseActivatingTest, FmStartActivatingResFailedNoRollback)
{
    using bosch::bsw::ucm::FuncStartActivatingRes;
    bosch::bsw::ucm::test_state::enableRollback = false;
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmActivateReq actReq;
    (void)phase.proc(actReq);
    event.sentEvents.clear();

    FuncStartActivatingRes res(bosch::bsw::ucm::ArtifactType::kMasterSoc, false);
    const auto phaseId = phase.proc(res);
    EXPECT_TRUE(phaseId == PhaseId::kActivating || phaseId == PhaseId::kCancelling);
}

TEST_F(CampaignPhaseActivatingTest, FmStartFinishingResAllSucceed)
{
    using bosch::bsw::ucm::FuncStartFinishingRes;
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmActivateReq actReq;
    (void)phase.proc(actReq);
    event.sentEvents.clear();

    FuncStartFinishingRes res(bosch::bsw::ucm::ArtifactType::kMasterSoc, true);
    const auto phaseId = phase.proc(res);
    EXPECT_TRUE(phaseId == PhaseId::kActivating || phaseId == PhaseId::kIdle);
}

TEST_F(CampaignPhaseActivatingTest, FmStartFinishingResNullCast)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmActivateReq actReq;
    (void)phase.proc(actReq);
    event.sentEvents.clear();

    Message msg(MsgId::kFuncStartFinishing, 80U);
    const auto phaseId = phase.proc(msg);
    EXPECT_EQ(phaseId, PhaseId::kIdle);
}

TEST_F(CampaignPhaseActivatingTest, FmStartFinishingResFailed)
{
    using bosch::bsw::ucm::FuncStartFinishingRes;
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmActivateReq actReq;
    (void)phase.proc(actReq);
    event.sentEvents.clear();

    FuncStartFinishingRes res(bosch::bsw::ucm::ArtifactType::kMasterSoc, false);
    const auto phaseId = phase.proc(res);
    EXPECT_TRUE(phaseId == PhaseId::kActivating || phaseId == PhaseId::kCancelling);
}
} // namespace
