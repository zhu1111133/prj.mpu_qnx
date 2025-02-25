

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

/// @file         tests/SWUP_UT/Ucmm/Components/campaignphasevp_UT.cpp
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
#include "campaignphasevp.hpp"
#include "persistence.hpp"
#include "fileUtility.hpp"
#include "ucmmpath.hpp"
#include "functionmanager.hpp"
#include "funccampaign.hpp"
#include "requesterprovider.hpp"
#include "stub.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw;
using namespace bosch::bsw::swupdate::per;

int unlink_stub(const char* path)
{
    return 0;
}

int unlink_not_ok_stub(const char* path)
{
    return 1;
}

int close_stub(int fd)
{
    return 0;
}

// Test fixture for CampaignPhaseVp class
class CampaignPhaseVpTest : public ::testing::Test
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

        vdaProvider = std::make_unique<VdaProviderTester>(*paraRef, std::make_unique<Event>(EventId::EventVdaProvider));
        vdaProvider->start();

        ucmmProvider = std::make_unique<UcmmProviderTester>(*paraRef, std::make_unique<Event>(EventId::EventUcmmProvider));
        ucmmProvider->start();

        functionManager = std::make_unique<FunctionManager>(*paraRef, std::make_unique<Event>(EventId::EventFunctionManager));

        vp = std::make_unique<CampaignPhaseVp>(*paraRef, functionManager->getEvent(), functionManager->m_pkgMgr, *stepMgr, *subMgr);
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

    ComponentParameterRef* paraRef;
    DataMgr::Ptr dataMgr{nullptr};
    Logger::Ptr logger{nullptr};
    PkgMgr::Ptr pkgMgr{nullptr};
    std::shared_ptr<StepMgr> stepMgr{nullptr};
    std::shared_ptr<SubMgr> subMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    std::unique_ptr<CampaignPhaseVp> vp{nullptr};
    FunctionManager::Ptr functionManager{nullptr};
    VdaProviderTester::Ptr vdaProvider{nullptr};
    UcmmProviderTester::Ptr ucmmProvider{nullptr};

    String srcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehiclepkg"};
    String vpkgfile{ota_paths::UCMM_WORK_DIRECTORY + "/vehiclepkg"};
};

TEST_F(CampaignPhaseVpTest, proc_nohandler)
{
    VdaDriverApprovalRes msg;
    PhaseId phaseId = vp->proc(msg);
    ASSERT_EQ(phaseId, PhaseId::kError);
}

TEST_F(CampaignPhaseVpTest, proc_common_handler)
{
    ARATypes::CampaignHistoryType history;
    UcmGetHistoryRes msg(std::move(history));
    PhaseId phaseId = vp->proc(msg);
    ASSERT_EQ(phaseId, PhaseId::kVp);
}

TEST_F(CampaignPhaseVpTest, transferVehiclePackage_wrong_msg_type)
{
    // wrong message type
    VdaDriverApprovalRes msg;
    PhaseId phase = vp->transferVehiclePackage(msg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
    ASSERT_EQ(ucmmProvider->errorCode, ErrorCode::WrongMessageType);
}

TEST_F(CampaignPhaseVpTest, transferVehiclePackage_prepareWorkDir_fail)
{
    vp->m_baseDir = "/lib/unit_test";  // set a no permission base folder
    UInt64 pakcageSize{1024};
    VpmTransferVehiclePackageReq msg(std::move(pakcageSize));
    PhaseId phase = vp->transferVehiclePackage(msg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, transferVehiclePackage_openfile_fail)
{
    vp->m_vpkgFilePath = "/lib/vehiclepkg";  // open vpkgFile failed
    UInt64 pakcageSize{1024};
    VpmTransferVehiclePackageReq msg(std::move(pakcageSize));
    PhaseId phase = vp->transferVehiclePackage(msg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, transferVehiclePackage_openfile_fail_unlinkok)
{
    vp->m_vpkgFilePath = "/lib/vehiclepkg";  // open vpkgFile failed

    // set the unlink stub
    Stub stub;
    stub.set(unlink, unlink_stub);

    UInt64 pakcageSize{1024};
    VpmTransferVehiclePackageReq msg(std::move(pakcageSize));
    PhaseId phase = vp->transferVehiclePackage(msg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, transferVehiclePackage_ftruncate_fail)
{
    UInt64 packageSize{(UInt64)2048 * 1024 * 1024 * 1024 * 1024};  // 2048T ftruncate vpkgFile failed
    VpmTransferVehiclePackageReq msg(std::move(packageSize));
    PhaseId phase = vp->transferVehiclePackage(msg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, transferVehiclePackage_ftruncate_fail_unlink_not_ok)
{
    // set the unlink stub
    Stub stub;
    stub.set(unlink, unlink_not_ok_stub);

    UInt64 packageSize{(UInt64)2048 * 1024 * 1024 * 1024 * 1024};  // 2048T ftruncate vpkgFile failed
    VpmTransferVehiclePackageReq msg(std::move(packageSize));
    PhaseId phase = vp->transferVehiclePackage(msg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, transferData_wrong_msg_type)
{
    // wrong message type
    VdaDriverApprovalRes msg;
    PhaseId phase = vp->transferData(msg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
    ASSERT_EQ(ucmmProvider->errorCode, ErrorCode::WrongMessageType);
}

TEST_F(CampaignPhaseVpTest, transferData_wrong_transferId)
{
    vp->m_transferId = {2};
    ARATypes::TransferIdType tid{{1}};
    ARATypes::ByteVectorType data{1};
    std::uint64_t blockCounter = 1;
    VpmTransferDataReq reqmsg{std::move(tid), std::move(data), std::move(blockCounter)};
    PhaseId phase = vp->transferData(reqmsg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, transferData_wrong_expectedBlock_bigger)
{
    vp->m_transferId = {1};
    vp->m_expectedBlock = 10;
    ARATypes::TransferIdType tid{{1}};
    ARATypes::ByteVectorType data{1};
    std::uint64_t blockCounter = 1;
    VpmTransferDataReq reqmsg{std::move(tid), std::move(data), std::move(blockCounter)};
    PhaseId phase = vp->transferData(reqmsg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, transferData_wrong_expectedBlock_smaller)
{
    vp->m_transferId = {1};
    vp->m_expectedBlock = 1;
    ARATypes::TransferIdType tid{{1}};
    ARATypes::ByteVectorType data{1};
    std::uint64_t blockCounter = 10;
    VpmTransferDataReq reqmsg{std::move(tid), std::move(data), std::move(blockCounter)};
    PhaseId phase = vp->transferData(reqmsg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, transferData_wrong_datasize)
{
    vp->m_transferId = {1};
    vp->m_expectedBlock = 1;
    vp->m_expectedBytes = 10;
    vp->m_receivedBytes = 20;
    ARATypes::TransferIdType tid{{1}};
    ARATypes::ByteVectorType data{1};
    std::uint64_t blockCounter = 1;
    VpmTransferDataReq reqmsg{std::move(tid), std::move(data), std::move(blockCounter)};
    PhaseId phase = vp->transferData(reqmsg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, transferExit_wrong_msg_type)
{
    // wrong message type
    VdaDriverApprovalRes msg;
    PhaseId phase = vp->transferExit(msg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
    ASSERT_EQ(ucmmProvider->errorCode, ErrorCode::WrongMessageType);
}

TEST_F(CampaignPhaseVpTest, transferExit_wrong_transferId)
{
    vp->m_transferId = {2};
    ARATypes::TransferIdType tid{{1}};
    VpmTransferExitReq reqmsg{std::move(tid)};
    PhaseId phase = vp->transferExit(reqmsg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, transferExit_wrong_transferId_close_ok)
{
    // set close stub
    Stub stub;
    stub.set(close, close_stub);

    vp->m_transferId = {2};
    ARATypes::TransferIdType tid{{1}};
    VpmTransferExitReq reqmsg{std::move(tid)};
    PhaseId phase = vp->transferExit(reqmsg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
    ASSERT_EQ(ucmmProvider->errorCode, ErrorCode::InvalidTransferId);
}

TEST_F(CampaignPhaseVpTest, transferExit_close_error)
{
    vp->m_transferId = {1};
    ARATypes::TransferIdType tid{{1}};
    VpmTransferExitReq reqmsg{std::move(tid)};
    PhaseId phase = vp->transferExit(reqmsg);
    ASSERT_EQ(phase, PhaseId::kVp);
}

TEST_F(CampaignPhaseVpTest, deleteTransfer)
{
    ARATypes::TransferIdType tid{{1}};
    VpmDeleteTransferReq reqmsg{std::move(tid)};
    PhaseId phase = vp->deleteTransfer(reqmsg);
    ASSERT_EQ(phase, PhaseId::kIdle);
}

TEST_F(CampaignPhaseVpTest, vpmActivate_errormsg)
{
    ARATypes::TransferIdType tid{{1}};
    VpmDeleteTransferReq reqmsg{std::move(tid)};
    PhaseId phase = vp->vpmActivate(reqmsg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, vpmCancel_errormsg)
{
    ARATypes::TransferIdType tid{{1}};
    VpmDeleteTransferReq reqmsg{std::move(tid)};
    PhaseId phase = vp->vpmCancel(reqmsg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, vpmRevert_errormsg)
{
    ARATypes::TransferIdType tid{{1}};
    VpmDeleteTransferReq reqmsg{std::move(tid)};
    PhaseId phase = vp->vpmRevert(reqmsg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, checkVPackage_wrong_msg_type)
{
    // wrong message type
    VdaDriverApprovalRes msg;
    PhaseId phase = vp->checkVPackage(msg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
    ASSERT_EQ(ucmmProvider->errorCode, ErrorCode::WrongMessageType);
}

TEST_F(CampaignPhaseVpTest, checkVPackage_open_package_fail)
{
    swupdate::utl::deleteFile(vpkgfile);
    CheckVPackageInd reqmsg{10, 20, 30};
    PhaseId phase = vp->checkVPackage(reqmsg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
    ASSERT_TRUE(ucmmProvider->isErrorMsg);
}

TEST_F(CampaignPhaseVpTest, checkVPackage_vpkg_not_null)
{
    vp->m_vpkg = std::make_unique<VPkg>(vp->m_paraRef, vp->m_pkgMgr, vp->m_stepMgr, vp->m_subMgr, vp->m_transferId, vp->m_expectedBytes, vp->m_receivedBytes, vp->m_expectedBlock);
    CheckVPackageInd reqmsg{10, 20, 30};
    PhaseId phase = vp->checkVPackage(reqmsg);
    ASSERT_EQ(phase, PhaseId::kSwp);
}

TEST_F(CampaignPhaseVpTest, prepareWorkDir_basedir_not_exist_and_create)
{
    vp->m_baseDir = vp->m_baseDir + "/base_test";
    bool result = vp->prepareWorkDir();
    ASSERT_TRUE(result);
}

TEST_F(CampaignPhaseVpTest, prepareWorkDir_basedir_fail)
{
    vp->m_baseDir = "/lib/unit_test";  // set a no permission base folder
    bool result = vp->prepareWorkDir();
    ASSERT_FALSE(result);
}

TEST_F(CampaignPhaseVpTest, prepareWorkDir_ucmm_fail)
{
    vp->m_ucmmDir = "/lib/unit_test";  // set a no permission ucmm folder
    bool result = vp->prepareWorkDir();
    ASSERT_FALSE(result);
}

TEST_F(CampaignPhaseVpTest, prepareWorkDir_work_fail)
{
    vp->m_workDir = "/lib/unit_test";  // set a no permission work folder
    bool result = vp->prepareWorkDir();
    ASSERT_FALSE(result);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
