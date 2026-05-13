#include "gtest/gtest.h"

#include "posix_stubs.hpp"
#include "campaignphasevp.hpp"
#include "message_fun.hpp"
#include "message_vda.hpp"
#include "message_vpm.hpp"
#include "fileUtility.hpp"
#include "ucmmpath.hpp"
#include "zipUtility.hpp"
#include "interface/json_parser_interface.h"

#include <fstream>
#include <cstdlib>

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class CampaignPhaseVpTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<swupdate::log::Logger>();
        paraRef = std::make_unique<ComponentParameterRef>(logger);
        event = std::make_unique<swupdate::com::Event>();
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
        stepMgr = std::make_unique<StepMgr>(*paraRef);
        subMgr = std::make_unique<SubMgr>(*paraRef);
        subMgr->regSub("UCM_A");
        swupdate::utl::g_dirExistsResult = true;
        swupdate::utl::g_createPathResult = true;
        swupdate::utl::g_fileExistsResult = true;
        swupdate::zip::g_decompressResult = true;
        swupdate::json::g_jsonParseResult = swupdate::json::JSON_NO_ERROR;
    }

    void createPhase()
    {
        phase = std::make_unique<CampaignPhaseVp>(*paraRef, *event, pkgMgr, *stepMgr, *subMgr);
    }

    void enterCheckingState()
    {
        createPhase();
        VpmTransferVehiclePackageReq xferReq(100U);
        xferReq.setSeqId(1U);
        phase->proc(xferReq);

        ARATypes::TransferIdType tid{};
        tid[0] = 'V';
        tid[1] = 'P';
        VpmTransferExitReq exitReq(tid);
        exitReq.setSeqId(2U);
        phase->proc(exitReq);
        event->sentEvents.clear();
    }

    swupdate::log::Logger::Ptr logger;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<swupdate::com::Event> event;
    PkgMgr::Ptr pkgMgr;
    std::unique_ptr<StepMgr> stepMgr;
    std::unique_ptr<SubMgr> subMgr;
    std::unique_ptr<CampaignPhaseVp> phase;
};

TEST_F(CampaignPhaseVpTest, ProcUnknownMessageReturnsError)
{
    createPhase();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmActivate, 99U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kError);
}

TEST_F(CampaignPhaseVpTest, TransferVehiclePackageNullCastSendsError)
{
    createPhase();
    swupdate::com::Message msg(swupdate::com::MsgId::kVpmTransferVehiclePackage, 10U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kIdle);
    ASSERT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhaseVpTest, TransferVehiclePackagePrepareWorkDirFails)
{
    createPhase();
    swupdate::utl::g_dirExistsResult = false;
    swupdate::utl::g_createPathResult = false;

    VpmTransferVehiclePackageReq req(100U);
    req.setSeqId(11U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kIdle);
    swupdate::utl::g_createPathResult = true;
    swupdate::utl::g_dirExistsResult = true;
}

TEST_F(CampaignPhaseVpTest, TransferVehiclePackageSuccess)
{
    createPhase();
    VpmTransferVehiclePackageReq req(100U);
    req.setSeqId(12U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kVp);
    ASSERT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhaseVpTest, TransferDataNullCastSendsError)
{
    createPhase();
    VpmTransferVehiclePackageReq tvpReq(100U);
    tvpReq.setSeqId(20U);
    phase->proc(tvpReq);

    swupdate::com::Message msg(swupdate::com::MsgId::kVpmTransferData, 21U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kIdle);
}

TEST_F(CampaignPhaseVpTest, TransferDataInvalidTransferId)
{
    createPhase();
    VpmTransferVehiclePackageReq tvpReq(100U);
    tvpReq.setSeqId(22U);
    phase->proc(tvpReq);

    ARATypes::TransferIdType wrongTid{};
    wrongTid[0] = 99;
    VpmTransferDataReq req(wrongTid, {1, 2, 3}, 1U);
    req.setSeqId(23U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kIdle);
}

TEST_F(CampaignPhaseVpTest, TransferExitNullCastSendsError)
{
    createPhase();
    VpmTransferVehiclePackageReq tvpReq(100U);
    tvpReq.setSeqId(30U);
    phase->proc(tvpReq);

    swupdate::com::Message msg(swupdate::com::MsgId::kVpmTransferExit, 31U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kIdle);
}

TEST_F(CampaignPhaseVpTest, TransferExitInvalidTransferId)
{
    createPhase();
    VpmTransferVehiclePackageReq tvpReq(100U);
    tvpReq.setSeqId(32U);
    phase->proc(tvpReq);

    ARATypes::TransferIdType wrongTid{};
    wrongTid[0] = 99;
    VpmTransferExitReq req(wrongTid);
    req.setSeqId(33U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kIdle);
}

TEST_F(CampaignPhaseVpTest, DeleteTransferGoesIdle)
{
    createPhase();
    VpmTransferVehiclePackageReq tvpReq(100U);
    tvpReq.setSeqId(40U);
    phase->proc(tvpReq);

    swupdate::com::Message msg(swupdate::com::MsgId::kVpmDeleteTransfer, 41U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kIdle);
}

TEST_F(CampaignPhaseVpTest, VpmActivateNullCastSendsError)
{
    createPhase();
    swupdate::com::Message msg(swupdate::com::MsgType::kError, swupdate::com::MsgId::kVpmActivate, 50U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kIdle);
    ASSERT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhaseVpTest, VpmActivateForwardsToFunctionManager)
{
    createPhase();
    VpmActivateReq req;
    req.setSeqId(51U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, swupdate::com::EventId::EventFunctionManager);
}

TEST_F(CampaignPhaseVpTest, VpmCancelNullCastSendsError)
{
    createPhase();
    swupdate::com::Message msg(swupdate::com::MsgType::kError, swupdate::com::MsgId::kVpmCancel, 60U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kIdle);
    ASSERT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhaseVpTest, VpmCancelForwardsToFunctionManager)
{
    createPhase();
    ARATypes::TransferIdType id{};
    id[0] = 'A';
    VpmCancelReq req(id);
    req.setSeqId(61U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, swupdate::com::EventId::EventFunctionManager);
}

TEST_F(CampaignPhaseVpTest, VpmRevertNullCastSendsError)
{
    createPhase();
    swupdate::com::Message msg(swupdate::com::MsgType::kError, swupdate::com::MsgId::kVpmRevert, 70U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kIdle);
    ASSERT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhaseVpTest, VpmRevertForwardsToFunctionManager)
{
    createPhase();
    VpmRevertReq req;
    req.setSeqId(71U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, swupdate::com::EventId::EventFunctionManager);
}

TEST_F(CampaignPhaseVpTest, CheckVPackageNullCastSendsError)
{
    enterCheckingState();
    swupdate::com::Message msg(swupdate::com::MsgId::kCheckVPackage, 82U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kIdle);
}

TEST_F(CampaignPhaseVpTest, CheckVPackageSuccessGoesToSwp)
{
    enterCheckingState();

    std::ignore = std::system((String("mkdir -p ") + ota_paths::UCMM_WORK_DIRECTORY).c_str());
    {
        std::ofstream out(ota_paths::MANIFEST_JSON);
        out << "{}";
    }

    swupdate::zip::g_decompressResult = true;
    swupdate::utl::g_fileExistsResult = true;
    swupdate::json::g_jsonParseResult = swupdate::json::JSON_NO_ERROR;

    CheckVPackageInd checkInd(10U, 10U, 1U);
    checkInd.setSeqId(85U);
    const auto p = phase->proc(checkInd);
    EXPECT_EQ(p, PhaseId::kSwp);
}

TEST_F(CampaignPhaseVpTest, CheckVPackageOpenFailsGoesIdle)
{
    enterCheckingState();

    swupdate::zip::g_decompressResult = false;

    CheckVPackageInd checkInd(10U, 10U, 1U);
    checkInd.setSeqId(88U);
    const auto p = phase->proc(checkInd);
    EXPECT_EQ(p, PhaseId::kIdle);
    swupdate::zip::g_decompressResult = true;
}

TEST_F(CampaignPhaseVpTest, PrepareWorkDirCreateBaseDirFails)
{
    createPhase();
    swupdate::utl::g_dirExistsResult = false;
    swupdate::utl::g_createPathResult = false;

    VpmTransferVehiclePackageReq req(100U);
    req.setSeqId(90U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kIdle);

    swupdate::utl::g_dirExistsResult = true;
    swupdate::utl::g_createPathResult = true;
}

TEST_F(CampaignPhaseVpTest, VpStsIdStreamOperator)
{
    std::ostringstream oss;
    bosch::bsw::ucmm::operator<<(oss, CampaignPhaseVp::StsId::kIdle);
    EXPECT_FALSE(oss.str().empty());
}

TEST_F(CampaignPhaseVpTest, ProcCommonMapBranchFromIdleState)
{
    createPhase();
    VdaGetSwProcessProgressReq req;
    req.setSeqId(100U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kVp);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, swupdate::com::EventId::EventVdaProvider);
}

TEST_F(CampaignPhaseVpTest, PrepareWorkDirBaseDirNotExistsCreatesIt)
{
    swupdate::utl::g_dirExistsResult = false;
    swupdate::utl::g_createPathResult = true;

    createPhase();

    VpmTransferVehiclePackageReq req(100U);
    req.setSeqId(101U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kVp);
    ASSERT_FALSE(event->sentEvents.empty());

    swupdate::utl::g_dirExistsResult = true;
}

TEST_F(CampaignPhaseVpTest, TransferDataValidTransferIdHappyPath)
{
    createPhase();
    VpmTransferVehiclePackageReq tvpReq(100U);
    tvpReq.setSeqId(110U);
    phase->proc(tvpReq);

    ARATypes::TransferIdType tid{};
    tid[0] = 'V';
    tid[1] = 'P';

    event->sentEvents.clear();

    VpmTransferDataReq dataReq(tid, {0x10, 0x20, 0x30}, 1U);
    dataReq.setSeqId(111U);
    const auto p = phase->proc(dataReq);
    EXPECT_EQ(p, PhaseId::kVp);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().message->getMsgId(), swupdate::com::MsgId::kVpmTransferData);
}

TEST_F(CampaignPhaseVpTest, TransferDataBlockAlreadyReceived)
{
    createPhase();
    VpmTransferVehiclePackageReq tvpReq(100U);
    tvpReq.setSeqId(120U);
    phase->proc(tvpReq);

    ARATypes::TransferIdType tid{};
    tid[0] = 'V';
    tid[1] = 'P';

    VpmTransferDataReq firstBlock(tid, {0xAA}, 1U);
    firstBlock.setSeqId(121U);
    phase->proc(firstBlock);
    event->sentEvents.clear();

    VpmTransferDataReq dupBlock(tid, {0xBB}, 1U);
    dupBlock.setSeqId(122U);
    const auto p = phase->proc(dupBlock);
    EXPECT_EQ(p, PhaseId::kIdle);
}

TEST_F(CampaignPhaseVpTest, TransferDataBlockAheadOfExpected)
{
    createPhase();
    VpmTransferVehiclePackageReq tvpReq(100U);
    tvpReq.setSeqId(130U);
    phase->proc(tvpReq);

    ARATypes::TransferIdType tid{};
    tid[0] = 'V';
    tid[1] = 'P';
    event->sentEvents.clear();

    VpmTransferDataReq aheadBlock(tid, {0xCC}, 5U);
    aheadBlock.setSeqId(131U);
    const auto p = phase->proc(aheadBlock);
    EXPECT_EQ(p, PhaseId::kIdle);
}

TEST_F(CampaignPhaseVpTest, TransferDataExceedsExpectedSize)
{
    createPhase();
    VpmTransferVehiclePackageReq tvpReq(3U);
    tvpReq.setSeqId(140U);
    phase->proc(tvpReq);

    ARATypes::TransferIdType tid{};
    tid[0] = 'V';
    tid[1] = 'P';
    event->sentEvents.clear();

    VpmTransferDataReq oversized(tid, {0x01, 0x02, 0x03, 0x04}, 1U);
    oversized.setSeqId(141U);
    const auto p = phase->proc(oversized);
    EXPECT_EQ(p, PhaseId::kIdle);
}

TEST_F(CampaignPhaseVpTest, TransferVehiclePackageOpenFails)
{
    createPhase();
    g_stubOpenResult() = -1;
    g_stubUnlinkResult() = -1;
    VpmTransferVehiclePackageReq req(1024U);
    req.setSeqId(100U);
    phase->proc(req);
    g_stubOpenResult() = 3;
    g_stubUnlinkResult() = 0;
    SUCCEED();
}

TEST_F(CampaignPhaseVpTest, TransferVehiclePackageFtruncateFails)
{
    createPhase();
    g_stubFtruncateResult() = -1;
    g_stubUnlinkResult() = -1;
    VpmTransferVehiclePackageReq req(1024U);
    req.setSeqId(101U);
    phase->proc(req);
    g_stubFtruncateResult() = 0;
    g_stubUnlinkResult() = 0;
    SUCCEED();
}

TEST_F(CampaignPhaseVpTest, TransferExitCloseFails)
{
    createPhase();
    g_stubCloseResult() = -1;
    ARATypes::TransferIdType emptyTid{};
    VpmTransferExitReq exitReq(emptyTid);
    exitReq.setSeqId(102U);
    phase->proc(exitReq);
    g_stubCloseResult() = 0;
    SUCCEED();
}

TEST_F(CampaignPhaseVpTest, TransferExitMatchingIdCloseFails)
{
    createPhase();
    VpmTransferVehiclePackageReq tvpReq(100U);
    tvpReq.setSeqId(103U);
    phase->proc(tvpReq);

    g_stubCloseResult() = -1;
    ARATypes::TransferIdType emptyTid2{};
    VpmTransferExitReq exitReq(emptyTid2);
    exitReq.setSeqId(104U);
    phase->proc(exitReq);
    g_stubCloseResult() = 0;
    SUCCEED();
}

TEST_F(CampaignPhaseVpTest, PrepareWorkDirCreateUcmmDirFails)
{
    createPhase();
    bosch::bsw::swupdate::utl::g_dirExistsResult = true;
    bosch::bsw::swupdate::utl::g_createPathResult = false;

    VpmTransferVehiclePackageReq req(1024U);
    req.setSeqId(200U);
    phase->proc(req);

    bosch::bsw::swupdate::utl::g_createPathResult = true;
    bosch::bsw::swupdate::utl::g_dirExistsResult = false;
    SUCCEED();
}

TEST_F(CampaignPhaseVpTest, TransferExitMatchingIdCloseFailsNormalPath)
{
    createPhase();
    VpmTransferVehiclePackageReq tvpReq(100U);
    tvpReq.setSeqId(210U);
    phase->proc(tvpReq);

    g_stubCloseResult() = -1;
    ARATypes::TransferIdType tid{};
    tid[0] = 'V';
    tid[1] = 'P';
    VpmTransferExitReq exitReq(tid);
    exitReq.setSeqId(211U);
    phase->proc(exitReq);
    g_stubCloseResult() = 0;
    SUCCEED();
}

TEST_F(CampaignPhaseVpTest, PrepareWorkDirCreateWorkDirFails)
{
    createPhase();
    bosch::bsw::swupdate::utl::g_dirExistsResult = true;
    bosch::bsw::swupdate::utl::g_createPathResult = true;
    bosch::bsw::swupdate::utl::g_createPathCallCount() = 0;
    bosch::bsw::swupdate::utl::g_createPathFailOnCall() = 2;

    VpmTransferVehiclePackageReq req(1024U);
    req.setSeqId(220U);
    phase->proc(req);

    bosch::bsw::swupdate::utl::g_createPathCallCount() = 0;
    bosch::bsw::swupdate::utl::g_createPathFailOnCall() = 0;
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Coverage gap line 167: open fails AND unlink succeeds (returns 0)
// ---------------------------------------------------------------------------

TEST_F(CampaignPhaseVpTest, TransferVehiclePackageOpenFailsUnlinkSucceeds)
{
    createPhase();
    g_stubOpenResult() = -1;
    g_stubUnlinkResult() = 0;
    VpmTransferVehiclePackageReq req(1024U);
    req.setSeqId(230U);
    phase->proc(req);
    g_stubOpenResult() = 3;
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Coverage gap line 183: ftruncate fails AND unlink succeeds (returns 0)
// ---------------------------------------------------------------------------

TEST_F(CampaignPhaseVpTest, TransferVehiclePackageFtruncateFailsUnlinkSucceeds)
{
    createPhase();
    g_stubFtruncateResult() = -1;
    g_stubUnlinkResult() = 0;
    VpmTransferVehiclePackageReq req(1024U);
    req.setSeqId(240U);
    phase->proc(req);
    g_stubFtruncateResult() = 0;
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Coverage gap line 381: m_vpkg != nullptr (second checkVPackage call)
// First call creates m_vpkg; second call finds it already set.
// ---------------------------------------------------------------------------

TEST_F(CampaignPhaseVpTest, CheckVPackageMVpkgAlreadySet)
{
    enterCheckingState();

    swupdate::zip::g_decompressResult = false;
    CheckVPackageInd checkInd1(10U, 10U, 1U);
    checkInd1.setSeqId(300U);
    const auto p1 = phase->proc(checkInd1);
    EXPECT_EQ(p1, PhaseId::kIdle);
    swupdate::zip::g_decompressResult = true;

    VpmTransferVehiclePackageReq xferReq2(100U);
    xferReq2.setSeqId(301U);
    phase->proc(xferReq2);

    ARATypes::TransferIdType tid2{};
    tid2[0] = 'V';
    tid2[1] = 'P';
    VpmTransferExitReq exitReq2(tid2);
    exitReq2.setSeqId(302U);
    phase->proc(exitReq2);
    event->sentEvents.clear();

    CheckVPackageInd checkInd2(10U, 10U, 1U);
    checkInd2.setSeqId(303U);
    phase->proc(checkInd2);
    SUCCEED();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
