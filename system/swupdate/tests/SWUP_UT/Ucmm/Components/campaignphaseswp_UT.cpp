

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         tests/SWUP_UT/Ucmm/Components/campaignphaseactivate_UT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include "typesdefine.hpp"
#include "aratypes.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "monkey.hpp"
#include "componentParameterRef.hpp"
#include "commonconst.hpp"
#include "campaignphaseswp.hpp"
#include "persistence.hpp"
#include "fileUtility.hpp"
#include "ucmmpath.hpp"
#include "functionmanager.hpp"
#include "funccampaign.hpp"
#include "requesterprovider.hpp"
#include "vehiclepackage.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw;
using namespace bosch::bsw::swupdate::per;

// Test fixture for CampaignPhaseSwp class
class CampaignPhaseSwpTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        STUB;
        // prepare vehiclepackage file
        if (swupdate::utl::dirExists(ota_paths::UCMM_WORK_DIRECTORY)) {
            swupdate::utl::deleteAllFiles(ota_paths::UCMM_WORK_DIRECTORY);
        }

        swupdate::utl::createPath(vpkgfile.c_str());
        swupdate::utl::copyFile(srcfile.c_str(), vpkgfile.c_str());

        // Set up any necessary objects or variables
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        persistence = std::make_shared<JsonPersistence>(String("./ucmm.db"));
        paraRef = new ComponentParameterRef{logger, persistence, dataMgr};
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
        stepMgr = std::make_shared<StepMgr>(*paraRef);
        subMgr = std::make_shared<SubMgr>(*paraRef);

        expectedBytes = 707;
        receivedBytes = 707;
        expectedBlock = 10;

        vpkg = std::make_unique<VPkg>(*paraRef, pkgMgr, *stepMgr, *subMgr, transferId, expectedBytes, receivedBytes, expectedBlock);

        vdaProvider = std::make_unique<VdaProviderTester>(*paraRef, std::make_unique<Event>(EventId::EventVdaProvider));
        vdaProvider->start();

        ucmmProvider = std::make_unique<UcmmProviderTester>(*paraRef, std::make_unique<Event>(EventId::EventUcmmProvider));
        ucmmProvider->start();

        functionManager = std::make_unique<FunctionManager>(*paraRef, std::make_unique<Event>(EventId::EventFunctionManager));

        swp = std::make_unique<CampaignPhaseSwp>(*paraRef, functionManager->getEvent(), pkgMgr, *stepMgr, *subMgr);
        functionManager->start();
    }

    void TearDown() override
    {
        STUB;
        // Clean up any objects or variables
        functionManager->stop();
        vdaProvider->stop();
        ucmmProvider->stop();
        dataMgr.reset();
        logger.reset();
        pkgMgr.reset();
        stepMgr.reset();
        subMgr.reset();
        persistence.reset();
        delete paraRef;
    }
    ARATypes::TransferIdType transferId{{1}};
    UInt64 expectedBytes;
    UInt64 receivedBytes;
    UInt64 expectedBlock;

    ComponentParameterRef* paraRef;
    DataMgr::Ptr dataMgr{nullptr};
    Logger::Ptr logger{nullptr};
    PkgMgr::Ptr pkgMgr{nullptr};
    std::shared_ptr<StepMgr> stepMgr{nullptr};
    std::shared_ptr<SubMgr> subMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    std::unique_ptr<CampaignPhaseSwp> swp{nullptr};
    FunctionManager::Ptr functionManager{nullptr};
    VdaProviderTester::Ptr vdaProvider{nullptr};
    VPkg::Ptr vpkg{nullptr};
    UcmmProviderTester::Ptr ucmmProvider{nullptr};

    String srcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehiclepkg"};
    String vpkgfile{ota_paths::UCMM_WORK_DIRECTORY + "/vehiclepkg"};
};

TEST_F(CampaignPhaseSwpTest, proc_nohandler)
{
    ARATypes::TransferIdType tid{{1}};
    VpmTransferVehiclePackageRes msg(std::move(tid));
    PhaseId phaseId = swp->proc(msg);
    ASSERT_EQ(phaseId, PhaseId::kError);
}

TEST_F(CampaignPhaseSwpTest, setWaitReady)
{
    UCMIdentifierType ucm{"UCM1"};
    swp->setWaitReady(ucm);
    ASSERT_EQ(swp->m_readyMap.size(), 1);
}

TEST_F(CampaignPhaseSwpTest, getWaitReady)
{
    UCMIdentifierType ucm{"UCM1"};
    swp->setWaitReady(ucm);
    UInt32 s = swp->getWaitReady(ucm);
    ASSERT_EQ(s, 0);
}

TEST_F(CampaignPhaseSwpTest, setSeqIdCnt)
{
    swp->setSeqIdCnt(0);
    swp->setSeqIdCnt(1);
    swp->setSeqIdCnt(100);

    ASSERT_EQ(swp->m_seqIdCntMap.size(), 3);
}

TEST_F(CampaignPhaseSwpTest, getSeqIdCnt)
{
    swp->setSeqIdCnt(0);
    swp->setSeqIdCnt(1);
    swp->setSeqIdCnt(1);

    int16_t seqid0 = swp->getSeqIdCnt(0);
    ASSERT_EQ(seqid0, 0);

    int16_t seqid1 = swp->getSeqIdCnt(1);
    ASSERT_EQ(seqid1, 1);
}

TEST_F(CampaignPhaseSwpTest, setSeqIdRoot)
{
    swp->setSeqIdRoot(0, 1001);
    swp->setSeqIdRoot(1, 1001);
    ASSERT_EQ(swp->m_seqIdRootMap.size(), 2);
}

TEST_F(CampaignPhaseSwpTest, getSeqIdRoot)
{
    swp->setSeqIdRoot(0, 1001);
    swp->setSeqIdRoot(1, 1002);

    swupdate::com::SeqId rootid = swp->getSeqIdRoot(0);
    ASSERT_EQ(rootid, 1001);
    rootid = swp->getSeqIdRoot(1);
    ASSERT_EQ(rootid, 1002);
}

TEST_F(CampaignPhaseSwpTest, stepProc_isUcmStepCompletedForStepCheck_false)
{
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);

    swp->m_transferMgr = swp->buildTransferMgr();

    swp->m_stepMgr.m_vehicleRolloutSteps[static_cast<std::uint64_t>(swp->m_stepMgr.m_rolloutStepCount)].m_ucm_processing.clear();

    bool ended = swp->stepProc(StepMgr::StepCheck::kCurrent, "UCM1", "app_1");
    ASSERT_FALSE(ended);
}

TEST_F(CampaignPhaseSwpTest, stepProc_sublist_zero)
{
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);

    swp->m_transferMgr = swp->buildTransferMgr();

    swp->m_subMgr.m_campaignSubList.clear();

    bool ended = swp->stepProc(StepMgr::StepCheck::kCurrent, "UCM1", "app_1");
    ASSERT_FALSE(ended);
}

TEST_F(CampaignPhaseSwpTest, processSwPackageList_not_parallel)
{
    // for ut 100% coverage
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);
    Vector<SoftwarePackageName> proclist{"UCM1", "UCM2"};
    swp->m_transferMgr = swp->buildTransferMgr();
    swp->m_transferMgr->m_startedProcess = true;
    swp->m_parallel = false;
    swp->m_safeToUpdate = true;
    swp->m_approved = true;
    swp->processSwPackageList(proclist);
}

TEST_F(CampaignPhaseSwpTest, processSwPackageList_not_parallel_suspended)
{
    // for ut 100% coverage
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);
    Vector<SoftwarePackageName> proclist{"UCM1", "UCM2"};
    swp->m_transferMgr = swp->buildTransferMgr();
    swp->m_transferMgr->m_startedProcess = true;
    swp->m_parallel = false;
    swp->m_safeToUpdate = false;
    swp->m_approved = true;
    swp->processSwPackageList(proclist);
}

TEST_F(CampaignPhaseSwpTest, approveProc_safeToUpdate_true)
{
    // for ut 100% coverage
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);

    swp->m_stepMgr.m_vehicleRolloutSteps.clear();
    swp->approveProc(CampaignStateType::kProcessing);
}

TEST_F(CampaignPhaseSwpTest, allStepDoneProc_busy)
{
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);

    swp->m_subMgr.m_campaignSubList["UCM1"] = PackageManagerStatusType::kBusy;
    result = swp->allStepDoneProc();
    ASSERT_FALSE(result);
}

TEST_F(CampaignPhaseSwpTest, campaignCmpVp_working)
{
    CampaignCmpVpInd reqmsg;
    swp->m_safeToUpdate = true;
    swp->m_approved = true;
    PhaseId phase = swp->campaignCmpVp(reqmsg);
    ASSERT_EQ(phase, PhaseId::kSwp);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kWorking);
}

TEST_F(CampaignPhaseSwpTest, vpmTransferStart_msg_type_error)
{
    // wrong message type
    UcmTransferDataRes resmsg("UCM1");
    swp->vpmTransferStart(resmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
    ASSERT_EQ(ucmmProvider->errorCode, ErrorCode::WrongMessageType);
}

TEST_F(CampaignPhaseSwpTest, vpmTransferStart_not_requested_name)
{
    SwNameType name = "notexistucm";
    VpmTransferStartReq reqmsg{std::move(name)};
    swp->m_transferMgr = swp->buildTransferMgr();
    swp->vpmTransferStart(reqmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseSwpTest, pmTransferStart_msg_type_error)
{
    // wrong message type
    UcmTransferDataRes resmsg("UCM1");
    swp->pmTransferStart(resmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
    ASSERT_EQ(ucmmProvider->errorCode, ErrorCode::WrongMessageType);
}

TEST_F(CampaignPhaseSwpTest, pmTransferStart_errormsg)
{
    ARATypes::TransferIdType tid{{1}};
    UcmTransferStartRes resmsg("UCM1", std::move(tid));
    resmsg.setErrCode(ErrorCode::InsufficientMemory);
    swp->pmTransferStart(resmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseSwpTest, vpmTransferData_wrong_msg_type)
{
    // wrong message type
    ARATypes::TransferIdType tid{{1}};
    UcmTransferStartRes resmsg("UCM1", std::move(tid));
    swp->vpmTransferData(resmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
    ASSERT_EQ(ucmmProvider->errorCode, ErrorCode::WrongMessageType);
}

TEST_F(CampaignPhaseSwpTest, vpmTransferData_not_kSwp)
{
    ARATypes::TransferIdType tid{{1}};
    ARATypes::ByteVectorType data{1};
    std::uint64_t blockCounter = 1;
    VpmTransferDataReq reqmsg{std::move(tid), std::move(data), std::move(blockCounter)};
    swp->vpmTransferData(reqmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseSwpTest, vpmTransferData_not_xferring)
{
    ARATypes::TransferIdType tid{{1}};
    ARATypes::ByteVectorType data{1};
    std::uint64_t blockCounter = 1;
    VpmTransferDataReq reqmsg{std::move(tid), std::move(data), std::move(blockCounter)};

    SwNameType name = "MyPackage";
    String ucmid = "123456";
    SwpVer version = "1.0";
    SwpSize size = 10.0;
    bool result = swp->m_pkgMgr->regSwp(name, ucmid, version, size);
    ASSERT_TRUE(result);

    swp->m_transferMgr = swp->buildTransferMgr();

    result = swp->m_pkgMgr->setTransferId(name, tid);
    ASSERT_TRUE(result);

    swp->vpmTransferData(reqmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseSwpTest, pmTransferData_wrong_message_type)
{
    // wrong message type
    SwNameType name = "notexistucm";
    VpmTransferStartReq reqmsg{std::move(name)};
    swp->pmTransferData(reqmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
    ASSERT_EQ(ucmmProvider->errorCode, ErrorCode::WrongMessageType);
}

TEST_F(CampaignPhaseSwpTest, pmTransferData_errormsg)
{
    UcmTransferDataRes resmsg("UCM1");
    resmsg.setErrCode(ErrorCode::InsufficientMemory);
    swp->pmTransferData(resmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseSwpTest, vpmTransferExit_wrong_msg_type)
{
    // wrong message type
    SwNameType name = "notexistucm";
    VpmTransferStartReq reqmsg{std::move(name)};
    swp->vpmTransferExit(reqmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
    ASSERT_EQ(ucmmProvider->errorCode, ErrorCode::WrongMessageType);
}

TEST_F(CampaignPhaseSwpTest, vpmTransferExit_not_kSwp)
{
    ARATypes::TransferIdType tid{{1}};
    VpmTransferExitReq reqmsg{std::move(tid)};
    swp->vpmTransferExit(reqmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseSwpTest, vpmTransferExit_not_xferring)
{
    ARATypes::TransferIdType tid{{1}};
    VpmTransferExitReq reqmsg{std::move(tid)};

    SwNameType name = "MyPackage";
    String ucmid = "123456";
    SwpVer version = "1.0";
    SwpSize size = 10.0;
    bool result = swp->m_pkgMgr->regSwp(name, ucmid, version, size);
    ASSERT_TRUE(result);

    swp->m_transferMgr = swp->buildTransferMgr();

    result = swp->m_pkgMgr->setTransferId(name, tid);
    ASSERT_TRUE(result);

    swp->vpmTransferExit(reqmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseSwpTest, pmTransferExit_wrong_msg_type)
{
    // wrong message type
    SwNameType name = "notexistucm";
    VpmTransferStartReq reqmsg{std::move(name)};
    swp->pmTransferExit(reqmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
    ASSERT_EQ(ucmmProvider->errorCode, ErrorCode::WrongMessageType);
}

TEST_F(CampaignPhaseSwpTest, pmTransferExit_errormsg)
{
    UcmTransferExitRes resmsg("UCM1");
    resmsg.setErrCode(ErrorCode::InsufficientMemory);
    swp->pmTransferExit(resmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseSwpTest, pmProcessSwPackage_wrong_msg_type)
{
    // for ut 100% coverage
    // wrong message type
    UcmTransferExitRes resmsg("UCM1");
    PhaseId phase = swp->pmProcessSwPackage(resmsg);
    ASSERT_EQ(phase, PhaseId::kSwp);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kWorking);
}

TEST_F(CampaignPhaseSwpTest, pmProcessSwPackage_errormsg)
{
    // for ut 100% coverage
    UcmProcessSwPackageRes resmsg("UCM1");
    resmsg.setErrCode(ErrorCode::InsufficientMemory);
    PhaseId phase = swp->pmProcessSwPackage(resmsg);
    ASSERT_EQ(phase, PhaseId::kSwp);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kWorking);
}

TEST_F(CampaignPhaseSwpTest, pmProcessSwPackage_isAllStepDone_false)
{
    // for ut 100% coverage
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);

    swp->m_transferMgr = swp->buildTransferMgr();

    ARATypes::TransferIdType tid1{{1}};
    result = swp->m_pkgMgr->setTransferId("app_1", tid1);
    ASSERT_TRUE(result);

    ARATypes::TransferIdType tid2{{2}};
    result = swp->m_pkgMgr->setTransferId("app_2", tid2);
    ASSERT_TRUE(result);

    UcmProcessSwPackageRes resmsg1("UCM1");
    SeqId seqid1 = functionManager->getEvent().setMsgId(resmsg1);
    swp->setSeqIdTid(seqid1, tid1);

    UcmProcessSwPackageRes resmsg2("UCM2");
    SeqId seqid2 = functionManager->getEvent().setMsgId(resmsg2);
    swp->setSeqIdTid(seqid2, tid2);

    // complete transfer
    swp->m_transferMgr->xferCompleted(tid1);
    swp->m_transferMgr->xferCompleted(tid2);
    swp->stepProc(StepMgr::StepCheck::kXferDone, std::move(tid1));
    swp->stepProc(StepMgr::StepCheck::kXferDone, std::move(tid2));

    PhaseId phase = swp->pmProcessSwPackage(resmsg1);
    ASSERT_EQ(phase, PhaseId::kSwp);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kWorking);

    // isAllStepDone false
    swp->m_stepMgr.m_running = 10;

    phase = swp->pmProcessSwPackage(resmsg2);
    ASSERT_EQ(phase, PhaseId::kSwp);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kWorking);
}

TEST_F(CampaignPhaseSwpTest, pmProcessSwPackage_allStepDoneProc_false)
{
    // for ut 100% coverage
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);

    swp->m_transferMgr = swp->buildTransferMgr();

    ARATypes::TransferIdType tid1{{1}};
    result = swp->m_pkgMgr->setTransferId("app_1", tid1);
    ASSERT_TRUE(result);

    ARATypes::TransferIdType tid2{{2}};
    result = swp->m_pkgMgr->setTransferId("app_2", tid2);
    ASSERT_TRUE(result);

    UcmProcessSwPackageRes resmsg1("UCM1");
    SeqId seqid1 = functionManager->getEvent().setMsgId(resmsg1);
    swp->setSeqIdTid(seqid1, tid1);

    UcmProcessSwPackageRes resmsg2("UCM2");
    SeqId seqid2 = functionManager->getEvent().setMsgId(resmsg2);
    swp->setSeqIdTid(seqid2, tid2);

    // complete transfer
    swp->m_transferMgr->xferCompleted(tid1);
    swp->m_transferMgr->xferCompleted(tid2);
    swp->stepProc(StepMgr::StepCheck::kXferDone, std::move(tid1));
    swp->stepProc(StepMgr::StepCheck::kXferDone, std::move(tid2));

    PhaseId phase = swp->pmProcessSwPackage(resmsg1);
    ASSERT_EQ(phase, PhaseId::kSwp);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kWorking);

    // allStepDoneProc false
    swp->m_subMgr.m_campaignSubList["UCM1"] = PackageManagerStatusType::kBusy;

    phase = swp->pmProcessSwPackage(resmsg2);
    ASSERT_EQ(phase, PhaseId::kSwp);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kWaitReady);
}

TEST_F(CampaignPhaseSwpTest, vpmDeleteTransfer_wrong_msg_type)
{
    // wrong message type
    UcmTransferExitRes resmsg("UCM1");
    PhaseId phase = swp->vpmDeleteTransfer(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kIdle);
}

TEST_F(CampaignPhaseSwpTest, vpmDeleteTransfer_not_kSwp)
{
    ARATypes::TransferIdType tid{{1}};
    VpmDeleteTransferReq reqmsg{std::move(tid)};
    swp->vpmDeleteTransfer(reqmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseSwpTest, vpmDeleteTransfer_not_xferring)
{
    ARATypes::TransferIdType tid{{1}};
    VpmDeleteTransferReq reqmsg{std::move(tid)};

    SwNameType name = "MyPackage";
    String ucmid = "123456";
    SwpVer version = "1.0";
    SwpSize size = 10.0;
    bool result = swp->m_pkgMgr->regSwp(name, ucmid, version, size);
    ASSERT_TRUE(result);

    result = swp->m_pkgMgr->setTransferId(name, tid);
    ASSERT_TRUE(result);

    swp->vpmDeleteTransfer(reqmsg);
}

TEST_F(CampaignPhaseSwpTest, pmDeleteTransfer)
{
    UcmDeleteTransferRes resmsg("UCM1");
    swp->pmDeleteTransfer(resmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_FALSE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseSwpTest, pmDeleteTransfer_wrong_msg_type)
{
    // wrong message type
    UcmTransferExitRes resmsg("UCM1");
    PhaseId phase = swp->pmDeleteTransfer(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kIdle);
}

TEST_F(CampaignPhaseSwpTest, pmDeleteTransfer_errormsg)
{
    UcmDeleteTransferRes resmsg("UCM1");
    resmsg.setErrCode(ErrorCode::InsufficientMemory);
    swp->pmDeleteTransfer(resmsg);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseSwpTest, vdaGetSwProcessProgress_wrong_msg_type)
{
    // wrong message type
    UcmTransferExitRes resmsg("UCM1");
    PhaseId phase = swp->vdaGetSwProcessProgress(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kIdle);
}

TEST_F(CampaignPhaseSwpTest, vdaGetSwProcessProgress)
{
    swp->m_transferMgr = swp->buildTransferMgr();
    ARATypes::TransferIdType tid{{1}};
    swp->m_transferMgr->m_processingMap[tid] = true;
    std::unique_ptr<VdaGetSwProcessProgressReq> msgPtr = std::make_unique<VdaGetSwProcessProgressReq>();
    PhaseId phase = swp->vdaGetSwProcessProgress(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, pmGetSwProcessProgress_wrong_msg_type)
{
    // wrong message type
    UcmTransferExitRes resmsg("UCM1");
    PhaseId phase = swp->pmGetSwProcessProgress(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kIdle);
}

TEST_F(CampaignPhaseSwpTest, pmGetSwProcessProgress)
{
    swp->m_transferMgr = swp->buildTransferMgr();
    UInt32 progress = 60;
    UcmGetSwProcessProgressRes resmsg("UCM1", std::move(progress));
    resmsg.setSeqId(0);
    swp->setSeqIdRoot(1, 0);
    swp->setSeqIdCnt(0);
    PhaseId phase = swp->pmGetSwProcessProgress(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, pmGetSwProcessProgress_getSeqIdCnt_false)
{
    swp->m_transferMgr = swp->buildTransferMgr();
    UInt32 progress = 60;
    UcmGetSwProcessProgressRes resmsg("UCM1", std::move(progress));
    PhaseId phase = swp->pmGetSwProcessProgress(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, vpmCancel_wrong_msg_type)
{
    // wrong message type
    UcmTransferExitRes resmsg("UCM1");
    PhaseId phase = swp->vpmCancel(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kIdle);
}

TEST_F(CampaignPhaseSwpTest, vpmCancel_pkgtypeerror)
{
    ARATypes::TransferIdType tid{{1}};
    VpmCancelReq resmsg(std::move(tid));
    PhaseId phase = swp->vpmCancel(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseSwpTest, vpmCancel_normal)
{
    SwNameType name = "MyPackage";
    String ucmid = "123456";
    SwpVer version = "1.0";
    SwpSize size = 10.0;
    bool result = swp->m_pkgMgr->regSwp(name, ucmid, version, size);
    ASSERT_TRUE(result);

    ARATypes::TransferIdType tid{{1}};
    result = swp->m_pkgMgr->setTransferId(name, tid);
    ASSERT_TRUE(result);

    VpmCancelReq resmsg(std::move(tid));
    PhaseId phase = swp->vpmCancel(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, vpmRevert)
{
    VpmRevertReq reqmsg;
    PhaseId phase = swp->vpmRevert(reqmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, pmCurrentStatus_wrong_msg_type)
{
    // wrong message type
    UcmTransferExitRes resmsg("UCM1");
    PhaseId phase = swp->pmCurrentStatus(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kIdle);
}

TEST_F(CampaignPhaseSwpTest, pmCurrentStatus)
{
    swp->m_subMgr.m_campaignSubList["UCM1"] = PackageManagerStatusType::kBusy;
    ARATypes::PackageManagerStatusType currenstatus{ARATypes::PackageManagerStatusType::kActivated};
    UcmCurrentStatusInd resmsg("UCM1", std::move(currenstatus));
    PhaseId phase = swp->pmCurrentStatus(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(swp->m_subMgr.m_campaignSubList["UCM1"], ARATypes::PackageManagerStatusType::kActivated);
}

TEST_F(CampaignPhaseSwpTest, pmCurrentStatusWr_wrong_msg_type)
{
    // wrong message type
    UcmTransferExitRes resmsg("UCM1");
    PhaseId phase = swp->pmCurrentStatusWr(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kIdle);
}

TEST_F(CampaignPhaseSwpTest, pmCurrentStatusWr)
{
    swp->m_subMgr.m_campaignSubList["UCM1"] = PackageManagerStatusType::kBusy;
    ARATypes::PackageManagerStatusType currenstatus{ARATypes::PackageManagerStatusType::kActivated};
    UcmCurrentStatusInd resmsg("UCM1", std::move(currenstatus));
    PhaseId phase = swp->pmCurrentStatusWr(resmsg);
    ASSERT_EQ(phase, PhaseId::kActivating);
    ASSERT_EQ(swp->m_subMgr.m_campaignSubList["UCM1"], ARATypes::PackageManagerStatusType::kActivated);
}

TEST_F(CampaignPhaseSwpTest, pmCurrentStatusWr_getWaitReady_false)
{
    UCMIdentifierType ucm1{"UCM1"};
    UCMIdentifierType ucm2{"UCM2"};
    swp->setWaitReady(ucm1);
    swp->setWaitReady(ucm2);
    swp->m_subMgr.m_campaignSubList["UCM1"] = PackageManagerStatusType::kBusy;
    ARATypes::PackageManagerStatusType currenstatus{ARATypes::PackageManagerStatusType::kActivated};
    UcmCurrentStatusInd resmsg("UCM1", std::move(currenstatus));
    PhaseId phase = swp->pmCurrentStatusWr(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(swp->m_subMgr.m_campaignSubList["UCM1"], ARATypes::PackageManagerStatusType::kActivated);
}

TEST_F(CampaignPhaseSwpTest, vdaDriverApproval_wrong_msg_type)
{
    // wrong message type
    UcmTransferExitRes resmsg("UCM1");
    PhaseId phase = swp->vdaDriverApproval(resmsg);
    ASSERT_EQ(phase, PhaseId::kSwp);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kApproving);
}

TEST_F(CampaignPhaseSwpTest, vdaDriverApproval_msgerror)
{
    bool approval_status = true;
    ARATypes::SafetyStatesVectorType safety_states{ARATypes::SafetyStatesType::Safe};
    auto msgPtr = std::make_unique<VdaDriverApprovalReq>(std::move(approval_status), std::move(safety_states));
    msgPtr->setErrCode(ErrorCode::InsufficientMemory);
    swp->vdaDriverApproval(*msgPtr);
    sleep(2);
    ASSERT_TRUE(vdaProvider->recvRes);
    ASSERT_TRUE(vdaProvider->isErrorMsg);
}

TEST_F(CampaignPhaseSwpTest, vdaDriverApproval_empty_state)
{
    bool approval_status = true;
    ARATypes::SafetyStatesVectorType safety_states{};
    auto msgPtr = std::make_unique<VdaDriverApprovalReq>(std::move(approval_status), std::move(safety_states));
    PhaseId phase = swp->vdaDriverApproval(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kSwp);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kApproving);
}

TEST_F(CampaignPhaseSwpTest, vdaDriverApproval_started_process)
{
    swp->m_safeToUpdate = false;
    swp->m_approved = true;
    ASSERT_TRUE(swp->isSuspended());

    // for setup m_stepMgr
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);

    swp->m_transferMgr = swp->buildTransferMgr();

    swp->m_transferMgr->m_startedProcess = true;

    bool approval_status = true;
    ARATypes::SafetyStatesVectorType safety_states{ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe};

    auto msgPtr = std::make_unique<VdaDriverApprovalReq>(std::move(approval_status), std::move(safety_states));
    PhaseId phase = swp->vdaDriverApproval(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kSwp);
    //ASSERT_FALSE(swp->isSuspended());
}

TEST_F(CampaignPhaseSwpTest, vsmSafetyState_wrong_msg_type)
{
    // wrong message type
    UcmTransferExitRes resmsg("UCM1");
    PhaseId phase = swp->vsmSafetyState(resmsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(swp->m_stsId, CampaignPhaseSwp::StsId::kIdle);
}

TEST_F(CampaignPhaseSwpTest, vsmSafetyState_mesgerror)
{
    ARATypes::SafetyStatesVectorType safety_states{ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe};

    auto msgPtr = std::make_unique<VsmSafetyStateReq>(std::move(safety_states));
    msgPtr->setErrCode(ErrorCode::InsufficientMemory);
    PhaseId phase = swp->vsmSafetyState(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseSwpTest, vsmSafetyState_suspended_going)
{
    swp->m_safeToUpdate = false;
    swp->m_approved = true;
    ASSERT_TRUE(swp->isSuspended());

    // for setup m_stepMgr
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);

    swp->m_transferMgr = swp->buildTransferMgr();

    ARATypes::SafetyStatesVectorType safety_states{ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe};

    auto msgPtr = std::make_unique<VsmSafetyStateReq>(std::move(safety_states));
    PhaseId phase = swp->vsmSafetyState(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kSwp);
    ASSERT_FALSE(swp->isSuspended());
}

TEST_F(CampaignPhaseSwpTest, vsmSafetyState_started_process)
{
    swp->m_safeToUpdate = false;
    swp->m_approved = true;
    ASSERT_TRUE(swp->isSuspended());

    // for setup m_stepMgr
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);

    swp->m_transferMgr = swp->buildTransferMgr();

    swp->m_transferMgr->m_startedProcess = true;

    ARATypes::SafetyStatesVectorType safety_states{ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe};

    auto msgPtr = std::make_unique<VsmSafetyStateReq>(std::move(safety_states));
    PhaseId phase = swp->vsmSafetyState(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kSwp);
    ASSERT_FALSE(swp->isSuspended());
}

TEST_F(CampaignPhaseSwpTest, vsmSafetyState_suspended_approving)
{
    swp->m_safeToUpdate = true;
    swp->m_approved = true;
    ASSERT_FALSE(swp->isSuspended());

    // for setup m_stepMgr
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);

    swp->m_transferMgr = swp->buildTransferMgr();

    // not enough states, so suspended
    ARATypes::SafetyStatesVectorType safety_states{ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe};

    auto msgPtr = std::make_unique<VsmSafetyStateReq>(std::move(safety_states));
    PhaseId phase = swp->vsmSafetyState(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kSwp);
    ASSERT_TRUE(swp->isSuspended());
}

TEST_F(CampaignPhaseSwpTest, requestedPackageReq_not_parallel)
{
    // for ut 100% coverage
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);
    swp->m_transferMgr = swp->buildTransferMgr();
    swp->m_parallel = false;
    swp->requestedPackageReq();
}

TEST_F(CampaignPhaseSwpTest, checkNeedRsv_isExistSwp_false)
{
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);
    swp->m_transferMgr = swp->buildTransferMgr();

    result = swp->checkNeedRsv("UCM10");
    ASSERT_TRUE(result);
}

TEST_F(CampaignPhaseSwpTest, campaignStateReq_state_false)
{
    // for ut 100% coverage
    bool result = vpkg->openVehiclePackage();
    ASSERT_TRUE(result);
    swp->m_transferMgr = swp->buildTransferMgr();
    swp->campaignStateReq(static_cast<CampaignStateType>(100));
}

TEST_F(CampaignPhaseSwpTest, pmGetUpgradeResult_wrong_msg_type)
{
    // wrong message type
    SwNameType name = "notexistucm";
    VpmTransferStartReq reqmsg{std::move(name)};
    PhaseId phase = swp->pmGetUpgradeResult(reqmsg);
    sleep(1);
    ASSERT_FALSE(ucmmProvider->recvRes);
    ASSERT_EQ(phase, PhaseId::kSwp);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
