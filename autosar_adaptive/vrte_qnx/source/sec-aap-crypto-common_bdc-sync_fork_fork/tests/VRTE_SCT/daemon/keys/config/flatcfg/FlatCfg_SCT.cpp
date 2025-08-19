//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file
/// @brief     Unit test  for KeySlotManager class
/// @author    VRTE security team
/// @copyright 2021
///

#include <utility>

#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "ara/crypto/common/crypto_error_domain.h"

#include "config/flatcfg/FlatCfgParser.hpp"
#include "flatcfg/flatcfg_error.h"
#include <string>
#include <unistd.h>
namespace svc
{
namespace crypto
{
namespace config
{
namespace test
{
using namespace ara::crypto;
using namespace svc::crypto::config::test;

// Parse Empty File
TEST(FlatCfgParser, SCT1_EmptyFlatCfgFile)
{
    // C1
    ara::core::Map<ksp::KeySlotId, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration;
    ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration>
        cryptoProviderConfiguration;
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>
        ispecToKeySlotIdMap;
    // C2
    const char* cwd = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/Emptyfile/";
    std::string current_dir(cwd);

    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd, 1); // to override unwanted env variables

    auto result = FlatCfgParser::GetInstance().Parse(current_dir, keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(flatcfg::FlatCfgErrorCode::kFileEmpty, result.Error())
        << " Flatcfg parse returned error : " << (result.Error().Message().data())
        << " , env variable " << getenv("ECUCFG_ENV_VAR_ROOTFOLDER");
}

// no module instatiation
TEST(FlatCfgParser, SCT2_NoModuleInstantiation)
{
    // C1
    ara::core::Map<ksp::KeySlotId, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration;
    ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration>
        cryptoProviderConfiguration;
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>
        ispecToKeySlotIdMap;
    // C3
    const char* cwd = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/NoModuleInstantiation/";
    std::string current_dir(cwd);

    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd, 1); // to override unwanted env variables

    auto result = FlatCfgParser::GetInstance().Parse(current_dir, keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kEmptyContainer, result.Error())
        << " Flatcfg parse returned error : " << (result.Error().Message().data())
        << " , env variable " << getenv("ECUCFG_ENV_VAR_ROOTFOLDER");
}

// Valid Binary
TEST(FlatCfgParser, SCT3_ValidFlatCfgFile)
{
    // C1
    ara::core::Map<ksp::KeySlotId, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration;
    ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration>
        cryptoProviderConfiguration;
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>
        ispecToKeySlotIdMap;

    // C4
    const char* cwd = "/opt/vrte/_bin/share/test/bin/flatcfgdata";
    std::string current_dir(cwd);

    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd, 1); // to override unwanted env variables

    auto result = FlatCfgParser::GetInstance().Parse(current_dir, keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);

    ASSERT_TRUE(result.HasValue())
        << " Flatcfg parse returned error : " << (result.Error().Message().data())
        << " , env variable " << getenv("ECUCFG_ENV_VAR_ROOTFOLDER");
}

/* Invalid Folder Path*/
TEST(FlatCfgParser, SCT4_InvalidFolderPath)
{
    // C1
    ara::core::Map<ksp::KeySlotId, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration;
    ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration>
        cryptoProviderConfiguration;
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>
        ispecToKeySlotIdMap;
    // C5
    /*Here "InvalidFolderPath" directory is not present*/
    const char* cwd = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/InvalidFolderPath/";
    std::string current_dir(cwd);

    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd, 1); // to override unwanted env variables

    auto result = FlatCfgParser::GetInstance().Parse(current_dir, keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kEmptyContainer, result.Error())
        << " Flatcfg parse returned error : " << (result.Error().Message().data())
        << " , env variable " << getenv("ECUCFG_ENV_VAR_ROOTFOLDER");
}

/* No SW Cluster*/
TEST(FlatCfgParser, SCT5_NoSwCluster)
{
    // C1
    ara::core::Map<ksp::KeySlotId, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration;
    ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration>
        cryptoProviderConfiguration;
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>
        ispecToKeySlotIdMap;
    // C6
    const char* cwd = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/NoSwCluster/";
    std::string current_dir(cwd);

    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd, 1); // to override unwanted env variables

    auto result = FlatCfgParser::GetInstance().Parse(current_dir, keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kEmptyContainer, result.Error())
        << " Flatcfg parse returned error : " << (result.Error().Message().data())
        << " , env variable " << getenv("ECUCFG_ENV_VAR_ROOTFOLDER");
}

/* No Provider*/
TEST(FlatCfgParser, SCT6_NoProvider)
{
    // C1
    ara::core::Map<ksp::KeySlotId, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration;
    ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration>
        cryptoProviderConfiguration;
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>
        ispecToKeySlotIdMap;
    // C7
    const char* cwd = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/NoProvider/";
    std::string current_dir(cwd);

    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd, 1); // to override unwanted env variables

    auto result = FlatCfgParser::GetInstance().Parse(current_dir, keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kEmptyContainer, result.Error())
        << " Flatcfg parse returned error : " << (result.Error().Message().data())
        << " , env variable " << getenv("ECUCFG_ENV_VAR_ROOTFOLDER");
}

/* Invalid FlatCfgFile - Updated wrong functionCluster in json file*/
TEST(FlatCfgParser, SCT7_InvalidFlatCfgFile)
{
    // C1
    ara::core::Map<ksp::KeySlotId, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration;
    ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration>
        cryptoProviderConfiguration;
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>
        ispecToKeySlotIdMap;
    // C8
    const char* cwd = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/InvalidFlatCfgFile/";
    std::string current_dir(cwd);

    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd, 1); // to override unwanted env variables

    auto result = FlatCfgParser::GetInstance().Parse(current_dir, keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(flatcfg::FlatCfgErrorCode::kBadName, result.Error())
        << " Flatcfg parse returned error : " << (result.Error().Message().data())
        << " , env variable " << getenv("ECUCFG_ENV_VAR_ROOTFOLDER");
}
} // namespace test
} // namespace config
} // namespace crypto
} // namespace svc
