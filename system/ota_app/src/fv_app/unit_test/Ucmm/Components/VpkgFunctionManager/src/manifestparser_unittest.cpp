#include "gtest/gtest.h"

#include <cstdlib>
#include <fstream>

#include "interface/json_parser_interface.h"
#include "manifestparser.hpp"
#include "configstorer.hpp"
#include "vehicle_package_manifest_types.hpp"
#include "stepmgr.hpp"
#include "ucmmpath.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace mnf_parser
{
namespace
{
void ensureManifestFileExists(const String& path)
{
    const String dir = bosch::bsw::ota_paths::UCMM_WORK_DIRECTORY;
    std::ignore = std::system((String("mkdir -p ") + dir).c_str());
    std::ofstream out(path);
    out << "{}";
}
}  // namespace

TEST(ManifestParserTest, LoadConfigFileFailsWhenFileCannotBeOpened)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ManifestParser parser(paraRef, pkgMgr, stepMgr, subMgr);

    bosch::bsw::swupdate::json::g_jsonParseResult = bosch::bsw::swupdate::json::JSON_NO_ERROR;
    EXPECT_FALSE(parser.loadConfigFile("/tmp/does-not-exist-manifest.json"));
}

TEST(ManifestParserTest, LoadConfigFileSucceedsWhenFileExistsAndParserSucceeds)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ManifestParser parser(paraRef, pkgMgr, stepMgr, subMgr);

    ensureManifestFileExists(bosch::bsw::ota_paths::MANIFEST_JSON);
    bosch::bsw::swupdate::json::g_jsonParseResult = bosch::bsw::swupdate::json::JSON_NO_ERROR;

    EXPECT_TRUE(parser.loadConfigFile(bosch::bsw::ota_paths::MANIFEST_JSON));
}

TEST(ManifestParserTest, LoadConfigFileFailsWhenParserReportsError)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ManifestParser parser(paraRef, pkgMgr, stepMgr, subMgr);

    ensureManifestFileExists(bosch::bsw::ota_paths::MANIFEST_JSON);
    bosch::bsw::swupdate::json::g_jsonParseResult = bosch::bsw::swupdate::json::JSON_PARSE_ERROR;

    EXPECT_FALSE(parser.loadConfigFile(bosch::bsw::ota_paths::MANIFEST_JSON));
    bosch::bsw::swupdate::json::g_jsonParseResult = bosch::bsw::swupdate::json::JSON_NO_ERROR;
}

TEST(ManifestParserTest, OpenCalledTwiceResetsAndReparses)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ManifestParser parser(paraRef, pkgMgr, stepMgr, subMgr);

    ensureManifestFileExists(bosch::bsw::ota_paths::MANIFEST_JSON);
    bosch::bsw::swupdate::json::g_jsonParseResult = bosch::bsw::swupdate::json::JSON_NO_ERROR;

    EXPECT_TRUE(parser.loadConfigFile(bosch::bsw::ota_paths::MANIFEST_JSON));
    ensureManifestFileExists(bosch::bsw::ota_paths::MANIFEST_JSON);
    EXPECT_TRUE(parser.loadConfigFile(bosch::bsw::ota_paths::MANIFEST_JSON));
}

TEST(ManifestParserTest, LoadConfigFileSucceedsThenSucceedsAgainAfterReopen)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ManifestParser parser(paraRef, pkgMgr, stepMgr, subMgr);

    ensureManifestFileExists(bosch::bsw::ota_paths::MANIFEST_JSON);
    bosch::bsw::swupdate::json::g_jsonParseResult = bosch::bsw::swupdate::json::JSON_NO_ERROR;

    EXPECT_TRUE(parser.loadConfigFile(bosch::bsw::ota_paths::MANIFEST_JSON));

    ensureManifestFileExists(bosch::bsw::ota_paths::MANIFEST_JSON);
    EXPECT_TRUE(parser.loadConfigFile(bosch::bsw::ota_paths::MANIFEST_JSON));
}

TEST(ManifestParserTest, ParseCalledTwiceReturnsFalse)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ManifestParser parser(paraRef, pkgMgr, stepMgr, subMgr);

    ensureManifestFileExists(bosch::bsw::ota_paths::MANIFEST_JSON);
    bosch::bsw::swupdate::json::g_jsonParseResult = bosch::bsw::swupdate::json::JSON_NO_ERROR;

    parser.open(bosch::bsw::ota_paths::MANIFEST_JSON);
    EXPECT_TRUE(parser.parse());
    EXPECT_FALSE(parser.parse());
}

TEST(ManifestParserTest, ParseWithNullParserReturnsFalse)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ManifestParser parser(paraRef, pkgMgr, stepMgr, subMgr);

    ensureManifestFileExists(bosch::bsw::ota_paths::MANIFEST_JSON);
    bosch::bsw::swupdate::json::g_createParserResult() = false;
    EXPECT_FALSE(parser.loadConfigFile(bosch::bsw::ota_paths::MANIFEST_JSON));
    bosch::bsw::swupdate::json::g_createParserResult() = true;
}

TEST(ManifestParserTest, SaveConfigWithPopulatedData)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    auto pkgMgr = std::make_shared<PkgMgr>(paraRef);
    StepMgr stepMgr(paraRef);
    SubMgr subMgr(paraRef);
    ManifestParser parser(paraRef, pkgMgr, stepMgr, subMgr);

    auto cs = ConfigStorer::get_instance();
    cs->get_vehicle_rollout_step().clear();
    cs->get_driver_notification().clear();

    cs->AddNotificationStateValue("transfer");
    cs->AddApprovalRequiredValue(true);
    cs->PushBackDriverNotificationObj();

    cs->AddSoftwarePackageNameValue("SWP_SAVE");
    cs->AddSoftwarePackageSizeValue(2048.0);
    cs->PushBackSoftwarePackageObj();
    cs->PushBackSoftwarePackageStoringObj();
    cs->PushBackSoftwarePackageStepObj();
    cs->AddUcmValue("UCM_SAVE");
    cs->PushBackUcmStepObj();
    cs->PushBackVehicleRolloutStepObj();

    parser.saveConfig();

    EXPECT_TRUE(pkgMgr->isExistSwp("SWP_SAVE"));
}

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
