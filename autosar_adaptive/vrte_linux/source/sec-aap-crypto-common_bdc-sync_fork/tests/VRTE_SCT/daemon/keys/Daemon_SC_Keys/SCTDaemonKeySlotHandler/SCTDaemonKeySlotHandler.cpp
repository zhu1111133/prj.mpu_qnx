#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "KeyStorageProviderHandles.hpp"
#include "config/ConfigFactory.hpp"
#include "handlers/keys/KeySlot.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
namespace handlers = svc::crypto::handlers;
namespace ipc = ara::crypto::ipc;
namespace keystore = svc::crypto::keystore;
class SCTDaemonKeySlotHandler : public ::testing::Test
{
protected:
    // test data as specified in the test spec .rst file

    // C1
    ara::core::InstanceSpecifier validInstanceSpecifier{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy"};

    // C2
    ara::core::InstanceSpecifier inValidInstanceSpecifier{"an/unknown/keyslot"};

    // C3
    ara::core::InstanceSpecifier instanceSpecifierPointingToEmptyFile{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_EmptyFile"};
    // C4
    ara::core::InstanceSpecifier validInstanceSpecifier3{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_Savecopy"};
    // C5
    ara::core::InstanceSpecifier validInstanceSpecifier2{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_symkey"};

    // instance of the class under test

    // interface base type is used, so that same test suite can be reused for all concrete types
    // possibly by using tped tests / parameterized tests

    std::unique_ptr<svc::crypto::handlers::Handler> mKeySlotUnderTest;
    ara::crypto::ipc::CryptoDataType shm;
    void SetUp() override
    {
        mKeySlotUnderTest = std::make_unique<svc::crypto::handlers::KeySlot>(&shm);
    }

    void TearDown() override
    {
    }

    void loadValidInstanceSpecifer()
    {
        auto keySlot = ksp->get().LoadKeySlot(validInstanceSpecifier, 0);
        shm.KeyHandleId = keySlot.Value().Id;
        shm.Id_1 = keySlot.Value().RuntimeVersion;
        auto associatedProviderHandle = ksp->get().GetAssociatedProviderHandle(*keySlot);
        auto protoProps = ksp->get().GetKeySlotPrototypeProps(*keySlot);
        auto isEmpty = ksp->get().IsKeySlotEmpty(*keySlot);
        auto contentProps = ksp->get().GetKeySlotContentProps(*keySlot);
        ASSERT_TRUE(contentProps.HasValue());

        shm.buffType.inOutSz_1 = sizeof(contentProps.Value());

        memcpy(shm.buffType.inOut_2.data(), &protoProps.Value(), sizeof(protoProps.Value()));
        shm.buffType.inOutSz_2 = sizeof(protoProps.Value());
    }
    void loadValidInstanceSpeciferforSymKey()
    {
        auto keySlot = ksp->get().LoadKeySlot(validInstanceSpecifier2, 0);
        shm.KeyHandleId = keySlot.Value().Id;
        shm.Id_1 = keySlot.Value().RuntimeVersion;
        auto associatedProviderHandle = ksp->get().GetAssociatedProviderHandle(*keySlot);
        auto protoProps = ksp->get().GetKeySlotPrototypeProps(*keySlot);
        auto isEmpty = ksp->get().IsKeySlotEmpty(*keySlot);
        auto contentProps = ksp->get().GetKeySlotContentProps(*keySlot);
        ASSERT_TRUE(contentProps.HasValue());

        shm.buffType.inOutSz_1 = sizeof(contentProps.Value());

        memcpy(shm.buffType.inOut_2.data(), &protoProps.Value(), sizeof(protoProps.Value()));
        shm.buffType.inOutSz_2 = sizeof(protoProps.Value());
    }
    void loadValidInstanceSpecifer2()
    {
        auto ksp = svc::crypto::keystore::KeyStorageProviderFactory::GetInstance().Get(
            validInstanceSpecifier,
            0);
        auto keySlot = ksp->get().LoadKeySlot(validInstanceSpecifier3, 0);
        shm.KeyHandleId = keySlot.Value().Id;
        shm.Id_1 = keySlot.Value().RuntimeVersion;
        auto associatedProviderHandle = ksp->get().GetAssociatedProviderHandle(*keySlot);
        auto protoProps = ksp->get().GetKeySlotPrototypeProps(*keySlot);
        auto isEmpty = ksp->get().IsKeySlotEmpty(*keySlot);
        auto contentProps = ksp->get().GetKeySlotContentProps(*keySlot);
        ASSERT_TRUE(contentProps.HasValue());

        shm.buffType.inOutSz_1 = sizeof(contentProps.Value());

        memcpy(shm.buffType.inOut_2.data(), &protoProps.Value(), sizeof(protoProps.Value()));
        shm.buffType.inOutSz_2 = sizeof(protoProps.Value());
    }
    void loadInstanceSpeciferforEmptyFile()
    {
        auto ksp = svc::crypto::keystore::KeyStorageProviderFactory::GetInstance().Get(
            validInstanceSpecifier,
            0);
        auto keySlot = ksp->get().LoadKeySlot(instanceSpecifierPointingToEmptyFile, 0);
        shm.KeyHandleId = keySlot.Value().Id;
        shm.Id_1 = keySlot.Value().RuntimeVersion;
        auto associatedProviderHandle = ksp->get().GetAssociatedProviderHandle(*keySlot);
        auto protoProps = ksp->get().GetKeySlotPrototypeProps(*keySlot);
        auto isEmpty = ksp->get().IsKeySlotEmpty(*keySlot);
        auto contentProps = ksp->get().GetKeySlotContentProps(*keySlot);
        ASSERT_TRUE(contentProps.HasValue());

        shm.buffType.inOutSz_1 = sizeof(contentProps.Value());

        memcpy(shm.buffType.inOut_2.data(), &protoProps.Value(), sizeof(protoProps.Value()));
        shm.buffType.inOutSz_2 = sizeof(protoProps.Value());
    }
    static void SetUpTestSuite()
    {
        const char* flatcfgPath = "/opt/vrte/_bin/share/test/bin/DaemonKeys";
        setenv("ECUCFG_ENV_VAR_ROOTFOLDER", flatcfgPath, 1); // to override unwanted env variables
        svc::crypto::config::GetInstance().parse();
        svc::crypto::keystore::KeyStorageProviderFactory::GetInstance().init();
    }
    ara::core::Result<std::reference_wrapper<svc::crypto::keystore::IKeyStorageProvider>> ksp =
        svc::crypto::keystore::KeyStorageProviderFactory::GetInstance().Get(validInstanceSpecifier,
                                                                            0);
};

TEST_F(SCTDaemonKeySlotHandler, SCT1_UnsupportedRequest)
{
    ara::crypto::ipc::IPCRequest req{ipc::ReqID::INVALID_REQ_ID};

    auto ret = mKeySlotUnderTest->handleClientRequest(req);

    EXPECT_EQ(ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ, ret);
}
TEST_F(SCTDaemonKeySlotHandler, SCT2_supportedRequest)
{
    ara::crypto::ipc::IPCRequest req{ipc::ReqID::KeySlotOpen};

    auto ret = mKeySlotUnderTest->handleClientRequest(req);

    EXPECT_EQ(ipc::IPCReturnCode::NO_ERROR, ret);

    {
        ara::crypto::ipc::IPCRequest req{ipc::ReqID::KeySlotClear};

        auto ret = mKeySlotUnderTest->handleClientRequest(req);

        EXPECT_EQ(ipc::IPCReturnCode::NO_ERROR, ret);
    }

    {
        ara::crypto::ipc::IPCRequest req{ipc::ReqID::KeySlotSaveCopy};

        auto ret = mKeySlotUnderTest->handleClientRequest(req);

        EXPECT_EQ(ipc::IPCReturnCode::NO_ERROR, ret);
    }

    {
        ara::crypto::ipc::IPCRequest req{ipc::ReqID::KeySlotIsEmpty};

        auto ret = mKeySlotUnderTest->handleClientRequest(req);

        EXPECT_EQ(ipc::IPCReturnCode::NO_ERROR, ret);
    }
    {
        ara::crypto::ipc::IPCRequest req{ipc::ReqID::KeySlotDecrementRefCount};

        auto ret = mKeySlotUnderTest->handleClientRequest(req);

        EXPECT_EQ(ipc::IPCReturnCode::NO_ERROR, ret);
    }
    {
        ara::crypto::ipc::IPCRequest req{ipc::ReqID::KeySlotContentProps};

        auto ret = mKeySlotUnderTest->handleClientRequest(req);

        EXPECT_EQ(ipc::IPCReturnCode::NO_ERROR, ret);
    }
    {
        ara::crypto::ipc::IPCRequest req{ipc::ReqID::KeySlotPrototypeProps};

        auto ret = mKeySlotUnderTest->handleClientRequest(req);

        EXPECT_EQ(ipc::IPCReturnCode::NO_ERROR, ret);
    }
}

TEST_F(SCTDaemonKeySlotHandler, SCT3_getContentPropsSuccessForValidKeySlot)
{
    loadValidInstanceSpecifer();
    ara::crypto::keys::KeySlotContentProps keySlotContentProps1;
    keySlotContentProps1.mObjectUid = {{1U, 2U}, 0U};
    keySlotContentProps1.mAlgId = 1;
    keySlotContentProps1.mObjectSize = 16;
    keySlotContentProps1.mContentAllowedUsage = 12;
    keySlotContentProps1.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotContentProps};
    mKeySlotUnderTest->handleClientRequest(req2);
    ara::crypto::keys::KeySlotContentProps keySlotContentProps2;
    memcpy(&keySlotContentProps2,
           shm.buffType.inOut_1.data(),
           sizeof(ara::crypto::keys::KeySlotContentProps));
    EXPECT_EQ(keySlotContentProps1.mObjectUid, keySlotContentProps2.mObjectUid);
    EXPECT_EQ(keySlotContentProps1.mAlgId, keySlotContentProps2.mAlgId);
    EXPECT_EQ(keySlotContentProps1.mObjectSize, keySlotContentProps2.mObjectSize);
    EXPECT_EQ(keySlotContentProps1.mContentAllowedUsage, keySlotContentProps2.mContentAllowedUsage);
    EXPECT_EQ(keySlotContentProps1.mObjectType, keySlotContentProps2.mObjectType);
    EXPECT_EQ(CryptoErrc::kNoError, shm.ErrorCode);
}
TEST_F(SCTDaemonKeySlotHandler, SCT4_getContentPropskunreservedResourceForInvalidKeySlot)
{
    loadValidInstanceSpecifer();
    shm.KeyHandleId = INT_MAX;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotContentProps};
    mKeySlotUnderTest->handleClientRequest(req2);
    EXPECT_EQ(CryptoErrc::kUnreservedResource, shm.ErrorCode);
}

TEST_F(SCTDaemonKeySlotHandler, SCT5_getPrototypePropsSuccessforValidKs)
{
    loadValidInstanceSpecifer();
    ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps1;
    keySlotPrototypeProps1.mAlgId = 1;
    keySlotPrototypeProps1.mSlotCapacity = 256;
    keySlotPrototypeProps1.mAllocateSpareSlot = false;
    keySlotPrototypeProps1.mAllowContentTypeChange = false;
    keySlotPrototypeProps1.mMaxUpdateAllowed = 100;
    keySlotPrototypeProps1.mExportAllowed = true;
    keySlotPrototypeProps1.mContentAllowedUsage = 12;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotPrototypeProps};
    mKeySlotUnderTest->handleClientRequest(req2);
    ara::crypto::keys::KeySlotPrototypeProps KeySlotPrototypeProps2;
    memcpy(&KeySlotPrototypeProps2,
           shm.buffType.inOut_2.data(),
           sizeof(ara::crypto::keys::KeySlotPrototypeProps));
    EXPECT_EQ(keySlotPrototypeProps1.mAlgId, KeySlotPrototypeProps2.mAlgId);
    EXPECT_EQ(keySlotPrototypeProps1.mSlotCapacity, KeySlotPrototypeProps2.mSlotCapacity);
    EXPECT_EQ(keySlotPrototypeProps1.mAllocateSpareSlot, KeySlotPrototypeProps2.mAllocateSpareSlot);
    EXPECT_EQ(keySlotPrototypeProps1.mAllowContentTypeChange,
              KeySlotPrototypeProps2.mAllowContentTypeChange);
    EXPECT_EQ(keySlotPrototypeProps1.mMaxUpdateAllowed, KeySlotPrototypeProps2.mMaxUpdateAllowed);
    EXPECT_EQ(keySlotPrototypeProps1.mContentAllowedUsage,
              KeySlotPrototypeProps2.mContentAllowedUsage);

    EXPECT_EQ(sizeof(ara::crypto::keys::KeySlotPrototypeProps), shm.buffType.inOutSz_2);

    EXPECT_EQ(CryptoErrc::kNoError, shm.ErrorCode);
}
TEST_F(SCTDaemonKeySlotHandler, SCT6_getPrototypePropsKUnresrevedResourceForInvalidKeySlot)
{
    loadValidInstanceSpecifer();
    shm.KeyHandleId = INT_MAX;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotPrototypeProps};
    mKeySlotUnderTest->handleClientRequest(req2);
    EXPECT_EQ(CryptoErrc::kUnreservedResource, shm.ErrorCode);
}
TEST_F(SCTDaemonKeySlotHandler, SCT7_SaveCopySuccess)
{
    loadValidInstanceSpecifer();
    auto keyslot = shm.KeyHandleId; // 11
    loadValidInstanceSpecifer2();
    ASSERT_NE(shm.KeyHandleId, 0);
    auto keyslot2 = shm.KeyHandleId; // 14
    ara::crypto::ipc::IPCRequest req1{ipc::ReqID::KeySlotOpen};
    mKeySlotUnderTest->handleClientRequest(req1);

    shm.RefKeyHandleId = keyslot; // 11
    shm.KeyHandleId = keyslot2;   // 14
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotSaveCopy};
    mKeySlotUnderTest->handleClientRequest(req2);
    EXPECT_EQ(CryptoErrc::kNoError, shm.ErrorCode);
}
TEST_F(SCTDaemonKeySlotHandler, SCT8_SaveCopy_contentRestriction)
{
    loadValidInstanceSpeciferforSymKey();
    auto keyHandle1 = shm.KeyHandleId;

    ara::core::Result<keystore::IOInterfaceHandleType> volContainer =
        ksp->get().AllocVolatileContainer(ipc::crypto_providers::WOLFCRYPT_PROVIDER, 0);
    ASSERT_TRUE(volContainer.HasValue());
    keystore::IOInterfaceHandleType result = volContainer.Value();
    ara::core::Vector<uint8_t> derEncodedObject{
        0x30, 0x40, 0x81, 0x01, 0x00, 0x82, 0x01, 0x0c, 0x83, 0x01, 0x22, 0x84, 0x01, 0x38,
        0x85, 0x01, 0x20, 0x86, 0x01, 0x03, 0x87, 0x01, 0x07, 0x88, 0x01, 0x08, 0x89, 0x01,
        0x00, 0x8a, 0x01, 0x00, 0x8b, 0x20, 0x3d, 0x40, 0x17, 0xc3, 0xe8, 0x43, 0x89, 0x5a,
        0x92, 0xb7, 0x0a, 0xa7, 0x4d, 0x1b, 0x7e, 0xbc, 0x9c, 0x98, 0x2c, 0xcf, 0x2e, 0xc4,
        0x96, 0x8c, 0xc0, 0xcd, 0x55, 0xf1, 0x2a, 0xf4, 0x66, 0x00};

    ara::crypto::ReadOnlyMemRegion importObject{derEncodedObject.data(), derEncodedObject.size()};
    ASSERT_TRUE(ksp->get().ImportToIOInterface(result, importObject));
    shm.RefKeyHandleId = result.Id;
    shm.KeyHandleId = keyHandle1;
    shm.offset = false;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotSaveCopy};
    mKeySlotUnderTest->handleClientRequest(req2);
    ASSERT_EQ(CryptoErrc::kContentRestrictions, shm.ErrorCode);
}
TEST_F(SCTDaemonKeySlotHandler, SCT9_SaveCopy_InCompatible)
{
    loadValidInstanceSpeciferforSymKey();
    auto keyHandle1 = shm.KeyHandleId;
    auto volContainer =
        ksp->get().AllocVolatileContainer(ipc::crypto_providers::WOLFCRYPT_PROVIDER, 0);
    ASSERT_TRUE(volContainer.HasValue());
    auto result = volContainer.Value();
    /* Import key material into volatile container */
    /* Session flag set to true */
    ara::core::Vector<uint8_t> derEncodedObject_incompatible{
        0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1b, 0xc7, 0x84, 0x03,
        0x01, 0x15, 0xc7, 0x85, 0x01, 0x10, 0x86, 0x01, 0x01, 0x87, 0x01, 0x01, 0x88, 0x01,
        0x0c, 0x89, 0x01, 0x00, 0x8a, 0x01, 0xff, 0x8b, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73,
        0x20, 0x6d, 0x79, 0x20, 0x4b, 0x75, 0x6e, 0x67, 0x20, 0x46, 0x75};

    ara::crypto::ReadOnlyMemRegion importObject{derEncodedObject_incompatible.data(),
                                                derEncodedObject_incompatible.size()};
    ASSERT_TRUE(ksp->get().ImportToIOInterface(result, importObject));
    shm.RefKeyHandleId = result.Id;
    shm.KeyHandleId = keyHandle1;

    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotSaveCopy};
    mKeySlotUnderTest->handleClientRequest(req2);
    ASSERT_EQ(CryptoErrc::kIncompatibleObject, shm.ErrorCode);
}
TEST_F(SCTDaemonKeySlotHandler, SCT10_SaveCopy_kBusyResource)
{
    loadValidInstanceSpeciferforSymKey();
    auto keyslot = shm.KeyHandleId; // different ks //11
    ara::core::Result<keystore::IOInterfaceHandleType> volContainer =
        ksp->get().AllocVolatileContainer(ipc::crypto_providers::WOLFCRYPT_PROVIDER, 0);
    ASSERT_TRUE(volContainer.HasValue());
    keystore::IOInterfaceHandleType result = volContainer.Value();
    ara::core::Vector<uint8_t> derEncodedObject{
        0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B, 0xC7, 0x84, 0x03,
        0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01, 0x01, 0x87, 0x01, 0x01, 0x88, 0x01,
        0x0C, 0x89, 0x01, 0x00, 0x8A, 0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73,
        0x20, 0x6D, 0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};

    ara::crypto::ReadOnlyMemRegion importObject{derEncodedObject.data(), derEncodedObject.size()};
    ASSERT_TRUE(ksp->get().ImportToIOInterface(result, importObject));
    shm.offset = true;
    ara::crypto::ipc::IPCRequest req1{ipc::ReqID::KeySlotOpen};
    mKeySlotUnderTest->handleClientRequest(req1);
    shm.RefKeyHandleId = result.Id;
    shm.KeyHandleId = keyslot;
    shm.offset = true;

    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotSaveCopy};
    mKeySlotUnderTest->handleClientRequest(req2);
    EXPECT_EQ(CryptoErrc::kBusyResource, shm.ErrorCode);
}
TEST_F(SCTDaemonKeySlotHandler, SCT11_SaveCopy_kEmpty)
{
    loadValidInstanceSpecifer();
    auto keyHandle1 = shm.KeyHandleId;

    ara::core::Result<keystore::IOInterfaceHandleType> volContainer =
        ksp->get().AllocVolatileContainer(ipc::crypto_providers::WOLFCRYPT_PROVIDER, 0);
    ASSERT_TRUE(volContainer.HasValue());
    keystore::IOInterfaceHandleType result = volContainer.Value();
    shm.RefKeyHandleId = result.Id;
    shm.KeyHandleId = keyHandle1;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotSaveCopy};
    mKeySlotUnderTest->handleClientRequest(req2);
    ASSERT_EQ(CryptoErrc::kEmptyContainer, shm.ErrorCode);
}

TEST_F(SCTDaemonKeySlotHandler, SCT12_OpenSuccessWhenKeySlotValid)
{
    loadValidInstanceSpecifer();
    auto keyHandle = shm.KeyHandleId;
    // shm.offset = true;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotOpen};
    mKeySlotUnderTest->handleClientRequest(req2);
    EXPECT_EQ(keyHandle, shm.KeyHandleId);
    EXPECT_EQ(shm.RefKeyHandleId, 0);
    EXPECT_EQ(shm.Id_1, 0);

    EXPECT_EQ(CryptoErrc::kNoError, shm.ErrorCode);
}
TEST_F(SCTDaemonKeySlotHandler, SCT13_OpenKeySlotFailure_Busy_Resource)
{
    loadValidInstanceSpeciferforSymKey();
    shm.offset = true;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotOpen};
    mKeySlotUnderTest->handleClientRequest(req2);
    ara::crypto::ipc::IPCRequest req3{ipc::ReqID::KeySlotOpen};
    mKeySlotUnderTest->handleClientRequest(req3);
    EXPECT_EQ(CryptoErrc::kBusyResource, shm.ErrorCode);
}
TEST_F(SCTDaemonKeySlotHandler, SCT14_OpenErrorHandle_kModifiedResource)
{
    loadValidInstanceSpecifer();
    auto keyHandle1 = shm.KeyHandleId;
    loadValidInstanceSpecifer();
    auto keyHandle2 = shm.KeyHandleId;
    auto runtimeVersion = shm.Id_1;
    auto volContainer =
        ksp->get().AllocVolatileContainer(ipc::crypto_providers::WOLFCRYPT_PROVIDER, 0);
    ASSERT_TRUE(volContainer.HasValue());
    auto result3 = volContainer.Value();

    /* Import key material into volatile container */
    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};
    ASSERT_TRUE(ksp->get().ImportToIOInterface(result3, srcObject));
    shm.RefKeyHandleId = result3.Id;
    shm.KeyHandleId = keyHandle1;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotSaveCopy};
    mKeySlotUnderTest->handleClientRequest(req2);
    shm.KeyHandleId = keyHandle2;
    shm.Id_1 = runtimeVersion + 2;
    ara::crypto::ipc::IPCRequest req1{ipc::ReqID::KeySlotOpen};
    mKeySlotUnderTest->handleClientRequest(req1);
    ASSERT_EQ(CryptoErrc::kModifiedResource, shm.ErrorCode);
}
TEST_F(SCTDaemonKeySlotHandler, SCT15_OpenUnresrvedResourceForInvalidKeySlot)
{
    loadValidInstanceSpecifer();
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotOpen};
    shm.KeyHandleId = INT_MAX;
    mKeySlotUnderTest->handleClientRequest(req2);
    EXPECT_EQ(CryptoErrc::kUnreservedResource, shm.ErrorCode);
}

TEST_F(SCTDaemonKeySlotHandler, SCT16_DecrementRefCountSuccessforValidKeyslot)
{
    loadValidInstanceSpecifer();
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotDecrementRefCount};
    mKeySlotUnderTest->handleClientRequest(req2);
    EXPECT_EQ(CryptoErrc::kNoError, shm.ErrorCode);
}

TEST_F(SCTDaemonKeySlotHandler, SCT17_DecrementRefCountForInvalidKeySlot)
{
    loadValidInstanceSpecifer();
    shm.KeyHandleId = INT_MAX;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotDecrementRefCount};
    mKeySlotUnderTest->handleClientRequest(req2);
}

TEST_F(SCTDaemonKeySlotHandler, SCT18_getEmptySuccessforNonEmptyfile)
{
    loadValidInstanceSpecifer();
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotIsEmpty};
    mKeySlotUnderTest->handleClientRequest(req2);
    EXPECT_EQ(CryptoErrc::kNoError, shm.ErrorCode);
    EXPECT_EQ(shm.flag_1, false);
}

TEST_F(SCTDaemonKeySlotHandler, SCT19_getEmptyUnreservedResourceForInvalidKeySlot)
{
    loadValidInstanceSpecifer();
    shm.KeyHandleId = INT_MAX;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotIsEmpty};
    mKeySlotUnderTest->handleClientRequest(req2);
    EXPECT_EQ(CryptoErrc::kUnreservedResource, shm.ErrorCode);
}

TEST_F(SCTDaemonKeySlotHandler, SCT20_clearFailureKUnreservedResourceForInvalidKeySlot)
{
    loadValidInstanceSpecifer();
    shm.KeyHandleId = INT_MAX;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotClear};
    mKeySlotUnderTest->handleClientRequest(req2);
    EXPECT_EQ(CryptoErrc::kUnreservedResource, shm.ErrorCode);
}

TEST_F(SCTDaemonKeySlotHandler, SCT21_SaveCopyFailureForInvalidKS)
{
    loadValidInstanceSpecifer();
    shm.KeyHandleId = INT_MAX;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotSaveCopy};
    mKeySlotUnderTest->handleClientRequest(req2);
    EXPECT_EQ(CryptoErrc::kUnreservedResource, shm.ErrorCode);
}

TEST_F(SCTDaemonKeySlotHandler, SCT22_ClearSuccessforValidKs)
{
    loadValidInstanceSpecifer();
    shm.offset = false;
    ara::crypto::ipc::IPCRequest req2{ipc::ReqID::KeySlotClear};
    mKeySlotUnderTest->handleClientRequest(req2);
    EXPECT_EQ(CryptoErrc::kNoError, shm.ErrorCode);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
