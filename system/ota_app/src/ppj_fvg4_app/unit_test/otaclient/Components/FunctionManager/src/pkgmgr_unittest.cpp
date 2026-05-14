#include <string>
#include <memory>
#include <sstream>
#include <fstream>
#include <cstdio>
#include <cstdlib>
#include <filesystem>

#define private public
#define protected public

#include "pkgmgr.hpp"

#undef private
#undef protected

#include <gtest/gtest.h>

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::com;
namespace utl = bosch::bsw::swupdate::utl;
namespace json = bosch::bsw::swupdate::util::json;

class PkgMgrTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<swupdate::log::Logger>();
        persist = std::make_shared<swupdate::per::Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persist);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persist, dataMgr);
        mgr = std::make_shared<PkgMgr>(*paraRef);

    std::filesystem::create_directories("/tmp/ut_fm_work");
    std::filesystem::create_directories("/tmp/ut_work");
        { std::ofstream f("/tmp/ut_fm_work/manifest.json"); f << "{}"; }
        { std::ofstream f("/tmp/ut_work/manifest.json"); f << "{}"; }
        { std::ofstream f("/tmp/ut_fm_sig_text"); f << "0xAB,\n0xCD,\n"; }
        { std::ofstream f("/tmp/ut_fm_sig_bad"); f << "0xZZ,\n"; }
        {
            std::ofstream f("/tmp/ut_fm_sig_bin", std::ios::binary);
            uint8_t data[] = {0xAB, 0xCD, 0xEF};
            f.write(reinterpret_cast<char*>(data), sizeof(data));
        }
    }
    void TearDown() override {
        g_ota_reset_overrides();
        g_stub_file_exists_ref() = true;
        g_stub_disk_space_ref() = 1000000000ULL;
        g_stub_create_dir_ref() = true;
        g_stub_decompress_ref() = true;
        g_stub_dir_exists_ref() = true;
        utl::g_stub_file_exists_seq().clear();
        utl::g_stub_dir_exists_seq().clear();
        utl::g_stub_create_dir_seq().clear();
        utl::g_stub_files_and_dirs_ref().clear();
        json::g_stub_json_null_ref() = false;
        json::g_stub_json_uint64_ref() = 0;

        std::filesystem::remove_all("/tmp/ut_fm_work");
        std::filesystem::remove_all("/tmp/ut_work");
        std::ignore = std::remove("/tmp/ut_fm_sig_text");
        std::ignore = std::remove("/tmp/ut_fm_sig_bad");
        std::ignore = std::remove("/tmp/ut_fm_sig_bin");
        std::ignore = std::remove("/tmp/ut_fm_sig_dest");
    }
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    PkgMgr::Ptr mgr;
};

// --- Constructor ---

TEST_F(PkgMgrTest, Constructor_DefaultState) {
    EXPECT_FALSE(mgr->m_parsed);
    EXPECT_EQ(mgr->m_swpkgTotalSize, 0u);
    EXPECT_TRUE(mgr->m_packageRootDir.empty());
    EXPECT_EQ(mgr->m_vehiclePackageName, ota_paths::VIHICLE_PACKAGE_NAME);
}

// --- setPackagePath / getPackagePath ---

TEST_F(PkgMgrTest, SetPackagePath_GetPackagePath) {
    mgr->setPackagePath("/tmp/test/package.zip");
    EXPECT_EQ(mgr->getPackagePath(), "/tmp/test/package.zip");
    EXPECT_EQ(mgr->m_packageRootDir, "/tmp/test");
    EXPECT_EQ(mgr->m_packageName, "package.zip");
    EXPECT_EQ(mgr->m_packageWorkDir, ota_paths::OTACLIENT_WORK_DIR);
}

// --- getVehiclePackagePath / getManifestPath ---

TEST_F(PkgMgrTest, GetVehiclePackagePath) {
    mgr->m_packageWorkDir = "/tmp/work";
    EXPECT_EQ(mgr->getVehiclePackagePath(), "/tmp/work/vehiclepkg");
}

TEST_F(PkgMgrTest, GetManifestPath) {
    mgr->m_packageWorkDir = "/tmp/work";
    EXPECT_EQ(mgr->getManifestPath(), "/tmp/work/manifest.json");
}

// --- parsePackage ---

TEST_F(PkgMgrTest, ParsePackage_AlreadyParsed) {
    mgr->m_parsed = true;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_TRUE(mgr->parsePackage(ec));
}

TEST_F(PkgMgrTest, ParsePackage_EmptyPath) {
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(mgr->parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::FilePathInvalid);
}

TEST_F(PkgMgrTest, ParsePackage_PathFromPersistence) {
    g_ota_str_overrides()["packagePath"] = "/tmp/ut_fm_work/package.zip";
    g_stub_file_exists_ref() = false;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(mgr->parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::PackageNotExist);
    EXPECT_EQ(mgr->m_packageName, "package.zip");
}

TEST_F(PkgMgrTest, ParsePackage_PackageNotExist) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_file_exists_ref() = false;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(mgr->parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::PackageNotExist);
}

TEST_F(PkgMgrTest, ParsePackage_PrepareDirFails) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_file_exists_ref() = true;
    g_stub_create_dir_ref() = false;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(mgr->parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::CreateFolderFailed);
}

TEST_F(PkgMgrTest, ParsePackage_ParseManifestFails) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_file_exists_ref() = true;
    g_stub_create_dir_ref() = true;
    g_stub_decompress_ref() = false;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(mgr->parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::PackageNotExist);
}

TEST_F(PkgMgrTest, ParsePackage_CheckSpaceFails) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_file_exists_ref() = true;
    g_stub_create_dir_ref() = true;
    g_stub_decompress_ref() = true;
    json::g_stub_json_uint64_ref() = 100000000;
    g_stub_disk_space_ref() = 100;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(mgr->parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InsufficientSpace);
}

TEST_F(PkgMgrTest, ParsePackage_ExtractPackageFails) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_file_exists_ref() = true;
    g_stub_create_dir_ref() = true;
    g_stub_decompress_ref() = true;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(mgr->parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::ExtractPackageFailed);
}

TEST_F(PkgMgrTest, ParsePackage_VehiclePackageNotExists) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_create_dir_ref() = true;
    g_stub_decompress_ref() = true;
    utl::g_stub_files_and_dirs_ref().push_back(utl::File{"/tmp/ut_fm_work/pkg", true});
    utl::g_stub_file_exists_seq().push_back(true);
    utl::g_stub_file_exists_seq().push_back(true);
    utl::g_stub_file_exists_seq().push_back(true);
    utl::g_stub_file_exists_seq().push_back(false);
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(mgr->parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::VehiclePackageMissing);
}

TEST_F(PkgMgrTest, ParsePackage_Success) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_file_exists_ref() = true;
    g_stub_create_dir_ref() = true;
    g_stub_decompress_ref() = true;
    utl::g_stub_files_and_dirs_ref().push_back(utl::File{"/tmp/ut_fm_work/pkg", true});
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_TRUE(mgr->parsePackage(ec));
    EXPECT_TRUE(mgr->m_parsed);
}

// --- extractPackage ---

TEST_F(PkgMgrTest, ExtractPackage_Zip) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_decompress_ref() = true;
    utl::g_stub_files_and_dirs_ref().push_back(utl::File{"/tmp/ut_fm_work/pkg", true});
    EXPECT_TRUE(mgr->extractPackage(PkgFormat::Zip));
}

TEST_F(PkgMgrTest, ExtractPackage_Tar) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.tar");
    utl::g_stub_files_and_dirs_ref().push_back(utl::File{"/tmp/ut_fm_work/pkg", true});
    EXPECT_TRUE(mgr->extractPackage(PkgFormat::Tar));
}

TEST_F(PkgMgrTest, ExtractPackage_Default) {
    EXPECT_FALSE(mgr->extractPackage(PkgFormat::Unknown));
}

// --- extractZip ---

TEST_F(PkgMgrTest, ExtractZip_DecompressSuccess_WithFiles) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_decompress_ref() = true;
    utl::g_stub_files_and_dirs_ref().push_back(utl::File{"/tmp/ut_fm_work/pkg", true});
    EXPECT_TRUE(mgr->extractZip());
}

TEST_F(PkgMgrTest, ExtractZip_DecompressFail) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_decompress_ref() = false;
    EXPECT_FALSE(mgr->extractZip());
}

TEST_F(PkgMgrTest, ExtractZip_FilesEmpty) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_decompress_ref() = true;
    EXPECT_FALSE(mgr->extractZip());
}

TEST_F(PkgMgrTest, ExtractZip_FilesWithNoDirEntry) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_decompress_ref() = true;
    utl::g_stub_files_and_dirs_ref().push_back(utl::File{"/tmp/ut_fm_work/file.txt", false});
    EXPECT_TRUE(mgr->extractZip());
}

// --- extractTar ---

TEST_F(PkgMgrTest, ExtractTar_FilesEmpty) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.tar");
    EXPECT_FALSE(mgr->extractTar());
}

TEST_F(PkgMgrTest, ExtractTar_FilesWithDir) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.tar");
    utl::g_stub_files_and_dirs_ref().push_back(utl::File{"/tmp/ut_fm_work/pkg", true});
    EXPECT_TRUE(mgr->extractTar());
}

TEST_F(PkgMgrTest, ExtractTar_FilesNoDirEntry) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.tar");
    utl::g_stub_files_and_dirs_ref().push_back(utl::File{"/tmp/ut_fm_work/file.txt", false});
    EXPECT_TRUE(mgr->extractTar());
}

// --- extractManifest ---

TEST_F(PkgMgrTest, ExtractManifest_Zip_Success) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_decompress_ref() = true;
    EXPECT_TRUE(mgr->extractManifest(PkgFormat::Zip));
}

TEST_F(PkgMgrTest, ExtractManifest_Zip_Fail) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_decompress_ref() = false;
    EXPECT_FALSE(mgr->extractManifest(PkgFormat::Zip));
}

TEST_F(PkgMgrTest, ExtractManifest_Tar) {
    EXPECT_FALSE(mgr->extractManifest(PkgFormat::Tar));
}

TEST_F(PkgMgrTest, ExtractManifest_Default) {
    EXPECT_FALSE(mgr->extractManifest(PkgFormat::Unknown));
}

// --- parseManifest ---

TEST_F(PkgMgrTest, ParseManifest_ExtractManifestFails) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_decompress_ref() = false;
    EXPECT_FALSE(mgr->parseManifest());
}

TEST_F(PkgMgrTest, ParseManifest_ManifestNotExist) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_decompress_ref() = true;
    g_stub_file_exists_ref() = false;
    EXPECT_FALSE(mgr->parseManifest());
}

TEST_F(PkgMgrTest, ParseManifest_OpenFails) {
    mgr->m_packageWorkDir = "/tmp/ut_fm_nonexistent_dir";
    g_stub_decompress_ref() = true;
    g_stub_file_exists_ref() = true;
    EXPECT_FALSE(mgr->parseManifest());
}

TEST_F(PkgMgrTest, ParseManifest_ObjectPtrNull) {
    mgr->m_packageWorkDir = "/tmp/ut_fm_work";
    g_stub_decompress_ref() = true;
    g_stub_file_exists_ref() = true;
    json::g_stub_json_null_ref() = true;
    EXPECT_FALSE(mgr->parseManifest());
}

TEST_F(PkgMgrTest, ParseManifest_Success) {
    mgr->m_packageWorkDir = "/tmp/ut_fm_work";
    g_stub_decompress_ref() = true;
    g_stub_file_exists_ref() = true;
    EXPECT_TRUE(mgr->parseManifest());
}

// --- checkSpace ---

TEST_F(PkgMgrTest, CheckSpace_NeedSpaceZero) {
    mgr->m_config.needSpace = 0;
    EXPECT_TRUE(mgr->checkSpace());
}

TEST_F(PkgMgrTest, CheckSpace_Sufficient) {
    mgr->m_config.needSpace = 1000;
    g_stub_disk_space_ref() = 1000000000ULL;
    EXPECT_TRUE(mgr->checkSpace());
}

TEST_F(PkgMgrTest, CheckSpace_Insufficient) {
    mgr->m_config.needSpace = 1000000000;
    g_stub_disk_space_ref() = 100;
    EXPECT_FALSE(mgr->checkSpace());
}

// --- getExtractPercent ---

TEST_F(PkgMgrTest, GetExtractPercent_ZeroTotalSize) {
    mgr->m_swpkgTotalSize = 0;
    EXPECT_EQ(mgr->getExtractPercent(), 0);
}

TEST_F(PkgMgrTest, GetExtractPercent_NonZeroTotalSize) {
    mgr->m_swpkgTotalSize = 100;
    UInt8 pct = mgr->getExtractPercent();
    EXPECT_GE(pct, 0);
}

// --- prepareDir ---

TEST_F(PkgMgrTest, PrepareDir_AllSuccess) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_dir_exists_ref() = true;
    g_stub_create_dir_ref() = true;
    EXPECT_TRUE(mgr->prepareDir());
}

TEST_F(PkgMgrTest, PrepareDir_BaseNotExist_CreateFail) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_dir_exists_ref() = false;
    g_stub_create_dir_ref() = false;
    EXPECT_FALSE(mgr->prepareDir());
}

TEST_F(PkgMgrTest, PrepareDir_BaseNotExist_CreateSucceed) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    utl::g_stub_dir_exists_seq().push_back(false);
    utl::g_stub_dir_exists_seq().push_back(true);
    g_stub_create_dir_ref() = true;
    EXPECT_TRUE(mgr->prepareDir());
}

TEST_F(PkgMgrTest, PrepareDir_OtaclientCreateFail) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_dir_exists_ref() = true;
    g_stub_create_dir_ref() = false;
    EXPECT_FALSE(mgr->prepareDir());
}

TEST_F(PkgMgrTest, PrepareDir_WorkDirCreateFail) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_stub_dir_exists_ref() = true;
    utl::g_stub_create_dir_seq().push_back(true);
    utl::g_stub_create_dir_seq().push_back(false);
    EXPECT_FALSE(mgr->prepareDir());
}

// --- cleanup ---

TEST_F(PkgMgrTest, Cleanup_EmptyPaths) {
    EXPECT_NO_THROW(mgr->cleanup());
    EXPECT_FALSE(mgr->m_parsed);
}

TEST_F(PkgMgrTest, Cleanup_AutoDeleteTrue) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_ota_bool_overrides()["autoDeletePackage"] = true;
    EXPECT_NO_THROW(mgr->cleanup());
    EXPECT_FALSE(mgr->m_parsed);
}

TEST_F(PkgMgrTest, Cleanup_AutoDeleteFalse) {
    mgr->setPackagePath("/tmp/ut_fm_work/package.zip");
    g_ota_bool_overrides()["autoDeletePackage"] = false;
    EXPECT_NO_THROW(mgr->cleanup());
    EXPECT_FALSE(mgr->m_parsed);
}

// --- parseSigFile ---

TEST_F(PkgMgrTest, ParseSigFile_TextNotExist) {
    g_stub_file_exists_ref() = false;
    EXPECT_FALSE(mgr->parseSigFile("/tmp/nonexistent", "/tmp/dest"));
}

TEST_F(PkgMgrTest, ParseSigFile_ValidHexData) {
    g_stub_file_exists_ref() = true;
    EXPECT_TRUE(mgr->parseSigFile("/tmp/ut_fm_sig_text", "/tmp/ut_fm_sig_dest"));
}

TEST_F(PkgMgrTest, ParseSigFile_BadHex_Exception) {
    g_stub_file_exists_ref() = true;
    EXPECT_FALSE(mgr->parseSigFile("/tmp/ut_fm_sig_bad", "/tmp/ut_fm_sig_dest"));
}

TEST_F(PkgMgrTest, ParseSigFile_DestCantOpen) {
    g_stub_file_exists_ref() = true;
    EXPECT_FALSE(mgr->parseSigFile("/tmp/ut_fm_sig_text", "/nonexistent_dir/sig_out"));
}

// --- getSigVec ---

TEST_F(PkgMgrTest, GetSigVec_FileNotExist) {
    g_stub_file_exists_ref() = false;
    mgr->setSigFilePath("/tmp/ut_fm_sig_bin");
    Vector<UInt8> vec = mgr->getSigVec();
    EXPECT_TRUE(vec.empty());
}

TEST_F(PkgMgrTest, GetSigVec_FileExists) {
    g_stub_file_exists_ref() = true;
    mgr->setSigFilePath("/tmp/ut_fm_sig_bin");
    Vector<UInt8> vec = mgr->getSigVec();
    EXPECT_FALSE(vec.empty());
    EXPECT_EQ(vec[0], 0xAB);
}

// --- getSoftwarePackageInfo ---

TEST_F(PkgMgrTest, GetSoftwarePackageInfo_FoundInMap) {
    auto pi = std::make_shared<PkgInfoTar>(*paraRef, "/tmp/test.tar");
    mgr->m_pkgInfoMap["testpkg"] = pi;
    auto result = mgr->getSoftwarePackageInfo("testpkg");
    EXPECT_NE(result, nullptr);
}

TEST_F(PkgMgrTest, GetSoftwarePackageInfo_NotFound_NotExist) {
    g_stub_file_exists_ref() = false;
    auto result = mgr->getSoftwarePackageInfo("missing_pkg");
    EXPECT_EQ(result, nullptr);
}

TEST_F(PkgMgrTest, GetSoftwarePackageInfo_NotFound_Exists) {
    mgr->m_packageWorkDir = "/tmp/ut_fm_work";
    g_stub_file_exists_ref() = true;
    auto result = mgr->getSoftwarePackageInfo("new_pkg");
    EXPECT_NE(result, nullptr);
}

// --- removeSoftwarePackage ---

TEST_F(PkgMgrTest, RemoveSoftwarePackage_HasPkgInfo) {
    mgr->m_packageWorkDir = "/tmp/ut_fm_work";
    auto pi = std::make_shared<PkgInfoTar>(*paraRef, "/tmp/test.tar");
    mgr->m_pkgInfoMap["testpkg"] = pi;
    EXPECT_NO_THROW(mgr->removeSoftwarePackage("testpkg"));
    EXPECT_EQ(mgr->m_pkgInfoMap.find("testpkg"), mgr->m_pkgInfoMap.end());
}

TEST_F(PkgMgrTest, RemoveSoftwarePackage_NoPkgInfo) {
    mgr->m_packageWorkDir = "/tmp/ut_fm_work";
    g_stub_file_exists_ref() = false;
    EXPECT_NO_THROW(mgr->removeSoftwarePackage("nonexistent"));
}

// --- removeVehiclePackage ---

TEST_F(PkgMgrTest, RemoveVehiclePackage_HasPkgInfo) {
    mgr->m_packageWorkDir = "/tmp/ut_fm_work";
    auto pi = std::make_shared<PkgInfoTar>(*paraRef, "/tmp/test.tar");
    mgr->m_pkgInfoMap[mgr->m_vehiclePackageName] = pi;
    EXPECT_NO_THROW(mgr->removeVehiclePackage());
}

TEST_F(PkgMgrTest, RemoveVehiclePackage_NoPkgInfo) {
    mgr->m_packageWorkDir = "/tmp/ut_fm_work";
    g_stub_file_exists_ref() = false;
    EXPECT_NO_THROW(mgr->removeVehiclePackage());
}

// --- checkEcuSoftwareVer ---

TEST_F(PkgMgrTest, CheckEcuSoftwareVer_EmptyBoard) {
    EXPECT_TRUE(mgr->checkEcuSoftwareVer(""));
}

TEST_F(PkgMgrTest, CheckEcuSoftwareVer_SpecialVersion_00) {
    EXPECT_TRUE(mgr->checkEcuSoftwareVer("00.00.00"));
}

TEST_F(PkgMgrTest, CheckEcuSoftwareVer_SpecialVersion_99) {
    EXPECT_TRUE(mgr->checkEcuSoftwareVer("99.99.99"));
}

TEST_F(PkgMgrTest, CheckEcuSoftwareVer_EmptyManifest) {
    mgr->m_config.ecuSoftwareVer = "";
    mgr->m_packageWorkDir = "/tmp/ut_fm_work";
    g_stub_decompress_ref() = true;
    g_stub_file_exists_ref() = true;
    EXPECT_TRUE(mgr->checkEcuSoftwareVer("01.02.03"));
}

TEST_F(PkgMgrTest, CheckEcuSoftwareVer_LowerPkgVer) {
    mgr->m_config.ecuSoftwareVer = "01.00.00";
    EXPECT_FALSE(mgr->checkEcuSoftwareVer("02.00.00"));
}

TEST_F(PkgMgrTest, CheckEcuSoftwareVer_Success) {
    mgr->m_config.ecuSoftwareVer = "02.00.00";
    EXPECT_TRUE(mgr->checkEcuSoftwareVer("01.00.00"));
}

// --- compareVersions ---

TEST_F(PkgMgrTest, CompareVersions_Equal) {
    EXPECT_EQ(mgr->compareVersions("01.02.03", "01.02.03"), 0);
}

TEST_F(PkgMgrTest, CompareVersions_Less) {
    EXPECT_LT(mgr->compareVersions("01.02.03", "01.02.04"), 0);
}

TEST_F(PkgMgrTest, CompareVersions_Greater) {
    EXPECT_GT(mgr->compareVersions("02.00.00", "01.99.99"), 0);
}

// --- logManifest ---

TEST_F(PkgMgrTest, LogManifest_ManifestExists) {
    mgr->m_packageWorkDir = "/tmp/ut_fm_work";
    g_stub_file_exists_ref() = true;
    EXPECT_NO_THROW(mgr->logManifest());
}

TEST_F(PkgMgrTest, LogManifest_ManifestNotExists) {
    mgr->m_packageWorkDir = "/tmp/ut_fm_work";
    g_stub_file_exists_ref() = false;
    EXPECT_NO_THROW(mgr->logManifest());
}

// --- logConfig ---

TEST_F(PkgMgrTest, LogConfig) {
    EXPECT_NO_THROW(mgr->logConfig());
}

// --- setSwpkgTotalSize ---

TEST_F(PkgMgrTest, SetSwpkgTotalSize) {
    mgr->m_config.needSpace = 12345;
    mgr->setSwpkgTotalSize();
    EXPECT_EQ(mgr->m_swpkgTotalSize, 12345u);
}

// --- getEnableOTAAutoReset ---

TEST_F(PkgMgrTest, GetEnableOTAAutoReset_Default) {
    EXPECT_TRUE(mgr->getEnableOTAAutoReset());
}

TEST_F(PkgMgrTest, GetEnableOTAAutoReset_False) {
    g_ota_bool_overrides()["enableOTAAutoReset"] = false;
    EXPECT_FALSE(mgr->getEnableOTAAutoReset());
}

// --- setSigFilePath ---

TEST_F(PkgMgrTest, SetSigFilePath) {
    mgr->setSigFilePath("/tmp/test_sig");
    EXPECT_EQ(mgr->m_sigFilePath, "/tmp/test_sig");
}

// --- getEnableRollback / getSwpkgTotalSize ---

TEST_F(PkgMgrTest, GetEnableRollback_Default) {
    EXPECT_FALSE(mgr->getEnableRollback());
}

TEST_F(PkgMgrTest, GetSwpkgTotalSize_Default) {
    EXPECT_EQ(mgr->getSwpkgTotalSize(), 0u);
}

// --- removeSoftwarePackageInfo ---

TEST_F(PkgMgrTest, RemoveSoftwarePackageInfo) {
    auto pi = std::make_shared<PkgInfoTar>(*paraRef, "/tmp/test.tar");
    mgr->m_pkgInfoMap["key"] = pi;
    mgr->removeSoftwarePackageInfo("key");
    EXPECT_EQ(mgr->m_pkgInfoMap.find("key"), mgr->m_pkgInfoMap.end());
}

// --- parseVehiclePackage ---

TEST_F(PkgMgrTest, ParseVehiclePackage) {
    mgr->m_packageWorkDir = "/tmp/ut_fm_work";
    EXPECT_TRUE(mgr->parseVehiclePackage());
    EXPECT_NE(mgr->m_pkgInfoMap.find(mgr->m_vehiclePackageName), mgr->m_pkgInfoMap.end());
}

// --- getVehiclePackageInfo ---

TEST_F(PkgMgrTest, GetVehiclePackageInfo) {
    mgr->m_packageWorkDir = "/tmp/ut_fm_work";
    g_stub_file_exists_ref() = true;
    auto info = mgr->getVehiclePackageInfo();
    EXPECT_NE(info, nullptr);
}
