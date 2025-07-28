#include "AlgIdMapping.hpp"
#include "CryptoProvider.hpp"
#include "handlers/CryptoProvider.hpp"
#include "handlers/keys/KeyStorageProvider.hpp"
#include "ksp/KeySlotManager.hpp"
#include "ksp/KeyStorageProvider.hpp"
#include "ksp/MemoryManagerHeap.hpp"
#include "ksp/RamKeyContainer.hpp"
#include "providers/wolfcrypt_provider/CryptoProviderImpl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "config/ConfigFactory.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
namespace keystore = svc::crypto::keystore;
namespace ipc = ara::crypto::ipc;
namespace handlers = svc::crypto::handlers;

class SCTDaemonKeyStorageProvider : public ::testing::Test
{
protected:
    // test data as specified in the test spec .rst file

    // C1
    ara::core::InstanceSpecifier validInstanceSpecifier{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_symkey"};

    // instance of the class under test

    // interface base type is used, so that same test suite can be reused for all concrete
    // types possibly by using tped tests / parameterized tests
    std::unique_ptr<keystore::IKeyStorageProvider> mKeyStorageProviderUnderTest;

    // everything required for KeyStorageProvider

    std::shared_ptr<keystore::IMemoryManager> pMemoryManager;
    std::shared_ptr<keystore::IRamKeyContainer> pramKeyContainer;
    std::shared_ptr<keystore::IKeySlotManager> pkeySlotManager;
    void SetUp() override
    {
        pMemoryManager = std::make_shared<keystore::MemoryManagerHeap>();
        pramKeyContainer = std::make_shared<keystore::RamKeyContainer>(pMemoryManager);
        pkeySlotManager =
            std::make_shared<keystore::KeySlotManager>(pMemoryManager, pramKeyContainer);

        mKeyStorageProviderUnderTest =
            std::make_unique<keystore::KeyStorageProvider>(pMemoryManager,
                                                           pramKeyContainer,
                                                           pkeySlotManager,
                                                           svc::crypto::config::GetInstance());
    }
    static void SetUpTestSuite()
    {
        const char* flatcfgPath = "/opt/vrte/_bin/share/test/bin/DaemonKeys";
        setenv("ECUCFG_ENV_VAR_ROOTFOLDER", flatcfgPath, 1); // to override unwanted env variables
        svc::crypto::config::GetInstance().parse();
    }
};

TEST_F(SCTDaemonKeyStorageProvider, SCT1_1_Export_SuccessForValidIO)
{
    ara::core::Result<keystore::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(
            ipc::crypto_providers::WOLFCRYPT_PROVIDER,
            0);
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
                                                          ara::crypto::CryptoObjectType::kUndefined,
                                                          true);
    ASSERT_TRUE(result2.HasValue());
    auto exported =
        mKeyStorageProviderUnderTest->ExportFromIOInterface(result,
                                                            Serializable::kFormatDerEncoded);
    ASSERT_TRUE(exported.HasValue());

    /* verify the result */
    std::string expected =
        "303381010082014783021bc784030115c785011086010187010188010c8901008a01008b105468617473206d79"
        "204b756e67204675";
    ASSERT_EQ(api::utils::bytes::toHex(*exported), expected);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT1_2_Export_FailureForUnknownIO)
{
    keystore::IOInterfaceHandleType dummyIoiHandleVolContainer{0x80012345, INT_MAX, true, 0};
    auto exported =
        mKeyStorageProviderUnderTest->ExportFromIOInterface(dummyIoiHandleVolContainer,
                                                            Serializable::kFormatDerEncoded);
    ASSERT_FALSE(exported.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, exported.Error());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT1_3_Export_FailureForInvalidIO)
{
    auto keySlotRes = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(keySlotRes.HasValue());

    auto ioiRes = mKeyStorageProviderUnderTest->OpenKeySlot(keySlotRes.Value());
    ASSERT_TRUE(ioiRes.HasValue());

    auto modifiedHandle = ioiRes.Value();
    modifiedHandle.RuntimeVersion -= 1;

    auto exported =
        mKeyStorageProviderUnderTest->ExportFromIOInterface(modifiedHandle,
                                                            Serializable::kFormatDerEncoded);
    ASSERT_FALSE(exported.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, exported.Error());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT2_1_FindPublicKeyUnreservedResource)
{
    const keystore::ResourceId dummyResId = 1;
    auto key = mKeyStorageProviderUnderTest->FindPublicKey(dummyResId);
    ASSERT_EQ(CryptoErrc::kUnreservedResource, key.Error());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT2_2_FindPublicKeySuccess)
{
    keystore::CryptoMaterialContentProps dummyContentProps = {};

    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 128;
    std::array<uint8_t, 8> buf{0};
    ara::core::Result<keystore::ResourceId> temp1 =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size());
    keystore::CryptoMaterialContentProps dummyContentProps2 = {};

    dummyContentProps2.mAlgId = 1;
    dummyContentProps2.mContentAllowedUsage = 1;
    dummyContentProps2.mIsExportable = true;
    dummyContentProps2.mIsSession = false;
    dummyContentProps2.mObjectType = CryptoObjectType::kPublicKey;
    dummyContentProps2.mObjectUid = {{1, 2}, 3};
    dummyContentProps2.mObjectSize = 128;
    ara::core::Result<keystore::ResourceId> temp2 =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps2,
                                                         buf.data(),
                                                         buf.size());
    ASSERT_TRUE(mKeyStorageProviderUnderTest->FindPublicKey(temp1.Value()).HasValue());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT3_1_getCryptoObjectSuccessForInsertedData)
{
    keystore::CryptoMaterialContentProps contentProps = {};
    std::array<uint8_t, 8> buf{0};
    ara::core::Result<keystore::ResourceId> temp =
        mKeyStorageProviderUnderTest->InsertCryptoObject(contentProps, buf.data(), buf.size());
    ASSERT_TRUE(mKeyStorageProviderUnderTest->GetCryptoObjectContentProps(temp.Value()).HasValue());
    ASSERT_TRUE(mKeyStorageProviderUnderTest->GetCryptoObjectData(temp.Value()).HasValue());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT3_2_getCryptoObjecFailureforDummyData)
{
    const keystore::ResourceId dummyResId2 = 2;
    auto result = mKeyStorageProviderUnderTest->GetCryptoObjectData(dummyResId2);
    ASSERT_TRUE(result.Error() == CryptoErrc::kUnreservedResource);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT4_1_ReleaseAllObject)
{
    auto FileSlot = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(FileSlot.HasValue());
    mKeyStorageProviderUnderTest->ReleaseKeySlotObject(FileSlot.Value());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT5_1_GetCryptoObjectContentPropsSuccess)
{
    keystore::CryptoMaterialContentProps contentProps = {};
    std::array<uint8_t, 8> buf{0};
    ara::core::Result<keystore::ResourceId> temp =
        mKeyStorageProviderUnderTest->InsertCryptoObject(contentProps, buf.data(), buf.size())
            .HasValue();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->GetCryptoObjectContentProps(temp.Value()));
}

TEST_F(SCTDaemonKeyStorageProvider, SCT5_2_GetCryptoObjectContentPropsFailure)
{
    keystore::ResourceId temp = 400000;
    auto result = mKeyStorageProviderUnderTest->GetCryptoObjectContentProps(temp);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.Error() == CryptoErrc::kUnreservedResource);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT6_1_GetAssociatedProviderHandle_Success)
{
    auto FileSlot = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(FileSlot.HasValue());
    auto result = mKeyStorageProviderUnderTest->GetAssociatedProviderHandle(FileSlot.Value());
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(result.Value(), ipc::crypto_providers::WOLFCRYPT_PROVIDER);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT6_2_GetAssociatedProviderHandle_Failure)
{
    keystore::KeySlotHandleType fakeCorrectID{};
    fakeCorrectID.Id = 99;

    fakeCorrectID.RuntimeVersion = INT_MAX;
    auto result = mKeyStorageProviderUnderTest->GetAssociatedProviderHandle(fakeCorrectID);
    ASSERT_TRUE(result.Error() == CryptoErrc::kUnreservedResource);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT7_1_closeIOSuccess)
{
    ara::core::Result<keystore::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(
            ipc::crypto_providers::WOLFCRYPT_PROVIDER,
            0);
    ASSERT_TRUE(volContainer.HasValue());
    keystore::IOInterfaceHandleType result = volContainer.Value();
    mKeyStorageProviderUnderTest->CloseIOInterface(result);
    ASSERT_FALSE(mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(result).HasValue());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT8_1_IsIOValidSuccess)
{
    ara::core::Result<keystore::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(
            ipc::crypto_providers::WOLFCRYPT_PROVIDER,
            0);
    ASSERT_TRUE(volContainer.HasValue());
    keystore::IOInterfaceHandleType result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));
}

TEST_F(SCTDaemonKeyStorageProvider, SCT8_2_IOValidUnknownIoi)
{
    const keystore::IOInterfaceHandleType dummyIoiHandleVolContainer{0x80012345, INT_MAX, true, 0};
    auto result = mKeyStorageProviderUnderTest->IsIOInterfaceValid(dummyIoiHandleVolContainer);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, result.Error());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT8_3_IOValidInvalidIoi)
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

TEST_F(SCTDaemonKeyStorageProvider, SCT9_1_SetIOInterfaceDataSuccess)
{
    ara::core::Result<keystore::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(
            ipc::crypto_providers::WOLFCRYPT_PROVIDER,
            0);
    ASSERT_TRUE(volContainer.HasValue());
    keystore::IOInterfaceHandleType result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));
    keystore::CryptoMaterialContentProps dummyContentProps = {};

    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 128;

    const ara::core::Vector<std::uint8_t> dummyData{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    ara::core::Span<const std::uint8_t> dummyCryptoMaterialData{dummyData};
    ASSERT_TRUE(mKeyStorageProviderUnderTest
                    ->SetIOInterfaceData(result, dummyContentProps, dummyCryptoMaterialData)
                    .HasValue());
    ASSERT_TRUE(mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(result).HasValue());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT9_2_SetIOInterfaceDataFailureUnknownIoi)
{
    keystore::IOInterfaceHandleType dummyIoiHandleVolContainer{0x80012345, INT_MAX, true, 0};
    keystore::CryptoMaterialContentProps dummyContentProps = {};

    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 128;

    const ara::core::Vector<std::uint8_t> dummyData{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    ara::core::Span<const std::uint8_t> dummyCryptoMaterialData{dummyData};
    auto result = mKeyStorageProviderUnderTest->SetIOInterfaceData(dummyIoiHandleVolContainer,
                                                                   dummyContentProps,
                                                                   dummyCryptoMaterialData);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kUnreservedResource);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT9_3_SetIOInterfaceDataFailureInvalidIoi)
{
    auto keySlotRes = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(keySlotRes.HasValue());
    auto ioiRes = mKeyStorageProviderUnderTest->OpenKeySlot(keySlotRes.Value(), true);
    ASSERT_TRUE(ioiRes.HasValue());

    auto modifiedHandle = ioiRes.Value();
    modifiedHandle.RuntimeVersion -= 1;

    keystore::CryptoMaterialContentProps dummyContentProps = {};
    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 128;

    const ara::core::Vector<std::uint8_t> dummyData{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    ara::core::Span<const std::uint8_t> dummyCryptoMaterialData{dummyData};

    auto result = mKeyStorageProviderUnderTest->SetIOInterfaceData(modifiedHandle,
                                                                   dummyContentProps,
                                                                   dummyCryptoMaterialData);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kModifiedResource);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT10_1_GetIOInterfaceContentPropsSuccess)
{
    ara::core::Result<keystore::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(
            ipc::crypto_providers::WOLFCRYPT_PROVIDER,
            0);
    ASSERT_TRUE(volContainer.HasValue());
    keystore::IOInterfaceHandleType result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));
    keystore::CryptoMaterialContentProps dummyContentProps = {};

    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 128;

    const ara::core::Vector<std::uint8_t> dummyData{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    ara::core::Span<const std::uint8_t> dummyCryptoMaterialData{dummyData};
    ASSERT_TRUE(mKeyStorageProviderUnderTest->SetIOInterfaceData(result,
                                                                 dummyContentProps,
                                                                 dummyCryptoMaterialData));
    ASSERT_TRUE(mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(result).HasValue());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT11_2_GetIOInterfaceContentPropsFailureUnknownIOI)
{
    const keystore::IOInterfaceHandleType dummyIoiHandleVolContainer{0x80012345, INT_MAX, true, 0};
    auto result =
        mKeyStorageProviderUnderTest->GetIOInterfaceContentProps(dummyIoiHandleVolContainer);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kUnreservedResource);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT11_3_GetIOInterfaceContentPropsFailureInValidIOI)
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

TEST_F(SCTDaemonKeyStorageProvider, SCT12_1_SaveCryptoOjectSuccess)
{
    const keystore::ResourceId dummyResId = 1;
    ara::core::Result<keystore::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(
            ipc::crypto_providers::WOLFCRYPT_PROVIDER,
            0);
    ASSERT_TRUE(volContainer.HasValue());
    keystore::IOInterfaceHandleType result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));
    auto result2 = mKeyStorageProviderUnderTest->SaveCryptoObject(result, dummyResId);
    ASSERT_TRUE(result2.HasValue());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT12_2_SaveCryptoObjectFailureUnknownIOI)
{
    const keystore::ResourceId dummyResId = 1;
    keystore::IOInterfaceHandleType dummyIoiHandleVolContainer{0x80012345, INT_MAX, true, 0};
    auto result =
        mKeyStorageProviderUnderTest->SaveCryptoObject(dummyIoiHandleVolContainer, dummyResId);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kUnreservedResource);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT12_3_SaveCryptoObjectFailureInvalidIOI)
{
    auto keySlotRes = mKeyStorageProviderUnderTest->LoadKeySlot(validInstanceSpecifier, 0);
    ASSERT_TRUE(keySlotRes.HasValue());
    auto ioiRes = mKeyStorageProviderUnderTest->OpenKeySlot(keySlotRes.Value(), false, true);
    ASSERT_TRUE(ioiRes.HasValue());

    auto modifiedHandle = ioiRes.Value();
    modifiedHandle.RuntimeVersion -= 1;

    const keystore::ResourceId dummyResId = 1;
    auto result = mKeyStorageProviderUnderTest->SaveCryptoObject(modifiedHandle, dummyResId);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kModifiedResource);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT13_1_AllocVolatileContainerSuccess)
{
    auto volContainer = mKeyStorageProviderUnderTest->AllocVolatileContainer(
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        0);
    ASSERT_TRUE(volContainer.HasValue());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT13_2_AllocVolatileContainerFailure)
{
    auto volContainer = mKeyStorageProviderUnderTest->AllocVolatileContainer(
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        4096);
    ASSERT_TRUE(volContainer.Error() == CryptoErrc::kInsufficientCapacity);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT14_1_LoadFromIOInterfaceSuccess)
{
    const keystore::ResourceId dummyResId = 1;
    ara::core::Result<keystore::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(
            ipc::crypto_providers::WOLFCRYPT_PROVIDER,
            0);
    ASSERT_TRUE(volContainer.HasValue());
    keystore::IOInterfaceHandleType result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));
    mKeyStorageProviderUnderTest->SaveCryptoObject(result, dummyResId);
    /* Import key material into volatile container */
    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};
    ASSERT_TRUE(mKeyStorageProviderUnderTest->ImportToIOInterface(result, srcObject).HasValue());

    auto result2 =
        mKeyStorageProviderUnderTest->LoadFromIOInterface(result, CryptoObjectType::kSymmetricKey);
    ASSERT_TRUE(result2.HasValue());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT14_2_LoadFromIOInterfaceFailureUnknownIOI)
{
    const keystore::IOInterfaceHandleType dummyIoiHandleKeySlot{4, 1, false, 0};
    auto result = mKeyStorageProviderUnderTest->LoadFromIOInterface(dummyIoiHandleKeySlot,
                                                                    CryptoObjectType::kUndefined);
    ASSERT_TRUE(result.Error() == CryptoErrc::kUnreservedResource);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT14_3_LoadFromIOInterfaceFailureUnknownIOI)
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

TEST_F(SCTDaemonKeyStorageProvider, SCT15_1_ImportToIOInterfaceSuccess)
{
    const keystore::ResourceId dummyResId = 1;
    ara::core::Result<keystore::IOInterfaceHandleType> volContainer =
        mKeyStorageProviderUnderTest->AllocVolatileContainer(
            ipc::crypto_providers::WOLFCRYPT_PROVIDER,
            0);
    ASSERT_TRUE(volContainer.HasValue());
    keystore::IOInterfaceHandleType result = volContainer.Value();
    ASSERT_TRUE(mKeyStorageProviderUnderTest->IsIOInterfaceValid(result));
    mKeyStorageProviderUnderTest->SaveCryptoObject(result, dummyResId);
    /* Import key material into volatile container */
    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};
    ASSERT_TRUE(mKeyStorageProviderUnderTest->ImportToIOInterface(result, srcObject).HasValue());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT15_2_ImportToIOInterfaceFailureUnknownIOI)
{
    keystore::IOInterfaceHandleType dummyIoiHandleVolContainer{0x80012345, INT_MAX, true, 0};
    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};
    auto result =
        mKeyStorageProviderUnderTest->ImportToIOInterface(dummyIoiHandleVolContainer, srcObject);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kUnreservedResource);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT15_3_ImportToIOInterfaceFailureInvalidIOI)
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
    auto result = mKeyStorageProviderUnderTest->ImportToIOInterface(modifiedHandle, srcObject);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), CryptoErrc::kModifiedResource);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT_16_1_InsertCryptoObjectSuccess)
{
    keystore::CryptoMaterialContentProps dummyContentProps = {};

    dummyContentProps.mAlgId = 1;
    dummyContentProps.mContentAllowedUsage = 1;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kPrivateKey;
    dummyContentProps.mObjectUid = {{1, 2}, 3};
    dummyContentProps.mObjectSize = 128;
    std::array<uint8_t, 8> buf{0};
    ASSERT_TRUE(
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size())
            .HasValue());
}

TEST_F(SCTDaemonKeyStorageProvider, SCT_16_2_InsertCryptoObjectFailure)
{
    keystore::CryptoMaterialContentProps dummyContentProps = {};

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
    ASSERT_TRUE(result.Error() == CryptoErrc::kInsufficientCapacity);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT17_1_ExportCryptoObjectSuccess)
{
    keystore::CryptoMaterialContentProps dummyContentProps = {};
    auto alg = ara::crypto::cryp::AlgIdFromName("AES-128");

    dummyContentProps.mAlgId = alg;
    dummyContentProps.mContentAllowedUsage = 3;
    dummyContentProps.mIsExportable = true;
    dummyContentProps.mIsSession = false;
    dummyContentProps.mObjectType = CryptoObjectType::kSymmetricKey;
    dummyContentProps.mObjectUid = {{473624536350710007U, 139360590778589369U}, 0};
    dummyContentProps.mObjectSize = 16;
    std::array<uint8_t, 16> buf{0x2b,
                                0x7e,
                                0x15,
                                0x16,
                                0x28,
                                0xae,
                                0xd2,
                                0xa6,
                                0xab,
                                0xf7,
                                0x15,
                                0x88,
                                0x09,
                                0xcf,
                                0x4f,
                                0x3c};
    auto resource =
        mKeyStorageProviderUnderTest->InsertCryptoObject(dummyContentProps, buf.data(), buf.size());
    ASSERT_TRUE(resource.HasValue());
    auto result = mKeyStorageProviderUnderTest->ExportCryptoObject(resource.Value(),
                                                                   Serializable::kFormatDerEncoded);
    ASSERT_TRUE(result.HasValue());
    std::string expected =
        "303e81010082080692a701a617d8f7830801ef1bb80d0be0b98401008501108601018701018801038901008a01"
        "008b102b7e151628aed2a6abf7158809cf4f3c";
    ASSERT_EQ(api::utils::bytes::toHex(*result), expected);
}

TEST_F(SCTDaemonKeyStorageProvider, SCT17_2_ExportCryptoObjectFailure)
{
    const keystore::ResourceId dummyResId = 1;
    auto result = mKeyStorageProviderUnderTest->ExportCryptoObject(dummyResId,
                                                                   Serializable::kFormatPemEncoded);
    ASSERT_TRUE(result.Error() == CryptoErrc::kUnsupportedFormat);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
