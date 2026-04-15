#include <memory>

#include "campaignphasebase.hpp"
#include "gtest/gtest.h"
#include "pkgfunctionmanager_test_globals.hpp"
#include "fileUtility.hpp"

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

    void callNotifyProgress() const { notifyProgress(); }
    bosch::bsw::Bool callCleanDir() const { return cleanDir(); }
    bosch::bsw::Bool callAreAllEcusProcessFinish() const { return areAllEcusProcessFinish(); }
    bosch::bsw::Bool callHasEcuProcessError(bosch::bsw::swupdate::com::ErrorCode& code) const { return hasEcuProcessError(code); }
    bosch::bsw::Bool callGetSocArtifact(bosch::bsw::ucm::Artifact& a) const { return getSocArtifact(a); }
    bosch::bsw::Bool callGetParameterArtifact(bosch::bsw::ucm::Artifact& a) const { return getParameterArtifact(a); }
    void callLogEcusProcess() const { logEcusProcess(); }

    void addProcessEcu(bosch::bsw::ucm::ArtifactType type, bosch::bsw::ucm::ProcessResult result, bosch::bsw::swupdate::com::ErrorCode code)
    {
        m_processEcus[type] = {result, code};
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

TEST_F(CampaignPhaseBaseTest, ErrorOnNonRequestDoesNotSendResponse)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kCheck, event, pkgMgr);
    Message req(MessageInfo(MsgType::kPrcRes, MsgId::kPmActivate),
                bosch::bsw::swupdate::com::ErrorCode::Ok,
                EventId::EventUcmProvider,
                9U);

    const auto phase = probe.Error(req);

    EXPECT_EQ(phase, PhaseId::kError);
    EXPECT_TRUE(event.sentEvents.empty());
}

TEST_F(CampaignPhaseBaseTest, NotifyProgressSendsUpgradeNotification)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);

    dataMgr->setProgress(DataMgr::Step::kExtract, 50U);
    probe.callNotifyProgress();

    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventUcmProvider);
}

TEST_F(CampaignPhaseBaseTest, CleanDirReturnsTrue)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);

    EXPECT_TRUE(probe.callCleanDir());
}

TEST_F(CampaignPhaseBaseTest, AreAllEcusProcessFinishReturnsTrueWhenEmpty)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);

    EXPECT_TRUE(probe.callAreAllEcusProcessFinish());
}

TEST_F(CampaignPhaseBaseTest, HasEcuProcessErrorReturnsFalseWhenEmpty)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);

    bosch::bsw::swupdate::com::ErrorCode code{bosch::bsw::swupdate::com::ErrorCode::Ok};
    EXPECT_FALSE(probe.callHasEcuProcessError(code));
}

TEST_F(CampaignPhaseBaseTest, GetSocArtifactReturnsTrueFromStub)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);
    bosch::bsw::ucm::Artifact artifact{};
    EXPECT_TRUE(probe.callGetSocArtifact(artifact));
}

TEST_F(CampaignPhaseBaseTest, GetParameterArtifactReturnsFalseFromStub)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);
    bosch::bsw::ucm::Artifact artifact{};
    EXPECT_FALSE(probe.callGetParameterArtifact(artifact));
}

TEST_F(CampaignPhaseBaseTest, LogEcusProcessDoesNotCrashWhenEmpty)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);
    EXPECT_NO_THROW(probe.callLogEcusProcess());
}

TEST_F(CampaignPhaseBaseTest, AreAllEcusProcessFinishWithSucceededEcuReturnsTrue)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);
    probe.addProcessEcu(bosch::bsw::ucm::ArtifactType::kMasterSoc,
                        bosch::bsw::ucm::ProcessResult::kSucceed,
                        bosch::bsw::swupdate::com::ErrorCode::Ok);
    EXPECT_TRUE(probe.callAreAllEcusProcessFinish());
}

TEST_F(CampaignPhaseBaseTest, AreAllEcusProcessFinishWithProcessingEcuReturnsFalse)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);
    probe.addProcessEcu(bosch::bsw::ucm::ArtifactType::kMasterSoc,
                        bosch::bsw::ucm::ProcessResult::kProcessing,
                        bosch::bsw::swupdate::com::ErrorCode::Ok);
    EXPECT_FALSE(probe.callAreAllEcusProcessFinish());
}

TEST_F(CampaignPhaseBaseTest, HasEcuProcessErrorWithFailedEcuReturnsTrue)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);
    probe.addProcessEcu(bosch::bsw::ucm::ArtifactType::kMasterSoc,
                        bosch::bsw::ucm::ProcessResult::kFailed,
                        bosch::bsw::swupdate::com::ErrorCode::CloneFailed);
    bosch::bsw::swupdate::com::ErrorCode code{bosch::bsw::swupdate::com::ErrorCode::Ok};
    EXPECT_TRUE(probe.callHasEcuProcessError(code));
    EXPECT_EQ(code, bosch::bsw::swupdate::com::ErrorCode::CloneFailed);
}

TEST_F(CampaignPhaseBaseTest, LogEcusProcessWithEntriesDoesNotCrash)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);
    probe.addProcessEcu(bosch::bsw::ucm::ArtifactType::kMasterSoc,
                        bosch::bsw::ucm::ProcessResult::kSucceed,
                        bosch::bsw::swupdate::com::ErrorCode::Ok);
    probe.addProcessEcu(bosch::bsw::ucm::ArtifactType::kSlaveSoc,
                        bosch::bsw::ucm::ProcessResult::kFailed,
                        bosch::bsw::swupdate::com::ErrorCode::CloneFailed);
    EXPECT_NO_THROW(probe.callLogEcusProcess());
}

TEST_F(CampaignPhaseBaseTest, GetSocArtifactFallsBackToSlaveSoc)
{
    bosch::bsw::ucm::test_state::hasSocArtifact = false;
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);
    bosch::bsw::ucm::Artifact artifact{};
    EXPECT_FALSE(probe.callGetSocArtifact(artifact));
    bosch::bsw::ucm::test_state::hasSocArtifact = true;
}

TEST_F(CampaignPhaseBaseTest, GetParameterArtifactReturnsTrueWhenMasterFound)
{
    bosch::bsw::ucm::test_state::hasParameterArtifact = true;
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);
    bosch::bsw::ucm::Artifact artifact{};
    EXPECT_TRUE(probe.callGetParameterArtifact(artifact));
    bosch::bsw::ucm::test_state::hasParameterArtifact = false;
}

TEST_F(CampaignPhaseBaseTest, CleanDirWhenDirsExist)
{
    bosch::bsw::swupdate::utl::stub_state::existingDirs.insert("/tmp/ucm");
    bosch::bsw::swupdate::utl::stub_state::existingDirs.insert("/tmp/ucm_soc");
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);
    EXPECT_TRUE(probe.callCleanDir());
    bosch::bsw::swupdate::utl::stub_state::reset();
}

TEST_F(CampaignPhaseBaseTest, AreAllEcusProcessFinishWithFailedEcuReturnsTrue)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);
    probe.addProcessEcu(bosch::bsw::ucm::ArtifactType::kMasterSoc,
                        bosch::bsw::ucm::ProcessResult::kFailed,
                        bosch::bsw::swupdate::com::ErrorCode::CloneFailed);
    EXPECT_TRUE(probe.callAreAllEcusProcessFinish());
}

TEST_F(CampaignPhaseBaseTest, HasEcuProcessErrorWithSucceededEcuReturnsFalse)
{
    CampaignPhaseBaseProbe probe(*paraRef, PhaseId::kSwp, event, pkgMgr);
    probe.addProcessEcu(bosch::bsw::ucm::ArtifactType::kMasterSoc,
                        bosch::bsw::ucm::ProcessResult::kSucceed,
                        bosch::bsw::swupdate::com::ErrorCode::Ok);
    bosch::bsw::swupdate::com::ErrorCode code{bosch::bsw::swupdate::com::ErrorCode::Ok};
    EXPECT_FALSE(probe.callHasEcuProcessError(code));
}

TEST_F(CampaignPhaseBaseTest, DataMgrResetClearsPopulatedProgress)
{
    dataMgr->setProgress(DataMgr::Step::kExtract, 100U);
    dataMgr->setProgress(DataMgr::Step::kUcmInstall, 50U);
    EXPECT_GT(dataMgr->getProgress(), 0U);
    dataMgr->reset();
    EXPECT_EQ(dataMgr->getProgress(), 0U);
}

TEST_F(CampaignPhaseBaseTest, DataMgrUndefinedStepWeightIsZero)
{
    dataMgr->setProgress(static_cast<DataMgr::Step>(99), 100U);
    EXPECT_EQ(dataMgr->getProgress(), 0U);
}

}  // namespace
