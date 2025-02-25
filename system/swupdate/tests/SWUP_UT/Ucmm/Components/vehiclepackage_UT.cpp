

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

/// @file         tests/SWUP_UT/Ucmm/Components/vehiclepackage_UT.cpp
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
#include "vehiclepackage.hpp"
#include "persistence.hpp"
#include "jsonpersistence.hpp"
#include "fileUtility.hpp"
#include "ucmmpath.hpp"
#include "stub.hpp"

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

Bool checkAuthentication_stub(void* obj)
{
    return false;
}

// Test fixture for VPkg class
class VPkgTest : public ::testing::Test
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
        swupdate::utl::copyFile(tarSrcfile.c_str(), tarVpkgfile.c_str());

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
    }

    void TearDown() override
    {
        STUB;
        // Clean up any objects or variables
        dataMgr.reset();
        logger.reset();
        pkgMgr.reset();
        vpkg.reset();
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
    ARATypes::TransferIdType transferId{{1}};
    UInt64 expectedBytes;
    UInt64 receivedBytes;
    UInt64 expectedBlock;
    std::unique_ptr<VPkg> vpkg{nullptr};
    String srcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehiclepkg"};
    String brokenSrcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/broken_vehiclepkg"};
    String noManifestSrcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/no_json_vehiclepkg"};
    String nosigncontainerSrcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/no_signcontainer_vehiclepkg"};
    String brokenManifestSrcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/broken_manifest_vehiclepkg"};
    String vpkgfile{ota_paths::UCMM_WORK_DIRECTORY + "/vehiclepkg"};
    String tarSrcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehiclepkg.tar"};
    String tarVpkgfile{ota_paths::UCMM_WORK_DIRECTORY + "/vehiclepkg.tar"};
};

TEST_F(VPkgTest, SetTransferId)
{
    ARATypes::TransferIdType tid = {2};
    vpkg->setTransferId(tid);

    // Assert
    EXPECT_EQ(vpkg->m_transferId, tid);
}

TEST_F(VPkgTest, SetExpectedBytes)
{
    vpkg->setExpectedBytes(100);

    // Assert
    EXPECT_EQ(vpkg->m_expectedBytes, 100);
}

TEST_F(VPkgTest, SetReceivedBytes)
{
    vpkg->setReceivedBytes(100);
    // Assert
    EXPECT_EQ(vpkg->m_receivedBytes, 100);
}

TEST_F(VPkgTest, SetExpectedBlock)
{
    vpkg->setExpectedBlock(100);
    // Assert
    EXPECT_EQ(vpkg->m_expectedBlock, 100);
}

TEST_F(VPkgTest, SetFileDescriptor)
{
    vpkg->setFileDescriptor(101);
    // Assert
    EXPECT_EQ(vpkg->m_fileDescriptor, 101);
}

TEST_F(VPkgTest, ExtractZip)
{
    Bool result = vpkg->extractZip();
    // Assert
    EXPECT_TRUE(result);
}

TEST_F(VPkgTest, ExtractZip_broken)
{
    swupdate::utl::copyFile(brokenSrcfile.c_str(), vpkgfile.c_str());
    Bool result = vpkg->extractZip();
    // Assert
    EXPECT_FALSE(result);
}

TEST_F(VPkgTest, ExtractZip_no_signcontainer)
{
    swupdate::utl::copyFile(nosigncontainerSrcfile.c_str(), vpkgfile.c_str());
    Bool result = vpkg->extractZip();
    // Assert
    EXPECT_FALSE(result);
}

TEST_F(VPkgTest, ExtractTar_normal)
{
    // we does not support tar any more
    Bool result = vpkg->extractTar();
    // Assert
    EXPECT_FALSE(result);
}

TEST_F(VPkgTest, ExtractTar_empty)
{
    swupdate::utl::deleteFile(tarVpkgfile);
    Bool result = vpkg->extractTar();
    // Assert
    EXPECT_FALSE(result);
}

TEST_F(VPkgTest, Extract_Test1)
{
    Bool result = vpkg->extract(VPkgFormat::Zip);
    // Assert
    EXPECT_TRUE(result);
}

TEST_F(VPkgTest, Extract_Test2)
{
    // we does not support tar any more
    Bool result = vpkg->extract(VPkgFormat::Tar);
    // Assert
    EXPECT_FALSE(result);
}

TEST_F(VPkgTest, Extract_Test3)
{
    Bool result = vpkg->extract(VPkgFormat::Unknown);
    // Assert
    EXPECT_FALSE(result);
}

TEST_F(VPkgTest, CheckAuthentication)
{
    Bool result = vpkg->checkAuthentication();
    // Assert
    EXPECT_TRUE(result);
}

TEST_F(VPkgTest, parseAndLoad_notexist)
{
    // not exist yet
    Bool result = vpkg->parseAndLoad();
    EXPECT_FALSE(result);
}

TEST_F(VPkgTest, OpenVehiclePackage_WhenCalled_CorrectStatusReturned)
{
    Bool result = vpkg->openVehiclePackage();
    // Assert
    EXPECT_TRUE(result);
}

TEST_F(VPkgTest, OpenVehiclePackage_expected_not_equal)
{
    vpkg->m_expectedBytes = 100;
    vpkg->m_receivedBytes = 200;
    Bool result = vpkg->openVehiclePackage();
    EXPECT_FALSE(result);
}

TEST_F(VPkgTest, OpenVehiclePackage_zip_wrong_format)
{
    swupdate::utl::copyFile(brokenSrcfile.c_str(), vpkgfile.c_str());
    Bool result = vpkg->openVehiclePackage();
    EXPECT_FALSE(result);
}

TEST_F(VPkgTest, OpenVehiclePackage_no_manifest)
{
    swupdate::utl::copyFile(noManifestSrcfile.c_str(), vpkgfile.c_str());
    Bool result = vpkg->openVehiclePackage();
    EXPECT_FALSE(result);
}

TEST_F(VPkgTest, OpenVehiclePackage_broken_manifest)
{
    swupdate::utl::copyFile(brokenManifestSrcfile.c_str(), vpkgfile.c_str());
    Bool result = vpkg->openVehiclePackage();
    EXPECT_FALSE(result);
}

TEST_F(VPkgTest, OpenVehiclePackage_checkAuthentication_failed)
{
    Stub stub;
    typedef bool (*fptr)(bosch::bsw::ucmm::VPkg*);
    fptr myCheckAuthentication = (fptr)(&bosch::bsw::ucmm::VPkg::checkAuthentication);
    stub.set(myCheckAuthentication, checkAuthentication_stub);
    swupdate::utl::copyFile(brokenManifestSrcfile.c_str(), vpkgfile.c_str());
    Bool result = vpkg->openVehiclePackage();
    EXPECT_FALSE(result);
}

TEST_F(VPkgTest, ReopenVehiclePackage_WhenCalled_CorrectStatusReturned)
{
    Log_Info(paraRef->log) << "src: " << srcfile;
    Log_Info(paraRef->log) << "vpkgfile: " << vpkgfile;
    EXPECT_TRUE(swupdate::utl::fileExists(vpkgfile));
    // Act
    vpkg->reopenVehiclePackage();
    VPkg::Status result = vpkg->getResultOfRecovery();

    // Assert
    EXPECT_EQ(result, VPkg::Status::SucceededWithCompleteFile);
}

TEST_F(VPkgTest, ReopenVehiclePackage_expected_zero)
{
    vpkg->m_expectedBytes = 0;

    vpkg->reopenVehiclePackage();
    VPkg::Status result = vpkg->getResultOfRecovery();

    // Assert
    EXPECT_EQ(result, VPkg::Status::NoOngoingCampaign);
}

TEST_F(VPkgTest, ReopenVehiclePackage_expected_received_not_equal)
{
    vpkg->m_expectedBytes = 20480;  // tar file size
    vpkg->m_receivedBytes = 200;

    vpkg->reopenVehiclePackage();
    VPkg::Status result = vpkg->getResultOfRecovery();

    // Assert
    EXPECT_EQ(result, VPkg::Status::SucceededWithIncompleteFile);
}

TEST_F(VPkgTest, ReopenVehiclePackage_expected_received_not_equal_1)
{
    vpkg->m_expectedBytes = 2048;  // not equal actual tar file
    vpkg->m_receivedBytes = 200;

    vpkg->reopenVehiclePackage();
    VPkg::Status result = vpkg->getResultOfRecovery();

    // Assert
    EXPECT_EQ(result, VPkg::Status::FailedWithIncompleteFile);
}

TEST_F(VPkgTest, ReopenVehiclePackage_open_failed)
{
    swupdate::utl::copyFile(noManifestSrcfile.c_str(), vpkgfile.c_str());
    vpkg->reopenVehiclePackage();
    VPkg::Status result = vpkg->getResultOfRecovery();

    // Assert
    EXPECT_EQ(result, VPkg::Status::FailedWithCompleteFile);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
