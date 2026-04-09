#include "gtest/gtest.h"

#include <cstdlib>
#include <fstream>

#include "fileUtility.hpp"
#include "interface/json_parser_interface.h"
#include "ucmmpath.hpp"
#include "vehiclepackage.hpp"
#include "zipUtility.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

TEST(VPkgTest, ReopenWithNoExpectedBytesMarksNoOngoingCampaign)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ARATypes::TransferIdType tid{};
    VPkg pkg(paraRef, pkgMgr, stepMgr, subMgr, tid, 0U, 0U, 0U);

    pkg.reopenVehiclePackage();

    EXPECT_EQ(pkg.getResultOfRecovery(), VPkg::Status::NoOngoingCampaign);
}

TEST(VPkgTest, ReopenWithIncompleteFileUsesPersistedFileSize)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ARATypes::TransferIdType tid{};
    VPkg pkg(paraRef, pkgMgr, stepMgr, subMgr, tid, 100U, 50U, 0U);

    bosch::bsw::swupdate::utl::g_fileSizeResult = 100U;
    pkg.reopenVehiclePackage();
    EXPECT_EQ(pkg.getResultOfRecovery(), VPkg::Status::SucceededWithIncompleteFile);

    bosch::bsw::swupdate::utl::g_fileSizeResult = 90U;
    pkg.reopenVehiclePackage();
    EXPECT_EQ(pkg.getResultOfRecovery(), VPkg::Status::FailedWithIncompleteFile);
}

TEST(VPkgTest, OpenVehiclePackageFailsForIncompleteTransfer)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ARATypes::TransferIdType tid{};
    VPkg pkg(paraRef, pkgMgr, stepMgr, subMgr, tid, 100U, 99U, 0U);

    EXPECT_FALSE(pkg.openVehiclePackage());
    EXPECT_EQ(pkg.getResultOfRecovery(), VPkg::Status::FailedWithIncompleteFile);
}

TEST(VPkgTest, OpenVehiclePackageSucceedsWhenExtractionAndManifestLoadingSucceed)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ARATypes::TransferIdType tid{};
    VPkg pkg(paraRef, pkgMgr, stepMgr, subMgr, tid, 100U, 100U, 0U);

    std::ignore = std::system((String("mkdir -p ") + bosch::bsw::ota_paths::UCMM_WORK_DIRECTORY).c_str());
    std::ofstream out(bosch::bsw::ota_paths::MANIFEST_JSON);
    out << "{}";
    out.close();

    bosch::bsw::swupdate::zip::g_decompressResult = true;
    bosch::bsw::swupdate::utl::g_fileExistsResult = true;
    bosch::bsw::swupdate::json::g_jsonParseResult = bosch::bsw::swupdate::json::JSON_NO_ERROR;

    EXPECT_TRUE(pkg.openVehiclePackage());
    EXPECT_EQ(pkg.getResultOfRecovery(), VPkg::Status::SucceededWithCompleteFile);
}

TEST(VPkgTest, OpenVehiclePackageFailsWhenExtractionFails)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ARATypes::TransferIdType tid{};
    VPkg pkg(paraRef, pkgMgr, stepMgr, subMgr, tid, 100U, 100U, 0U);

    bosch::bsw::swupdate::zip::g_decompressResult = false;

    EXPECT_FALSE(pkg.openVehiclePackage());
    EXPECT_EQ(pkg.getResultOfRecovery(), VPkg::Status::FailedWithCompleteFile);
}

TEST(VPkgTest, OpenVehiclePackageFailsWhenManifestNotFound)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ARATypes::TransferIdType tid{};
    VPkg pkg(paraRef, pkgMgr, stepMgr, subMgr, tid, 100U, 100U, 0U);

    bosch::bsw::swupdate::zip::g_decompressResult = true;
    bosch::bsw::swupdate::utl::g_fileExistsResult = false;

    EXPECT_FALSE(pkg.openVehiclePackage());
    EXPECT_EQ(pkg.getResultOfRecovery(), VPkg::Status::FailedWithCompleteFile);
}

TEST(VPkgTest, OpenVehiclePackageFailsWhenManifestParseFails)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ARATypes::TransferIdType tid{};
    VPkg pkg(paraRef, pkgMgr, stepMgr, subMgr, tid, 100U, 100U, 0U);

    std::ignore = std::system((String("mkdir -p ") + bosch::bsw::ota_paths::UCMM_WORK_DIRECTORY).c_str());
    std::ofstream out(bosch::bsw::ota_paths::MANIFEST_JSON);
    out << "{}";
    out.close();

    bosch::bsw::swupdate::zip::g_decompressResult = true;
    bosch::bsw::swupdate::utl::g_fileExistsResult = true;
    bosch::bsw::swupdate::json::g_jsonParseResult = bosch::bsw::swupdate::json::JSON_PARSE_ERROR;

    EXPECT_FALSE(pkg.openVehiclePackage());
    EXPECT_EQ(pkg.getResultOfRecovery(), VPkg::Status::FailedWithCompleteFile);
    bosch::bsw::swupdate::json::g_jsonParseResult = bosch::bsw::swupdate::json::JSON_NO_ERROR;
}

TEST(VPkgTest, ReopenWithCompleteFileCallsOpenVehiclePackage)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ARATypes::TransferIdType tid{};
    VPkg pkg(paraRef, pkgMgr, stepMgr, subMgr, tid, 100U, 100U, 0U);

    std::ignore = std::system((String("mkdir -p ") + bosch::bsw::ota_paths::UCMM_WORK_DIRECTORY).c_str());
    std::ofstream out(bosch::bsw::ota_paths::MANIFEST_JSON);
    out << "{}";
    out.close();

    bosch::bsw::swupdate::zip::g_decompressResult = true;
    bosch::bsw::swupdate::utl::g_fileExistsResult = true;
    bosch::bsw::swupdate::json::g_jsonParseResult = bosch::bsw::swupdate::json::JSON_NO_ERROR;

    pkg.reopenVehiclePackage();
    EXPECT_EQ(pkg.getResultOfRecovery(), VPkg::Status::SucceededWithCompleteFile);
}

TEST(VPkgTest, ReopenWithCompleteFileButOpenFails)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ARATypes::TransferIdType tid{};
    VPkg pkg(paraRef, pkgMgr, stepMgr, subMgr, tid, 100U, 100U, 0U);

    bosch::bsw::swupdate::zip::g_decompressResult = false;

    pkg.reopenVehiclePackage();
    EXPECT_EQ(pkg.getResultOfRecovery(), VPkg::Status::FailedWithCompleteFile);
}

TEST(VPkgTest, ExtractZipSecondDecompressFails)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ARATypes::TransferIdType tid{};
    VPkg pkg(paraRef, pkgMgr, stepMgr, subMgr, tid, 100U, 100U, 0U);

    bosch::bsw::swupdate::zip::g_decompressCallCount = 0;
    bosch::bsw::swupdate::zip::g_decompressFailOnCall = 2;
    bosch::bsw::swupdate::zip::g_decompressResult = true;

    EXPECT_FALSE(pkg.openVehiclePackage());
    EXPECT_EQ(pkg.getResultOfRecovery(), VPkg::Status::FailedWithCompleteFile);

    bosch::bsw::swupdate::zip::g_decompressFailOnCall = 0;
    bosch::bsw::swupdate::zip::g_decompressCallCount = 0;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
