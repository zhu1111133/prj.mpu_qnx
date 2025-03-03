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
/// @brief     Unit test for EcuCfgCertManagerConfig class
/// @author    VRTE security team
/// @copyright 2022
///

#include "MockCertLib.hpp"
#include "MockEcuCfgCertManagerConfigTable.hpp"
#include "MockInputStream.hpp"
#include "MockOutputStream.hpp"
#include "certificates/config/EcuCfgCertManagerConfig.hpp"
#include "gtest/gtest.h"
#include <cstring>
#include <gmock/gmock.h>
#include <memory>

namespace svc
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto::certstore;
using namespace svc::crypto::certstore::test;
using namespace svc::crypto::util::test;

using ::testing::_;
using ::testing::An;
using ::testing::DoAll;
using ::testing::IgnoreResult;
using ::testing::NiceMock;
using ::testing::Return;
using ::testing::ReturnRef;

/// @brief Unit Test of class EcuCfgCertManagerConfig
///
/// @defgroup EcuCfgCertManagerConfig_Unit_Test KeySlot Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: EcuCfgCertManagerConfig Unit Test
///      :id: TS_UNIT_ECUCFGCERTMANAGERCONFIG
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_ECUCFGCERTMANAGERCONFIG
///
///      **Test Scope**
///
///      | Verify the behaviour of EcuCfgCertManagerConfig. This tests all elements and methods of
///      the class.
///
///      **Test Design**
///
///      Google test with interfaces for class EcuCfgCertManagerConfig.
///      Private methods are tested indirectly, as public methods get tested.
///      All dependencies have been mocked.
///
/// @endverbatim
class EcuCfgCertManagerConfig_UT : public ::testing::Test
{
public:
protected:
    std::shared_ptr<EcuCfgCertManagerConfig> m_EcuCfgCertManager; // class under test

    // // mocks of dependencies
    std::shared_ptr<NiceMock<MockCertLib>> m_certLib;
    std::shared_ptr<NiceMock<MockEcuCfgCertManagerConfigTable>> m_mockCertManagerConfig;

    // setup and teardown
    virtual void SetUp()
    {
        m_certLib = std::make_shared<NiceMock<MockCertLib>>();
        m_mockCertManagerConfig = std::make_shared<NiceMock<MockEcuCfgCertManagerConfigTable>>();
        util::test::p_MockInputStream = new MockInputStream();
        util::test::p_MockOutputStream = new MockOutputStream();
        // m_EcuCfgCertManager it is not initialized in setup because we have a different
        // configuration in each test
    }

    virtual void TearDown()
    {
        delete util::test::p_MockInputStream;
        delete util::test::p_MockOutputStream;
    }
};

// test strategy for UT :  test cases should be positive , negative, boundary value test cases

/**************************** Test cases for Update *****************************/
TEST_F(EcuCfgCertManagerConfig_UT, GetCertSlotId_failed)
{
    // test data :
    auto instSpecRes = ara::core::InstanceSpecifier::Create("invalidSlot");

    // expect instance specifier to be valid
    EXPECT_TRUE(instSpecRes);

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {};
    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->GetCertSlotId(*instSpecRes);

    // expect slot id to be invalid
    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<svc::crypto::certstore::CertSlotId>::FromError(
                  ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(EcuCfgCertManagerConfig_UT, GetCertSlotId_success)
{
    // test data :
    auto instSpecRes = ara::core::InstanceSpecifier::Create("NIST/PKITS/GoodCACert");

    // expect instance specifier to be valid
    EXPECT_TRUE(instSpecRes);

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {
            {2, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
                 {
                     false, // isPrivate
                     true   // mWriteAccess
                 },
                 {"SWCertFile", "certstore/GoodCACert.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->GetCertSlotId(*instSpecRes);

    // expect slot id to be valid
    EXPECT_TRUE(slotIdRes);

    // from mocked configuration table
    EXPECT_EQ(*slotIdRes, 2);
}

TEST_F(EcuCfgCertManagerConfig_UT, GetAssociatedProviderHandle_failed)
{
    // test data :
    auto slotId = std::numeric_limits<uint32_t>::max();

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->GetAssociatedProviderHandle(slotId);

    // slot not found
    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromError(
                  ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(EcuCfgCertManagerConfig_UT, GetAssociatedProviderHandle_success)
{
    // test data :
    auto slotId = 2;

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {
            {2, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
                 {
                     false, // isPrivate
                     true   // mWriteAccess
                 },
                 {"SWCertFile", "certstore/GoodCACert.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->GetAssociatedProviderHandle(slotId);

    // expect crypto_providers::CryptoProviderId to be valid
    EXPECT_TRUE(slotIdRes);

    // from mocked configuration table
    EXPECT_EQ(*slotIdRes, ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER);
}

TEST_F(EcuCfgCertManagerConfig_UT, IsCertSlotEmpty_getFilePath_getDeployment_failed)
{
    // test data :
    auto slotId = std::numeric_limits<uint32_t>::max();

    // set expectations
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->IsCertSlotEmpty(slotId);

    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromError(
                  ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(EcuCfgCertManagerConfig_UT, IsCertSlotEmpty_ifFileEmpty_getFileSize_badFile)
{
    // test data :
    auto slotId = 2;

    // set expectations
    // bad file
    EXPECT_CALL(*util::test::p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockInputStream, bad).WillOnce(Return(true));

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {
            {2, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
                 {
                     false, // isPrivate
                     true   // mWriteAccess
                 },
                 {"SWCertFile", "certstore/GoodCACert.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->IsCertSlotEmpty(slotId);

    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromError(
                  ara::crypto::CryptoErrc::kResourceFault));
}

TEST_F(EcuCfgCertManagerConfig_UT, IsCertSlotEmpty_tellg_failed)
{
    // test data :
    auto slotId = 2;

    // set expectations
    // bad file
    EXPECT_CALL(*util::test::p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockInputStream, bad).WillOnce(Return(false));
    EXPECT_CALL(*util::test::p_MockInputStream, tellg).WillOnce(Return(-1));

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {
            {2, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
                 {
                     false, // isPrivate
                     true   // mWriteAccess
                 },
                 {"SWCertFile", "certstore/GoodCACert.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->IsCertSlotEmpty(slotId);

    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromError(
                  ara::crypto::CryptoErrc::kResourceFault));
}

TEST_F(EcuCfgCertManagerConfig_UT, IsCertSlotEmpty_ifFileEmpty_empty)
{
    // test data :
    auto slotId = 2;

    // set expectations
    // bad file
    EXPECT_CALL(*util::test::p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockInputStream, bad).WillOnce(Return(false));
    EXPECT_CALL(*util::test::p_MockInputStream, tellg).WillOnce(Return(0));

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {
            {2, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
                 {
                     false, // isPrivate
                     true   // mWriteAccess
                 },
                 {"SWCertFile", "certstore/GoodCACert.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->IsCertSlotEmpty(slotId);

    EXPECT_TRUE(slotIdRes);
    EXPECT_EQ(*slotIdRes, true);
}

TEST_F(EcuCfgCertManagerConfig_UT, IsCertSlotEmpty_ifFileEmpty_nonEmpty)
{
    // test data :
    auto slotId = 2;

    // set expectations
    // good file, large file -> non empty file
    EXPECT_CALL(*util::test::p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockInputStream, bad).WillOnce(Return(false));
    EXPECT_CALL(*util::test::p_MockInputStream, tellg)
        .WillOnce(Return(std::numeric_limits<uint32_t>::max()));

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {
            {2, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
                 {
                     false, // isPrivate
                     true   // mWriteAccess
                 },
                 {"SWCertFile", "certstore/GoodCACert.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->IsCertSlotEmpty(slotId);

    // expect non empty
    EXPECT_TRUE(slotIdRes);
    EXPECT_EQ(*slotIdRes, false);
}

TEST_F(EcuCfgCertManagerConfig_UT, GetPrototypeProps_notfound)
{
    // test data :
    auto slotId = std::numeric_limits<uint32_t>::max();

    // set expectations

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->GetPrototypeProps(slotId);

    // slot not found
    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromError(
                  ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(EcuCfgCertManagerConfig_UT, GetPrototypeProps_success)
{
    // test data :
    auto slotId = 2;

    // set expectations
    IEcuCfgCertManagerConfigTable::CertSlotConfiguration mapItem = {
        {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
        {
            false, // isPrivate
            true   // mWriteAccess
        },
        {"SWCertFile", "certstore/GoodCACert.bin"},
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
    };
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {{2, mapItem}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->GetPrototypeProps(slotId);

    // expect to get result from configuration table
    EXPECT_TRUE(slotIdRes);
    EXPECT_EQ((*slotIdRes).isPrivate, mapItem.mPrototypeProps.isPrivate);
    EXPECT_EQ((*slotIdRes).writeAccess, mapItem.mPrototypeProps.writeAccess);
}

TEST_F(EcuCfgCertManagerConfig_UT, GetInstanceSpecifier_notfound)
{
    // test data :
    auto slotId = std::numeric_limits<uint32_t>::max();

    // set expectations

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->GetInstanceSpecifier(slotId);

    // slot not found
    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromError(
                  ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(EcuCfgCertManagerConfig_UT, GetInstanceSpecifier_success)
{
    // test data :
    auto slotId = 2;

    // set expectations
    IEcuCfgCertManagerConfigTable::CertSlotConfiguration mapItem = {
        {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
        {
            false, // isPrivate
            true   // mWriteAccess
        },
        {"SWCertFile", "certstore/GoodCACert.bin"},
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
    };
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {{2, mapItem}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->GetInstanceSpecifier(slotId);

    // expect to get result from configuration table
    EXPECT_TRUE(slotIdRes);
    EXPECT_EQ((*slotIdRes), "NIST/PKITS/GoodCACert");
}

TEST_F(EcuCfgCertManagerConfig_UT, GetContentProps_notfound)
{
    // test data :
    auto slotId = std::numeric_limits<uint32_t>::max();

    // set expectations

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->GetContentProps(slotId);

    // slot not found
    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromError(
                  ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(EcuCfgCertManagerConfig_UT, GetContentProps_openFile_failed)
{
    // test data :
    auto slotId = 2;

    // set expectations
    EXPECT_CALL(*util::test::p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockInputStream, NotOp)
        .WillOnce(Return(true)); // Returns true if fail

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    IEcuCfgCertManagerConfigTable::CertSlotConfiguration mapItem = {
        {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
        {
            false, // isPrivate
            true   // mWriteAccess
        },
        {"SWCertFile", "certstore/GoodCACert.bin"},
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
    };
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {{2, mapItem}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->GetContentProps(slotId);

    // slot not found
    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromError(
                  ara::crypto::CryptoErrc::kResourceFault));
}

TEST_F(EcuCfgCertManagerConfig_UT, GetContentProps_success)
{
    // test data :
    auto slotId = 2;

    // set expectations

    // data to be read from bin file
    // source: tools/GenCertMaterialBin_RB/MetadataV0/vrte_sec_certificate_schema_v0.json
    std::ifstream is;
    auto metadataVersionNumber = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {0, 0, 0, 0}; // version 0
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto certificateEncoding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {2, 0, 0, 0}; // kFormatDerEncoded
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto exportAllowed = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // true
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto storageHeaderPadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {0, 0, 0, 0}; // padding
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    auto certificateSize = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 8> buffer = {2, 0, 0, 0, 0, 0, 0, 0}; // size 2
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto certificateType = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // kX509Certificate
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto isRoot = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // isRoot true
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto payloadPropertiesCertificatePadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 0> buffer = {}; // no padding
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    std::array<uint8_t, 2> payloadBuffer = {66, 99}; // payload size 2 from certificateSize
    auto payload = [payloadBuffer, &is](char* s, std::streamsize n) -> std::ifstream& {
        std::copy(payloadBuffer.begin(), payloadBuffer.end(), s);
        return is;
    };
    auto payloadPadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 6> buffer = {0, 0, 0, 0, 0, 0}; // padding 8 - 2(payload) = 6
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto sizePersistentStorageFooter = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 16> buffer =
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}; // footer
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    EXPECT_CALL(*util::test::p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*util::test::p_MockInputStream, NotOp).WillOnce(Return(false));
    EXPECT_CALL(*util::test::p_MockInputStream, read)
        .Times(11)
        .WillOnce(Invoke(metadataVersionNumber))
        .WillOnce(Invoke(certificateEncoding))
        .WillOnce(Invoke(exportAllowed))
        .WillOnce(Invoke(storageHeaderPadding))
        .WillOnce(Invoke(certificateSize))
        .WillOnce(Invoke(certificateType))
        .WillOnce(Invoke(isRoot))
        .WillOnce(Invoke(payloadPropertiesCertificatePadding))
        .WillOnce(Invoke(payload))
        .WillOnce(Invoke(payloadPadding))
        .WillOnce(Invoke(sizePersistentStorageFooter));

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    IEcuCfgCertManagerConfigTable::CertSlotConfiguration mapItem = {
        {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
        {
            false, // isPrivate
            true   // mWriteAccess
        },
        {"SWCertFile", "certstore/GoodCACert.bin"},
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
    };
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {{2, mapItem}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->GetContentProps(slotId);

    EXPECT_TRUE(slotIdRes);
    EXPECT_EQ((*slotIdRes).certificateSize, 2);
    EXPECT_EQ((*slotIdRes).isRoot, 1);
}

TEST_F(EcuCfgCertManagerConfig_UT, GetCertMaterial_success)
{
    // test data :
    auto slotId = 2;

    // set expectations

    // data to be read from bin file
    // source: tools/GenCertMaterialBin_RB/MetadataV0/vrte_sec_certificate_schema_v0.json
    std::ifstream is;
    auto metadataVersionNumber = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {0, 0, 0, 0}; // version 0
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto certificateEncoding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {2, 0, 0, 0}; // kFormatDerEncoded
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto exportAllowed = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // true
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto storageHeaderPadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {0, 0, 0, 0}; // padding
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    auto certificateSize = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 8> buffer = {2, 0, 0, 0, 0, 0, 0, 0}; // size 2
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto certificateType = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // kX509Certificate
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto isRoot = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // isRoot true
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto payloadPropertiesCertificatePadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 0> buffer = {}; // no padding
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    std::vector<uint8_t> payloadBuffer{66, 99}; // payload size 2 from certificateSize
    auto payload = [payloadBuffer, &is](char* s, std::streamsize n) -> std::ifstream& {
        std::copy(payloadBuffer.begin(), payloadBuffer.end(), s);
        return is;
    };
    auto payloadPadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 6> buffer = {0, 0, 0, 0, 0, 0}; // padding 8 - 2(payload) = 6
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto sizePersistentStorageFooter = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 16> buffer =
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}; // footer
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    EXPECT_CALL(*util::test::p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*util::test::p_MockInputStream, NotOp).WillOnce(Return(false));
    EXPECT_CALL(*util::test::p_MockInputStream, read)
        .Times(11)
        .WillOnce(Invoke(metadataVersionNumber))
        .WillOnce(Invoke(certificateEncoding))
        .WillOnce(Invoke(exportAllowed))
        .WillOnce(Invoke(storageHeaderPadding))
        .WillOnce(Invoke(certificateSize))
        .WillOnce(Invoke(certificateType))
        .WillOnce(Invoke(isRoot))
        .WillOnce(Invoke(payloadPropertiesCertificatePadding))
        .WillOnce(Invoke(payload))
        .WillOnce(Invoke(payloadPadding))
        .WillOnce(Invoke(sizePersistentStorageFooter));

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    IEcuCfgCertManagerConfigTable::CertSlotConfiguration mapItem = {
        {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
        {
            false, // isPrivate
            true   // mWriteAccess
        },
        {"SWCertFile", "certstore/GoodCACert.bin"},
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
    };
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {{2, mapItem}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    std::vector<uint8_t> buffer;
    auto slotIdRes = m_EcuCfgCertManager->GetCertMaterial(slotId);
    buffer.assign(slotIdRes.Value().begin(), slotIdRes.Value().end());

    EXPECT_TRUE(slotIdRes);
    EXPECT_EQ(buffer, payloadBuffer);
}

TEST_F(EcuCfgCertManagerConfig_UT, GetCertFormat_success)
{
    // test data :
    auto slotId = 2;

    // set expectations

    // data to be read from bin file
    // source: tools/GenCertMaterialBin_RB/MetadataV0/vrte_sec_certificate_schema_v0.json
    std::ifstream is;
    auto metadataVersionNumber = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {0, 0, 0, 0}; // version 0
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto certificateEncoding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {2, 0, 0, 0}; // kFormatDerEncoded
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto exportAllowed = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // true
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto storageHeaderPadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {0, 0, 0, 0}; // padding
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    auto certificateSize = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 8> buffer = {2, 0, 0, 0, 0, 0, 0, 0}; // size 2
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto certificateType = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // kX509Certificate
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto isRoot = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // isRoot true
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto payloadPropertiesCertificatePadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 0> buffer = {}; // no padding
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    std::array<uint8_t, 2> payloadBuffer = {66, 99}; // payload size 2 from certificateSize
    auto payload = [payloadBuffer, &is](char* s, std::streamsize n) -> std::ifstream& {
        std::copy(payloadBuffer.begin(), payloadBuffer.end(), s);
        return is;
    };
    auto payloadPadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 6> buffer = {0, 0, 0, 0, 0, 0}; // padding 8 - 2(payload) = 6
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto sizePersistentStorageFooter = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 16> buffer =
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}; // footer
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    EXPECT_CALL(*util::test::p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*util::test::p_MockInputStream, NotOp).WillOnce(Return(false));
    EXPECT_CALL(*util::test::p_MockInputStream, read)
        .Times(11)
        .WillOnce(Invoke(metadataVersionNumber))
        .WillOnce(Invoke(certificateEncoding))
        .WillOnce(Invoke(exportAllowed))
        .WillOnce(Invoke(storageHeaderPadding))
        .WillOnce(Invoke(certificateSize))
        .WillOnce(Invoke(certificateType))
        .WillOnce(Invoke(isRoot))
        .WillOnce(Invoke(payloadPropertiesCertificatePadding))
        .WillOnce(Invoke(payload))
        .WillOnce(Invoke(payloadPadding))
        .WillOnce(Invoke(sizePersistentStorageFooter));

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    IEcuCfgCertManagerConfigTable::CertSlotConfiguration mapItem = {
        {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
        {
            false, // isPrivate
            true   // mWriteAccess
        },
        {"SWCertFile", "certstore/GoodCACert.bin"},
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
    };
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {{2, mapItem}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->GetCertFormat(slotId);

    EXPECT_TRUE(slotIdRes);
    EXPECT_EQ((*slotIdRes), 2); // kFormatDerEncoded = 2
}

TEST_F(EcuCfgCertManagerConfig_UT, FindCert_notFound)
{
    // test data :

    // set expectations

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    // find any certificate
    auto slotIdRes = m_EcuCfgCertManager->FindCert(CertQuery::Create().GetQuery());

    // slot not found
    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromError(
                  ara::crypto::CryptoErrc::kUnknownIdentifier));
}

TEST_F(EcuCfgCertManagerConfig_UT, FindCert_readCertFileData_failed)
{
    // test data :

    // set expectations

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    IEcuCfgCertManagerConfigTable::CertSlotConfiguration mapItem = {
        {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
        {
            false, // isPrivate
            true   // mWriteAccess
        },
        {"wrongDeployment", "certstore/GoodCACert.bin"},
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
    };
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {{2, mapItem}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    // find any certificate
    auto slotIdRes = m_EcuCfgCertManager->FindCert(CertQuery::Create().GetQuery());

    // slot not found
    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromError(
                  ara::crypto::CryptoErrc::kUnknownIdentifier));
}

TEST_F(EcuCfgCertManagerConfig_UT, FindCert_GetCertMaterial_Failed)
{
    // test data :

    // set expectations

    // data to be read from bin file
    // source: tools/GenCertMaterialBin_RB/MetadataV0/vrte_sec_certificate_schema_v0.json
    std::ifstream is;
    auto metadataVersionNumber = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {0, 0, 0, 0}; // version 0
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto certificateEncoding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {2, 0, 0, 0}; // kFormatDerEncoded
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto exportAllowed = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // true
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto storageHeaderPadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {0, 0, 0, 0}; // padding
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    auto certificateSize = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 8> buffer = {2, 0, 0, 0, 0, 0, 0, 0}; // size 2
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto certificateType = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // kX509Certificate
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto isRoot = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // isRoot true
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto payloadPropertiesCertificatePadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 0> buffer = {}; // no padding
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    std::array<uint8_t, 2> payloadBuffer = {66, 99}; // payload size 2 from certificateSize
    auto payload = [payloadBuffer, &is](char* s, std::streamsize n) -> std::ifstream& {
        std::copy(payloadBuffer.begin(), payloadBuffer.end(), s);
        return is;
    };
    auto payloadPadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 6> buffer = {0, 0, 0, 0, 0, 0}; // padding 8 - 2(payload) = 6
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto sizePersistentStorageFooter = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 16> buffer =
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}; // footer
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    EXPECT_CALL(*util::test::p_MockInputStream, good)
        .Times(4)
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*util::test::p_MockInputStream, NotOp).Times(2).WillRepeatedly(Return(false));
    EXPECT_CALL(*util::test::p_MockInputStream, read)
        .Times(11)
        .WillOnce(Invoke(metadataVersionNumber))
        .WillOnce(Invoke(certificateEncoding))
        .WillOnce(Invoke(exportAllowed))
        .WillOnce(Invoke(storageHeaderPadding))
        .WillOnce(Invoke(certificateSize))
        .WillOnce(Invoke(certificateType))
        .WillOnce(Invoke(isRoot))
        .WillOnce(Invoke(payloadPropertiesCertificatePadding))
        .WillOnce(Invoke(payload))
        .WillOnce(Invoke(payloadPadding))
        .WillOnce(Invoke(sizePersistentStorageFooter));

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    IEcuCfgCertManagerConfigTable::CertSlotConfiguration mapItem = {
        {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
        {
            false, // isPrivate
            true   // mWriteAccess
        },
        {"SWCertFile", "certstore/GoodCACert.bin"},
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
    };
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {{2, mapItem}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    // find any certificate
    auto slotIdRes = m_EcuCfgCertManager->FindCert(CertQuery::Create().GetQuery());

    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromError(
                  ara::crypto::CryptoErrc::kUnknownIdentifier));
}

TEST_F(EcuCfgCertManagerConfig_UT, FindCert_success)
{
    // test data :

    // set expectations

    // data to be read from bin file
    // source: tools/GenCertMaterialBin_RB/MetadataV0/vrte_sec_certificate_schema_v0.json
    std::ifstream is;
    auto metadataVersionNumber = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {0, 0, 0, 0}; // version 0
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto certificateEncoding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {2, 0, 0, 0}; // kFormatDerEncoded
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto exportAllowed = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // true
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto storageHeaderPadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {0, 0, 0, 0}; // padding
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    auto certificateSize = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 8> buffer = {2, 0, 0, 0, 0, 0, 0, 0}; // size 2
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto certificateType = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // kX509Certificate
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto isRoot = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 4> buffer = {1, 0, 0, 0}; // isRoot true
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto payloadPropertiesCertificatePadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 0> buffer = {}; // no padding
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    std::array<uint8_t, 2> payloadBuffer = {66, 99}; // payload size 2 from certificateSize
    auto payload = [payloadBuffer, &is](char* s, std::streamsize n) -> std::ifstream& {
        std::copy(payloadBuffer.begin(), payloadBuffer.end(), s);
        return is;
    };
    auto payloadPadding = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 6> buffer = {0, 0, 0, 0, 0, 0}; // padding 8 - 2(payload) = 6
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    auto sizePersistentStorageFooter = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 16> buffer =
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}; // footer
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };
    EXPECT_CALL(*util::test::p_MockInputStream, good).Times(4).WillRepeatedly(Return(true));
    EXPECT_CALL(*util::test::p_MockInputStream, NotOp).Times(2).WillRepeatedly(Return(false));
    EXPECT_CALL(*util::test::p_MockInputStream, read)
        .Times(22)
        .WillOnce(Invoke(metadataVersionNumber))
        .WillOnce(Invoke(certificateEncoding))
        .WillOnce(Invoke(exportAllowed))
        .WillOnce(Invoke(storageHeaderPadding))
        .WillOnce(Invoke(certificateSize))
        .WillOnce(Invoke(certificateType))
        .WillOnce(Invoke(isRoot))
        .WillOnce(Invoke(payloadPropertiesCertificatePadding))
        .WillOnce(Invoke(payload))
        .WillOnce(Invoke(payloadPadding))
        .WillOnce(Invoke(sizePersistentStorageFooter))
        .WillOnce(Invoke(metadataVersionNumber))
        .WillOnce(Invoke(certificateEncoding))
        .WillOnce(Invoke(exportAllowed))
        .WillOnce(Invoke(storageHeaderPadding))
        .WillOnce(Invoke(certificateSize))
        .WillOnce(Invoke(certificateType))
        .WillOnce(Invoke(isRoot))
        .WillOnce(Invoke(payloadPropertiesCertificatePadding))
        .WillOnce(Invoke(payload))
        .WillOnce(Invoke(payloadPadding))
        .WillOnce(Invoke(sizePersistentStorageFooter));

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    IEcuCfgCertManagerConfigTable::CertSlotConfiguration mapItem = {
        {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
        {
            false, // isPrivate
            true   // mWriteAccess
        },
        {"SWCertFile", "certstore/GoodCACert.bin"},
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
    };
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {{2, mapItem}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    // find any certificate
    auto slotIdRes = m_EcuCfgCertManager->FindCert(CertQuery::Create().GetQuery());

    EXPECT_TRUE(slotIdRes);
    EXPECT_EQ((*slotIdRes), 2); // kFormatDerEncoded = 2
}

TEST_F(EcuCfgCertManagerConfig_UT, Update_notFound)
{
    // test data :
    auto slotId = std::numeric_limits<uint32_t>::max();
    std::vector<uint8_t> certContent{0x44, 0x88, 0xBB, 0xFF};
    CertSlotContentProps contentProps;
    contentProps.certificateSize = sizeof(certContent);
    contentProps.certificateType = certstore::CertificateType::kX509Certificate;
    contentProps.isRoot = true;

    // set expectations

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    // find any certificate
    auto slotIdRes = m_EcuCfgCertManager->Update(slotId, contentProps, certContent);

    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<svc::crypto::certstore::CertSlotId>::FromError(
                  ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(EcuCfgCertManagerConfig_UT, Update_bufferAddress_wrong)
{
    // test data :
    auto slotId = 2;
    std::vector<uint8_t> certContent{};
    CertSlotContentProps contentProps;
    contentProps.certificateSize = sizeof(certContent);
    contentProps.certificateType = certstore::CertificateType::kX509Certificate;
    contentProps.isRoot = true;

    // set expectations
    EXPECT_CALL(*util::test::p_MockInputStream, good).WillOnce(Return(true));

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    IEcuCfgCertManagerConfigTable::CertSlotConfiguration mapItem = {
        {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
        {
            false, // isPrivate
            true   // mWriteAccess
        },
        {"SWCertFile", "certstore/GoodCACert.bin"},
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
    };
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {{2, mapItem}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    // find any certificate
    auto slotIdRes = m_EcuCfgCertManager->Update(slotId, contentProps, certContent);

    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<svc::crypto::certstore::CertSlotId>::FromError(
                  ara::crypto::CryptoErrc::kInvalidArgument));
}

TEST_F(EcuCfgCertManagerConfig_UT, Update_openOutputFile_failed)
{
    // test data :
    auto slotId = 2;
    std::vector<uint8_t> certContent{0x44, 0x88, 0xBB, 0xFF};
    CertSlotContentProps contentProps;
    contentProps.certificateSize = sizeof(certContent);
    contentProps.certificateType = certstore::CertificateType::kX509Certificate;
    contentProps.isRoot = true;

    // set expectations
    EXPECT_CALL(*util::test::p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockOutputStream, NotOp)
        .WillOnce(Return(true)); // Returns true if fail

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    IEcuCfgCertManagerConfigTable::CertSlotConfiguration mapItem = {
        {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
        {
            false, // isPrivate
            true   // mWriteAccess
        },
        {"SWCertFile", "certstore/GoodCACert.bin"},
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
    };
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {{2, mapItem}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    // find any certificate
    auto slotIdRes = m_EcuCfgCertManager->Update(slotId, contentProps, certContent);

    EXPECT_FALSE(slotIdRes);
    EXPECT_EQ(slotIdRes.Error(),
              ara::core::Result<svc::crypto::certstore::CertSlotId>::FromError(
                  ara::crypto::CryptoErrc::kResourceFault));
}

TEST_F(EcuCfgCertManagerConfig_UT, Update_openOutputFile_success)
{
    // test data :
    auto slotId = 2;
    std::vector<uint8_t> certContent{0x44, 0x88, 0xBB, 0xFF};
    CertSlotContentProps contentProps;
    contentProps.certificateSize = sizeof(certContent);
    contentProps.certificateType = certstore::CertificateType::kX509Certificate;
    contentProps.isRoot = true;

    // set expectations
    EXPECT_CALL(*util::test::p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockOutputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockOutputStream, NotOp).WillOnce(Return(false));
    std::ofstream os;
    EXPECT_CALL(*util::test::p_MockOutputStream, write).Times(11).WillRepeatedly(ReturnRef(os));

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    IEcuCfgCertManagerConfigTable::CertSlotConfiguration mapItem = {
        {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
        {
            false, // isPrivate
            true   // mWriteAccess
        },
        {"SWCertFile", "certstore/GoodCACert.bin"},
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
    };
    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {{2, mapItem}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    // call function under test
    // find any certificate
    auto slotIdRes = m_EcuCfgCertManager->Update(slotId, contentProps, certContent);

    EXPECT_TRUE(slotIdRes);
}

TEST_F(EcuCfgCertManagerConfig_UT, SetCertificateStorePathPrefix_success)
{
    // test data :
    auto slotId = 2;

    // set expectations
    // good file, large file -> non empty file
    EXPECT_CALL(*util::test::p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockInputStream, bad).WillOnce(Return(false));
    EXPECT_CALL(*util::test::p_MockInputStream, tellg)
        .WillOnce(Return(std::numeric_limits<uint32_t>::max()));
    EXPECT_CALL(*p_MockInputStream, ctor("/home/certstore/GoodCACert.bin", _)).WillRepeatedly(Return());

    // use expect call to initialize configuration and call EcuCfgCertManagerConfig constructor
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {
            {2, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
                 {
                     false, // isPrivate
                     true   // mWriteAccess
                 },
                 {"SWCertFile", "certstore/GoodCACert.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    EXPECT_CALL(*m_mockCertManagerConfig, GetCertSlotConfiguration)
        .WillOnce(ReturnRef(certSlotConfiguration));
    m_EcuCfgCertManager =
        std::make_shared<EcuCfgCertManagerConfig>(*m_certLib, m_mockCertManagerConfig);

    std::string prefixpath = "/home";
    auto res = m_EcuCfgCertManager->SetCertstorePrefixPath(prefixpath);

    // call function under test
    auto slotIdRes = m_EcuCfgCertManager->IsCertSlotEmpty(slotId);

    // expect non empty
    EXPECT_TRUE(slotIdRes);
    EXPECT_EQ(*slotIdRes, false);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace svc
