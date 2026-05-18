#include <memory>

#include "campaignphasebase.hpp"
#define private public
#include "campaignphaseupdating.hpp"
#undef private
#include "message_ucm.hpp"
#include "gtest/gtest.h"
#include "pkgfunctionmanager_test_globals.hpp"
#include "message_fun.hpp"

namespace {

using bosch::bsw::ucm::CampaignPhaseUpdating;
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::PhaseId;
using bosch::bsw::ucm::PkgMgr;
using bosch::bsw::ucm::UcmGetUpgradeResultReq;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

class CampaignPhaseUpdatingTest : public ::testing::Test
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

    void TearDown() override
    {
        bosch::bsw::ucm::test_state::reset();
        bosch::bsw::ucm::OtaPersistence::autoDeployTestFlag_ = false;
    }

    Event event;
    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    PkgMgr::Ptr pkgMgr;
};

TEST_F(CampaignPhaseUpdatingTest, UnknownMessageFallsBackToError)
{
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    Message req(MsgId::kPmFinish, 11U);

    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kError);
    ASSERT_FALSE(event.sentEvents.empty());
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventFunctionManager);
}

TEST_F(CampaignPhaseUpdatingTest, GetUpgradeResultSendsUcmProviderResponse)
{
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    UcmGetUpgradeResultReq req;
    const auto before = event.sentEvents.size();

    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kUpdating);
    ASSERT_EQ(event.sentEvents.size(), before + 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventUcmProvider);
}

TEST_F(CampaignPhaseUpdatingTest, ConstructorWithAutoDeploy)
{
    bosch::bsw::ucm::OtaPersistence::autoDeployTestFlag_ = true;
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    ASSERT_FALSE(event.sentEvents.empty());
}

TEST_F(CampaignPhaseUpdatingTest, ProcessSwPackageNullCast)
{
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    Message msg(MsgId::kPmProcessSwPackage, 20U);
    const auto nextPhase = phase.proc(msg);
    EXPECT_EQ(nextPhase, PhaseId::kUpdating);
}

TEST_F(CampaignPhaseUpdatingTest, ProcessSwPackageParsePackageFails)
{
    using bosch::bsw::ucm::UcmProcessSwPackageReq;
    bosch::bsw::ucm::test_state::parsePackageResult = false;
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    UcmProcessSwPackageReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseUpdatingTest, ProcessSwPackageSuccessWithSocOnly)
{
    using bosch::bsw::ucm::UcmProcessSwPackageReq;
    bosch::bsw::ucm::test_state::hasSocArtifact = true;
    bosch::bsw::ucm::test_state::hasParameterArtifact = false;
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    UcmProcessSwPackageReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kUpdating);
}

TEST_F(CampaignPhaseUpdatingTest, ProcessSwPackageSuccessWithSocAndParameter)
{
    using bosch::bsw::ucm::UcmProcessSwPackageReq;
    bosch::bsw::ucm::test_state::hasSocArtifact = true;
    bosch::bsw::ucm::test_state::hasParameterArtifact = true;
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    UcmProcessSwPackageReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kUpdating);
}

TEST_F(CampaignPhaseUpdatingTest, ProcessSwPackageNoArtifacts)
{
    using bosch::bsw::ucm::UcmProcessSwPackageReq;
    bosch::bsw::ucm::test_state::hasSocArtifact = false;
    bosch::bsw::ucm::test_state::hasParameterArtifact = false;
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    UcmProcessSwPackageReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseUpdatingTest, DupProcessSwPackageResNullCast)
{
    using bosch::bsw::ucm::UcmProcessSwPackageReq;
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    UcmProcessSwPackageReq procReq;
    (void)phase.proc(procReq);

    Message msg(MsgId::kFuncStartUpdating, 30U);
    const auto nextPhase = phase.proc(msg);
    EXPECT_EQ(nextPhase, PhaseId::kUpdating);
}

TEST_F(CampaignPhaseUpdatingTest, DupProcessSwPackageResSucceed)
{
    using bosch::bsw::ucm::FuncStartUpdatingRes;
    using bosch::bsw::ucm::UcmProcessSwPackageReq;
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    UcmProcessSwPackageReq procReq;
    (void)phase.proc(procReq);

    FuncStartUpdatingRes res(bosch::bsw::ucm::ArtifactType::kMasterSoc, true);
    const auto nextPhase = phase.proc(res);
    EXPECT_TRUE(nextPhase == PhaseId::kUpdating || nextPhase == PhaseId::kActivating || nextPhase == PhaseId::kIdle);
}

TEST_F(CampaignPhaseUpdatingTest, DupProcessSwPackageResFailedWithRollback)
{
    using bosch::bsw::ucm::FuncStartUpdatingRes;
    using bosch::bsw::ucm::UcmProcessSwPackageReq;
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    UcmProcessSwPackageReq procReq;
    (void)phase.proc(procReq);

    FuncStartUpdatingRes res(bosch::bsw::ucm::ArtifactType::kMasterSoc, false, bosch::bsw::swupdate::com::ErrorCode::CloneFailed);
    const auto nextPhase = phase.proc(res);
    EXPECT_TRUE(nextPhase == PhaseId::kUpdating || nextPhase == PhaseId::kReverting || nextPhase == PhaseId::kCancelling);
}

TEST_F(CampaignPhaseUpdatingTest, DupProcessSwPackageResFailedNoRollback)
{
    using bosch::bsw::ucm::FuncStartUpdatingRes;
    using bosch::bsw::ucm::UcmProcessSwPackageReq;
    bosch::bsw::ucm::test_state::enableRollback = false;
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    UcmProcessSwPackageReq procReq;
    (void)phase.proc(procReq);

    FuncStartUpdatingRes res(bosch::bsw::ucm::ArtifactType::kMasterSoc, false, bosch::bsw::swupdate::com::ErrorCode::CloneFailed);
    const auto nextPhase = phase.proc(res);
    EXPECT_TRUE(nextPhase == PhaseId::kUpdating || nextPhase == PhaseId::kCancelling);
}

TEST_F(CampaignPhaseUpdatingTest, ProcessSwPackageSocZipFileFails)
{
    using bosch::bsw::ucm::UcmProcessSwPackageReq;
    bosch::bsw::ucm::test_state::hasSocArtifact = true;
    bosch::bsw::ucm::test_state::getSocZipFileResult = false;
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    UcmProcessSwPackageReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseUpdatingTest, ProcessSwPackageParaZipFileFails)
{
    using bosch::bsw::ucm::UcmProcessSwPackageReq;
    bosch::bsw::ucm::test_state::hasSocArtifact = false;
    bosch::bsw::ucm::test_state::hasParameterArtifact = true;
    bosch::bsw::ucm::test_state::getParaZipFileResult = false;
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    UcmProcessSwPackageReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseUpdatingTest, ProcessSwPackageParaManifestFileFails)
{
    using bosch::bsw::ucm::UcmProcessSwPackageReq;
    bosch::bsw::ucm::test_state::hasSocArtifact = false;
    bosch::bsw::ucm::test_state::hasParameterArtifact = true;
    bosch::bsw::ucm::test_state::getParaZipFileResult = true;
    bosch::bsw::ucm::test_state::getParaManifestFileResult = false;
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    UcmProcessSwPackageReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseUpdatingTest, ProcessSwPackageParameterOnlySuccess)
{
    using bosch::bsw::ucm::UcmProcessSwPackageReq;
    bosch::bsw::ucm::test_state::hasSocArtifact = false;
    bosch::bsw::ucm::test_state::hasParameterArtifact = true;
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    UcmProcessSwPackageReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kUpdating);
    bool hasParameterEvent = false;
    for (const auto& e : event.sentEvents) {
        if (e.eventId == bosch::bsw::swupdate::com::EventId::EventParameterUpdaterProvider) {
            hasParameterEvent = true;
            break;
        }
    }
    EXPECT_TRUE(hasParameterEvent);
}

// 覆盖 if (msg.getMsgId() != MsgId::kPmProcessSwPackage)
TEST_F(CampaignPhaseUpdatingTest, ProcWithWrongMsgId_ReturnsCurrentPhaseId)
{
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kFuncStartUpdating, 123U); // 非 kPmProcessSwPackage
    auto ret = phase.ucmProcessSwPackage(wrongMsg);
    EXPECT_EQ(ret, phase.getPhaseId());
}

// 覆盖 if (msg.getMsgId() != MsgId::kFuncStartUpdating)
TEST_F(CampaignPhaseUpdatingTest, FuncStartUpdatingResWithWrongMsgId_ReturnsCurrentPhaseId)
{
    CampaignPhaseUpdating phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kPmProcessSwPackage, 456U); // 非 kFuncStartUpdating
    auto ret = phase.dupProcessSwPackageRes(wrongMsg);
    EXPECT_EQ(ret, phase.getPhaseId());
}
}  // namespace
