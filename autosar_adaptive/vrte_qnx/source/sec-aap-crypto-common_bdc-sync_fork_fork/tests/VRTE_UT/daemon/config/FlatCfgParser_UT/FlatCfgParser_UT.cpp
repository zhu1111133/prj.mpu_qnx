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
/// @brief     Unit test  for FlatCfgFactory
/// @author    VRTE security team
/// @copyright 2022
///

#include "flatcfg/flatcfg.h"
#include "flatcfg/flatcfg_error.h"
#include "gmock/gmock.h"
#include <gtest/gtest.h>
#include <utility>
#define private public
#include "config/flatcfg/FlatCfgParser.hpp"
#undef private

#include "crypto_flatcfg_generated.h"

#include "Mock_flatcfg.h"

using ::testing::_;
using ::testing::Return;

flatcfg::testing::Mock_Flatcfg* flatcfg::testing::Mock_Flatcfg::s_pFlatCfgMock =
    nullptr; // required

namespace svc
{
namespace crypto
{
namespace config
{
namespace test
{
// test fixture

class FlatcfgParser_UT : public ::testing::Test
{
protected:
    FlatCfgParser& parser = config::FlatCfgParser::GetInstance();
    ara::core::Vector<ara::core::String> swcls;
     std::string FC = "CRYPTO";
     std::string kmoduleInstName  = "prpModule";
     std::string rulectx = "TestRuleCtx";
     std::string rulectx2 = "TestRuleCtx2";
     std::string keyShortName = "TestKeyslot";
     std::string certShortName = "Testcertslot";
     std::string ktestmappedInstanceSpecifier = "TestInstanceSpecifier";
     std::string CertTestmappedInstanceSpecifier = "CertTestInstanceSpecifier";
     std::string ktestProviderMappedISpecKey1 = "$Test$Crypto$Provider$Instance$Specifier1$";
     std::string ktestProviderMappedISpec1 = "Test/Crypto/Provider/Instance/Specifier1";
     std::string ktestProviderMappedISpecKey2 = "$Test$Crypto$Provider$Instance$Specifier2$";
     std::string ktestProviderMappedISpec2 = "Test/Crypto/Provider/Instance/Specifier2";
     std::string testAlgID = "1";
     std::string testdeploymentType = "CustomKeyFile1";
     std::string testdeploymentDetails = "testdeploymentDetails";
     std::string testAllowedUssageString = "testAllowedUssageString";
     std::string testAssociatedProvider = "WOLFCRYPT_PROVIDER"; // only supported provider as of now
     std::string anotherProvider = "SAMPLE_PROVIDER";

    flatcfg::testing::Mock_Flatcfg flatCfgMockObj;
    std::shared_ptr<CRYPTOFlatBuffer::CryptoModuleInstantiation> moduleInstantiationMock;
    std::shared_ptr<CRYPTOFlatBuffer::CryptoProvider> cryptoProviderMock;
    std::shared_ptr<CRYPTOFlatBuffer::CryptoProviderToPortPrototypeMapping> cryptoProviderToPortMappingMock;
    std::shared_ptr<CRYPTOFlatBuffer::testing::Mock_CRYPTOEcuCfg> mockFlatCfg;
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoModuleInstantiation> element1;
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoModuleInstantiation> element2;
    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoModuleInstantiation>>
        ModuleInst;
    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProvider>> providerTest;
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProvider> providerElement1;
    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProviderToPortPrototypeMapping>> providerToPortMappingTest;
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProviderToPortPrototypeMapping> providerToPortMappingElement1;
    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot>> keyslotContainer{};
    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::KeySlotISpecs>> ispectoKeyslotContainer{};
    std::shared_ptr<CRYPTOFlatBuffer::CryptoKeySlot> keyslotMock;
    std::shared_ptr<CRYPTOFlatBuffer::KeySlotISpecs> ipsectoKeyslotMock;
    std::shared_ptr<CRYPTOFlatBuffer::CryptoCertificate> certslotMock;
    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoCertificate>> certslotContainer{};
    std::shared_ptr<CRYPTOFlatBuffer::CryptoKeySlotContentAllowedUsage> allowedUsageMock;
    std::shared_ptr<CRYPTOFlatBuffer::RO_UID> allowedRO_uidMock;

    ara::core::Map<ksp::KeySlotId, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration;
    ara::core::Map<std::string,FlatCfgParser::CryptoProviderConfiguration>
        cryptoProviderConfiguration;
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>
        ispecToKeySlotIdMap;
    ara::core::Map<certstore::CertSlotId, config::CertConfigurationType::CertSlotConfiguration>
        mCertSlotConfig;

    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlotContentAllowedUsage>>
        allowedUsageVect;

    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::RO_UID>>
        allowedRO_uid_Vect;

    virtual void SetUp()
    {
        swcls = ara::core::Vector<ara::core::String>({"SoftwareCluster"});

        mockFlatCfg = std::make_shared<CRYPTOFlatBuffer::testing::Mock_CRYPTOEcuCfg>();

        // set up test data for module instantiation
        moduleInstantiationMock = std::make_shared<CRYPTOFlatBuffer::CryptoModuleInstantiation>();

        element1.SetObj(moduleInstantiationMock); // helper method on stub :)
        flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoModuleInstantiation>>
            ModuleInstTmp{element1, element2};
        ModuleInst = ModuleInstTmp;

        // set up test data for provider

        cryptoProviderMock = std::make_shared<CRYPTOFlatBuffer::CryptoProvider>();

        providerElement1.SetObj(cryptoProviderMock); // helper method on stub :)
        flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProvider>> ProviderTmp{
            providerElement1};

        providerTest = ProviderTmp;

        // Set up CryptoProviderToPortPrototypeMapping
        cryptoProviderToPortMappingMock = std::make_shared<CRYPTOFlatBuffer::CryptoProviderToPortPrototypeMapping>();
        providerToPortMappingElement1.SetObj(cryptoProviderToPortMappingMock);
        flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProviderToPortPrototypeMapping>> ProviderToPortMappingTmp{
            providerToPortMappingElement1};

        providerToPortMappingTest = ProviderToPortMappingTmp;

        keyslotMock = std::make_shared<CRYPTOFlatBuffer::CryptoKeySlot>();
        ipsectoKeyslotMock = std::make_shared<CRYPTOFlatBuffer::KeySlotISpecs>();
        keySlotConfiguration.clear(); // make this map out param clean for every iteration
        cryptoProviderConfiguration.clear();

        flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlotContentAllowedUsage> Usage1, Usage2;
        allowedUsageMock = std::make_shared<CRYPTOFlatBuffer::CryptoKeySlotContentAllowedUsage>();
        Usage1.SetObj(allowedUsageMock);
        Usage2.SetObj(allowedUsageMock);
        allowedUsageVect.push_back(Usage1);
        allowedUsageVect.push_back(Usage2);

        certslotMock = std::make_shared<CRYPTOFlatBuffer::CryptoCertificate>();
        parser.pcertSlotConfiguration.clear(); // make this map out param clean for every iteration
    }

    virtual void TearDown()
    {
        allowedUsageVect.clear();
    }

    /// @brief Utility function to aggregate repetitive expected calls
    void expectAllCallsTillModuleInstantiation()
    {
        ara::core::Result<std::shared_ptr<void>> resultPtr =
            ara::core::Result<std::shared_ptr<void>>::FromValue(mockFlatCfg);

        EXPECT_CALL(flatCfgMockObj, getSwClusterList())
            .Times(1)
            .WillOnce(
                Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swcls)));
        EXPECT_CALL(flatCfgMockObj, load(ara::core::String("SoftwareCluster")))
            .WillOnce(Return(resultPtr));
        EXPECT_CALL(*mockFlatCfg, functionCluster()).WillRepeatedly(Return(&FC));
        EXPECT_CALL(*mockFlatCfg, versionMajor());
        EXPECT_CALL(*mockFlatCfg, versionMinor());
        EXPECT_CALL(*mockFlatCfg, CryptoModuleInstantiation()).WillRepeatedly(Return(&ModuleInst));
        EXPECT_CALL(*moduleInstantiationMock, ruleContextKey())
            .WillRepeatedly(Return(&kmoduleInstName ));
    }

    /// @brief Utility function to aggregate repetitive expected calls

    void expectAllCallsTillProvider()
    {
        expectAllCallsTillModuleInstantiation();
        EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(&providerTest));
        EXPECT_CALL(*cryptoProviderMock, shortName()).WillRepeatedly(Return(&testAssociatedProvider));
        EXPECT_CALL(*mockFlatCfg, CryptoProviderToPortPrototypeMapping()).WillRepeatedly(Return(&providerToPortMappingTest));
        EXPECT_CALL(*cryptoProviderToPortMappingMock, providerShortName()).WillRepeatedly(Return(&testAssociatedProvider));
        EXPECT_CALL(*cryptoProviderToPortMappingMock, mappedInstanceSpecifier()).WillRepeatedly(Return(&ktestProviderMappedISpecKey1));
    }

    /// @brief Utility function to aggregate repetitive expected calls

    void expectAllCallsTillExportability()
    {
        EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
        EXPECT_CALL(*keyslotMock, slotType())
            .WillRepeatedly(Return(CRYPTOFlatBuffer::testing::CryptoKeySlotTypeEnum::Machine));
        EXPECT_CALL(*keyslotMock, slotCapacity()).WillRepeatedly(Return(1));

        EXPECT_CALL(*keyslotMock, cryptoObjectType())
            .WillRepeatedly(Return(CRYPTOFlatBuffer::testing::CryptoObjectTypeEnum::SymmetricKey));

        EXPECT_CALL(*keyslotMock, allocateShadowCopy()).WillRepeatedly(Return(true));

        EXPECT_CALL(*keyslotMock, allowedModification_allowContentTypeChange())
            .WillRepeatedly(Return(true));

        EXPECT_CALL(*keyslotMock, allowedModification_maxNumberOfAllowedUpdates())
            .WillRepeatedly(Return(1));
        EXPECT_CALL(*keyslotMock, allowedModification_exportability())
            .WillRepeatedly(Return(true));
    }

    void expectAllCallsTillExportabilityTwoKeyslots()
    {
        EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
        EXPECT_CALL(*keyslotMock, slotType())
            .WillRepeatedly(Return(CRYPTOFlatBuffer::testing::CryptoKeySlotTypeEnum::Machine));
        EXPECT_CALL(*keyslotMock, slotCapacity()).WillRepeatedly(Return(1));

        EXPECT_CALL(*keyslotMock, cryptoObjectType())
            .WillRepeatedly(Return(CRYPTOFlatBuffer::testing::CryptoObjectTypeEnum::SymmetricKey));

        EXPECT_CALL(*keyslotMock, allocateShadowCopy()).WillRepeatedly(Return(true));

        EXPECT_CALL(*keyslotMock, allowedModification_allowContentTypeChange())
            .WillRepeatedly(Return(true));

        EXPECT_CALL(*keyslotMock, allowedModification_maxNumberOfAllowedUpdates())
            .WillRepeatedly(Return(1));
        EXPECT_CALL(*keyslotMock, allowedModification_exportability())
            .WillRepeatedly(Return(true));
    }
    void expectCallsWithTwoProviders()
    {
        EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(&providerTest));
        EXPECT_CALL(*cryptoProviderMock, shortName())
                            .Times(4)
                            .WillOnce(Return(&anotherProvider))
                            .WillOnce(Return(&anotherProvider))
                            .WillOnce(Return(&testAssociatedProvider))
                            .WillOnce(Return(&testAssociatedProvider));
    }
    void expectCallsWithTwoProviderToPortPrototypeMappings()
    {
        EXPECT_CALL(*mockFlatCfg, CryptoProviderToPortPrototypeMapping()).WillRepeatedly(Return(&providerToPortMappingTest));
        EXPECT_CALL(*cryptoProviderToPortMappingMock, providerShortName())
                            .Times(4)
                            .WillOnce(Return(&anotherProvider))
                            .WillOnce(Return(&anotherProvider))
                            .WillOnce(Return(&testAssociatedProvider))
                            .WillOnce(Return(&testAssociatedProvider));
    }
    void expectCallsWithTwoMappedISpecs()
    {
        EXPECT_CALL(*mockFlatCfg, CryptoProviderToPortPrototypeMapping()).WillRepeatedly(Return(&providerToPortMappingTest));
        EXPECT_CALL(*cryptoProviderToPortMappingMock, providerShortName())
                            .Times(4)
                            .WillOnce(Return(&anotherProvider))
                            .WillOnce(Return(&anotherProvider))
                            .WillOnce(Return(&testAssociatedProvider))
                            .WillOnce(Return(&testAssociatedProvider));
        EXPECT_CALL(*cryptoProviderToPortMappingMock, mappedInstanceSpecifier())
                            .Times(4)
                            .WillOnce(Return(&ktestProviderMappedISpecKey1))
                            .WillOnce(Return(&ktestProviderMappedISpecKey1))
                            .WillOnce(Return(&ktestProviderMappedISpecKey2))
                            .WillOnce(Return(&ktestProviderMappedISpecKey2));

    }
    void expectAllCallsTillKeySlot()
    {
        flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
        of1.SetObj(keyslotMock);
        keyslotContainer.push_back(of1);
        expectAllCallsTillProvider();
        EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
        EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
        EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
        EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
        EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
            .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
        EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
        EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
            .WillRepeatedly(Return(&allowedUsageVect));
        expectAllCallsTillExportability();
        EXPECT_CALL(*allowedUsageMock, cryptoAllowedKeyslotUsage())
            .WillRepeatedly(Return(&testAllowedUssageString));
        EXPECT_CALL(*keyslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
        EXPECT_CALL(*keyslotMock, vrte_deploymentDetails())
            .WillRepeatedly(Return(&testdeploymentDetails));
        EXPECT_CALL(*keyslotMock, associatedProvider())
        .WillRepeatedly(Return(&testAssociatedProvider));
    }
};

/// @brief Unit Test of class FlatCfgParser
/////
///// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
///// @verbatim embed:rst:leading-slashes
/////   .. test_spec:: FlatCfgParser Unit Test
/////      :id: TS_UNIT_FLATCFGPARSER
/////      :status: accepted
/////      :tests:
/////      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
/////
/////      **Test Scope**
/////
/////      | Test the Parse function where configPathEnv is unset.
/////
/////      **Test Design**
/////
/////      Google test with interfaces for class FlatCfgParser.
/////
///// @endverbatim

TEST_F(FlatcfgParser_UT, configPathEnvisnullptr)
{
    unsetenv("ECUCFG_ENV_VAR_ROOTFOLDER");
    auto result = parser.Parse("./", keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);
    ASSERT_FALSE(result.HasValue());
}

/// @brief Unit Test of class FlatCfgParser
/////
///// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
///// @verbatim embed:rst:leading-slashes
/////   .. test_spec:: FlatCfgParser Unit Test
/////      :id: TS_UNIT_FLATCFGPARSER
/////      :status: accepted
/////      :tests:
/////      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
/////
/////      **Test Scope**
/////
/////      | Test the Insert Cert Slot Configuration functions.
/////
/////      **Test Design**
/////
/////      Google test with interfaces for class FlatCfgParser.
/////
///// @endverbatim

TEST_F(FlatcfgParser_UT, addAndgetcertconfiguration)
{
    parser.pcertSlotConfiguration.insert(
        {26, // CertSlotHandle
         {
             {ara::core::InstanceSpecifier(
                 "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_GoodCACert")},
             {
                 false, // isPrivate
                 true   // mWriteAccess
             },
             {"SWCertFile", "certstore/GoodCACert.bin"},
             ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER, // Associated provider
         }});

    auto result = parser.GetCertSlotConfiguration(mCertSlotConfig);
    ASSERT_TRUE(result.HasValue());
}
/// @brief Unit Test of class FlatCfgParser
/////
///// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
///// @verbatim embed:rst:leading-slashes
/////   .. test_spec:: FlatCfgParser Unit Test
/////      :id: TS_UNIT_FLATCFGPARSER
/////      :status: accepted
/////      :tests:
/////      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
/////
/////      **Test Scope**
/////
/////      | Test the Parse function where getSwClusterList fails with some error else than null
/////
/////      **Test Design**
/////
/////      Google test with interfaces for class FlatCfgParser.
/////
///// @endverbatim

TEST_F(FlatcfgParser_UT, getSwClusterListFailureWithoutValue)
{
    EXPECT_CALL(flatCfgMockObj, getSwClusterList())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::String>>(
            flatcfg::FlatCfgErrorCode::kInvalidFileName)));

    auto result = parser.Parse("./", keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);
    ASSERT_FALSE(result.HasValue());
}

/// @brief Unit Test of class FlatCfgParser
/////
///// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
///// @verbatim embed:rst:leading-slashes
/////   .. test_spec:: FlatCfgParser Unit Test
/////      :id: TS_UNIT_FLATCFGPARSER
/////      :status: accepted
/////      :tests:
/////      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
/////
/////      **Test Scope**
/////
/////      | Test the Parse function where getSwClusterList fails
/////
/////      **Test Design**
/////
/////      Google test with interfaces for class FlatCfgParser.
/////
///// @endverbatim
TEST_F(FlatcfgParser_UT, getSwClusterListFailure_EmptyList)
{
    auto swcls1 = ara::core::Vector<ara::core::String>({});

    std::shared_ptr<void> flatBuf = nullptr;
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(flatBuf);

    EXPECT_CALL(flatCfgMockObj, getSwClusterList())
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swcls1)));

    auto result = parser.Parse("./", keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);
    ASSERT_FALSE(result.HasValue());
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function where load fails other than nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim
TEST_F(FlatcfgParser_UT, loadFailureWithoutValue)
{
    EXPECT_CALL(flatCfgMockObj, getSwClusterList())
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swcls)));
    EXPECT_CALL(flatCfgMockObj, load(ara::core::String("SoftwareCluster")))
        .WillOnce(Return(
            ara::core::Result<std::shared_ptr<void>>(flatcfg::FlatCfgErrorCode::kFileAccessError)));

    //    std::string path = "./";
    auto result = parser.Parse("./", keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);
    ASSERT_FALSE(result.HasValue());
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function where flatcfg load fails returns nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim
TEST_F(FlatcfgParser_UT, loadFailure_nullptr)
{
    std::shared_ptr<void> flatBuf = nullptr;
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(flatBuf);

    EXPECT_CALL(flatCfgMockObj, getSwClusterList())
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swcls)));
    EXPECT_CALL(flatCfgMockObj, load(ara::core::String("SoftwareCluster")))
        .WillOnce(Return(result_ptr));

    auto result = parser.Parse("./", keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);
    ASSERT_FALSE(result.HasValue());
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper functional cluster  : nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, FunctionCluster_NULL)
{
    ara::core::Result<std::shared_ptr<void>> resultPtr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(mockFlatCfg);
    EXPECT_CALL(flatCfgMockObj, getSwClusterList())
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swcls)));
    EXPECT_CALL(flatCfgMockObj, load(ara::core::String("SoftwareCluster")))
        .WillOnce(Return(resultPtr));
    EXPECT_CALL(*mockFlatCfg, functionCluster()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_FALSE(result.HasValue());
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper functional cluster , different FC
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, WrongFunctionCluster)
{
    ara::core::Result<std::shared_ptr<void>> resultPtr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(mockFlatCfg);
    std::string FC1 = "COM";

    EXPECT_CALL(flatCfgMockObj, getSwClusterList())
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swcls)));
    EXPECT_CALL(flatCfgMockObj, load(ara::core::String("SoftwareCluster")))
        .WillOnce(Return(resultPtr));
    EXPECT_CALL(*mockFlatCfg, functionCluster())
        .WillRepeatedly(Return(&FC1)); // wrong FC, not crypto

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_FALSE(result.HasValue());
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper Module instantiation : nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, ModuleInstantiation_nullptr)
{
    ara::core::Result<std::shared_ptr<void>> resultPtr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(mockFlatCfg);

    EXPECT_CALL(flatCfgMockObj, getSwClusterList())
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swcls)));
    EXPECT_CALL(flatCfgMockObj, load(ara::core::String("SoftwareCluster")))
        .WillOnce(Return(resultPtr));
    EXPECT_CALL(*mockFlatCfg, functionCluster()).WillRepeatedly(Return(&FC));
    EXPECT_CALL(*mockFlatCfg, versionMajor());
    EXPECT_CALL(*mockFlatCfg, versionMinor());
    EXPECT_CALL(*mockFlatCfg, CryptoModuleInstantiation()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_FALSE(result.HasValue());
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper Module instantiation : empty
///      container
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, ModuleInstantiation_EmptyContainer)
{
    ara::core::Result<std::shared_ptr<void>> resultPtr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(mockFlatCfg);

    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoModuleInstantiation>>
        ModuleInst1{};

    EXPECT_CALL(flatCfgMockObj, getSwClusterList())
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swcls)));
    EXPECT_CALL(flatCfgMockObj, load(ara::core::String("SoftwareCluster")))
        .WillOnce(Return(resultPtr));
    EXPECT_CALL(*mockFlatCfg, functionCluster()).WillRepeatedly(Return(&FC));
    EXPECT_CALL(*mockFlatCfg, versionMajor());
    EXPECT_CALL(*mockFlatCfg, versionMinor());
    EXPECT_CALL(*mockFlatCfg, CryptoModuleInstantiation()).WillRepeatedly(Return(&ModuleInst1));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_FALSE(result.HasValue());
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper Module instantiation , improper
///      naming container
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, ModuleInstantiation_ImproperNaming)
{
    ara::core::Result<std::shared_ptr<void>> resultPtr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(mockFlatCfg);

    element1.SetObj(moduleInstantiationMock);

    EXPECT_CALL(flatCfgMockObj, getSwClusterList())
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swcls)));
    EXPECT_CALL(flatCfgMockObj, load(ara::core::String("SoftwareCluster")))
        .WillOnce(Return(resultPtr));
    EXPECT_CALL(*mockFlatCfg, functionCluster()).WillRepeatedly(Return(&FC));
    EXPECT_CALL(*mockFlatCfg, versionMajor());
    EXPECT_CALL(*mockFlatCfg, versionMinor());
    EXPECT_CALL(*mockFlatCfg, CryptoModuleInstantiation()).WillRepeatedly(Return(&ModuleInst));
    EXPECT_CALL(*moduleInstantiationMock, ruleContextKey()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_FALSE(result.HasValue());
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper Module instantiation , Null
///      element
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, ModuleInstantiation_NullElement)
{
    ara::core::Result<std::shared_ptr<void>> resultPtr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(mockFlatCfg);

    element1.SetObj(nullptr);

    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoModuleInstantiation>>
        ModuleInstLocal{element1, element2};

    EXPECT_CALL(flatCfgMockObj, getSwClusterList())
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swcls)));
    EXPECT_CALL(flatCfgMockObj, load(ara::core::String("SoftwareCluster")))
        .WillOnce(Return(resultPtr));
    EXPECT_CALL(*mockFlatCfg, functionCluster()).WillRepeatedly(Return(&FC));
    EXPECT_CALL(*mockFlatCfg, versionMajor());
    EXPECT_CALL(*mockFlatCfg, versionMinor());
    EXPECT_CALL(*mockFlatCfg, CryptoModuleInstantiation()).WillRepeatedly(Return(&ModuleInstLocal));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_FALSE(result.HasValue());
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of no configured provider : nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, Provider_Nullptr)
{
    expectAllCallsTillModuleInstantiation();
    EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(0U, cryptoProviderConfiguration.size());
}

TEST_F(FlatcfgParser_UT, Provider_emptyProvidersContainer)
{
    expectAllCallsTillModuleInstantiation();
    // crypto provider elements
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProvider> cpElement1;
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProvider> cpElement2;
    cpElement1.SetObj(nullptr);
    cpElement2.SetObj(nullptr);

    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProvider>> CryptoProviders{
        cpElement1,
        cpElement2};
    EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(&CryptoProviders));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(0U, cryptoProviderConfiguration.size());
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of no configured provider : empty provider
///      container
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, Provider_Empty)
{
    // test data for this case needs to be set up specially

    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProvider>> providerTestLocal;

    expectAllCallsTillModuleInstantiation();
    EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(&providerTestLocal));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(0U, cryptoProviderConfiguration.size());
}

TEST_F(FlatcfgParser_UT, Provider_EmptyShortName)
{
    expectAllCallsTillModuleInstantiation();
    EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(&providerTest));
    EXPECT_CALL(*cryptoProviderMock, shortName()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(0U, cryptoProviderConfiguration.size());
}

TEST_F(FlatcfgParser_UT, Provider_SuccessOneProvider)
{
    expectAllCallsTillModuleInstantiation();
    EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(&providerTest));
    EXPECT_CALL(*cryptoProviderMock, shortName()).WillRepeatedly(Return(&testAssociatedProvider));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(1U, cryptoProviderConfiguration.size());

    // test already present CP
    expectAllCallsTillModuleInstantiation();
    EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(&providerTest));
    EXPECT_CALL(*cryptoProviderMock, shortName()).WillRepeatedly(Return(&testAssociatedProvider));
    result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(1U, cryptoProviderConfiguration.size());
}

TEST_F(FlatcfgParser_UT, Provider_SuccessTwoProvider)
{
    expectAllCallsTillModuleInstantiation();
    //Set another Crypto Provider
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProvider> providerElement2;
    providerElement2.SetObj(cryptoProviderMock); // helper method on stub :)
    providerTest.push_back(providerElement2);

    expectCallsWithTwoProviders();
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(2U, cryptoProviderConfiguration.size());
}

TEST_F(FlatcfgParser_UT, ProviderToPortMapping_NullElementMapping)
{
    expectAllCallsTillModuleInstantiation();
    EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(&providerTest));
    EXPECT_CALL(*cryptoProviderMock, shortName()).WillRepeatedly(Return(&testAssociatedProvider));
    // crypto provider elements
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProviderToPortPrototypeMapping> cpElement1;
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProviderToPortPrototypeMapping> cpElement2;
    cpElement1.SetObj(nullptr);
    cpElement2.SetObj(nullptr);

    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProviderToPortPrototypeMapping>> CryptoProviderMappings{
        cpElement1,
        cpElement2};
    EXPECT_CALL(*mockFlatCfg, CryptoProviderToPortPrototypeMapping()).WillRepeatedly(Return(&CryptoProviderMappings));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(1, cryptoProviderConfiguration.size());
    ASSERT_TRUE(cryptoProviderConfiguration.find(testAssociatedProvider) != cryptoProviderConfiguration.end());
    ASSERT_EQ(1,cryptoProviderConfiguration[testAssociatedProvider].providerId);
    ASSERT_EQ(0,cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.size());
}

TEST_F(FlatcfgParser_UT, ProviderToPortMapping_OneProviderEmptyMapping)
{
    expectAllCallsTillModuleInstantiation();
    EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(&providerTest));
    EXPECT_CALL(*cryptoProviderMock, shortName()).WillRepeatedly(Return(&testAssociatedProvider));
    EXPECT_CALL(*mockFlatCfg, CryptoProviderToPortPrototypeMapping()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(1, cryptoProviderConfiguration.size());
    ASSERT_TRUE(cryptoProviderConfiguration.find(testAssociatedProvider) != cryptoProviderConfiguration.end());
    ASSERT_EQ(1,cryptoProviderConfiguration[testAssociatedProvider].providerId);
    ASSERT_EQ(0,cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.size());
}

TEST_F(FlatcfgParser_UT, ProviderToPortMapping_OneProviderEmptyMappedProviderShortName)
{
    expectAllCallsTillModuleInstantiation();
    EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(&providerTest));
    EXPECT_CALL(*cryptoProviderMock, shortName()).WillRepeatedly(Return(&testAssociatedProvider));
    EXPECT_CALL(*mockFlatCfg, CryptoProviderToPortPrototypeMapping()).WillRepeatedly(Return(&providerToPortMappingTest));
    EXPECT_CALL(*cryptoProviderToPortMappingMock, providerShortName()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(1, cryptoProviderConfiguration.size());
    ASSERT_TRUE(cryptoProviderConfiguration.find(testAssociatedProvider) != cryptoProviderConfiguration.end());
    ASSERT_EQ(1,cryptoProviderConfiguration[testAssociatedProvider].providerId);
    ASSERT_EQ(0,cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.size());
}

TEST_F(FlatcfgParser_UT, ProviderToPortMapping_OneProviderEmptyMappedISpec)
{
    expectAllCallsTillModuleInstantiation();
    EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(&providerTest));
    EXPECT_CALL(*cryptoProviderMock, shortName()).WillRepeatedly(Return(&testAssociatedProvider));
    EXPECT_CALL(*mockFlatCfg, CryptoProviderToPortPrototypeMapping()).WillRepeatedly(Return(&providerToPortMappingTest));
    EXPECT_CALL(*cryptoProviderToPortMappingMock, providerShortName()).WillRepeatedly(Return(&testAssociatedProvider));
    EXPECT_CALL(*cryptoProviderToPortMappingMock, mappedInstanceSpecifier()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(1, cryptoProviderConfiguration.size());
    ASSERT_TRUE(cryptoProviderConfiguration.find(testAssociatedProvider) != cryptoProviderConfiguration.end());
    ASSERT_EQ(1,cryptoProviderConfiguration[testAssociatedProvider].providerId);
    ASSERT_EQ(0,cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.size());
}

TEST_F(FlatcfgParser_UT, ProviderToPortMapping_WrongISpecToProviderMapping)
{
    expectAllCallsTillModuleInstantiation();
    ara::core::InstanceSpecifier testmappedInstanceSpecifier(
    ktestProviderMappedISpec1);
    EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(&providerTest));
    EXPECT_CALL(*cryptoProviderMock, shortName()).WillRepeatedly(Return(&testAssociatedProvider));
    EXPECT_CALL(*mockFlatCfg, CryptoProviderToPortPrototypeMapping()).WillRepeatedly(Return(&providerToPortMappingTest));
    EXPECT_CALL(*cryptoProviderToPortMappingMock, providerShortName()).WillRepeatedly(Return(&anotherProvider));
    EXPECT_CALL(*cryptoProviderToPortMappingMock, mappedInstanceSpecifier()).WillRepeatedly(Return(&ktestProviderMappedISpecKey1));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(1, cryptoProviderConfiguration.size());
    ASSERT_TRUE(cryptoProviderConfiguration.find(testAssociatedProvider) != cryptoProviderConfiguration.end());
    ASSERT_EQ(1,cryptoProviderConfiguration[testAssociatedProvider].providerId);
    ASSERT_EQ(0,cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.size());
}

TEST_F(FlatcfgParser_UT, ProviderToPortMapping_SuccessOneProviderOneMappedISpec)
{
    ara::core::InstanceSpecifier testmappedInstanceSpecifier(
    ktestProviderMappedISpec1);
    expectAllCallsTillProvider();

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(1, cryptoProviderConfiguration.size());
    ASSERT_TRUE(cryptoProviderConfiguration.find(testAssociatedProvider) != cryptoProviderConfiguration.end());
    ASSERT_EQ(1,cryptoProviderConfiguration[testAssociatedProvider].providerId);
    ASSERT_EQ(1,cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.size());
    ASSERT_TRUE(cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.find(testmappedInstanceSpecifier) 
                != cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.end());
}

TEST_F(FlatcfgParser_UT, ProviderToPortMapping_OneProviderDuplicateISpec)
{
    ara::core::InstanceSpecifier testmappedInstanceSpecifier(
    ktestProviderMappedISpec1);

    //Set one more Crypto Provider to Port Mapping
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProviderToPortPrototypeMapping> providerToPortMappingElement2;
    providerToPortMappingElement2.SetObj(cryptoProviderToPortMappingMock);
    providerToPortMappingTest.push_back(providerToPortMappingElement2);

    expectAllCallsTillModuleInstantiation();
    EXPECT_CALL(*mockFlatCfg, CryptoProvider()).WillRepeatedly(Return(&providerTest));
    EXPECT_CALL(*cryptoProviderMock, shortName()).WillRepeatedly(Return(&testAssociatedProvider));
    EXPECT_CALL(*mockFlatCfg, CryptoProviderToPortPrototypeMapping()).WillRepeatedly(Return(&providerToPortMappingTest));
    EXPECT_CALL(*cryptoProviderToPortMappingMock, providerShortName()).WillRepeatedly(Return(&testAssociatedProvider));
    EXPECT_CALL(*cryptoProviderToPortMappingMock, mappedInstanceSpecifier()).WillRepeatedly(Return(&ktestProviderMappedISpecKey1));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(1, cryptoProviderConfiguration.size());
    ASSERT_TRUE(cryptoProviderConfiguration.find(testAssociatedProvider) != cryptoProviderConfiguration.end());
    ASSERT_EQ(1,cryptoProviderConfiguration[testAssociatedProvider].providerId);
    ASSERT_EQ(1,cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.size());
    ASSERT_TRUE(cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.find(testmappedInstanceSpecifier) 
                != cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.end());
}

TEST_F(FlatcfgParser_UT, ProviderToPortMapping_TwoProviderDuplicateISpec)
{
    ara::core::InstanceSpecifier testmappedInstanceSpecifier(
    ktestProviderMappedISpec1);
    std::string anotherProvider = "SAMPLE_PROVIDER";
    expectAllCallsTillModuleInstantiation();
    //Set another Crypto Provider
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProvider> providerElement2;
    providerElement2.SetObj(cryptoProviderMock); // helper method on stub :)
    providerTest.push_back(providerElement2);

    //Set one more Crypto Provider to Port Mapping
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProviderToPortPrototypeMapping> providerToPortMappingElement2;
    providerToPortMappingElement2.SetObj(cryptoProviderToPortMappingMock);
    providerToPortMappingTest.push_back(providerToPortMappingElement2);

    expectCallsWithTwoProviders();
    expectCallsWithTwoProviderToPortPrototypeMappings();
    EXPECT_CALL(*cryptoProviderToPortMappingMock, mappedInstanceSpecifier()).WillRepeatedly(Return(&ktestProviderMappedISpecKey1));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(2, cryptoProviderConfiguration.size());

    ASSERT_TRUE(cryptoProviderConfiguration.find(testAssociatedProvider) != cryptoProviderConfiguration.end());
    ASSERT_TRUE(cryptoProviderConfiguration.find(anotherProvider) != cryptoProviderConfiguration.end());

    ASSERT_EQ(1,cryptoProviderConfiguration[testAssociatedProvider].providerId);
    ASSERT_EQ(5,cryptoProviderConfiguration[anotherProvider].providerId);

    ASSERT_EQ(1,cryptoProviderConfiguration[anotherProvider].mappedInstanceSpecifiers.size());
    ASSERT_TRUE(cryptoProviderConfiguration[anotherProvider].mappedInstanceSpecifiers.find(testmappedInstanceSpecifier) 
                != cryptoProviderConfiguration[anotherProvider].mappedInstanceSpecifiers.end());
}

TEST_F(FlatcfgParser_UT, ProviderToPortMapping_SuccessTwoProviderTwoISpecs)
{
    ara::core::InstanceSpecifier testmappedInstanceSpecifier1(
    ktestProviderMappedISpec1);
    std::string anotherProvider = "SAMPLE_PROVIDER";
    ara::core::InstanceSpecifier testmappedInstanceSpecifier2(
    ktestProviderMappedISpec2);
    expectAllCallsTillModuleInstantiation();
    //Set another Crypto Provider
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProvider> providerElement2;
    providerElement2.SetObj(cryptoProviderMock); // helper method on stub :)
    providerTest.push_back(providerElement2);

    //Set one more Crypto Provider to Port Mapping
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProviderToPortPrototypeMapping> providerToPortMappingElement2;
    providerToPortMappingElement2.SetObj(cryptoProviderToPortMappingMock);
    providerToPortMappingTest.push_back(providerToPortMappingElement2);

    expectCallsWithTwoProviders();
    expectCallsWithTwoMappedISpecs();

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(2, cryptoProviderConfiguration.size());

    ASSERT_TRUE(cryptoProviderConfiguration.find(anotherProvider) != cryptoProviderConfiguration.end());
    ASSERT_EQ(5,cryptoProviderConfiguration[anotherProvider].providerId);
    ASSERT_EQ(1,cryptoProviderConfiguration[anotherProvider].mappedInstanceSpecifiers.size());
    ASSERT_TRUE(cryptoProviderConfiguration[anotherProvider].mappedInstanceSpecifiers.find(testmappedInstanceSpecifier1) 
                != cryptoProviderConfiguration[anotherProvider].mappedInstanceSpecifiers.end());

    ASSERT_TRUE(cryptoProviderConfiguration.find(testAssociatedProvider) != cryptoProviderConfiguration.end());
    ASSERT_EQ(1,cryptoProviderConfiguration[testAssociatedProvider].providerId);
    ASSERT_EQ(1,cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.size());
    ASSERT_TRUE(cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.find(testmappedInstanceSpecifier2) 
                != cryptoProviderConfiguration[testAssociatedProvider].mappedInstanceSpecifiers.end());

}
/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of no configured keyslots, nullptr
///      naming container
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, Keyslots_Nullptr)
{
    ara::core::Result<std::shared_ptr<void>> resultPtr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(mockFlatCfg);
    expectAllCallsTillProvider();
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(nullptr));
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function in case of no configured keyslots ,when config
///      contains empty container of keyslots naming container
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, EmptyContainerOfKeyslots)
{
    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function in case of no configured keyslots, When keyslot element is null
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeySlotElementNull)
{
    // key slots elements
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> ksElement1;
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> ksElement2;
    ksElement2.SetObj(nullptr);
    ksElement1.SetObj(nullptr);

    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot>> KeyslotLocal{
        ksElement1,
        ksElement2};

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&KeyslotLocal));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function in case of  improper configured keyslots ,when config
///      keyslot elements contain rulecontext key which is nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeyslotError_RuleContextKeyNullptr)
{
    // key slots

    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function in case of  improper configured keyslots ,when config
///      keyslot elements contain keyslots whose shortname is nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeyslotError_ShortNameNullptr)
{
    // keyslots test data
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(nullptr));
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured keyslots ,when config
///      keyslot elements contain keyslots whose shortname is nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeyslotError_DuplicateKeyslot)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1, of2;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    of2.SetObj(keyslotMock);
    keyslotContainer.push_back(of2);

    // allowed usage

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVect));

    EXPECT_CALL(*allowedUsageMock, cryptoAllowedKeyslotUsage())
        .WillRepeatedly(Return(&testAllowedUssageString));
    EXPECT_CALL(*keyslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*keyslotMock, vrte_deploymentDetails())
        .WillRepeatedly(Return(&testdeploymentDetails));
    EXPECT_CALL(*keyslotMock, associatedProvider())
        .WillRepeatedly(Return(&testAssociatedProvider));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, slotType())
        .WillRepeatedly(Return(CRYPTOFlatBuffer::testing::CryptoKeySlotTypeEnum::Machine));
    EXPECT_CALL(*keyslotMock, slotCapacity()).WillRepeatedly(Return(1));

    EXPECT_CALL(*keyslotMock, cryptoObjectType())
        .WillRepeatedly(Return(CRYPTOFlatBuffer::testing::CryptoObjectTypeEnum::SymmetricKey));

    EXPECT_CALL(*keyslotMock, allocateShadowCopy()).WillRepeatedly(Return(true));

    EXPECT_CALL(*keyslotMock, allowedModification_allowContentTypeChange())
        .WillRepeatedly(Return(true));

    EXPECT_CALL(*keyslotMock, allowedModification_maxNumberOfAllowedUpdates())
        .WillRepeatedly(Return(1));
    EXPECT_CALL(*keyslotMock, allowedModification_exportability()).WillRepeatedly(Return(true));
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());

    ASSERT_TRUE(1 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured keyslots ,when config
///      keyslot elements contain keyslots whose mapped instance specifier  is nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeyslotError_MappedInstanceSpecifierNull)
{
    // key slots
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured keyslots ,when config
///      keyslot elements contain keyslots whose Alg ID is nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeyslotError_AlgIDNull)
{
    // key slots

    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(nullptr));
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured keyslots ,when config
///      keyslot elements contain keyslots whose Alg ID is invalid , out of range
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeyslotError_AlgIDInvalid)
{
    // key slots

    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    std::shared_ptr<CRYPTOFlatBuffer::CryptoKeySlot> keyslotMock_local =
        std::make_shared<CRYPTOFlatBuffer::CryptoKeySlot>();
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of2;
    of2.SetObj(keyslotMock_local);
    keyslotContainer.push_back(of2);
    std::string invalid_alg = "99"; // not supported yet

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(nullptr));

    EXPECT_CALL(*keyslotMock_local, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock_local, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock_local, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock_local, cryptoAlgId()).WillRepeatedly(Return(&invalid_alg));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function keyslot config, with prototype props AlgID being AlgIdAny
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, Keyslot_AlgIDAny)
{
    // key slots
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    std::string testAlgIDAny = "0";

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgIDAny));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVect));

    EXPECT_CALL(*keyslotMock, slotType())
        .WillRepeatedly(Return(CRYPTOFlatBuffer::testing::CryptoKeySlotTypeEnum::Machine));
    EXPECT_CALL(*keyslotMock, slotCapacity()).WillRepeatedly(Return(1));

    EXPECT_CALL(*keyslotMock, cryptoObjectType())
        .WillRepeatedly(Return(CRYPTOFlatBuffer::testing::CryptoObjectTypeEnum::SymmetricKey));

    EXPECT_CALL(*keyslotMock, allocateShadowCopy()).WillRepeatedly(Return(true));

    EXPECT_CALL(*keyslotMock, allowedModification_allowContentTypeChange())
        .WillRepeatedly(Return(true));

    EXPECT_CALL(*keyslotMock, allowedModification_maxNumberOfAllowedUpdates())
        .WillRepeatedly(Return(1));
    EXPECT_CALL(*keyslotMock, allowedModification_exportability()).WillRepeatedly(Return(true));
    EXPECT_CALL(*allowedUsageMock, cryptoAllowedKeyslotUsage())
        .WillRepeatedly(Return(&testAllowedUssageString));
    EXPECT_CALL(*keyslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*keyslotMock, vrte_deploymentDetails())
        .WillRepeatedly(Return(&testdeploymentDetails));
    EXPECT_CALL(*keyslotMock, associatedProvider())
        .WillRepeatedly(Return(&testAssociatedProvider));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_FALSE(0 == keySlotConfiguration.size());

    auto foundKeySlotConfig = keySlotConfiguration.find(1);
    ASSERT_NE(foundKeySlotConfig, keySlotConfiguration.end());

    ASSERT_EQ(0, foundKeySlotConfig->second.PrototypeProps.mAlgId);
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured keyslots ,when config
///      keyslot elements contain keyslots whose Allowed usage  is nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeyslotError_AllowedUsageNull)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage()).WillRepeatedly(Return(nullptr));
    expectAllCallsTillExportability();
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured keyslots ,when config
///      keyslot elements contain keyslots whose Allowed usage  is Empty
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeyslotError_AllowedUsageEmpty)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    // allowed usage
    // empty container
    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlotContentAllowedUsage>>
        allowedUsageVectLocal{};

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVectLocal));
    expectAllCallsTillExportability();

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}
/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured keyslots ,
///      when allowed usage container has nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeyslotError_AllowedUsageElementNull)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    // allowed usage
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlotContentAllowedUsage> AllowedUsageElement1,
        AllowedUsageElement2;
    AllowedUsageElement1.SetObj(nullptr);
    AllowedUsageElement2.SetObj(nullptr);
    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlotContentAllowedUsage>>
        allowedUsageVectLocal{AllowedUsageElement1, AllowedUsageElement2};

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVectLocal));
    expectAllCallsTillExportability();
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured keyslots ,
///      when allowed usage container has an element which is a  null string
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeyslotError_AllowedUsageElementStringNull)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    // allowed usage

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVect));

    expectAllCallsTillExportability();
    EXPECT_CALL(*allowedUsageMock, cryptoAllowedKeyslotUsage()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured keyslots ,
///      when Deployment type is null
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeyslotError_DeploymentTypeNull)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVect));
    expectAllCallsTillExportability();
    EXPECT_CALL(*allowedUsageMock, cryptoAllowedKeyslotUsage())
        .WillRepeatedly(Return(&testAllowedUssageString));
    EXPECT_CALL(*keyslotMock, vrte_deploymentType()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}
/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured keyslots ,
///      when Deployment details is null
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeyslotError_DeploymentDetailsNull)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVect));
    expectAllCallsTillExportability();
    EXPECT_CALL(*allowedUsageMock, cryptoAllowedKeyslotUsage())
        .WillRepeatedly(Return(&testAllowedUssageString));
    EXPECT_CALL(*keyslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*keyslotMock, vrte_deploymentDetails()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured keyslots ,
///      when Associated provider is null
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeyslotError_AssociatedProviderNull)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVect));
    expectAllCallsTillExportability();
    EXPECT_CALL(*allowedUsageMock, cryptoAllowedKeyslotUsage())
        .WillRepeatedly(Return(&testAllowedUssageString));
    EXPECT_CALL(*keyslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*keyslotMock, vrte_deploymentDetails())
        .WillRepeatedly(Return(&testdeploymentDetails));
    EXPECT_CALL(*keyslotMock, associatedProvider()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for error case, unsupported provider
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, UnsupportedProvider)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    std::string UnsupportedProvider = "UnsupportedProvider";

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVect));
    expectAllCallsTillExportability();
    EXPECT_CALL(*allowedUsageMock, cryptoAllowedKeyslotUsage())
        .WillRepeatedly(Return(&testAllowedUssageString));
    EXPECT_CALL(*keyslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*keyslotMock, vrte_deploymentDetails())
        .WillRepeatedly(Return(&testdeploymentDetails));
    EXPECT_CALL(*keyslotMock, associatedProvider()).WillRepeatedly(Return(&UnsupportedProvider));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == keySlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for success use case.
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, ParseSuccess)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1, of2;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);
    of2.SetObj(keyslotMock);
    keyslotContainer.push_back(of2);

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    // To add two key slots to pKeySlotARPathToIdMap
    EXPECT_CALL(*keyslotMock, ruleContextKey())
        .WillOnce(Return(&rulectx))
        .WillOnce(Return(&rulectx))
        .WillOnce(Return(&rulectx2))
        .WillOnce(Return(&rulectx2));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVect));
    expectAllCallsTillExportabilityTwoKeyslots();
    EXPECT_CALL(*allowedUsageMock, cryptoAllowedKeyslotUsage())
        .WillRepeatedly(Return(&testAllowedUssageString));
    EXPECT_CALL(*keyslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*keyslotMock, vrte_deploymentDetails())
        .WillRepeatedly(Return(&testdeploymentDetails));
    EXPECT_CALL(*keyslotMock, associatedProvider())
        .WillRepeatedly(Return(&testAssociatedProvider));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(2 == keySlotConfiguration.size())
        << "Prased data structure must have same number of keyslots as those in test data";

    auto foundKeySlotConfig = keySlotConfiguration.find(1);
    ASSERT_NE(foundKeySlotConfig, keySlotConfiguration.end())
        << "the keyslot ID in test data, with correct, valid attributes must be present in parsed "
           "data structure ";

    ASSERT_EQ(1, foundKeySlotConfig->second.PrototypeProps.mAlgId);
    ASSERT_EQ(true, foundKeySlotConfig->second.PrototypeProps.mAllocateSpareSlot);
    ASSERT_EQ(true, foundKeySlotConfig->second.PrototypeProps.mAllowContentTypeChange);
    ASSERT_EQ(true, foundKeySlotConfig->second.PrototypeProps.mExportAllowed);
    ASSERT_EQ(1, foundKeySlotConfig->second.PrototypeProps.mMaxUpdateAllowed);
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of no configured Certslots, nullptr
///      naming container
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, Certslots_Nullptr)
{
    ara::core::Result<std::shared_ptr<void>> resultPtr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(mockFlatCfg);
    expectAllCallsTillKeySlot();
    EXPECT_CALL(*mockFlatCfg, CryptoCertificate()).WillRepeatedly(Return(nullptr));
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == parser.pcertSlotConfiguration.size()); // no Certslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function in case of no configured Certslots ,when config
///      contains empty container of Certslots naming container
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, EmptyContainerOfCertslots)
{
    expectAllCallsTillKeySlot();

    EXPECT_CALL(*mockFlatCfg, CryptoCertificate()).WillRepeatedly(Return(&certslotContainer));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 ==  parser.pcertSlotConfiguration.size()); // no Certslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function in case of no configured Certslots, When keyslot element is null
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, CertslotElementNull)
{
    // certslots test elements
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoCertificate> ccElement1;
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoCertificate> ccElement2;
    ccElement1.SetObj(nullptr);
    ccElement1.SetObj(nullptr);

    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoCertificate>> CertslotLocal{
        ccElement1,
        ccElement1};

    expectAllCallsTillKeySlot();

    EXPECT_CALL(*mockFlatCfg, CryptoCertificate()).WillRepeatedly(Return(&CertslotLocal));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == parser.pcertSlotConfiguration.size()); // no Certslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function in case of  improper configured Certslots ,when config
///      Certslot elements contain rulecontext key which is nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, CertslotError_RuleContextKeyNullptr)
{
    // certslots test data

    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoCertificate> of1;
    of1.SetObj(certslotMock);
    certslotContainer.push_back(of1);

    expectAllCallsTillKeySlot();
    EXPECT_CALL(*mockFlatCfg, CryptoCertificate()).WillRepeatedly(Return(&certslotContainer));
    EXPECT_CALL(*certslotMock, ruleContextKey()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == parser.pcertSlotConfiguration.size()); // no Certslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function in case of  improper configured Certslots ,when config
///      Certslot elements contain keyslots whose shortname is nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, CertslotError_ShortNameNullptr)
{
    // certslots test data
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoCertificate> of1;
    of1.SetObj(certslotMock);
    certslotContainer.push_back(of1);

    expectAllCallsTillKeySlot();

    EXPECT_CALL(*mockFlatCfg, CryptoCertificate()).WillRepeatedly(Return(&certslotContainer));
    EXPECT_CALL(*certslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*certslotMock, shortName()).WillRepeatedly(Return(nullptr));
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == parser.pcertSlotConfiguration.size()); // no Certslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured Certslots ,when config
///      Certslot elements contain keyslots whose shortname is nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, CertslotError_DuplicateKeyslot)
{
    // certslots test data
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoCertificate> of1,of2;
    of1.SetObj(certslotMock);
    certslotContainer.push_back(of1);

    of2.SetObj(certslotMock);
    certslotContainer.push_back(of2);

    expectAllCallsTillKeySlot();

    EXPECT_CALL(*mockFlatCfg, CryptoCertificate()).WillRepeatedly(Return(&certslotContainer));
    EXPECT_CALL(*certslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*certslotMock, shortName()).WillRepeatedly(Return(&certShortName));
    EXPECT_CALL(*certslotMock, vrte_CertSlotNum()).WillRepeatedly(Return(1U));
    EXPECT_CALL(*certslotMock, cryptoCertificateIsPrivate()).WillRepeatedly(Return(false));
    EXPECT_CALL(*certslotMock, cryptoCertificateHasWriteAccess()).WillRepeatedly(Return(true));
    EXPECT_CALL(*certslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*certslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*certslotMock, vrte_deploymentDetails())
        .WillRepeatedly(Return(&testdeploymentDetails));
    EXPECT_CALL(*certslotMock, associatedProvider())
        .WillRepeatedly(Return(&testAssociatedProvider));
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());

    ASSERT_TRUE(1 == parser.pcertSlotConfiguration.size()); // no Certslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured Certslots ,when config
///      Certslot elements contain keyslots whose mapped instance specifier  is nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, CertslotError_MappedInstanceSpecifierNull)
{
    // Cert slots
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoCertificate> of1;
    of1.SetObj(certslotMock);
    certslotContainer.push_back(of1);

    expectAllCallsTillKeySlot();

    EXPECT_CALL(*mockFlatCfg, CryptoCertificate()).WillRepeatedly(Return(&certslotContainer));
    EXPECT_CALL(*certslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*certslotMock, shortName()).WillRepeatedly(Return(&certShortName));
    EXPECT_CALL(*certslotMock, vrte_CertSlotNum()).WillRepeatedly(Return(1U));
    EXPECT_CALL(*certslotMock, mappedInstanceSpecifier()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == parser.pcertSlotConfiguration.size()); // no Certslots so
}

TEST_F(FlatcfgParser_UT, CertslotError_DeploymentTypeNull)
{
    // Cert slots
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoCertificate> of1;
    of1.SetObj(certslotMock);
    certslotContainer.push_back(of1);

    expectAllCallsTillKeySlot();

    EXPECT_CALL(*mockFlatCfg, CryptoCertificate()).WillRepeatedly(Return(&certslotContainer));
    EXPECT_CALL(*certslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*certslotMock, shortName()).WillRepeatedly(Return(&certShortName));
    EXPECT_CALL(*certslotMock, vrte_CertSlotNum()).WillRepeatedly(Return(1U));
    EXPECT_CALL(*certslotMock, cryptoCertificateIsPrivate()).WillRepeatedly(Return(false));
    EXPECT_CALL(*certslotMock, cryptoCertificateHasWriteAccess()).WillRepeatedly(Return(true));
    EXPECT_CALL(*certslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&CertTestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, vrte_deploymentType()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == parser.pcertSlotConfiguration.size()); // no Certslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured Certslots ,
///      when Deployment details is null
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, CertslotError_DeploymentDetailsNull)
{
    // Cert slots
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoCertificate> of1;
    of1.SetObj(certslotMock);
    certslotContainer.push_back(of1);

    expectAllCallsTillKeySlot();

    EXPECT_CALL(*mockFlatCfg, CryptoCertificate()).WillRepeatedly(Return(&certslotContainer));
    EXPECT_CALL(*certslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*certslotMock, shortName()).WillRepeatedly(Return(&certShortName));
    EXPECT_CALL(*certslotMock, vrte_CertSlotNum()).WillRepeatedly(Return(1U));
    EXPECT_CALL(*certslotMock, cryptoCertificateIsPrivate()).WillRepeatedly(Return(false));
    EXPECT_CALL(*certslotMock, cryptoCertificateHasWriteAccess()).WillRepeatedly(Return(true));
    EXPECT_CALL(*certslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&CertTestmappedInstanceSpecifier));
    EXPECT_CALL(*certslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*certslotMock, vrte_deploymentDetails()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == parser.pcertSlotConfiguration.size()); // no keyslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of improper configured Certslots ,
///      when Associated provider is null
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, CertslotError_AssociatedProviderNull)
{
    // Cert slots
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoCertificate> of1;
    of1.SetObj(certslotMock);
    certslotContainer.push_back(of1);

    expectAllCallsTillKeySlot();

    EXPECT_CALL(*mockFlatCfg, CryptoCertificate()).WillRepeatedly(Return(&certslotContainer));
    EXPECT_CALL(*certslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*certslotMock, shortName()).WillRepeatedly(Return(&certShortName));
    EXPECT_CALL(*certslotMock, vrte_CertSlotNum()).WillRepeatedly(Return(1U));
    EXPECT_CALL(*certslotMock, cryptoCertificateIsPrivate()).WillRepeatedly(Return(false));
    EXPECT_CALL(*certslotMock, cryptoCertificateHasWriteAccess()).WillRepeatedly(Return(true));
    EXPECT_CALL(*certslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&CertTestmappedInstanceSpecifier));
    EXPECT_CALL(*certslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*certslotMock, vrte_deploymentDetails())
        .WillRepeatedly(Return(&testdeploymentDetails));
    EXPECT_CALL(*certslotMock, associatedProvider()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == parser.pcertSlotConfiguration.size()); // no Certslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for error case, unsupported provider
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, CertslotUnsupportedProvider)
{
    // Cert slots
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoCertificate> of1;
    of1.SetObj(certslotMock);
    certslotContainer.push_back(of1);

    std::string UnsupportedProvider = "UnsupportedProvider";

    expectAllCallsTillKeySlot();

    EXPECT_CALL(*mockFlatCfg, CryptoCertificate()).WillRepeatedly(Return(&certslotContainer));
    EXPECT_CALL(*certslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*certslotMock, shortName()).WillRepeatedly(Return(&certShortName));
    EXPECT_CALL(*certslotMock, vrte_CertSlotNum()).WillRepeatedly(Return(1U));
    EXPECT_CALL(*certslotMock, cryptoCertificateIsPrivate()).WillRepeatedly(Return(false));
    EXPECT_CALL(*certslotMock, cryptoCertificateHasWriteAccess()).WillRepeatedly(Return(true));
    EXPECT_CALL(*certslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&CertTestmappedInstanceSpecifier));
    EXPECT_CALL(*certslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*certslotMock, vrte_deploymentDetails())
        .WillRepeatedly(Return(&testdeploymentDetails));
    EXPECT_CALL(*certslotMock, associatedProvider()).WillRepeatedly(Return(&UnsupportedProvider));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == parser.pcertSlotConfiguration.size()); // no Certslots so
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for success use case.
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, ParseAllConfigurationSuccess)
{
    // certslots test data
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoCertificate> of1,of2;
    of1.SetObj(certslotMock);
    certslotContainer.push_back(of1);

    of2.SetObj(certslotMock);
    certslotContainer.push_back(of2);

    expectAllCallsTillKeySlot();

    EXPECT_CALL(*mockFlatCfg, CryptoCertificate()).WillRepeatedly(Return(&certslotContainer));
    EXPECT_CALL(*certslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*certslotMock, shortName()).WillRepeatedly(Return(&certShortName));
    EXPECT_CALL(*certslotMock, vrte_CertSlotNum()).WillOnce(Return(1U)).WillOnce(Return(2U));
    EXPECT_CALL(*certslotMock, cryptoCertificateIsPrivate()).WillRepeatedly(Return(false));
    EXPECT_CALL(*certslotMock, cryptoCertificateHasWriteAccess()).WillRepeatedly(Return(true));
    EXPECT_CALL(*certslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&CertTestmappedInstanceSpecifier));
    EXPECT_CALL(*certslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*certslotMock, vrte_deploymentDetails())
        .WillRepeatedly(Return(&testdeploymentDetails));
    EXPECT_CALL(*certslotMock, associatedProvider())
        .WillRepeatedly(Return(&testAssociatedProvider));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(2 == parser.pcertSlotConfiguration.size())
        << "Prased data structure must have same number of keyslots as those in test data";

    auto foundKeySlotConfig = parser.pcertSlotConfiguration.find(1);
    ASSERT_NE(foundKeySlotConfig, parser.pcertSlotConfiguration.end())
        << "the keyslot ID in test data, with correct, valid attributes must be present in parsed "
           "data structure ";

    ASSERT_EQ(false, foundKeySlotConfig->second.mPrototypeProps.isPrivate);
    ASSERT_EQ(true, foundKeySlotConfig->second.mPrototypeProps.writeAccess);
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for failure because of no configured KeySlotISpecs, nullptr
///      naming container
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, KeySlotISpecs_Nullptr)
{
    ara::core::Result<std::shared_ptr<void>> resultPtr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(mockFlatCfg);
    expectAllCallsTillProvider();
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(nullptr));
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(0 == ispectoKeyslotContainer.size());
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for no elements in ispectoKeyslotContainer as instanceSpecifier
///      returns nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, ParseKeySlot_NoinstanceSpecifierForISpecMapping)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1, of2;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    of2.SetObj(keyslotMock);
    keyslotContainer.push_back(of2);

    flatbuffers::Offset<CRYPTOFlatBuffer::KeySlotISpecs> ksof1;
    ksof1.SetObj(ipsectoKeyslotMock);
    ispectoKeyslotContainer.push_back(ksof1);

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    // To add two key slots to pKeySlotARPathToIdMap
    EXPECT_CALL(*keyslotMock, ruleContextKey())
        .WillOnce(Return(&rulectx))
        .WillOnce(Return(&rulectx))
        .WillOnce(Return(&rulectx2))
        .WillOnce(Return(&rulectx2));
    EXPECT_CALL(*ipsectoKeyslotMock, instanceSpecifier()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVect));
    expectAllCallsTillExportabilityTwoKeyslots();
    EXPECT_CALL(*allowedUsageMock, cryptoAllowedKeyslotUsage())
        .WillRepeatedly(Return(&testAllowedUssageString));
    EXPECT_CALL(*keyslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*keyslotMock, vrte_deploymentDetails())
        .WillRepeatedly(Return(&testdeploymentDetails));
    EXPECT_CALL(*keyslotMock, associatedProvider())
        .WillRepeatedly(Return(&testAssociatedProvider));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());

    ASSERT_TRUE(0 == ispecToKeySlotIdMap.size())
        << "instanceSpecifier returns nullptr, so no elements are added into ispecToKeySlotIdMap";
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test the Parse function for no elements in ispectoKeyslotContainer as keySlotARPath
///      returns nullptr
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, ParseKeySlot_NokeySlotARPathForISpecMapping)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1, of2;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    of2.SetObj(keyslotMock);
    keyslotContainer.push_back(of2);

    flatbuffers::Offset<CRYPTOFlatBuffer::KeySlotISpecs> ksof1;
    ksof1.SetObj(ipsectoKeyslotMock);
    ispectoKeyslotContainer.push_back(ksof1);
    std::string ispec = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_Customkeyslot1";

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    // To add two key slots to pKeySlotARPathToIdMap
    EXPECT_CALL(*keyslotMock, ruleContextKey())
        .WillOnce(Return(&rulectx))
        .WillOnce(Return(&rulectx))
        .WillOnce(Return(&rulectx2))
        .WillOnce(Return(&rulectx2));
    EXPECT_CALL(*ipsectoKeyslotMock, instanceSpecifier()).WillRepeatedly(Return(&ispec));
    EXPECT_CALL(*ipsectoKeyslotMock, keySlotARPath()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVect));
    expectAllCallsTillExportabilityTwoKeyslots();
    EXPECT_CALL(*allowedUsageMock, cryptoAllowedKeyslotUsage())
        .WillRepeatedly(Return(&testAllowedUssageString));
    EXPECT_CALL(*keyslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*keyslotMock, vrte_deploymentDetails())
        .WillRepeatedly(Return(&testdeploymentDetails));
    EXPECT_CALL(*keyslotMock, associatedProvider()).WillRepeatedly(Return(&testAssociatedProvider));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration,
                     cryptoProviderConfiguration,
                     ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());

    ASSERT_TRUE(0 == ispecToKeySlotIdMap.size())
        << "keySlotARPath returns nullptr, so no elements are added into ispecToKeySlotIdMap";
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test whether ispecToKeySlotIdMap is successfully updated with with KeySlotISpecs()
///      | returned data
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, ParseKeySlotISpecSuccess)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1, of2;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    of2.SetObj(keyslotMock);
    keyslotContainer.push_back(of2);

    flatbuffers::Offset<CRYPTOFlatBuffer::KeySlotISpecs> ksof1;
    ksof1.SetObj(ipsectoKeyslotMock);
    ispectoKeyslotContainer.push_back(ksof1);
    std::string ispec = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_Customkeyslot1";

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    // To add two key slots to pKeySlotARPathToIdMap
    EXPECT_CALL(*keyslotMock, ruleContextKey())
        .WillOnce(Return(&rulectx))
        .WillOnce(Return(&rulectx))
        .WillOnce(Return(&rulectx2))
        .WillOnce(Return(&rulectx2));
    EXPECT_CALL(*ipsectoKeyslotMock, instanceSpecifier()).WillRepeatedly(Return(&ispec));
    EXPECT_CALL(*ipsectoKeyslotMock, keySlotARPath())
        .WillOnce(Return(&rulectx))
        .WillOnce(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVect));
    expectAllCallsTillExportabilityTwoKeyslots();
    EXPECT_CALL(*allowedUsageMock, cryptoAllowedKeyslotUsage())
        .WillRepeatedly(Return(&testAllowedUssageString));
    EXPECT_CALL(*keyslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*keyslotMock, vrte_deploymentDetails())
        .WillRepeatedly(Return(&testdeploymentDetails));
    EXPECT_CALL(*keyslotMock, associatedProvider())
        .WillRepeatedly(Return(&testAssociatedProvider));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());

    ASSERT_TRUE(1 == ispecToKeySlotIdMap.size())
        << "Parsed data structure must have same number of keyslots as those in test data";

    std::string testmappedInstanceSpecifier(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_Customkeyslot1");
    // Get the instance specifier in correct format
    auto testiSpec{parser.getInstanceSpecifierFromIref(testmappedInstanceSpecifier)};
    auto foundisec = ispecToKeySlotIdMap.find(testiSpec);
    // Check if the formatted instance specifier is present in the map
    ASSERT_NE(foundisec, ispecToKeySlotIdMap.end())
        << "the keyslot ID in test data, with correct, valid attributes must be present in parsed "
           "data structure ";
    // Check if the keyslotid is present in the map
    ASSERT_EQ(foundisec->second, 1U);
}

/// @brief Unit Test of class FlatCfgParser
///
/// @defgroup FlatCfgParser_Unit_Test FlatCfgParser Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FlatCfgParser Unit Test
///      :id: TS_UNIT_FLATCFGPARSER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FLATCFGPARSER
///
///      **Test Scope**
///
///      | Test whether ro_uids and rw_uid are populated in keySlotConfiguration data
///
///      **Test Design**
///
///      Google test with interfaces for class FlatCfgParser.
///
/// @endverbatim

TEST_F(FlatcfgParser_UT, ParseKeySlot_uidsCheck)
{
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot> of1, of2;
    of1.SetObj(keyslotMock);
    keyslotContainer.push_back(of1);

    of2.SetObj(keyslotMock);
    keyslotContainer.push_back(of2);

    flatbuffers::Offset<CRYPTOFlatBuffer::KeySlotISpecs> ksof1;
    ksof1.SetObj(ipsectoKeyslotMock);
    ispectoKeyslotContainer.push_back(ksof1);
    std::string testiref = "/CryptoQTProcess/CryptoQTExecutable/customkeyslot2/";
    uint32_t rw_uid = 5001U;

    flatbuffers::Offset<CRYPTOFlatBuffer::RO_UID> Usage1;
    allowedRO_uidMock = std::make_shared<CRYPTOFlatBuffer::RO_UID>();
    Usage1.SetObj(allowedRO_uidMock);
    allowedRO_uid_Vect.push_back(Usage1);

    expectAllCallsTillProvider();

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*mockFlatCfg, KeySlotISpecs()).WillRepeatedly(Return(&ispectoKeyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey())
        .WillOnce(Return(&rulectx))
        .WillOnce(Return(&rulectx))
        .WillOnce(Return(&rulectx2))
        .WillOnce(Return(&rulectx2));
    EXPECT_CALL(*ipsectoKeyslotMock, instanceSpecifier()).WillRepeatedly(Return(&testiref));
    EXPECT_CALL(*ipsectoKeyslotMock, keySlotARPath())
        .WillOnce(Return(&rulectx))
        .WillOnce(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, rw_uid()).WillRepeatedly(Return(rw_uid));
    EXPECT_CALL(*keyslotMock, ro_uids()).WillRepeatedly(Return(&allowedRO_uid_Vect));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVect));
    expectAllCallsTillExportabilityTwoKeyslots();
    EXPECT_CALL(*allowedUsageMock, cryptoAllowedKeyslotUsage())
        .WillRepeatedly(Return(&testAllowedUssageString));
    EXPECT_CALL(*keyslotMock, vrte_deploymentType()).WillRepeatedly(Return(&testdeploymentType));
    EXPECT_CALL(*keyslotMock, vrte_deploymentDetails())
        .WillRepeatedly(Return(&testdeploymentDetails));
    EXPECT_CALL(*keyslotMock, associatedProvider())
        .WillRepeatedly(Return(&testAssociatedProvider));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap); // should not matter which path we pass in case of UT
    ASSERT_TRUE(result.HasValue());

    ASSERT_TRUE(1 == ispecToKeySlotIdMap.size())
        << "Parsed data structure must have same number of keyslots as those in test data";

    std::string testmappedInstanceSpecifier("/CryptoQTProcess/CryptoQTExecutable/customkeyslot2/");
    // Get the instance specifier in correct format
    auto testiSpec{parser.getInstanceSpecifierFromIref(testmappedInstanceSpecifier)};

    auto foundisec = ispecToKeySlotIdMap.find(testiSpec);
    // Check if the formatted instance specifier is present in the map
    ASSERT_NE(foundisec, ispecToKeySlotIdMap.end())
        << "the keyslot ID in test data, with correct, valid attributes must be present in parsed "
           "data structure ";
    // Check if the keyslotid is present in the map
    ASSERT_EQ(foundisec->second, 1U);

    auto foundKeySlotConfig = keySlotConfiguration.find(foundisec->second);
    ASSERT_NE(foundKeySlotConfig, keySlotConfiguration.end())
        << "the keyslot ID in test data, with correct, valid attributes must be present in parsed "
           "data structure ";

    ASSERT_EQ(rw_uid, foundKeySlotConfig->second.rw_uid);
    // Check whether ro_uid vector is not empty
    ASSERT_NE(foundKeySlotConfig->second.ro_uids.size(), 0U);
}

} // namespace test
} // namespace config
} // namespace crypto
} // namespace svc
