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

#include "config/flatcfg/FlatCfgParser.hpp"
#include "flatcfg/flatcfg.h"
#include "flatcfg/flatcfg_error.h"
#include "gmock/gmock.h"
#include <gtest/gtest.h>
#include <utility>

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
    FlatCfgParser parser;
    ara::core::Vector<ara::core::String> swcls;
     std::string FC = "CRYPTO";
     std::string kmoduleInstName  = "prpModule";
     std::string rulectx = "TestRuleCtx";
     std::string keyShortName = "TestKeyslot";
     std::string ktestmappedInstanceSpecifier = "TestInstanceSpecifier";
     std::string testAlgID = "1";
     std::string testdeploymentType = "testDepType";
     std::string testdeploymentDetails = "testdeploymentDetails";
     std::string testAllowedUssageString = "testAllowedUssageString";
     std::string testAssociatedProvider = "WOLFCRYPT_PROVIDER"; // only supported provider as of now

    flatcfg::testing::Mock_Flatcfg flatCfgMockObj;
    std::shared_ptr<CRYPTOFlatBuffer::CryptoModuleInstantiation> moduleInstantiationMock;
    std::shared_ptr<CRYPTOFlatBuffer::CryptoProvider> cryptoProviderMock;
    std::shared_ptr<CRYPTOFlatBuffer::testing::Mock_CRYPTOEcuCfg> mockFlatCfg;
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoModuleInstantiation> element1;
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoModuleInstantiation> element2;
    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoModuleInstantiation>>
        ModuleInst;
    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProvider>> providerTest;
    flatbuffers::Offset<CRYPTOFlatBuffer::CryptoProvider> providerElement1;
    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlot>> keyslotContainer{};
    std::shared_ptr<CRYPTOFlatBuffer::CryptoKeySlot> keyslotMock;
    std::shared_ptr<CRYPTOFlatBuffer::CryptoKeySlotContentAllowedUsage> allowedUsageMock;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration;
    flatbuffers::Vector<flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlotContentAllowedUsage>>
        allowedUsageVect;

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

        keyslotMock = std::make_shared<CRYPTOFlatBuffer::CryptoKeySlot>();
        keySlotConfiguration.clear(); // make this map out param clean for every iteration

        flatbuffers::Offset<CRYPTOFlatBuffer::CryptoKeySlotContentAllowedUsage> Usage1, Usage2;
        allowedUsageMock = std::make_shared<CRYPTOFlatBuffer::CryptoKeySlotContentAllowedUsage>();
        Usage1.SetObj(allowedUsageMock);
        Usage2.SetObj(allowedUsageMock);
        allowedUsageVect.push_back(Usage1);
        allowedUsageVect.push_back(Usage2);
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
    }

    /// @brief Utility function to aggregate repetitive expected calls

    void expectAllCallsTillExportability()
    {
        EXPECT_CALL(*keyslotMock, vrte_keySlotNum()); // todo :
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
        EXPECT_CALL(*keyslotMock, vrte_keySlotNum())
            .WillOnce(Return(1U))
            .WillOnce(Return(2U)); // todo :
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

    auto result = parser.Parse("./", keySlotConfiguration);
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

    auto result = parser.Parse("./", keySlotConfiguration);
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
    auto result = parser.Parse("./", keySlotConfiguration);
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

    auto result = parser.Parse("./", keySlotConfiguration);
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(nullptr));
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&KeyslotLocal));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(nullptr));

    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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

    EXPECT_CALL(*mockFlatCfg, CryptoKeySlot()).WillRepeatedly(Return(&keyslotContainer));
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(nullptr));
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
    EXPECT_CALL(*keyslotMock, vrte_keySlotNum()).WillRepeatedly(Return(1U));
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgIDAny));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage())
        .WillRepeatedly(Return(&allowedUsageVect));
    EXPECT_CALL(*keyslotMock, vrte_keySlotNum()).WillRepeatedly(Return(1));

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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
    EXPECT_CALL(*keyslotMock, shortName()).WillRepeatedly(Return(&keyShortName));
    EXPECT_CALL(*keyslotMock, mappedInstanceSpecifier())
        .WillRepeatedly(Return(&ktestmappedInstanceSpecifier));
    EXPECT_CALL(*keyslotMock, cryptoAlgId()).WillRepeatedly(Return(&testAlgID));
    EXPECT_CALL(*keyslotMock, keySlotContentAllowedUsage()).WillRepeatedly(Return(nullptr));
    expectAllCallsTillExportability();
    auto result =
        parser.Parse("/opt/vrte/crypto_daemon/etc/",
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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
    EXPECT_CALL(*keyslotMock, ruleContextKey()).WillRepeatedly(Return(&rulectx));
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
                     keySlotConfiguration); // should not matter which path we pass in case of UT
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

} // namespace test
} // namespace config
} // namespace crypto
} // namespace svc
