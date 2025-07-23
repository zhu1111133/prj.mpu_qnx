//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "AlgIdMapping.hpp"
#include "CryptoProvider.hpp"
#include "config/ConfigFactory.hpp"
#include "handlers/CryptoProvider.hpp"
#include "handlers/keys/KeyStorageProvider.hpp"
#include "ksp/DeploymentManager.hpp"
#include "ksp/KeySlotManager.hpp"
#include "ksp/KeyStorageProvider.hpp"
#include "certificates/certstore/MemoryManagerHeap.hpp"
#include "ksp/RuntimeKeyContainer.hpp"
#include "providers/CryptoProviderRegistryFactory.hpp"
#include "providers/wolfcrypt_provider/CryptoProviderImpl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
namespace ksp = svc::crypto::ksp;
namespace ipc = ara::crypto::ipc;
namespace handlers = svc::crypto::handlers;

const ipc::crypto_providers::CryptoProviderId SAMPLE_PROVIDER_1 = 5U;

class DaemonKeyStorageProvider : public ::testing::Test
{
protected:
    // test data as specified in the test spec .rst file

    // C1
    ara::core::InstanceSpecifier validInstanceSpecifier{
        "CryptoCTProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_aes128_1_symkey"};

    // C10
    ara::core::InstanceSpecifier HwInstanceSpecific{
        "CryptoCTProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_HW_SymKeySlot"};

    // C16
    ara::core::InstanceSpecifier HwInstanceClearKeySlot{
        "CryptoCTProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_HW_SymKeySlot_Copy"};

    // instance of the class under test

    // interface base type is used, so that same test suite can be reused for all concrete
    // types possibly by using tped tests / parameterized tests
    std::unique_ptr<ksp::KeyStorageProvider> mKeyStorageProviderUnderTest;

    // everything required for KeyStorageProvider

    std::shared_ptr<ksp::DeploymentManager> pdeploymentManager;
    std::shared_ptr<ksp::RuntimeKeyContainer> pruntimeKeyContainer;
    std::shared_ptr<ksp::KeySlotManager> pkeySlotManager;
    ksp::IKeyStorageProvider::CryptoObjectContainerProps targetContainerType;

    void SetUp() override
    {
        pdeploymentManager = std::make_shared<ksp::DeploymentManager>();
        pruntimeKeyContainer = std::make_shared<ksp::RuntimeKeyContainer>(pdeploymentManager);
        pkeySlotManager =
            std::make_shared<ksp::KeySlotManager>(pdeploymentManager, pruntimeKeyContainer);

        mKeyStorageProviderUnderTest =
            std::make_unique<ksp::KeyStorageProvider>(pruntimeKeyContainer,
                                                           pkeySlotManager,
                                                           svc::crypto::config::GetInstance());
        targetContainerType.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;
        targetContainerType.Format = ksp::CryptoMaterialEncodingFormat::RAW;
        targetContainerType.TargetProvider = ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;
    }
    static void SetUpTestSuite()
    {
        const char* flatcfgPath = "/opt/vrte/_bin/share/test/bin/DaemonKeys";
        setenv("ECUCFG_ENV_VAR_ROOTFOLDER", flatcfgPath, 1); // to override unwanted env variables
        svc::crypto::config::Init("ecucfg", flatcfgPath);
        svc::crypto::config::GetInstance().parse();
        const std::string dynPath = "/opt/vrte/_bin/share/test/bin/providerlibs";
        svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().Init(dynPath);
    }
};

TEST_F(DaemonKeyStorageProvider, SCT1_1_Export_SuccessForValidIO)
{
    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());
    auto result = volContainer.Value();

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};
    auto result2 =
        mKeyStorageProviderUnderTest->ImportToIOInterface(result,
                                                          srcObject,
                                                          targetContainerType.TargetProvider,
                                                          CryptoObjectType::kUndefined,
                                                          true);
    ASSERT_TRUE(result2.HasValue());
    auto exported = mKeyStorageProviderUnderTest->ExportFromIOInterface(
        result,
        ksp::CryptoMaterialEncodingFormat::DER,
        Serializable::kFormatDerEncoded);
    ASSERT_TRUE(exported.HasValue());

    /* verify the result */
    std::string expected =
        "303381010182014783021bc784030115c785011086010187010188010c8901008a0100"
        "8b105468617473206d79204b756e67204675";
    ASSERT_EQ(api::utils::bytes::toHex(*exported), expected);
}

TEST_F(DaemonKeyStorageProvider, SCT1_2_Export_FailureForUnknownIO)
{
    ksp::IOInterfaceHandleType dummyIoiHandleVolContainer{0x80012345, INT_MAX, true, 0};
    auto exported = mKeyStorageProviderUnderTest->ExportFromIOInterface(
        dummyIoiHandleVolContainer,
        ksp::CryptoMaterialEncodingFormat::DER,
        Serializable::kFormatDerEncoded);
    ASSERT_FALSE(exported.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, exported.Error());
}

TEST_F(DaemonKeyStorageProvider, SCT1_3_Export_FailureForInvalidIO)
{
    auto keySlotRes = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(keySlotRes.HasValue());

    auto ioiRes = mKeyStorageProviderUnderTest->OpenKeySlot(keySlotRes.Value());
    ASSERT_TRUE(ioiRes.HasValue());

    auto modifiedHandle = ioiRes.Value();
    modifiedHandle.RuntimeVersion -= 1;

    auto exported = mKeyStorageProviderUnderTest->ExportFromIOInterface(
        modifiedHandle,
        ksp::CryptoMaterialEncodingFormat::DER,
        Serializable::kFormatDerEncoded);
    ASSERT_FALSE(exported.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, exported.Error());
}

TEST_F(DaemonKeyStorageProvider,
       SCT1_4_ExportFromIOInterface_DynamicProvider_VolatileContainer_PlainTextFormat)
{
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    targetContainerType.TargetProvider = SAMPLE_PROVIDER_1;
    targetContainerType.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;

    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());

    auto result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));
    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x03, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};

    auto importResult =
        mKeyStorageProviderUnderTest->ImportToIOInterface(result,
                                                          srcObject,
                                                          targetContainerType.TargetProvider,
                                                          CryptoObjectType::kSymmetricKey,
                                                          true);
    ASSERT_TRUE(importResult.HasValue());
    auto exported = mKeyStorageProviderUnderTest->ExportFromIOInterface(
        result,
        ksp::CryptoMaterialEncodingFormat::DER,
        Serializable::kFormatDerEncoded);
    ASSERT_TRUE(exported.HasValue());

    /* verify the result */
    std::string expected =
        "303381010182014783021bc784030115c785011086010187010188010c8901018a0100"
        "8b105468617473206d79204b756e67204675";
    ASSERT_EQ(api::utils::bytes::toHex(*exported), expected);
}

TEST_F(DaemonKeyStorageProvider,
       SCT1_5_ExportFromIOInterface_DynamicProvider_VolatileContainer_CustomFormat)
{
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    targetContainerType.TargetProvider = SAMPLE_PROVIDER_1;
    targetContainerType.Format = ksp::CryptoMaterialEncodingFormat::RAW;

    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());

    auto result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};

    auto result2 =
        mKeyStorageProviderUnderTest->ImportToIOInterface(result,
                                                          srcObject,
                                                          targetContainerType.TargetProvider,
                                                          CryptoObjectType::kSymmetricKey,
                                                          true);
    ASSERT_TRUE(result2.HasValue());

    auto exported = mKeyStorageProviderUnderTest->ExportFromIOInterface(
        result,
        ksp::CryptoMaterialEncodingFormat::CUSTOM,
        Serializable::kFormatDerEncoded);
    ASSERT_TRUE(exported.HasValue());

    /* verify the result */
    std::string expected =
        "303381010182014783021bc784030115c785011086010187010188010c8901038a0100"
        "8b105468617473206d79204b756e67204675";
    ASSERT_EQ(api::utils::bytes::toHex(*exported), expected);
}

TEST_F(DaemonKeyStorageProvider,
       SCT1_6_ExportFromIOInterface_DynamicProvider_KeySlot_PlainTextFormat)
{
    auto keySlotHandle = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(keySlotHandle.HasValue());

    auto keySlotIO = mKeyStorageProviderUnderTest->OpenKeySlot(keySlotHandle.Value(), false, true);
    ASSERT_TRUE(keySlotIO.HasValue());

    auto resId = keySlotIO.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(resId));

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x03, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};

    auto importResult =
        mKeyStorageProviderUnderTest->ImportToIOInterface(resId,
                                                          srcObject,
                                                          SAMPLE_PROVIDER_1,
                                                          CryptoObjectType::kSymmetricKey,
                                                          true);
    ASSERT_TRUE(importResult.HasValue());

    auto exported = mKeyStorageProviderUnderTest->ExportFromIOInterface(
        resId,
        ksp::CryptoMaterialEncodingFormat::RAW,
        Serializable::kFormatDerEncoded);
    ASSERT_TRUE(exported.HasValue());

    /* verify the result */
    std::string expected =
        "303381010182014783021bc784030115c785011086010187010188010c8901008a0100"
        "8b105468617473206d79204b756e67204675";
    ASSERT_EQ(api::utils::bytes::toHex(*exported), expected);
}

TEST_F(DaemonKeyStorageProvider, SCT1_7_ExportFromIOInterface_DynamicProvider_KeySlot_CustomFormat)
{
    auto keySlotHandle = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(keySlotHandle.HasValue());

    auto keySlotIO = mKeyStorageProviderUnderTest->OpenKeySlot(keySlotHandle.Value(), false, true);
    ASSERT_TRUE(keySlotIO.HasValue());

    auto resId = keySlotIO.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(resId));

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x03, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};

    auto importResult =
        mKeyStorageProviderUnderTest->ImportToIOInterface(resId,
                                                          srcObject,
                                                          SAMPLE_PROVIDER_1,
                                                          CryptoObjectType::kSymmetricKey,
                                                          true);
    ASSERT_TRUE(importResult.HasValue());

    // export the imported object
    auto exported = mKeyStorageProviderUnderTest->ExportFromIOInterface(
        resId,
        ksp::CryptoMaterialEncodingFormat::CUSTOM,
        Serializable::kFormatDerEncoded);
    ASSERT_TRUE(exported.HasValue());

    /* verify the result */
    std::string expected =
        "303381010182014783021bc784030115c785011086010187010188010c8901038a0100"
        "8b105468617473206d79204b756e67204675";
    ASSERT_EQ(api::utils::bytes::toHex(*exported), expected);
}


TEST_F(DaemonKeyStorageProvider, SCT2_1_FindPublicKeyUnreservedResource)
{
    const ksp::ResourceId dummyResId = 1;
    auto key = mKeyStorageProviderUnderTest->FindPublicKey(dummyResId);
    ASSERT_FALSE(key.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, key.Error());
}

TEST_F(DaemonKeyStorageProvider, SCT2_2_FindPublicKeySuccess)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};
    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 8;
    std::array<uint8_t, 8> buf{0};

    ara::core::Result<ksp::ResourceId> temp1 =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size());
    ASSERT_TRUE(temp1.HasValue());

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps2 = {};
    dummyContentProps2.mAlgId = 1;
    dummyContentProps2.mContentAllowedUsage = 1;
    dummyContentProps2.mIsExportable = true;
    dummyContentProps2.mIsSession = false;
    dummyContentProps2.mObjectType = CryptoObjectType::kPublicKey;
    dummyContentProps2.mObjectUid = {{1, 2}, 3};
    dummyContentProps2.mObjectSize = 8;

    ara::core::Result<ksp::ResourceId> temp2 =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps2,
                                                         buf.data(),
                                                         buf.size());
    ASSERT_TRUE(mKeyStorageProviderUnderTest->FindPublicKey(temp1.Value()).HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT3_1_getCryptoObjectSuccessForInsertedData)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    std::array<uint8_t, 8> buf{0};
    ara::core::Result<ksp::ResourceId> temp =
        mKeyStorageProviderUnderTest->InsertCryptoObject(contentProps, buf.data(), buf.size());

    ASSERT_TRUE(temp.HasValue());
    ASSERT_TRUE(mKeyStorageProviderUnderTest->GetCryptoObjectContentProps(temp.Value()).HasValue());
    ASSERT_TRUE(mKeyStorageProviderUnderTest->GetCryptoObjectData(temp.Value()).HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT3_2_getCryptoObjecFailureforDummyData)
{
    const ksp::ResourceId dummyResId2 = 2;
    auto result = mKeyStorageProviderUnderTest->GetCryptoObjectData(dummyResId2);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.Error() == CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonKeyStorageProvider, SCT3_3_GetCryptoObjectData_DynamicProvider_CustomFormat)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};
    auto alg = ara::crypto::cryp::AlgIdFromName("AES-128");
    std::array<uint8_t, 16> data{0};
    dummyContentProps.mAlgId = alg;
    dummyContentProps.mContentAllowedUsage = 3;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kSymmetricKey;
    dummyContentProps.mObjectUid = {{473624536350710007U, 139360590778589369U}, 0};
    dummyContentProps.mObjectSize = 16;
    dummyContentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    dummyContentProps.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;
    dummyContentProps.ContainerProps.TargetProvider = SAMPLE_PROVIDER_1;
    std::array<uint8_t, 16> buf{0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
                                0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

    ara::core::Result<ksp::ResourceId> temp =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size());
    ASSERT_TRUE(temp.HasValue());

    auto result = mKeyStorageProviderUnderTest->GetCryptoObjectData(temp.Value());
    ASSERT_TRUE(result.HasValue());

    ara::core::Span<const uint8_t> objData = result.Value();
    ASSERT_TRUE(objData.size() == 16);

    for (int i = 0; i < 16; i++)
    {
        data[i] = objData[i];
    }
    ASSERT_EQ(data, buf);
}

TEST_F(DaemonKeyStorageProvider, SCT3_4_GetCryptoObjectData_DynamicProvider_PlainTextFormat)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};
    auto alg = ara::crypto::cryp::AlgIdFromName("AES-128");
    std::array<uint8_t, 16> data{0};
    dummyContentProps.mAlgId = alg;
    dummyContentProps.mContentAllowedUsage = 3;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kSymmetricKey;
    dummyContentProps.mObjectUid = {{473624536350710007U, 139360590778589369U}, 0};
    dummyContentProps.mObjectSize = 16;
    dummyContentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    dummyContentProps.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::RAW;
    dummyContentProps.ContainerProps.TargetProvider = SAMPLE_PROVIDER_1;
    std::array<uint8_t, 16> buf{0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
                                0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

    ara::core::Result<ksp::ResourceId> temp =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size());
    ASSERT_TRUE(temp.HasValue());

    auto result = mKeyStorageProviderUnderTest->GetCryptoObjectData(temp.Value());
    ASSERT_TRUE(result.HasValue());

    ara::core::Span<const uint8_t> objData = result.Value();
    ASSERT_TRUE(objData.size() == 16);

    for (int i = 0; i < 16; i++)
    {
        data[i] = objData[i];
    }
    ASSERT_EQ(data, buf);
}

TEST_F(DaemonKeyStorageProvider, SCT4_1_ReleaseAllObject)
{
    auto FileSlot = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(FileSlot.HasValue());
    mKeyStorageProviderUnderTest->ReleaseKeySlotObject(FileSlot.Value());
}

TEST_F(DaemonKeyStorageProvider, SCT4_2_ReleaseAllObject_HardwareDeployment)
{
    auto FileSlot = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(FileSlot.HasValue());
    mKeyStorageProviderUnderTest->ReleaseKeySlotObject(FileSlot.Value());
    auto resId = FileSlot.Value();
    ASSERT_FALSE(mKeyStorageProviderUnderTest->OpenKeySlot(resId, false, true).HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT5_1_GetCryptoObjectContentPropsSuccess)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    std::array<uint8_t, 8> buf{0};
    ara::core::Result<ksp::ResourceId> temp =
        mKeyStorageProviderUnderTest->InsertCryptoObject(contentProps, buf.data(), buf.size());
    ASSERT_TRUE(temp.HasValue());
    ASSERT_TRUE(mKeyStorageProviderUnderTest->GetCryptoObjectContentProps(temp.Value()));
}

TEST_F(DaemonKeyStorageProvider, SCT5_2_GetCryptoObjectContentPropsFailure)
{
    ksp::ResourceId temp = 400000;
    auto result = mKeyStorageProviderUnderTest->GetCryptoObjectContentProps(temp);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.Error() == CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonKeyStorageProvider, SCT5_3_GetCryptoObjectContentProps_DynamicProvider_CustomFormat)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};
    auto alg = ara::crypto::cryp::AlgIdFromName("AES-128");

    dummyContentProps.mAlgId = alg;
    dummyContentProps.mContentAllowedUsage = 3;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kSymmetricKey;
    dummyContentProps.mObjectUid = {{473624536350710007U, 139360590778589369U}, 0};
    dummyContentProps.mObjectSize = 16;
    dummyContentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    dummyContentProps.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;
    dummyContentProps.ContainerProps.TargetProvider = SAMPLE_PROVIDER_1;

    std::array<uint8_t, 16> buf{0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
                                0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

    ara::core::Result<ksp::ResourceId> temp =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size());
    ASSERT_TRUE(temp.HasValue());

    auto result = mKeyStorageProviderUnderTest->GetCryptoObjectContentProps(temp.Value());
    ASSERT_TRUE(result.HasValue());

    ASSERT_EQ(result.Value().mAlgId, dummyContentProps.mAlgId);
    ASSERT_EQ(result.Value().mContentAllowedUsage, dummyContentProps.mContentAllowedUsage);
    ASSERT_EQ(result.Value().mIsExportable, dummyContentProps.mIsExportable);
    ASSERT_EQ(result.Value().mIsSession, dummyContentProps.mIsSession);
    ASSERT_EQ(result.Value().mObjectType, dummyContentProps.mObjectType);
    ASSERT_EQ(result.Value().mObjectSize, dummyContentProps.mObjectSize);
    ASSERT_EQ(result.Value().mObjectUid.mVersionStamp, dummyContentProps.mObjectUid.mVersionStamp);
    ASSERT_EQ(result.Value().mObjectUid.mGeneratorUid.mQwordMs,
              dummyContentProps.mObjectUid.mGeneratorUid.mQwordMs);
    ASSERT_EQ(result.Value().mObjectUid.mGeneratorUid.mQwordLs,
              dummyContentProps.mObjectUid.mGeneratorUid.mQwordLs);
    ASSERT_EQ(result.Value().ContainerProps.DeploymentType,
              dummyContentProps.ContainerProps.DeploymentType);
    ASSERT_EQ(result.Value().ContainerProps.TargetProvider,
              dummyContentProps.ContainerProps.TargetProvider);
    ASSERT_EQ(result.Value().ContainerProps.Format, dummyContentProps.ContainerProps.Format);
}

TEST_F(DaemonKeyStorageProvider, SCT5_4_GetCryptoObjectContentProps_DynamicProvider_PlainTextFormat)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};
    auto alg = ara::crypto::cryp::AlgIdFromName("AES-128");

    dummyContentProps.mAlgId = alg;
    dummyContentProps.mContentAllowedUsage = 3;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kSymmetricKey;
    dummyContentProps.mObjectUid = {{473624536350710007U, 139360590778589369U}, 0};
    dummyContentProps.mObjectSize = 16;
    dummyContentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    dummyContentProps.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::RAW;
    dummyContentProps.ContainerProps.TargetProvider = SAMPLE_PROVIDER_1;

    std::array<uint8_t, 16> buf{0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
                                0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

    ara::core::Result<ksp::ResourceId> temp =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size());
    ASSERT_TRUE(temp.HasValue());

    auto result = mKeyStorageProviderUnderTest->GetCryptoObjectContentProps(temp.Value());
    ASSERT_TRUE(result.HasValue());

    ASSERT_EQ(result.Value().mAlgId, dummyContentProps.mAlgId);
    ASSERT_EQ(result.Value().mContentAllowedUsage, dummyContentProps.mContentAllowedUsage);
    ASSERT_EQ(result.Value().mIsExportable, dummyContentProps.mIsExportable);
    ASSERT_EQ(result.Value().mIsSession, dummyContentProps.mIsSession);
    ASSERT_EQ(result.Value().mObjectType, dummyContentProps.mObjectType);
    ASSERT_EQ(result.Value().mObjectSize, dummyContentProps.mObjectSize);
    ASSERT_EQ(result.Value().mObjectUid.mVersionStamp, dummyContentProps.mObjectUid.mVersionStamp);
    ASSERT_EQ(result.Value().mObjectUid.mGeneratorUid.mQwordMs,
              dummyContentProps.mObjectUid.mGeneratorUid.mQwordMs);
    ASSERT_EQ(result.Value().mObjectUid.mGeneratorUid.mQwordLs,
              dummyContentProps.mObjectUid.mGeneratorUid.mQwordLs);
    ASSERT_EQ(result.Value().ContainerProps.DeploymentType,
              dummyContentProps.ContainerProps.DeploymentType);
    ASSERT_EQ(result.Value().ContainerProps.TargetProvider,
              dummyContentProps.ContainerProps.TargetProvider);
    ASSERT_EQ(result.Value().ContainerProps.Format, dummyContentProps.ContainerProps.Format);
}

TEST_F(DaemonKeyStorageProvider, SCT6_1_GetAssociatedProviderHandle_Success)
{
    auto FileSlot = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(FileSlot.HasValue());
    auto result = mKeyStorageProviderUnderTest->GetAssociatedProviderHandle(FileSlot.Value());
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(result.Value(), ipc::crypto_providers::DEFAULT_PROVIDER);
}

TEST_F(DaemonKeyStorageProvider, SCT6_2_GetAssociatedProviderHandle_Failure)
{
    ksp::KeySlotHandleType fakeCorrectID{};
    fakeCorrectID.Id = 99;

    fakeCorrectID.RuntimeVersion = INT_MAX;
    auto result = mKeyStorageProviderUnderTest->GetAssociatedProviderHandle(fakeCorrectID);
    ASSERT_TRUE(result.Error() == CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonKeyStorageProvider, SCT6_3_GetAssociatedProviderHandle_DynamicProvider)
{
    auto FileSlot = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(FileSlot.HasValue());
    auto result = mKeyStorageProviderUnderTest->GetAssociatedProviderHandle(FileSlot.Value());
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(result.Value(), SAMPLE_PROVIDER_1);
}

TEST_F(DaemonKeyStorageProvider, SCT7_1_closeIOSuccess)
{
    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());
    ksp::IOInterfaceHandleType result = volContainer.Value();
    mKeyStorageProviderUnderTest->CloseIOInterface(result);
    ASSERT_FALSE(mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(result).HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT7_2_closeIOSuccess_DynamicProvider_RTHardwareDeployment)
{
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    targetContainerType.TargetProvider = SAMPLE_PROVIDER_1;

    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());

    auto resourceHandle = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(resourceHandle));

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};

    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};

    mKeyStorageProviderUnderTest->ImportToIOInterface(resourceHandle,
                                                      srcObject,
                                                      targetContainerType.TargetProvider,
                                                      CryptoObjectType::kSymmetricKey,
                                                      true);

    mKeyStorageProviderUnderTest->CloseIOInterface(resourceHandle);
    ASSERT_FALSE(
        mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(resourceHandle).HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT7_3_closeIOSuccess_DynamicProvider_KeySlot_HardwareDeployment)
{
    auto keySlotId = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(keySlotId.HasValue());

    ksp::IOInterfaceHandleType resourceHandle = {keySlotId.Value().Id,
                                                      keySlotId.Value().RuntimeVersion,
                                                      false,
                                                      0};
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(resourceHandle));

    mKeyStorageProviderUnderTest->CloseIOInterface(resourceHandle);
    ASSERT_FALSE(
        mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(resourceHandle).HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT8_1_IsIOValidSuccess)
{
    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());
    ksp::IOInterfaceHandleType result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));
}

TEST_F(DaemonKeyStorageProvider, SCT8_2_IOValidUnknownIoi)
{
    const ksp::IOInterfaceHandleType dummyIoiHandleVolContainer{0x80012345, INT_MAX, true, 0};
    auto result = mKeyStorageProviderUnderTest->IsIOInterfaceValid(dummyIoiHandleVolContainer);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, result.Error());
}

TEST_F(DaemonKeyStorageProvider, SCT8_3_IOValidInvalidIoi)
{
    auto keySlotRes = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(keySlotRes.HasValue());
    auto ioiRes = mKeyStorageProviderUnderTest->OpenKeySlot(keySlotRes.Value());
    ASSERT_TRUE(ioiRes.HasValue());

    auto modifiedHandle = ioiRes.Value();
    modifiedHandle.RuntimeVersion -= 1;

    auto isValid = mKeyStorageProviderUnderTest->IsIOInterfaceValid(modifiedHandle);
    ASSERT_TRUE(isValid.HasValue());
    ASSERT_FALSE(isValid.Value());
}

TEST_F(DaemonKeyStorageProvider, SCT9_1_SetIOInterfaceDataSuccess)
{
    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());
    ksp::IOInterfaceHandleType result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};
    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 10;

    const ara::core::Vector<std::uint8_t> dummyData{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    ara::core::Span<const std::uint8_t> dummyCryptoMaterialData{dummyData};
    ksp::IKeyStorageProvider::CryptoObject cryptoobject{dummyContentProps, dummyData};
    cryptoobject.Props.ContainerProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;
    cryptoobject.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::RAW;
    cryptoobject.Props.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;

    ASSERT_TRUE(mKeyStorageProviderUnderTest->SetIOInterfaceData(result, cryptoobject).HasValue());
    ASSERT_TRUE(mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(result).HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT9_2_SetIOInterfaceDataFailureUnknownIoi)
{
    ksp::IOInterfaceHandleType dummyIoiHandleVolContainer{0x80012345, INT_MAX, true, 0};
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};

    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 10;

    const ara::core::Vector<std::uint8_t> dummyData{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    ara::core::Span<const std::uint8_t> dummyCryptoMaterialData{dummyData};
    auto result = mKeyStorageProviderUnderTest->SetIOInterfaceData(
        dummyIoiHandleVolContainer,
        ksp::IKeyStorageProvider::CryptoObject{dummyContentProps, dummyData});

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonKeyStorageProvider, SCT9_3_SetIOInterfaceDataFailureInvalidIoi)
{
    auto keySlotRes = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(keySlotRes.HasValue());
    auto ioiRes = mKeyStorageProviderUnderTest->OpenKeySlot(keySlotRes.Value(), true);
    ASSERT_TRUE(ioiRes.HasValue());

    auto modifiedHandle = ioiRes.Value();
    modifiedHandle.RuntimeVersion -= 1;

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};
    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 10;

    const ara::core::Vector<std::uint8_t> dummyData{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    ara::core::Span<const std::uint8_t> dummyCryptoMaterialData{dummyData};

    auto result = mKeyStorageProviderUnderTest->SetIOInterfaceData(
        modifiedHandle,
        ksp::IKeyStorageProvider::CryptoObject{dummyContentProps, dummyData});

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kModifiedResource);
}

TEST_F(DaemonKeyStorageProvider,
       SCT9_4_SetIOInterfaceDataSuccess_DynamicProvider_VolatileContainer_RTHardwareDeployment)
{
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    targetContainerType.TargetProvider = SAMPLE_PROVIDER_1;

    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());

    ksp::IOInterfaceHandleType result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};
    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 10;
    const ara::core::Vector<std::uint8_t> dummyData{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    ara::core::Span<const std::uint8_t> dummyCryptoMaterialData{dummyData};
    ksp::IKeyStorageProvider::CryptoObject cryptoobject{dummyContentProps, dummyData};
    cryptoobject.Props.ContainerProps.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    cryptoobject.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::RAW;
    cryptoobject.Props.ContainerProps.TargetProvider = SAMPLE_PROVIDER_1;

    ASSERT_TRUE(mKeyStorageProviderUnderTest->SetIOInterfaceData(result, cryptoobject).HasValue());
    ASSERT_TRUE(mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(result).HasValue());
}

TEST_F(DaemonKeyStorageProvider,
       SCT9_5_SetIOInterfaceDataSuccess_DynamicProvider_KeySlot_HardwareDeployment)
{
    auto keySlotId = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(keySlotId.HasValue());

    auto interfaceHandle =
        mKeyStorageProviderUnderTest->OpenKeySlot(keySlotId.Value(), false, true);
    ASSERT_TRUE(interfaceHandle.HasValue());

    auto result = interfaceHandle.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};

    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kSymmetricKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 16;

    const ara::core::Vector<std::uint8_t> buf{0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
                                              0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

    ksp::IKeyStorageProvider::CryptoObject cryptoobject{dummyContentProps, buf};
    cryptoobject.Props.ContainerProps.DeploymentType = ksp::KeyDeploymentType::HARDWARE;
    cryptoobject.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::RAW;
    cryptoobject.Props.ContainerProps.TargetProvider = SAMPLE_PROVIDER_1;

    ASSERT_TRUE(mKeyStorageProviderUnderTest->SetIOInterfaceData(result, cryptoobject).HasValue());
    ASSERT_TRUE(mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(result).HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT10_1_GetIOInterfaceContentPropsSuccess)
{
    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());
    ksp::IOInterfaceHandleType result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};

    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 10;

    const ara::core::Vector<std::uint8_t> dummyData{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    ara::core::Span<const std::uint8_t> dummyCryptoMaterialData{dummyData};
    ksp::IKeyStorageProvider::CryptoObject cryptoobject{dummyContentProps, dummyData};
    cryptoobject.Props.ContainerProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;
    cryptoobject.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::RAW;
    cryptoobject.Props.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;

    ASSERT_TRUE(mKeyStorageProviderUnderTest->SetIOInterfaceData(result, cryptoobject));
    ASSERT_TRUE(mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(result).HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT11_2_GetIOInterfaceContentPropsFailureUnknownIOI)
{
    const ksp::IOInterfaceHandleType dummyIoiHandleVolContainer{0x80012345, INT_MAX, true, 0};
    auto result =
        mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(dummyIoiHandleVolContainer);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonKeyStorageProvider, SCT11_3_GetIOInterfaceContentPropsFailureInValidIOI)
{
    auto keySlotRes = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(keySlotRes.HasValue());
    auto ioiRes = mKeyStorageProviderUnderTest->OpenKeySlot(keySlotRes.Value());
    ASSERT_TRUE(ioiRes.HasValue());

    auto modifiedHandle = ioiRes.Value();
    modifiedHandle.RuntimeVersion -= 1;

    auto result = mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(modifiedHandle);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kModifiedResource);
}

TEST_F(DaemonKeyStorageProvider, SCT11_4_GetIOInterfaceContentProps_DynamicProvider_KeySlot)
{
    auto keySlotId = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(keySlotId.HasValue());

    auto resourceHandle =
        mKeyStorageProviderUnderTest->OpenKeySlot(keySlotId.Value(), false, false);
    ASSERT_TRUE(resourceHandle.HasValue());

    auto contentProps =
        mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(resourceHandle.Value());

    ASSERT_TRUE(contentProps.HasValue());
}

TEST_F(DaemonKeyStorageProvider,
       SCT11_5_GetIOInterfaceContentProps_DynamicProvider_VolatileContainer)
{
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    targetContainerType.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;
    targetContainerType.TargetProvider = SAMPLE_PROVIDER_1;

    auto volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());

    auto resourceHandle = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(resourceHandle));

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x03, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};

    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};

    mKeyStorageProviderUnderTest->ImportToIOInterface(resourceHandle,
                                                      srcObject,
                                                      targetContainerType.TargetProvider,
                                                      CryptoObjectType::kSymmetricKey,
                                                      true);

    auto contentProps = mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(resourceHandle);

    ASSERT_TRUE(contentProps.HasValue());
    ASSERT_EQ(contentProps.Value().mObjectType, CryptoObjectType::kSymmetricKey);
    ASSERT_EQ(contentProps.Value().mObjectSize, 16U);
    ASSERT_EQ(contentProps.Value().ContainerProps.DeploymentType,
              ksp::KeyDeploymentType::RT_HARDWARE);
    ASSERT_EQ(contentProps.Value().ContainerProps.Format,
              ksp::CryptoMaterialEncodingFormat::CUSTOM);
    ASSERT_EQ(contentProps.Value().ContainerProps.TargetProvider, SAMPLE_PROVIDER_1);
}

TEST_F(DaemonKeyStorageProvider, SCT12_1_SaveCryptoOjectSuccess)
{
    const ksp::ResourceId dummyResId = 1;
    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());
    ksp::IOInterfaceHandleType result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));
    auto result2 = mKeyStorageProviderUnderTest->SaveCryptoObject(result, dummyResId);
    ASSERT_TRUE(result2.HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT12_2_SaveCryptoObjectFailureUnknownIOI)
{
    const ksp::ResourceId dummyResId = 1;
    ksp::IOInterfaceHandleType dummyIoiHandleVolContainer{0x80012345, INT_MAX, true, 0};
    auto result =
        mKeyStorageProviderUnderTest->SaveCryptoObject(dummyIoiHandleVolContainer, dummyResId);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonKeyStorageProvider, SCT12_3_SaveCryptoObjectFailureInvalidIOI)
{
    auto keySlotRes = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(keySlotRes.HasValue());
    auto ioiRes = mKeyStorageProviderUnderTest->OpenKeySlot(keySlotRes.Value(), false, true);
    ASSERT_TRUE(ioiRes.HasValue());

    auto modifiedHandle = ioiRes.Value();
    modifiedHandle.RuntimeVersion -= 1;

    const ksp::ResourceId dummyResId = 1;
    auto result = mKeyStorageProviderUnderTest->SaveCryptoObject(modifiedHandle, dummyResId);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kModifiedResource);
}

TEST_F(DaemonKeyStorageProvider, SCT12_4_SaveCryptoObject_DynamicProvider_RTHardwareDeployment)
{
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    targetContainerType.TargetProvider = SAMPLE_PROVIDER_1;
    targetContainerType.Format = ksp::CryptoMaterialEncodingFormat::RAW;

    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());

    ksp::IOInterfaceHandleType destination = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(destination));

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};
    auto alg = ara::crypto::cryp::AlgIdFromName("AES-128");

    dummyContentProps.mAlgId = alg;
    dummyContentProps.mContentAllowedUsage = 3;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kSymmetricKey;
    dummyContentProps.mObjectUid = {{473624536350710007U, 139360590778589369U}, 0};
    dummyContentProps.mObjectSize = 16;
    dummyContentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    dummyContentProps.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::RAW;
    dummyContentProps.ContainerProps.TargetProvider = SAMPLE_PROVIDER_1;

    std::array<uint8_t, 16> buf{0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
                                0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

    ara::core::Result<ksp::ResourceId> source =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size());
    ASSERT_TRUE(source.HasValue());  

    auto result = mKeyStorageProviderUnderTest->SaveCryptoObject(destination, source.Value());
    ASSERT_TRUE(result.HasValue());

    auto res = mKeyStorageProviderUnderTest->ExportFromIOInterface(
        destination,
        ksp::CryptoMaterialEncodingFormat::DER,
        Serializable::kFormatDerEncoded);
    ASSERT_TRUE(res.HasValue());

    std::string expected =

        "303e81010182080692a701a617d8f7830801ef1bb80d0be0b9840100850110860101870101880103890100"
        "8a01008b102b7e151628aed2a6abf7158809cf4f3c";
    ASSERT_EQ(api::utils::bytes::toHex(*res), expected);
}

TEST_F(DaemonKeyStorageProvider, SCT12_5_SaveCryptoObject_DynamicProvider_HardwareDeployment)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};

    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 3;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kSymmetricKey;
    dummyContentProps.mObjectUid = {{473624536350710007U, 139360590778589369U}, 0};
    dummyContentProps.mObjectSize = 16;
    dummyContentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::HARDWARE;
    dummyContentProps.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::RAW;
    dummyContentProps.ContainerProps.TargetProvider = SAMPLE_PROVIDER_1;

    std::array<uint8_t, 16> buf{0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
                                0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

    auto res =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size());
    ASSERT_TRUE(res.HasValue());

    auto resId = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(resId.HasValue());

    auto resourceHandle = mKeyStorageProviderUnderTest->OpenKeySlot(resId.Value(), false, true);
    ASSERT_TRUE(resourceHandle.HasValue());

    ksp::IOInterfaceHandleType result = resourceHandle.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));

    auto saveResult = mKeyStorageProviderUnderTest->SaveCryptoObject(result, res.Value());
    ASSERT_TRUE(saveResult.HasValue());

    auto exported = mKeyStorageProviderUnderTest->ExportFromIOInterface(
        result,
        ksp::CryptoMaterialEncodingFormat::DER,
        Serializable::kFormatDerEncoded);
    ASSERT_TRUE(exported.HasValue());

    std::string expected =

        "303e81010182080692a701a617d8f7830801ef1bb80d0be0b9840100850110860101870101880103"
        "8901008a01008b102b7e151628aed2a6abf7158809cf4f3c";
    ASSERT_EQ(api::utils::bytes::toHex(*exported), expected);
}

TEST_F(DaemonKeyStorageProvider, SCT13_1_AllocVolatileContainerSuccess)
{
    auto volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT13_2_AllocVolatileContainerFailure)
{
    auto volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 4096);
    ASSERT_FALSE(volContainer.HasValue());
    ASSERT_TRUE(volContainer.Error() == CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonKeyStorageProvider,
       SCT13_3_AllocVolatileContainer_DynamicProvider_RTHardwareDeployment)
{
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    targetContainerType.TargetProvider = SAMPLE_PROVIDER_1;

    auto volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT14_1_LoadFromIOInterfaceSuccess)
{
    const ksp::ResourceId dummyResId = 1;
    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());
    ksp::IOInterfaceHandleType result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));
    mKeyStorageProviderUnderTest->SaveCryptoObject(result, dummyResId);
    /* Import key material into volatile container */
    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};
    ASSERT_TRUE(mKeyStorageProviderUnderTest
                    ->ImportToIOInterface(result, srcObject, targetContainerType.TargetProvider)
                    .HasValue());

    auto result2 =
        mKeyStorageProviderUnderTest->LoadFromIOInterface(result, CryptoObjectType::kSymmetricKey);
    ASSERT_TRUE(result2.HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT14_2_LoadFromIOInterfaceFailureUnknownIOI)
{
    const ksp::IOInterfaceHandleType dummyIoiHandleKeySlot{4, 1, false, 0};
    auto result = mKeyStorageProviderUnderTest->LoadFromIOInterface(dummyIoiHandleKeySlot,
                                                                    CryptoObjectType::kUndefined);
    ASSERT_TRUE(result.Error() == CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonKeyStorageProvider, SCT14_3_LoadFromIOInterfaceFailureUnknownIOI)
{
    auto keySlotRes = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(keySlotRes.HasValue());

    auto ioiRes = mKeyStorageProviderUnderTest->OpenKeySlot(keySlotRes.Value());
    ASSERT_TRUE(ioiRes.HasValue());

    auto modifiedHandle = ioiRes.Value();
    modifiedHandle.RuntimeVersion -= 1;
    auto result = mKeyStorageProviderUnderTest->LoadFromIOInterface(modifiedHandle,
                                                                    CryptoObjectType::kUndefined);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kModifiedResource);
}

TEST_F(DaemonKeyStorageProvider, SCT14_4_LoadFromIOInterface_DynamicProvider_KeySlot_HWDeployment)
{
    auto keySlotHandle = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(keySlotHandle.HasValue());

    svc::crypto::ksp::IOInterfaceHandleType KeySlotIO{keySlotHandle.Value().Id,
                                                           keySlotHandle.Value().RuntimeVersion,
                                                           false,
                                                           0};

    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(KeySlotIO));

    auto res = mKeyStorageProviderUnderTest->LoadFromIOInterface(KeySlotIO,
                                                                 CryptoObjectType::kSymmetricKey);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT14_5_LoadFromIOInterface_VolatileContainer_RTHardwareDeployment)
{
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    targetContainerType.TargetProvider = SAMPLE_PROVIDER_1;
    targetContainerType.Format = ksp::CryptoMaterialEncodingFormat::RAW;

    auto volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());

    auto resourceIO = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(resourceIO));

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};

    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};
    auto res = mKeyStorageProviderUnderTest->ImportToIOInterface(resourceIO,
                                                                 srcObject,
                                                                 targetContainerType.TargetProvider,
                                                                 CryptoObjectType::kSymmetricKey,
                                                                 true);
    ASSERT_TRUE(res.HasValue());

    auto result =
        mKeyStorageProviderUnderTest->LoadFromIOInterface(resourceIO,
                                                          CryptoObjectType::kSymmetricKey);

    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(result.Value(), resourceIO.InstanceHandle);
}

TEST_F(DaemonKeyStorageProvider, SCT15_1_ImportToIOInterfaceSuccess)
{
    const ksp::ResourceId dummyResId = 1;
    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());
    ksp::IOInterfaceHandleType result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));
    mKeyStorageProviderUnderTest->SaveCryptoObject(result, dummyResId);
    /* Import key material into volatile container */
    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};
    ASSERT_TRUE(mKeyStorageProviderUnderTest
                    ->ImportToIOInterface(result, srcObject, targetContainerType.TargetProvider)
                    .HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT15_2_ImportToIOInterfaceFailureUnknownIOI)
{
    ksp::IOInterfaceHandleType dummyIoiHandleVolContainer{0x80012345, INT_MAX, true, 0};
    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};
    auto result =
        mKeyStorageProviderUnderTest->ImportToIOInterface(dummyIoiHandleVolContainer,
                                                          srcObject,
                                                          targetContainerType.TargetProvider);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonKeyStorageProvider, SCT15_3_ImportToIOInterfaceFailureInvalidIOI)
{
    auto keySlotRes = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(keySlotRes.HasValue());
    auto ioiRes = mKeyStorageProviderUnderTest->OpenKeySlot(keySlotRes.Value(), false, true);
    ASSERT_TRUE(ioiRes.HasValue());

    auto modifiedHandle = ioiRes.Value();
    modifiedHandle.RuntimeVersion -= 1;

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};
    auto result =
        mKeyStorageProviderUnderTest->ImportToIOInterface(modifiedHandle,
                                                          srcObject,
                                                          targetContainerType.TargetProvider);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kModifiedResource);
}

TEST_F(DaemonKeyStorageProvider,
       SCT15_4_ImportToIOInterface_DynamicProvider_VolatileContainer_CustomFormat)
{
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    targetContainerType.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;
    targetContainerType.TargetProvider = SAMPLE_PROVIDER_1;

    auto volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());

    auto resId = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(resId));

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x03, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};

    auto importResult =
        mKeyStorageProviderUnderTest->ImportToIOInterface(resId,
                                                          srcObject,
                                                          targetContainerType.TargetProvider,
                                                          CryptoObjectType::kSymmetricKey,
                                                          true);
    ASSERT_TRUE(importResult.HasValue());
}

TEST_F(DaemonKeyStorageProvider,
       SCT15_5_ImportToIOInterface_DynamicProvider_VolatileContainer_PlainTextFormat)
{
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    targetContainerType.TargetProvider = SAMPLE_PROVIDER_1;

    auto volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());

    auto resId = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(resId));

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};

    auto importResult =
        mKeyStorageProviderUnderTest->ImportToIOInterface(resId,
                                                          srcObject,
                                                          targetContainerType.TargetProvider,
                                                          CryptoObjectType::kSymmetricKey,
                                                          true);

    ASSERT_TRUE(importResult.HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT15_6_ImportToIOInterface_DynamicProvider_KeySlot)
{
    auto keySlotHandle = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(keySlotHandle.HasValue());

    auto keySlotIO = mKeyStorageProviderUnderTest->OpenKeySlot(keySlotHandle.Value(), false, true);
    ASSERT_TRUE(keySlotIO.HasValue());

    auto resId = keySlotIO.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(resId));

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x03, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};

    auto importResult =
        mKeyStorageProviderUnderTest->ImportToIOInterface(resId,
                                                          srcObject,
                                                          SAMPLE_PROVIDER_1,
                                                          CryptoObjectType::kSymmetricKey,
                                                          true);

    ASSERT_TRUE(importResult.HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT_16_1_InsertCryptoObjectSuccess)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};

    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 8;
    std::array<uint8_t, 8> buf{0};
    ASSERT_TRUE(
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size())
            .HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT_16_2_InsertCryptoObjectFailure)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};

    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 128;
    std::array<uint8_t, 4092> buf{0};
    auto result =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size());
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.Error() == CryptoErrc::kInsufficientCapacity);
}

TEST_F(DaemonKeyStorageProvider, SCT_16_3_InsertCryptoObject_DynamicProvider_RTHardwareDeployment)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};

    dummyContentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    dummyContentProps.ContainerProps.TargetProvider = SAMPLE_PROVIDER_1;
    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 8;
    std::array<uint8_t, 8> buf{0};
    ASSERT_TRUE(
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size())
            .HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT17_1_ExportCryptoObjectSuccess)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};
    auto alg = ara::crypto::cryp::AlgIdFromName("AES-128");

    dummyContentProps.mAlgId = alg;
    dummyContentProps.mContentAllowedUsage = 3;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kSymmetricKey;
    dummyContentProps.mObjectUid = {{473624536350710007U, 139360590778589369U}, 0};
    dummyContentProps.mObjectSize = 16;
    dummyContentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;
    dummyContentProps.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::RAW;

    std::array<uint8_t, 16> buf{0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
                                0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

    auto resource =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size());
    ASSERT_TRUE(resource.HasValue());
    auto result = mKeyStorageProviderUnderTest->ExportCryptoObject(
        resource.Value(),
        ksp::CryptoMaterialEncodingFormat::DER,
        Serializable::kFormatDerEncoded);
    ASSERT_TRUE(result.HasValue());

    std::string expected =
        "303e81010182080692a701a617d8f7830801ef1bb80d0be0b9840100850110860101870101880103890100"
        "8a01008b102b7e151628aed2a6abf7158809cf4f3c";
    ASSERT_EQ(api::utils::bytes::toHex(*result), expected);
}

TEST_F(DaemonKeyStorageProvider, SCT17_2_ExportCryptoObjectFailure)
{
    const ksp::ResourceId dummyResId = 1;
    auto result = mKeyStorageProviderUnderTest->ExportCryptoObject(
        dummyResId,
        ksp::CryptoMaterialEncodingFormat::DER,
        Serializable::kFormatPemEncoded);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.Error() == CryptoErrc::kUnsupportedFormat);
}

TEST_F(DaemonKeyStorageProvider, SCT17_3_ExportCryptoObject_RTHardwareDeployment_PlaintextFormat)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};
    auto alg = ara::crypto::cryp::AlgIdFromName("AES-128");

    dummyContentProps.mAlgId = alg;
    dummyContentProps.mContentAllowedUsage = 3;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kSymmetricKey;
    dummyContentProps.mObjectUid = {{473624536350710007U, 139360590778589369U}, 0};
    dummyContentProps.mObjectSize = 16;
    dummyContentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    dummyContentProps.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;
    dummyContentProps.ContainerProps.TargetProvider = SAMPLE_PROVIDER_1;

    std::array<uint8_t, 16> buf{0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
                                0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

    auto resource =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size());
    ASSERT_TRUE(resource.HasValue());

    auto result = mKeyStorageProviderUnderTest->ExportCryptoObject(
        resource.Value(),
        ksp::CryptoMaterialEncodingFormat::DER,
        Serializable::kFormatDerEncoded);
    ASSERT_TRUE(result.HasValue());

    std::string expected =
        "303e81010182080692a701a617d8f7830801ef1bb80d0be0b9840100850110860101870101880103890101"
        "8a01008b102b7e151628aed2a6abf7158809cf4f3c";
    ASSERT_EQ(api::utils::bytes::toHex(*result), expected);
}

TEST_F(DaemonKeyStorageProvider, SCT17_4_ExportCryptoObject_RTHardwareDeployment_CustomFormat)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};
    auto alg = ara::crypto::cryp::AlgIdFromName("AES-128");

    dummyContentProps.mAlgId = alg;
    dummyContentProps.mContentAllowedUsage = 3;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kSymmetricKey;
    dummyContentProps.mObjectUid = {{473624536350710007U, 139360590778589369U}, 0};
    dummyContentProps.mObjectSize = 16;
    dummyContentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    dummyContentProps.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::RAW;
    dummyContentProps.ContainerProps.TargetProvider = SAMPLE_PROVIDER_1;

    std::array<uint8_t, 16> buf{0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
                                0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

    auto resource =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size());
    ASSERT_TRUE(resource.HasValue());

    auto result = mKeyStorageProviderUnderTest->ExportCryptoObject(
        resource.Value(),
        ksp::CryptoMaterialEncodingFormat::CUSTOM,
        Serializable::kFormatDerEncoded);
    ASSERT_TRUE(result.HasValue());

    std::string expected =
        "303e81010182080692a701a617d8f7830801ef1bb80d0be0b9840100850110860101870101880103890103"
        "8a01008b102b7e151628aed2a6abf7158809cf4f3c";
    ASSERT_EQ(api::utils::bytes::toHex(*result), expected);
}

TEST_F(DaemonKeyStorageProvider, SCT18_1_GetKeySlotContentProps_HardwareDeployment)
{
    auto keySlot = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(keySlot.HasValue());

    auto result = mKeyStorageProviderUnderTest->GetKeySlotContentProps(keySlot.Value());
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(result.Value().mObjectType, CryptoObjectType::kSymmetricKey);
    ASSERT_EQ(result.Value().mObjectSize, 16U);
    ASSERT_EQ(result.Value().ContainerProps.DeploymentType, ksp::KeyDeploymentType::HARDWARE);
    ASSERT_EQ(result.Value().ContainerProps.Format, ksp::CryptoMaterialEncodingFormat::CUSTOM);
    ASSERT_EQ(result.Value().ContainerProps.TargetProvider, SAMPLE_PROVIDER_1);
}

TEST_F(DaemonKeyStorageProvider, SCT19_1_SaveCopyToKeySlot_DynamicProvider_CustomFormat)
{
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::HARDWARE;
    targetContainerType.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;
    targetContainerType.TargetProvider = SAMPLE_PROVIDER_1;

    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);

    ASSERT_TRUE(volContainer.HasValue());
    ksp::IOInterfaceHandleType resource = volContainer.Value();

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x03, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};

    auto result =
        mKeyStorageProviderUnderTest->ImportToIOInterface(resource,
                                                          srcObject,
                                                          targetContainerType.TargetProvider,
                                                          CryptoObjectType::kUndefined,
                                                          true);
    ASSERT_TRUE(result.HasValue());

    auto keySlot = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(keySlot.HasValue());

    ksp::KeySlotHandleType slotId = keySlot.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->SaveCopyToKeySlot(slotId, resource).HasValue());

    ksp::IOInterfaceHandleType resId = {slotId.Id, slotId.RuntimeVersion, 0, 0};
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(resId));

    auto exported = mKeyStorageProviderUnderTest->ExportFromIOInterface(
        resId,
        ksp::CryptoMaterialEncodingFormat::CUSTOM,
        Serializable::kFormatDerEncoded);
    ASSERT_TRUE(exported.HasValue());

    /* verify the result */
    std::string expected =
        "303381010182014783021bc784030115c785011086010187010188010c8901038a0100"
        "8b105468617473206d79204b756e67204675";
    ASSERT_EQ(api::utils::bytes::toHex(*exported), expected);
}

TEST_F(DaemonKeyStorageProvider, SCT19_2_SaveCopyToKeySlot_DynamicProvider_PlainTextFormat)
{
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::HARDWARE;
    targetContainerType.Format = ksp::CryptoMaterialEncodingFormat::RAW;
    targetContainerType.TargetProvider = SAMPLE_PROVIDER_1;

    auto keySlot = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(keySlot.HasValue());
    ksp::KeySlotHandleType slotId = keySlot.Value();

    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);

    ASSERT_EQ(mKeyStorageProviderUnderTest->GetAssociatedProviderHandle(slotId), SAMPLE_PROVIDER_1);

    ASSERT_TRUE(volContainer.HasValue());
    ksp::IOInterfaceHandleType resource = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(resource));

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};

    auto result =
        mKeyStorageProviderUnderTest->ImportToIOInterface(resource,
                                                          srcObject,
                                                          targetContainerType.TargetProvider,
                                                          CryptoObjectType::kUndefined,
                                                          true);
    ASSERT_TRUE(result.HasValue());

    ASSERT_TRUE(mKeyStorageProviderUnderTest->SaveCopyToKeySlot(slotId, resource).HasValue());

    ksp::IOInterfaceHandleType resId = {slotId.Id, slotId.RuntimeVersion, 0, 0};
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(resId));

    auto exported = mKeyStorageProviderUnderTest->ExportFromIOInterface(
        resId,
        ksp::CryptoMaterialEncodingFormat::RAW,
        Serializable::kFormatDerEncoded);
    ASSERT_TRUE(exported.HasValue());

    /* verify the result */
    std::string expected =
        "303381010182014783021bc784030115c785011086010187010188010c8901008a0100"
        "8b105468617473206d79204b756e67204675";
    ASSERT_EQ(api::utils::bytes::toHex(*exported), expected);
}

TEST_F(DaemonKeyStorageProvider, SCT19_3_SaveCopyToKeySlotFailure_RT_HardwareDeployment)
{
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    targetContainerType.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;
    targetContainerType.TargetProvider = SAMPLE_PROVIDER_1;

    ara::core::Result<ksp::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(targetContainerType, 0);
    ASSERT_TRUE(volContainer.HasValue());

    ksp::IOInterfaceHandleType resource = volContainer.Value();

    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x03, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};

    auto result =
        mKeyStorageProviderUnderTest->ImportToIOInterface(resource,
                                                          srcObject,
                                                          targetContainerType.TargetProvider,
                                                          CryptoObjectType::kUndefined,
                                                          true);
    ASSERT_TRUE(result.HasValue());

    auto keySlot = mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceSpecific, 0);
    ASSERT_TRUE(keySlot.HasValue());

    ksp::KeySlotHandleType slotId = keySlot.Value();
    ASSERT_FALSE(mKeyStorageProviderUnderTest->SaveCopyToKeySlot(slotId, resource).HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT20_1_ClearKeySlot_DynamicProvider)
{
    ara::core::Result<ksp::KeySlotHandleType> keySlot =
        mKeyStorageProviderUnderTest->LoadKeySlot(HwInstanceClearKeySlot, 0);
    ASSERT_TRUE(keySlot.HasValue());
    ksp::KeySlotHandleType resId = keySlot.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->ClearKeySlot(resId).HasValue());
    ASSERT_FALSE(mKeyStorageProviderUnderTest->OpenKeySlot(resId, false, true).HasValue());
}

TEST_F(DaemonKeyStorageProvider, SCT23_1_LoadAllKeySlots_DynamicProvider)
{
    auto result = mKeyStorageProviderUnderTest->LoadAllKeySlots(SAMPLE_PROVIDER_1);
    ASSERT_TRUE(result.HasValue());
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
