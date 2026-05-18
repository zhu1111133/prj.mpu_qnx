#include <memory>

#include "campaignphasebase.hpp"
#define private public
#include "campaignphasereverting.hpp"
#undef private
#include "message_fun.hpp"
#include "message_ucm.hpp"
#include "gtest/gtest.h"
#include "pkgfunctionmanager_test_globals.hpp"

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

TEST_F(CampaignPhaseRevertingTest, RevertWithValidRequestSocOnly)
{
    using bosch::bsw::ucm::UcmRevertProcessedSwPackagesReq;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmRevertProcessedSwPackagesReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevertingTest, RevertWithValidRequestSocAndParameter)
{
    using bosch::bsw::ucm::UcmRevertProcessedSwPackagesReq;
    bosch::bsw::ucm::test_state::hasParameterArtifact = true;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmRevertProcessedSwPackagesReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevertingTest, RevertNullCast)
{
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    Message msg(MsgId::kPmRevertProcessedSwPackages, 20U);
    const auto nextPhase = phase.proc(msg);
    EXPECT_EQ(nextPhase, PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevertingTest, RevertParseManifestFails)
{
    using bosch::bsw::ucm::UcmRevertProcessedSwPackagesReq;
    bosch::bsw::ucm::test_state::parseAppManifestResult = false;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmRevertProcessedSwPackagesReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevertingTest, RevertNoArtifacts)
{
    using bosch::bsw::ucm::UcmRevertProcessedSwPackagesReq;
    bosch::bsw::ucm::test_state::hasSocArtifact = false;
    bosch::bsw::ucm::test_state::hasParameterArtifact = false;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmRevertProcessedSwPackagesReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevertingTest, RollbackNullCast)
{
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    Message msg(MsgId::kPmRollback, 30U);
    const auto nextPhase = phase.proc(msg);
    EXPECT_EQ(nextPhase, PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevertingTest, RollbackNoSocArtifactWithParameter)
{
    bosch::bsw::ucm::test_state::hasSocArtifact = false;
    bosch::bsw::ucm::test_state::hasParameterArtifact = true;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmRollbackReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevertingTest, RollbackNoArtifacts)
{
    bosch::bsw::ucm::test_state::hasSocArtifact = false;
    bosch::bsw::ucm::test_state::hasParameterArtifact = false;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmRollbackReq req;
    const auto nextPhase = phase.proc(req);
    EXPECT_EQ(nextPhase, PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevertingTest, UpdateResultNullCast)
{
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    Message msg(MsgId::kFuncUpdateResult, 40U);
    const auto nextPhase = phase.proc(msg);
    EXPECT_EQ(nextPhase, PhaseId::kIdle);
}

TEST_F(CampaignPhaseRevertingTest, UpdateResultInstallFailed)
{
    using bosch::bsw::ucm::FuncUpdateResultInd;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    FuncUpdateResultInd ind(bosch::bsw::swupdate::com::UpgradeResultType::kInstallFailed, 50U, "fail", bosch::bsw::swupdate::com::ErrorCode::ActivationFailed);
    const auto nextPhase = phase.proc(ind);
    EXPECT_EQ(nextPhase, PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevertingTest, UpdateResultActivateFailed)
{
    using bosch::bsw::ucm::FuncUpdateResultInd;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    FuncUpdateResultInd ind(bosch::bsw::swupdate::com::UpgradeResultType::kActivateFailed, 50U, "fail", bosch::bsw::swupdate::com::ErrorCode::ActivationFailed);
    const auto nextPhase = phase.proc(ind);
    EXPECT_EQ(nextPhase, PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevertingTest, UpdateResultOtherResult)
{
    using bosch::bsw::ucm::FuncUpdateResultInd;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    FuncUpdateResultInd ind(bosch::bsw::swupdate::com::UpgradeResultType::kCloneFailed, 50U, "fail", bosch::bsw::swupdate::com::ErrorCode::CloneFailed);
    const auto nextPhase = phase.proc(ind);
    EXPECT_EQ(nextPhase, PhaseId::kIdle);
}

TEST_F(CampaignPhaseRevertingTest, RevertResNullCast)
{
    using bosch::bsw::ucm::UcmRevertProcessedSwPackagesReq;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmRevertProcessedSwPackagesReq revertReq;
    (void)phase.proc(revertReq);

    Message msg(MsgId::kFuncCancelAsRevert, 50U);
    const auto nextPhase = phase.proc(msg);
    EXPECT_EQ(nextPhase, PhaseId::kIdle);
}

TEST_F(CampaignPhaseRevertingTest, RevertResSuccess)
{
    using bosch::bsw::ucm::FuncCancelAsRevertRes;
    using bosch::bsw::ucm::UcmRevertProcessedSwPackagesReq;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmRevertProcessedSwPackagesReq revertReq;
    (void)phase.proc(revertReq);

    FuncCancelAsRevertRes res(bosch::bsw::ucm::ArtifactType::kMasterSoc, FuncCancelAsRevertRes::RevertResultType::kSucceed);
    const auto nextPhase = phase.proc(res);
    EXPECT_TRUE(nextPhase == PhaseId::kReverting || nextPhase == PhaseId::kIdle);
}

TEST_F(CampaignPhaseRevertingTest, RevertResFailed)
{
    using bosch::bsw::ucm::FuncCancelAsRevertRes;
    using bosch::bsw::ucm::UcmRevertProcessedSwPackagesReq;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmRevertProcessedSwPackagesReq revertReq;
    (void)phase.proc(revertReq);

    FuncCancelAsRevertRes res(bosch::bsw::ucm::ArtifactType::kMasterSoc, FuncCancelAsRevertRes::RevertResultType::kFailed, bosch::bsw::swupdate::com::ErrorCode::RevertFailed);
    const auto nextPhase = phase.proc(res);
    EXPECT_TRUE(nextPhase == PhaseId::kReverting || nextPhase == PhaseId::kIdle);
}

TEST_F(CampaignPhaseRevertingTest, RollbackResNullCast)
{
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmRollbackReq rollReq;
    (void)phase.proc(rollReq);

    Message msg(MsgId::kFuncCancelAsRollback, 60U);
    const auto nextPhase = phase.proc(msg);
    EXPECT_EQ(nextPhase, PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevertingTest, RollbackResSuccess)
{
    using bosch::bsw::ucm::FuncCancelAsRollbackRes;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmRollbackReq rollReq;
    (void)phase.proc(rollReq);

    FuncCancelAsRollbackRes res(bosch::bsw::ucm::ArtifactType::kMasterSoc, FuncCancelAsRollbackRes::RollbackResultType::kSucceed);
    const auto nextPhase = phase.proc(res);
    EXPECT_TRUE(nextPhase == PhaseId::kReverting || nextPhase == PhaseId::kIdle);
}

TEST_F(CampaignPhaseRevertingTest, RollbackResFailed)
{
    using bosch::bsw::ucm::FuncCancelAsRollbackRes;
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    UcmRollbackReq rollReq;
    (void)phase.proc(rollReq);

    FuncCancelAsRollbackRes res(bosch::bsw::ucm::ArtifactType::kMasterSoc, FuncCancelAsRollbackRes::RollbackResultType::kFailed, bosch::bsw::swupdate::com::ErrorCode::RollbackFailed);
    const auto nextPhase = phase.proc(res);
    EXPECT_TRUE(nextPhase == PhaseId::kReverting || nextPhase == PhaseId::kIdle);
}

// 覆盖 if (msg.getMsgId() != MsgId::kPmRevertProcessedSwPackages)
TEST_F(CampaignPhaseRevertingTest, RevertWithWrongMsgId_ReturnsCurrentPhaseId)
{
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kFuncStartActivating, 400U); // 非 kPmRevertProcessedSwPackages
    auto ret = phase.revert(wrongMsg);
    EXPECT_EQ(ret, phase.getPhaseId());
}

// 覆盖 if (msg.getMsgId() != MsgId::kPmRollback)
TEST_F(CampaignPhaseRevertingTest, RollbackWithWrongMsgId_ReturnsCurrentPhaseId)
{
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kFuncStartActivating, 401U); // 非 kPmRollback
    auto ret = phase.rollback(wrongMsg);
    EXPECT_EQ(ret, phase.getPhaseId());
}

// 覆盖 if (msg.getMsgId() != MsgId::kFuncUpdateResultInd)
TEST_F(CampaignPhaseRevertingTest, UpdateResultWithWrongMsgId_ReturnsDone)
{
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kFuncStartActivating, 402U); // 非 kFuncUpdateResultInd
    auto ret = phase.updateResult(wrongMsg);
    EXPECT_EQ(ret, PhaseId::kIdle);
}

// 覆盖 if (msg.getMsgId() != MsgId::kFuncCancelAsRevertRes)
TEST_F(CampaignPhaseRevertingTest, CancelAsRevertWithWrongMsgId_ReturnsCurrentPhaseId)
{
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kFuncStartActivating, 403U); // 非 kFuncCancelAsRevertRes
    auto ret = phase.revertRes(wrongMsg);
    EXPECT_EQ(ret, phase.getPhaseId());
}

// 覆盖 if (msg.getMsgId() != MsgId::kFuncCancelAsRollbackRes)
TEST_F(CampaignPhaseRevertingTest, CancelAsRollbackWithWrongMsgId_ReturnsCurrentPhaseId)
{
    CampaignPhaseReverting phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kFuncStartActivating, 404U); // 非 kFuncCancelAsRollbackRes
    auto ret = phase.rollbackRes(wrongMsg);
    EXPECT_EQ(ret, phase.getPhaseId());
}
}  // namespace
