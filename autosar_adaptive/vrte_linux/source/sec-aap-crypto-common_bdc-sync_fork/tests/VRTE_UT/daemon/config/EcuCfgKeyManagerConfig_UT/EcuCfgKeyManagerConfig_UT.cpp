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
/// @file	   EcuCfgKeyManagerConfig_UT.cpp
/// @brief     Unit test  for EcuCfgKeyManagerConfig class
/// @author    VRTE security team
/// @copyright 2022
///

#include "gmock/gmock.h"
#include <gtest/gtest.h>
#include <utility>

#include "IpcCommonTypes.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#define private public
#include "config/flatcfg/EcuCfgKeyManagerConfig.hpp"
#undef private
#include <string>
#include <unistd.h>

#include "MockInputStream.hpp"
#include "MockOutputStream.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
namespace test
{
using namespace svc::crypto;
using namespace ara::crypto;
using namespace svc::crypto::config::test;
using namespace svc::crypto::util::test;
typedef int uid_t;

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::ReturnRef;
/// @brief Unit Test of class EcuCfgKeyManagerConfig
///
/// @defgroup EcuCfgKeyManagerConfig_Unit_Test EcuCfgKeyManagerConfig Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: EcuCfgKeyManagerConfig Unit Test
///      :id: TS_UNIT_ECUCFGKEYMANAGERCONFIG
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_ECUCFGKEYMANAGERCONFIG
///
///      **Test Scope**
///
///      | Verify the behaviour of EcuCfgKeyManagerConfig. This tests all elements and methods of
///      the class.
///
///      **Test Design**
///
///      Google test with interfaces for class EcuCfgKeyManagerConfig.
///
/// @endverbatim
class EcuCfgKeyManagerConfig_UT : public ::testing::Test
{
public:
    EcuCfgKeyManagerConfig* pEcuCfgKeyManagerConfig;
    //	MockInputStream* p_MockInputStream;
    //	MockOutputStream* p_MockOutputStream;

    EcuCfgKeyManagerConfig_UT()
    {
        pEcuCfgKeyManagerConfig = new EcuCfgKeyManagerConfig();
        util::test::p_MockInputStream = new MockInputStream();
        util::test::p_MockOutputStream = new MockOutputStream();
    };

    virtual ~EcuCfgKeyManagerConfig_UT()
    {
        delete pEcuCfgKeyManagerConfig;
        delete util::test::p_MockInputStream;
        delete util::test::p_MockOutputStream;
    };
};

TEST_F(EcuCfgKeyManagerConfig_UT, parseSuccess)
{
    pEcuCfgKeyManagerConfig->parse();
}

TEST_F(EcuCfgKeyManagerConfig_UT, getAssociatedProviderHandle_Failure)
{
    keystore::KeySlotIdType keyslotId = 101;
    pEcuCfgKeyManagerConfig->getAssociatedProviderHandle(keyslotId);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getAssociatedProviderHandle_Success)
{
    keystore::KeySlotIdType keyslotId = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    auto retVal = pEcuCfgKeyManagerConfig->getAssociatedProviderHandle(keyslotId);
    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getKeySlotId_failed)
{
    // test data :
    auto instSpecRes = ara::core::InstanceSpecifier::Create("invalidSlot");
    uid_t peerUid = 10;

    // expect instance specifier to be valid
    EXPECT_TRUE(instSpecRes);

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {};

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getKeySlotId(*instSpecRes, peerUid);

    // expect slot id to be invalid
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<svc::crypto::keystore::KeySlotIdType>::FromError(
                  ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(EcuCfgKeyManagerConfig_UT, getKeySlotId_success)
{
    // test data :
    auto instSpecRes = ara::core::InstanceSpecifier::Create(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2");
    uid_t peerUid = 10;
    // expect instance specifier to be valid
    EXPECT_TRUE(instSpecRes);

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getKeySlotId(*instSpecRes, peerUid);

    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getPrototypeProps_Failure)
{
    keystore::KeySlotIdType keyslotId = 101;
    auto retVal = pEcuCfgKeyManagerConfig->getPrototypeProps(keyslotId);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getPrototypeProps_Success)
{
    keystore::KeySlotIdType keyslotId = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    auto retVal = pEcuCfgKeyManagerConfig->getPrototypeProps(keyslotId);
    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getDeployment_Failure)
{
    keystore::KeySlotIdType keyslotId = 101;
    auto retVal = pEcuCfgKeyManagerConfig->getDeployment(keyslotId);

    EXPECT_EQ(retVal.Error(),
              ara::core::Result<const FlatCfgParser::DeploymentType*>::FromError(
                  ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(EcuCfgKeyManagerConfig_UT, getContentProps_Failure)
{
    // test data :
    auto keyslotId = std::numeric_limits<uint32_t>::max();

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {};

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getContentProps(keyslotId);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getRequiredFileSize_Success)
{
    size_t payloadSize = 10;
    /*auto retVal = */ pEcuCfgKeyManagerConfig->getRequiredFileSize(payloadSize);
}

TEST_F(EcuCfgKeyManagerConfig_UT, isKeySlotEmpty_getDeployement_success_isFileEmpty_Failure)
{
    // test data :
    keystore::KeySlotIdType keyslotId = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    EXPECT_CALL(*p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).WillOnce(Return(10));

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->isKeySlotEmpty(keyslotId);

    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, isKeySlotEmpty_getDeployement_success_isFileEmpty)
{
    // test data :
    auto keyslotId = std::numeric_limits<uint32_t>::max();

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {};

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->isKeySlotEmpty(keyslotId);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getKeyMaterial_Success)
{
    // test data :
    auto keyslotId = std::numeric_limits<uint32_t>::max();
    std::uint8_t* Keybuffer = new std::uint8_t();
    size_t payloadSize = 10;

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getKeyMaterial(keyslotId, Keybuffer, payloadSize);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getFileSize_Failure)
{
    // test data :
    const std::string filePath = "/opt/vrte/crypto_daemon/per/type2/ucm_verifier_Pub.bin";

    EXPECT_CALL(*p_MockInputStream, bad).WillOnce(Return(true));

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getFileSize(filePath);

    EXPECT_EQ(retVal, 0);
}

TEST_F(EcuCfgKeyManagerConfig_UT, doesFileExist_Success)
{
    // test data :
    const std::string filePath = "/opt/vrte/crypto_daemon/per/type2/ucm_verifier_Pub.bin";

    EXPECT_CALL(*p_MockInputStream, good).WillOnce(Return(true));
    // call function under test
    /*auto retVal = */ pEcuCfgKeyManagerConfig->doesFileExist(filePath);
}

TEST_F(EcuCfgKeyManagerConfig_UT, isFileEmpty_Success)
{
    // test data
    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    const std::string& filePath = "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin";

    EXPECT_CALL(*p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).WillOnce(Return(0));

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->isFileEmpty(filePath);

    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, isFileEmpty_Failure)
{
    // test data
    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    const std::string& filePath = "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin";

    EXPECT_CALL(*p_MockInputStream, good).WillOnce(Return(false));

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->isFileEmpty(filePath);

    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getAllKeySlotIds_Success)
{
    // test data
    FlatCfgParser::CryptoProviderHandleType HandleType =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getAllKeySlotIds(HandleType);

    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getAllKeySlotIds_Failure)
{
    // test data
    FlatCfgParser::CryptoProviderHandleType HandleType =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {};

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getAllKeySlotIds(HandleType);

    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getUpdateCounter_Failure)
{
    // test data
    keystore::KeySlotIdType keyslotId = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    const std::string& filePath = "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin";
    EXPECT_CALL(*p_MockInputStream, good).Times(1).WillOnce(Return(false));
    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getUpdateCounter(keyslotId);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, ProcessKeyFileData_FileEmpty)
{
    // test data
    config::EcuCfgKeyManagerConfig::EnumKeyContentProp keyPropValue =
        config::EcuCfgKeyManagerConfig::EnumKeyContentProp::get_key_updatecount;
    keystore::KeySlotIdType keyslotId = 2;
    void* KeyPropBuffer = new uint8_t();
    std::size_t bufSize = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    const std::string& filePath = "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin";

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(1).WillOnce(Return(0));

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->ProcessKeyFileData(keyPropValue,
                                                              keyslotId,
                                                              KeyPropBuffer,
                                                              bufSize);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, ProcessKeyFileData_No_Allocator_Resource)
{
    // test data
    config::EcuCfgKeyManagerConfig::EnumKeyContentProp keyPropValue =
        config::EcuCfgKeyManagerConfig::EnumKeyContentProp::get_key_updatecount;
    keystore::KeySlotIdType keyslotId = 2;
    void* KeyPropBuffer = nullptr;
    std::size_t bufSize = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {};

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->ProcessKeyFileData(keyPropValue,
                                                              keyslotId,
                                                              KeyPropBuffer,
                                                              bufSize);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, ProcessKeyFileData_Buffsize_less_FileSize)
{
    // test data
    config::EcuCfgKeyManagerConfig::EnumKeyContentProp keyPropValue =
        config::EcuCfgKeyManagerConfig::EnumKeyContentProp::get_key_updatecount;
    keystore::KeySlotIdType keyslotId = 2;
    void* KeyPropBuffer = new uint8_t();
    std::size_t bufSize = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    const std::string& filePath = "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin";

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(3).WillRepeatedly(Return(false));
    auto& expectFirst = EXPECT_CALL(*p_MockInputStream, tellg).Times(1).WillOnce(Return(100));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(1).After(expectFirst).WillOnce(Return(0));
    EXPECT_CALL(*p_MockInputStream, close).Times(1).WillOnce(Return());

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->ProcessKeyFileData(keyPropValue,
                                                              keyslotId,
                                                              KeyPropBuffer,
                                                              bufSize);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, ProcessKeyFileData_Incorrect_persistentStorageHeader)
{
    // test data
    config::EcuCfgKeyManagerConfig::EnumKeyContentProp keyPropValue =
        config::EcuCfgKeyManagerConfig::EnumKeyContentProp::get_key_updatecount;
    keystore::KeySlotIdType keyslotId = 2;
    void* KeyPropBuffer = new uint8_t();
    std::size_t bufSize = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    const std::string& filePath = "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin";
    std::ifstream is;
    auto randomArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 16> buffer =
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}; // footer
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(4).WillRepeatedly(Return(false));
    auto& expectFirst = EXPECT_CALL(*p_MockInputStream, tellg).Times(1).WillOnce(Return(100));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(1).After(expectFirst).WillOnce(Return(200));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(randomArray));
    EXPECT_CALL(*p_MockInputStream, close).Times(1).WillOnce(Return());

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->ProcessKeyFileData(keyPropValue,
                                                              keyslotId,
                                                              KeyPropBuffer,
                                                              bufSize);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT,
       ProcessKeyFileData_correct_persistentStorageHeader_Invalid_key_filesize)
{
    // test data
    config::EcuCfgKeyManagerConfig::EnumKeyContentProp keyPropValue =
        config::EcuCfgKeyManagerConfig::EnumKeyContentProp::get_key_updatecount;
    keystore::KeySlotIdType keyslotId = 2;
    void* KeyPropBuffer = new uint8_t();
    std::size_t bufSize = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    const std::string& filePath = "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin";

    std::ifstream is;

    auto randomArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        auto persistentStorageHeader =
            reinterpret_cast<config::EcuCfgKeyManagerConfig::PersistentStorageHeaderType*>(s);
        persistentStorageHeader->mMetadataVersionNumber =
            config::EcuCfgKeyManagerConfig::m_META_DATA_VERSION;
        persistentStorageHeader->mObjectEncoding =
            config::EcuCfgKeyManagerConfig::ObjectEncoding::raw;
        persistentStorageHeader->mSkekEnabled = 0;
        return is;
    };

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(4).WillRepeatedly(Return(false));
    auto& expectFirst = EXPECT_CALL(*p_MockInputStream, tellg).Times(1).WillOnce(Return(100));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(1).After(expectFirst).WillOnce(Return(200));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(randomArray));
    EXPECT_CALL(*p_MockInputStream, close).Times(1).WillOnce(Return());

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->ProcessKeyFileData(keyPropValue,
                                                              keyslotId,
                                                              KeyPropBuffer,
                                                              bufSize);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, saveToFile_Success)
{
    // test Data:
    const std::string& filePath = "/opt/vrte/crypto_daemon/per/type2/ucm_verifier_Pub.bin";
    const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps = {};
    const std::uint8_t* keyMaterial = new std::uint8_t();
    std::size_t keyMaterialSize = 10;
    std::uint32_t updateCounter = 2;
    std::ofstream os;

    EXPECT_CALL(*util::test::p_MockOutputStream, boolOp).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockOutputStream, write).Times(4).WillRepeatedly(ReturnRef(os));

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->saveToFile(filePath,
                                                      contentProps,
                                                      keyMaterial,
                                                      keyMaterialSize,
                                                      updateCounter);

    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, saveToFile_Error_in_openingFile)
{
    // test Data:
    const std::string& filePath = "/opt/vrte/crypto_daemon/per/type2/ucm_verifier_Pub.bin";
    const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps = {};
    const std::uint8_t* keyMaterial = new std::uint8_t();
    std::size_t keyMaterialSize = 10;
    std::uint32_t updateCounter = 2;

    EXPECT_CALL(*util::test::p_MockOutputStream, boolOp).WillOnce(Return(false));

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->saveToFile(filePath,
                                                      contentProps,
                                                      keyMaterial,
                                                      keyMaterialSize,
                                                      updateCounter);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, saveToFile_Failure)
{
    // test Data:
    const std::string& filePath = "/opt/vrte/crypto_daemon/per/type2/ucm_verifier_Pub.bin";
    const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps = {};
    const std::uint8_t* keyMaterial = nullptr;
    std::size_t keyMaterialSize = 10;
    std::uint32_t updateCounter = 2;

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->saveToFile(filePath,
                                                      contentProps,
                                                      keyMaterial,
                                                      keyMaterialSize,
                                                      updateCounter);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, Update_getDeployment_Failure)
{
    // test Data:
    auto keyslotId = std::numeric_limits<uint32_t>::max();

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {};
    const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps = {};
    const std::uint8_t* keyMaterial = nullptr;
    std::size_t keyMaterialSize = 10;
    std::uint32_t updateCounter = 2;

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->update(keyslotId,
                                                  contentProps,
                                                  keyMaterial,
                                                  keyMaterialSize,
                                                  updateCounter);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, Update_getDeployment_Success)
{
    // test Data:
    auto keyslotId = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};
    const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps = {};
    const std::uint8_t* keyMaterial = nullptr;
    std::size_t keyMaterialSize = 10;
    std::uint32_t updateCounter = 2;

    EXPECT_CALL(*p_MockInputStream, good).Times(1).WillOnce(Return(true));
    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->update(keyslotId,
                                                  contentProps,
                                                  keyMaterial,
                                                  keyMaterialSize,
                                                  updateCounter);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, Update_fileDoesnotExist)
{
    // test Data:
    auto keyslotId = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};
    const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps = {};
    const std::uint8_t* keyMaterial = nullptr;
    std::size_t keyMaterialSize = 10;
    std::uint32_t updateCounter = 2;

    EXPECT_CALL(*p_MockInputStream, good).Times(1).WillOnce(Return(false));
    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->update(keyslotId,
                                                  contentProps,
                                                  keyMaterial,
                                                  keyMaterialSize,
                                                  updateCounter);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, Clear_getDeployment_Failure)
{
    // test Data:
    auto keyslotId = std::numeric_limits<uint32_t>::max();

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {};

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->Clear(keyslotId);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, Clear_getDeployment_Success_fileDoesNotExist)
{
    // test Data:
    auto keyslotId = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    EXPECT_CALL(*p_MockInputStream, good).Times(1).WillOnce(Return(false));

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->Clear(keyslotId);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, Clear_getDeployment_Success_EmptyfileExist)
{
    // test Data:
    auto keyslotId = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(1).WillOnce(Return(0));

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->Clear(keyslotId);

    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, Clear_getDeployment_Success_fileExist_withData)
{
    // test Data:
    auto keyslotId = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};
    std::ifstream is;
    std::ofstream os;

    auto randomArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 16> buffer =
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}; // footer
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(1).WillOnce(Return(200));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(randomArray));
    EXPECT_CALL(*util::test::p_MockOutputStream, boolOp).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockOutputStream, write).Times(1).WillOnce(ReturnRef(os));

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->Clear(keyslotId);

    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, Clear_getDeployment_Success_fileopen_error)
{
    // test Data:
    auto keyslotId = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};
    std::ifstream is;
    auto randomArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 16> buffer =
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}; // footer
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(1).WillOnce(Return(200));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(randomArray));
    EXPECT_CALL(*p_MockOutputStream, boolOp).WillOnce(Return(false));

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->Clear(keyslotId);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, isKeySlotEmpty_Failure)
{
    // test Data:
    auto keyslotId = std::numeric_limits<uint32_t>::max();

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {};

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->isKeySlotEmpty(keyslotId);

    EXPECT_FALSE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, isKeySlotEmpty_getDeployment_Success_FileDoestNotExist)
{
    // test Data:
    auto keyslotId = 2;

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}};

    EXPECT_CALL(*p_MockInputStream, good).Times(1).WillOnce(Return(false));

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->isKeySlotEmpty(keyslotId);

    EXPECT_TRUE(retVal);
}

/* Below TCs are commented since we can reuse with little modification in future */
// TEST_F(EcuCfgKeyManagerConfig_UT, isKeySlotEmpty_getDeployment_Success_FileTYpechanged)
//{
//	//test Data:
//	auto keyslotId = 2;
//
//	ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
//	    keySlotConfiguration = {
//	            {2, // KeySlotHandle
//	             {
//	                 {ara::core::InstanceSpecifier("CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
//	                 {
//	                		 ara::crypto::KeySlotType::kApplication,
//	                		 ara::crypto::kAlgIdAny,
//	                		 4096, // mSlotCapacity
//	                		 ara::crypto::CryptoObjectType::kUndefined,
//	                		 false, // mAllocateSpareSlot
//	                		 true,  // mAllowContentTypeChange
//	                		 100,   // Max update allowed
//	                		 false, // mExportAllowed
//	                		 ara::crypto::kAllowSignature,
//	                 },
//	                 {"ABCD", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"},
//					 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
//	             }}};
//
//	EXPECT_CALL(*p_MockInputStream, good).Times(1).WillOnce(Return(true));
//	auto retVal = pEcuCfgKeyManagerConfig->isKeySlotEmpty(keyslotId);
//
//	EXPECT_TRUE(retVal);
// }

// TEST_F(EcuCfgKeyManagerConfig_UT,
// ProcessKeyFileData_correct_persistentStorageHeader_Valid_key_filesize)
//{
//     // test data
//	config::EcuCfgKeyManagerConfig::EnumKeyContentProp keyPropValue =
// config::EcuCfgKeyManagerConfig::EnumKeyContentProp::get_key_updatecount;
// keystore::KeySlotIdType
// keyslotId = 2; 	void* KeyPropBuffer = new uint8_t(); 	std::size_t bufSize = 2;
//
//     ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
//     keySlotConfiguration = {
//             {2, // KeySlotHandle
//              {
//                  {ara::core::InstanceSpecifier("CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
//                  {
//                 		 ara::crypto::KeySlotType::kApplication,
//                 		 ara::crypto::kAlgIdAny,
//                 		 4096, // mSlotCapacity
//                 		 ara::crypto::CryptoObjectType::kUndefined,
//                 		 false, // mAllocateSpareSlot
//                 		 true,  // mAllowContentTypeChange
//                 		 100,   // Max update allowed
//                 		 false, // mExportAllowed
//                 		 ara::crypto::kAllowSignature,
//                  },
//                  {"SWKeyFile", "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"},
//				 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
//              }}};
//
//     const std::string& filePath = "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin";
//
//     std::ifstream is;
//
//     auto randomArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
//     	auto persistentStorageHeader =
//     reinterpret_cast<config::EcuCfgKeyManagerConfig::PersistentStorageHeaderType*>(s);
//     	persistentStorageHeader->mMetadataVersionNumber =
//     config::EcuCfgKeyManagerConfig::m_META_DATA_VERSION;
//     persistentStorageHeader->mObjectEncoding =
//     config::EcuCfgKeyManagerConfig::ObjectEncoding::raw; persistentStorageHeader->mSkekEnabled =
//     0;
//             return is;
//     };
//
//     auto payloadArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
//     	auto persistentStorageHeader =
//     reinterpret_cast<config::EcuCfgKeyManagerConfig::PersistentStoragePayloadPropertiesType*>(s);
//         persistentStorageHeader->mObjectSize = 2;
//         	return is;
//     };
//
//     EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
//     EXPECT_CALL(*p_MockInputStream, bad).Times(4).WillRepeatedly(Return(false));
//     auto& expectFirst = EXPECT_CALL(*p_MockInputStream, tellg).Times(1).WillOnce(Return(100));
//     EXPECT_CALL(*p_MockInputStream, tellg).Times(1).After(expectFirst).WillOnce(Return(200));
//     EXPECT_CALL(*p_MockInputStream,
//     read).Times(1).WillOnce(Invoke(randomArray)).WillOnce(Invoke(payloadArray));
//     EXPECT_CALL(*p_MockInputStream, close).Times(1).WillOnce(Return());
//
//     // call function under test
//     auto retVal = pEcuCfgKeyManagerConfig->ProcessKeyFileData(keyPropValue, keyslotId,
//     KeyPropBuffer, bufSize);
//
//     EXPECT_FALSE(retVal);
// }

} // namespace test
} // namespace config
} // namespace crypto
} // namespace svc
