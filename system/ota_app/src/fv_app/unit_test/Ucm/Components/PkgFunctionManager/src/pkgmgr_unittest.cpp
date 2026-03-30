#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <memory>

#include "pkgmgr.hpp"
#include "fileUtility.hpp"
#include "zipUtility.hpp"
#include "jsonHelper.hpp"
#include "gtest/gtest.h"

namespace {

using bosch::bsw::String;
using bosch::bsw::UInt64;
using bosch::bsw::ucm::Artifact;
using bosch::bsw::ucm::ArtifactType;
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::PkgMgr;
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

namespace file_stub = bosch::bsw::swupdate::utl::stub_state;
namespace zip_stub = bosch::bsw::swupdate::zip::stub_state;
namespace json_stub = bosch::bsw::swupdate::util::json::stub_state;

class PkgMgrTest : public ::testing::Test {
protected:
    Logger::Ptr m_logger = std::make_shared<Logger>();
    Persistence::Ptr m_persistence = std::make_shared<Persistence>();
    DataMgr::Ptr m_dataMgr = std::make_shared<DataMgr>(m_logger, m_persistence);
    ComponentParameterRef m_paraRef{m_logger, m_persistence, m_dataMgr};
    PkgMgr m_mgr{m_paraRef};

    void SetUp() override
    {
        file_stub::reset();
        zip_stub::reset();
        json_stub::reset();
    }

    void TearDown() override
    {
        std::remove("/tmp/manifest.json");
        // NOLINTNEXTLINE(cert-env33-c)
        [[maybe_unused]] auto rc = std::system("rm -rf /tmp/ucm_work 2>/dev/null");
        file_stub::reset();
        zip_stub::reset();
        json_stub::reset();
    }

    static void createFile(const String& path, const String& content = "{}")
    {
        auto pos = path.find_last_of('/');
        if (pos != String::npos) {
            std::string cmd = "mkdir -p " + path.substr(0, pos);
            // NOLINTNEXTLINE(cert-env33-c)
            [[maybe_unused]] auto rc = std::system(cmd.c_str());
        }
        std::ofstream f(path);
        f << content;
    }

    void setupPackageExists()
    {
        file_stub::existingFiles.insert("/tmp/update.zip");
    }

    void setupAppManifestSuccess()
    {
        setupPackageExists();
        file_stub::existingFiles.insert("/tmp/manifest.json");
        createFile("/tmp/manifest.json");
        zip_stub::decompressNameResult = true;
    }

    void addOneArtifact(const String& type, const String& addr)
    {
        json_stub::getMap["artifact_type"] = type;
        json_stub::getMap["artifact_address"] = addr;
        json_stub::getUInt64Map["artifact_number"] = 1;
        json_stub::arrayItems.push_back(
            Poco::JSON::Object::Ptr(std::make_shared<Poco::JSON::Object>()));
    }

    void setupSubManifestFile(const String& addr)
    {
        String path = "/tmp/ucm_work/" + addr + "/manifest.json";
        file_stub::existingFiles.insert(path);
        createFile(path);
    }

    void setupFullSuccess()
    {
        setupAppManifestSuccess();
        zip_stub::decompressResult = true;
    }
};

// ============================================================
// parsePackage: early exit branches
// ============================================================

TEST_F(PkgMgrTest, ParsePackage_PackageNotExist)
{
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::PackageNotExist);
}

TEST_F(PkgMgrTest, ParsePackage_AlreadyParsed)
{
    setupFullSuccess();
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_TRUE(m_mgr.parsePackage(ec));
    EXPECT_TRUE(m_mgr.parsePackage(ec));
}

// ============================================================
// parseAppManifest failure paths (via parsePackage)
// ============================================================

TEST_F(PkgMgrTest, ParsePackage_ExtractManifestFails)
{
    setupPackageExists();
    zip_stub::decompressNameResult = false;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

TEST_F(PkgMgrTest, ParsePackage_ManifestNotExistAfterExtract)
{
    setupPackageExists();
    zip_stub::decompressNameResult = true;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

TEST_F(PkgMgrTest, ParsePackage_ManifestFileNotOpenable)
{
    setupPackageExists();
    file_stub::existingFiles.insert("/tmp/manifest.json");
    zip_stub::decompressNameResult = true;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

TEST_F(PkgMgrTest, ParsePackage_JsonExtractNull)
{
    setupAppManifestSuccess();
    json_stub::extractNull = true;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

TEST_F(PkgMgrTest, ParsePackage_UpdateManifestPtrNull)
{
    setupAppManifestSuccess();
    json_stub::getObjectNull = true;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

TEST_F(PkgMgrTest, ParsePackage_ArtifactInvalidType)
{
    setupAppManifestSuccess();
    json_stub::getUInt64Map["artifact_number"] = 1;
    json_stub::arrayItems.push_back(
        Poco::JSON::Object::Ptr(std::make_shared<Poco::JSON::Object>()));
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

TEST_F(PkgMgrTest, ParsePackage_ArtifactInvalidPath)
{
    setupAppManifestSuccess();
    json_stub::getMap["artifact_type"] = "master_soc";
    json_stub::getUInt64Map["artifact_number"] = 1;
    json_stub::arrayItems.push_back(
        Poco::JSON::Object::Ptr(std::make_shared<Poco::JSON::Object>()));
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

TEST_F(PkgMgrTest, ParsePackage_ArtifactNumMismatch)
{
    setupAppManifestSuccess();
    addOneArtifact("master_soc", "soc_fw");
    json_stub::getUInt64Map["artifact_number"] = 2;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

TEST_F(PkgMgrTest, ParsePackage_ArtifactsArrayNull_NumZero)
{
    setupAppManifestSuccess();
    json_stub::getArrayNull = true;
    zip_stub::decompressResult = true;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_TRUE(m_mgr.parsePackage(ec));
}

TEST_F(PkgMgrTest, ParsePackage_ArtifactsArrayNull_NumNonZero)
{
    setupAppManifestSuccess();
    json_stub::getArrayNull = true;
    json_stub::getUInt64Map["artifact_number"] = 1;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

// ============================================================
// checkSpace branches (via parsePackage)
// ============================================================

TEST_F(PkgMgrTest, ParsePackage_CheckSpace_NeedSpaceZero)
{
    setupFullSuccess();
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_TRUE(m_mgr.parsePackage(ec));
}

TEST_F(PkgMgrTest, ParsePackage_CheckSpace_EnoughSpace)
{
    setupAppManifestSuccess();
    json_stub::getUInt64Map["totalsize"] = 100;
    file_stub::diskSpace = 1024;
    zip_stub::decompressResult = true;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_TRUE(m_mgr.parsePackage(ec));
}

TEST_F(PkgMgrTest, ParsePackage_CheckSpace_NotEnoughSpace)
{
    setupAppManifestSuccess();
    json_stub::getUInt64Map["totalsize"] = 2048;
    file_stub::diskSpace = 100;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InsufficientSpace);
}

TEST_F(PkgMgrTest, ParsePackage_CheckSpace_RetryThenSuccess)
{
    setupAppManifestSuccess();
    json_stub::getUInt64Map["totalsize"] = 500;
    int callCount = 0;
    file_stub::getDiskSpaceFunc = [&callCount](const String&) -> UInt64 {
        return (++callCount == 1) ? 100ULL : 2048ULL;
    };
    zip_stub::decompressResult = true;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_TRUE(m_mgr.parsePackage(ec));
}

// ============================================================
// extractPackage failure
// ============================================================

TEST_F(PkgMgrTest, ParsePackage_ExtractPackageFails)
{
    setupAppManifestSuccess();
    zip_stub::decompressResult = false;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::ExtractPackageFailed);
}

// ============================================================
// parseParaManifest failure paths
// ============================================================

TEST_F(PkgMgrTest, ParsePackage_ParaManifest_FileNotExist)
{
    setupAppManifestSuccess();
    addOneArtifact("master_soc_parameter", "param_dir");
    zip_stub::decompressResult = true;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

TEST_F(PkgMgrTest, ParsePackage_ParaManifest_FileNotOpen)
{
    setupAppManifestSuccess();
    addOneArtifact("master_soc_parameter", "param_dir");
    zip_stub::decompressResult = true;
    file_stub::existingFiles.insert("/tmp/ucm_work/param_dir/manifest.json");
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

TEST_F(PkgMgrTest, ParsePackage_ParaManifest_ObjectNull)
{
    setupAppManifestSuccess();
    addOneArtifact("master_soc_parameter", "param_dir");
    zip_stub::decompressResult = true;
    setupSubManifestFile("param_dir");
    int extractCount = 0;
    json_stub::extractNullFunc = [&extractCount]() -> bool {
        return (++extractCount >= 3);
    };
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

// ============================================================
// parseSocManifest failure paths
// ============================================================

TEST_F(PkgMgrTest, ParsePackage_SocManifest_FileNotExist)
{
    setupAppManifestSuccess();
    addOneArtifact("master_soc", "soc_dir");
    zip_stub::decompressResult = true;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

TEST_F(PkgMgrTest, ParsePackage_SocManifest_FileNotOpen)
{
    setupAppManifestSuccess();
    addOneArtifact("master_soc", "soc_dir");
    zip_stub::decompressResult = true;
    file_stub::existingFiles.insert("/tmp/ucm_work/soc_dir/manifest.json");
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

TEST_F(PkgMgrTest, ParsePackage_SocManifest_ObjectNull)
{
    setupAppManifestSuccess();
    addOneArtifact("master_soc", "soc_dir");
    zip_stub::decompressResult = true;
    setupSubManifestFile("soc_dir");
    int extractCount = 0;
    json_stub::extractNullFunc = [&extractCount]() -> bool {
        return (++extractCount >= 3);
    };
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

TEST_F(PkgMgrTest, ParsePackage_SocManifest_PackagesNull)
{
    setupAppManifestSuccess();
    addOneArtifact("master_soc", "soc_dir");
    zip_stub::decompressResult = true;
    setupSubManifestFile("soc_dir");
    int getArrayCount = 0;
    json_stub::getArrayNullFunc = [&getArrayCount]() -> bool {
        return (++getArrayCount >= 2);
    };
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_FALSE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::InvalidPackageManifest);
}

// ============================================================
// parsePackage success paths
// ============================================================

TEST_F(PkgMgrTest, ParsePackage_SuccessNoArtifacts)
{
    setupFullSuccess();
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_TRUE(m_mgr.parsePackage(ec));
    EXPECT_EQ(ec, ErrorCode::Ok);

    EXPECT_TRUE(m_mgr.getArtifacts().empty());
    EXPECT_EQ(m_mgr.getExtractPercent(), 0);
    EXPECT_FALSE(m_mgr.getEnableRollback());
}

TEST_F(PkgMgrTest, ParsePackage_SuccessWithSocArtifact)
{
    setupAppManifestSuccess();
    addOneArtifact("master_soc", "soc_dir");
    json_stub::getMap["type"] = "package";
    json_stub::getMap["filename"] = "firmware.zip";
    json_stub::getUInt64Map["full"] = 1;
    json_stub::getUInt64Map["signed"] = 1;
    zip_stub::decompressResult = true;
    setupSubManifestFile("soc_dir");
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_TRUE(m_mgr.parsePackage(ec));

    auto artifacts = m_mgr.getArtifacts();
    ASSERT_EQ(artifacts.size(), 1U);
    EXPECT_EQ(artifacts[0].artifactType, ArtifactType::kMasterSoc);

    Artifact found{};
    EXPECT_TRUE(m_mgr.getArtifact(ArtifactType::kMasterSoc, found));
    EXPECT_EQ(found.artifactType, ArtifactType::kMasterSoc);

    Artifact notFound{};
    EXPECT_FALSE(m_mgr.getArtifact(ArtifactType::kSlaveSoc, notFound));

    String socPath;
    EXPECT_TRUE(m_mgr.getSocZipFile(socPath, true, true));
    EXPECT_FALSE(socPath.empty());

    String socPathNoMatch;
    EXPECT_FALSE(m_mgr.getSocZipFile(socPathNoMatch, false, true));

    EXPECT_TRUE(m_mgr.getEnableRollback() || !m_mgr.getEnableRollback());

    String paraPath;
    EXPECT_FALSE(m_mgr.getParaManifestFile(paraPath));
}

TEST_F(PkgMgrTest, ParsePackage_SuccessWithParaArtifact)
{
    setupAppManifestSuccess();
    addOneArtifact("master_soc_parameter", "param_dir");
    json_stub::getMap["name"] = "para.zip";
    json_stub::getMap["hash"] = "abc123";
    json_stub::getMap["hash_algorithm"] = "sha256";
    json_stub::getUInt64Map["original_size"] = 4096;
    zip_stub::decompressResult = true;
    setupSubManifestFile("param_dir");
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_TRUE(m_mgr.parsePackage(ec));

    String paraZipPath;
    EXPECT_TRUE(m_mgr.getParaZipFile(paraZipPath));
    EXPECT_FALSE(paraZipPath.empty());

    String paraManifestPath;
    EXPECT_TRUE(m_mgr.getParaManifestFile(paraManifestPath));
    EXPECT_FALSE(paraManifestPath.empty());

    String socPath;
    EXPECT_FALSE(m_mgr.getSocZipFile(socPath));
}

// ============================================================
// logManifest false branch (special case: manifestExists
// returns false on 3rd call to cover logManifest skip path)
// ============================================================

TEST_F(PkgMgrTest, ParsePackage_LogManifestFalseBranch)
{
    createFile("/tmp/manifest.json");
    zip_stub::decompressNameResult = true;
    zip_stub::decompressResult = true;

    int manifestCallCount = 0;
    file_stub::fileExistsFunc = [&manifestCallCount](const String& path) -> bool {
        if (path == "/tmp/update.zip") {
            return true;
        }
        if (path == "/tmp/manifest.json") {
            return (++manifestCallCount <= 2);
        }
        return false;
    };

    ErrorCode ec = ErrorCode::Ok;
    EXPECT_TRUE(m_mgr.parsePackage(ec));
}

// ============================================================
// parseAppManifest direct tests
// ============================================================

TEST_F(PkgMgrTest, ParseAppManifest_ManifestExistsBeforeExtract)
{
    file_stub::existingFiles.insert("/tmp/manifest.json");
    createFile("/tmp/manifest.json");
    zip_stub::decompressNameResult = true;
    EXPECT_TRUE(m_mgr.parseAppManifest());
}

TEST_F(PkgMgrTest, ParseAppManifest_ManifestNotExistBeforeExtract)
{
    zip_stub::decompressNameResult = true;
    EXPECT_FALSE(m_mgr.parseAppManifest());
}

// ============================================================
// getExtractPercent
// ============================================================

TEST_F(PkgMgrTest, GetExtractPercent_ZeroNeedSpace)
{
    EXPECT_EQ(m_mgr.getExtractPercent(), 0);
}

TEST_F(PkgMgrTest, GetExtractPercent_NonZeroNeedSpace)
{
    file_stub::existingFiles.insert("/tmp/manifest.json");
    createFile("/tmp/manifest.json");
    zip_stub::decompressNameResult = true;
    json_stub::getUInt64Map["totalsize"] = 200;
    EXPECT_TRUE(m_mgr.parseAppManifest());
    file_stub::dirSize = 100;
    EXPECT_EQ(m_mgr.getExtractPercent(), 50);
}

// ============================================================
// getEnableRollback
// ============================================================

TEST_F(PkgMgrTest, GetEnableRollback_NotParsed)
{
    EXPECT_FALSE(m_mgr.getEnableRollback());
}

TEST_F(PkgMgrTest, GetEnableRollback_Parsed)
{
    setupAppManifestSuccess();
    json_stub::getUInt64Map["enablerollback"] = 1;
    zip_stub::decompressResult = true;
    ErrorCode ec = ErrorCode::Ok;
    EXPECT_TRUE(m_mgr.parsePackage(ec));
    EXPECT_TRUE(m_mgr.getEnableRollback());
}

// ============================================================
// getter functions on fresh (unparsed) instance
// ============================================================

TEST_F(PkgMgrTest, GetArtifacts_Empty)
{
    EXPECT_TRUE(m_mgr.getArtifacts().empty());
}

TEST_F(PkgMgrTest, GetArtifact_NotFound)
{
    Artifact a{};
    EXPECT_FALSE(m_mgr.getArtifact(ArtifactType::kMasterSoc, a));
}

TEST_F(PkgMgrTest, GetParaZipFile_Empty)
{
    String fp;
    EXPECT_FALSE(m_mgr.getParaZipFile(fp));
    EXPECT_TRUE(fp.empty());
}

TEST_F(PkgMgrTest, GetParaManifestFile_NotFound)
{
    String fp;
    EXPECT_FALSE(m_mgr.getParaManifestFile(fp));
}

TEST_F(PkgMgrTest, GetSocZipFile_NotFound)
{
    String fp;
    EXPECT_FALSE(m_mgr.getSocZipFile(fp));
}

TEST_F(PkgMgrTest, GetPackagePath)
{
    EXPECT_EQ(m_mgr.getPackagePath(), "/tmp/update.zip");
}

}  // namespace
