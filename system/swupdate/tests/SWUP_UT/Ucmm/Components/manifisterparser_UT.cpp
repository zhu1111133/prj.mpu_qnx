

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

/// @file         tests/SWUP_UT/Ucmm/Components/configstorer_UT.cpp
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
#include "manifestparser.hpp"
#include "persistence.hpp"
#include "fileUtility.hpp"
#include "stepmgr.hpp"
#include "ucmmpath.hpp"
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
using namespace bosch::bsw::ucmm::mnf_parser;
using namespace bosch::bsw::swupdate::per;

// Test fixture for ManifestParser class
class ManifestParserTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        STUB;
        // prepare vehiclepackage file
        if (swupdate::utl::dirExists(ota_paths::UCMM_WORK_DIRECTORY)) {
            swupdate::utl::deleteAllFiles(ota_paths::UCMM_WORK_DIRECTORY);
        }

        swupdate::utl::createPath(validManifest.c_str());
        swupdate::utl::copyFile(srcfile.c_str(), validManifest.c_str());
        swupdate::utl::copyFile(invalidsrcfile.c_str(), invalidManifest.c_str());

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

        manifestParser = std::make_unique<ManifestParser>(*paraRef, pkgMgr, *stepMgr, *subMgr);
    }

    void TearDown() override
    {
        STUB;
        delete paraRef;
    }

    std::unique_ptr<ManifestParser> manifestParser;

    ComponentParameterRef* paraRef;
    DataMgr::Ptr dataMgr{nullptr};
    Logger::Ptr logger{nullptr};
    PkgMgr::Ptr pkgMgr{nullptr};
    std::shared_ptr<StepMgr> stepMgr{nullptr};
    std::shared_ptr<SubMgr> subMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    String srcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehicle_package_manifest.json"};
    String invalidsrcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/invalidManifest.json"};
    String validManifest{ota_paths::UCMM_WORK_DIRECTORY + "/vehicle_package_manifest.json"};
    String notexistManifest{ota_paths::UCMM_WORK_DIRECTORY + "/notexists.json"};
    String invalidManifest{ota_paths::UCMM_WORK_DIRECTORY + "/invalidManifest.json"};
};

TEST_F(ManifestParserTest, OpenTest)
{
    manifestParser->open(validManifest);
    EXPECT_TRUE(manifestParser->m_strm.is_open());
}

TEST_F(ManifestParserTest, open_notexist)
{
    manifestParser->open(notexistManifest);
    EXPECT_FALSE(manifestParser->m_strm.is_open());
}

TEST_F(ManifestParserTest, ParseTest)
{
    manifestParser->open(validManifest);
    EXPECT_TRUE(manifestParser->parse());
}

TEST_F(ManifestParserTest, parse_notexist)
{
    manifestParser->open(notexistManifest);
    bool result = manifestParser->parse();
    ASSERT_FALSE(result);
}

TEST_F(ManifestParserTest, parse_set)
{
    manifestParser->open(validManifest);
    manifestParser->m_parsed = true;
    bool result = manifestParser->parse();
    ASSERT_FALSE(result);
}

TEST_F(ManifestParserTest, parse_invalid_manifest)
{
    manifestParser->open(invalidManifest);
    bool result = manifestParser->parse();
    ASSERT_FALSE(result);
}

TEST_F(ManifestParserTest, LoadConfigFileTest)
{
    EXPECT_TRUE(manifestParser->loadConfigFile(validManifest));
}

TEST_F(ManifestParserTest, LoadConfigFile_invalid)
{
    EXPECT_FALSE(manifestParser->loadConfigFile(invalidManifest));
}

TEST_F(ManifestParserTest, SaveConfigTest)
{
    EXPECT_NO_THROW(manifestParser->saveConfig());
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
