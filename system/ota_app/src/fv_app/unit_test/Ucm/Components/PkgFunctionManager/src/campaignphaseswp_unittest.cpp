#include <memory>

#include "campaignphasebase.hpp"
#define private public
#include "campaignphaseswp.hpp"
#undef private
#include "message_ucm.hpp"
#include "gtest/gtest.h"
#include "pkgfunctionmanager_test_globals.hpp"
#include "fileUtility.hpp"
#include "ucmpath.hpp"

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

    void TearDown() override
    {
        bosch::bsw::swupdate::utl::stub_state::reset();
        bosch::bsw::ucm::ota_paths::UPDATE_FILE = "/tmp/update.zip";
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

TEST_F(CampaignPhaseSwpTest, TransferStartNullCastStaysInSwp)
{
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    Message msg(MsgId::kPmTransferStart, 10U);

    const auto nextPhase = phase.proc(msg);
    EXPECT_EQ(nextPhase, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, TransferDataNullCastStaysInSwp)
{
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq startReq;
    (void)phase.proc(startReq);

    Message msg(MsgId::kPmTransferData, 11U);
    const auto nextPhase = phase.proc(msg);
    EXPECT_EQ(nextPhase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, TransferExitNullCastStaysInSwp)
{
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq startReq;
    (void)phase.proc(startReq);

    Message msg(MsgId::kPmTransferExit, 12U);
    const auto nextPhase = phase.proc(msg);
    EXPECT_EQ(nextPhase, PhaseId::kUpdating);
}

TEST_F(CampaignPhaseSwpTest, GetUpgradeResultRespondsInWorkingState)
{
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq startReq;
    (void)phase.proc(startReq);

    Message req(MsgId::kPmGetUpgradeResult, 13U);
    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kSwp);
    bool hasProviderEvent = false;
    for (const auto& e : event.sentEvents) {
        if (e.eventId == EventId::EventUcmProvider &&
            e.message != nullptr &&
            e.message->getMsgId() == MsgId::kPmGetUpgradeResult) {
            hasProviderEvent = true;
            break;
        }
    }
    EXPECT_TRUE(hasProviderEvent);
}

TEST_F(CampaignPhaseSwpTest, TransferDataWithValidBlockWritesAndResponds)
{
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq startReq;
    (void)phase.proc(startReq);

    bosch::bsw::ucm::UcmTransferDataReq dataReq({0x01, 0x02, 0x03}, 0U);
    const auto nextPhase = phase.proc(dataReq);

    EXPECT_EQ(nextPhase, PhaseId::kSwp);
    bool hasDataRes = false;
    for (const auto& e : event.sentEvents) {
        if (e.eventId == EventId::EventUcmProvider &&
            e.message != nullptr &&
            e.message->getMsgId() == MsgId::kPmTransferData) {
            hasDataRes = true;
            break;
        }
    }
    EXPECT_TRUE(hasDataRes);
}

TEST_F(CampaignPhaseSwpTest, TransferDataDuplicateBlockCounterSucceeds)
{
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq startReq;
    (void)phase.proc(startReq);

    bosch::bsw::ucm::UcmTransferDataReq dataReq1({0x01}, 0U);
    (void)phase.proc(dataReq1);

    bosch::bsw::ucm::UcmTransferDataReq dataReq2({0x01}, 0U);
    const auto nextPhase = phase.proc(dataReq2);
    EXPECT_EQ(nextPhase, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, TransferDataNotContinuousBlock)
{
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq startReq;
    (void)phase.proc(startReq);

    bosch::bsw::ucm::UcmTransferDataReq dataReq1({0x01}, 0U);
    (void)phase.proc(dataReq1);

    bosch::bsw::ucm::UcmTransferDataReq dataReq2({0x02}, 5U);
    const auto nextPhase = phase.proc(dataReq2);
    EXPECT_EQ(nextPhase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, TransferStartPrepareDirFails)
{
    bosch::bsw::swupdate::utl::stub_state::createDirResult = false;
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq startReq;
    const auto nextPhase = phase.proc(startReq);
    EXPECT_EQ(nextPhase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, PrepareDirWhenUcmDirExists)
{
    bosch::bsw::swupdate::utl::stub_state::existingDirs.insert("/tmp/ucm");
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq startReq;
    const auto nextPhase = phase.proc(startReq);
    EXPECT_EQ(nextPhase, PhaseId::kSwp);
}

TEST_F(CampaignPhaseSwpTest, PrepareDirUcmCreateFails)
{
    bosch::bsw::swupdate::utl::stub_state::existingDirs.insert("/tmp");
    bosch::bsw::swupdate::utl::stub_state::createDirFailAfterN = 0;
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq startReq;
    const auto nextPhase = phase.proc(startReq);
    EXPECT_EQ(nextPhase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, PrepareDirWorkDirCreateFails)
{
    bosch::bsw::swupdate::utl::stub_state::existingDirs.insert("/tmp");
    bosch::bsw::swupdate::utl::stub_state::createDirFailAfterN = 1;
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq startReq;
    const auto nextPhase = phase.proc(startReq);
    EXPECT_EQ(nextPhase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, TransferStartFileOpenFails)
{
    bosch::bsw::ucm::ota_paths::UPDATE_FILE = "/nonexistent_dir_xyz/update.zip";
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq startReq;
    const auto nextPhase = phase.proc(startReq);
    EXPECT_EQ(nextPhase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, TransferDataStreamWriteFails)
{
    bosch::bsw::ucm::ota_paths::UPDATE_FILE = "/dev/full";
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    UcmTransferStartReq startReq;
    const auto startResult = phase.proc(startReq);
    EXPECT_EQ(startResult, PhaseId::kSwp);

    std::vector<bosch::bsw::UInt8> largeData(65536, 0xFFU);
    bosch::bsw::ucm::UcmTransferDataReq dataReq(largeData, 0U);
    const auto nextPhase = phase.proc(dataReq);
    EXPECT_EQ(nextPhase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, TransferStartWithWrongMsgId_ReturnsCurrentPhaseId)
{
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kPmTransferData, 200U);
    const auto nextPhase = phase.ucmTransferStart(wrongMsg);
    EXPECT_EQ(nextPhase, phase.getPhaseId());
}

TEST_F(CampaignPhaseSwpTest, TransferDataWithWrongMsgId_ReturnsCurrentPhaseId)
{
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kPmTransferStart, 201U);
    const auto nextPhase = phase.ucmTransferData(wrongMsg);
    EXPECT_EQ(nextPhase, phase.getPhaseId());
}

TEST_F(CampaignPhaseSwpTest, TransferExitWithWrongMsgId_ReturnsCurrentPhaseId)
{
    CampaignPhaseSwp phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kPmTransferData, 202U);
    const auto nextPhase = phase.ucmTransferExit(wrongMsg);
    EXPECT_EQ(nextPhase, phase.getPhaseId());
}

}  // namespace
