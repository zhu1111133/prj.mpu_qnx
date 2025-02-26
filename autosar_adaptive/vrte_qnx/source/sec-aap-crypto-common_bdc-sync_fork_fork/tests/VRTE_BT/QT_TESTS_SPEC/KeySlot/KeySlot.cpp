#include "AlgId.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{
namespace keys
{
ara::core::InstanceSpecifier c4CryptoProviderInstanceSpecifier =
    api::utils::kWolfsslInstanceSpecifier;
ara::core::Vector<uint8_t> c5ImportDataSessionObject{
    0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1b, 0xc7, 0x84, 0x03,
    0x01, 0x15, 0xc7, 0x85, 0x01, 0x10, 0x86, 0x01, 0x01, 0x87, 0x01, 0x01, 0x88, 0x01,
    0x0c, 0x89, 0x01, 0x00, 0x8a, 0x01, 0xff, 0x8b, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73,
    0x20, 0x6d, 0x79, 0x20, 0x4b, 0x75, 0x6e, 0x67, 0x20, 0x46, 0x75};

ara::core::Vector<uint8_t> c6ImportDataSymKey{
    0x30, 0x32, 0x81, 0x01, 0x00, 0x82, 0x01, 0x7c, 0x83, 0x02, 0x01, 0x58, 0x84,
    0x02, 0x02, 0x34, 0x85, 0x01, 0x10, 0x86, 0x01, 0x01, 0x87, 0x01, 0x01, 0x88,
    0x01, 0x04, 0x89, 0x01, 0x00, 0x8a, 0x01, 0x00, 0x8b, 0x10, 0x2b, 0x7e, 0x15,
    0x16, 0x28, 0xae, 0xd2, 0xa6, 0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

ara::core::Vector<uint8_t> c7ImportDataPublicKey{
    0x30, 0x40, 0x81, 0x01, 0x00, 0x82, 0x01, 0x0c, 0x83, 0x01, 0x22, 0x84, 0x01, 0x38,
    0x85, 0x01, 0x20, 0x86, 0x01, 0x03, 0x87, 0x01, 0x07, 0x88, 0x01, 0x08, 0x89, 0x01,
    0x00, 0x8a, 0x01, 0x00, 0x8b, 0x20, 0x3d, 0x40, 0x17, 0xc3, 0xe8, 0x43, 0x89, 0x5a,
    0x92, 0xb7, 0x0a, 0xa7, 0x4d, 0x1b, 0x7e, 0xbc, 0x9c, 0x98, 0x2c, 0xcf, 0x2e, 0xc4,
    0x96, 0x8c, 0xc0, 0xcd, 0x55, 0xf1, 0x2a, 0xf4, 0x66, 0x00};

ara::core::Vector<uint8_t> c8ImportDataSymKeyExtendedUsageFlags{
    0x30, 0x32, 0x81, 0x01, 0x00, 0x82, 0x01, 0x7c, 0x83, 0x02, 0x01, 0x58, 0x84,
    0x02, 0x02, 0x34, 0x85, 0x01, 0x10, 0x86, 0x01, 0x01, 0x87, 0x01, 0x01, 0x88,
    0x01, 0x30, 0x89, 0x01, 0x00, 0x8a, 0x01, 0x00, 0x8b, 0x10, 0x2b, 0x7e, 0x15,
    0x16, 0x28, 0xae, 0xd2, 0xa6, 0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

std::string c9AlgId = "EDDSA/ED25519";
core::Vector<std::uint8_t> c10Message{0xaf, 0x82};

core::Vector<std::uint8_t> c11ExpectedSignature{
    0x62, 0x91, 0xd6, 0x57, 0xde, 0xec, 0x24, 0x02, 0x48, 0x27, 0xe6, 0x9c, 0x3a, 0xbe, 0x01, 0xa3,
    0x0c, 0xe5, 0x48, 0xa2, 0x84, 0x74, 0x3a, 0x44, 0x5e, 0x36, 0x80, 0xd7, 0xdb, 0x5a, 0xc3, 0xac,
    0x18, 0xff, 0x9b, 0x53, 0x8d, 0x16, 0xf2, 0x90, 0xae, 0x67, 0xf7, 0x60, 0x98, 0x4d, 0xc6, 0x59,
    0x4a, 0x7c, 0x15, 0xe9, 0x71, 0x6e, 0xd2, 0x8d, 0xc0, 0x27, 0xbe, 0xce, 0xea, 0x1e, 0xc4, 0x0a};

core::Vector<std::uint8_t> c12ImportDataSymKeydiffAlgID{
    0x30, 0x42, 0x81, 0x01, 0x00, 0x82, 0x01, 0x7d, 0x83, 0x02, 0x01, 0x59, 0x84, 0x02,
    0x02, 0x34, 0x85, 0x01, 0x20, 0x86, 0x01, 0x01, 0x87, 0x01, 0x03, 0x88, 0x01, 0x04,
    0x89, 0x01, 0x00, 0x8a, 0x01, 0x00, 0x8b, 0x20, 0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae,
    0xd2, 0xa6, 0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c, 0x2b, 0x7e, 0x15, 0x16,
    0x28, 0xae, 0xd2, 0xa6, 0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

class KeySlot : public ::testing::Test
{
protected:
    ara::crypto::keys::KeyStorageProvider::Uptr mKeyStorageProvider;

public:
    void SetUp()
    {
        // <Pre-Conditions>
        // 1) Unmodified configuration as per test specification is deployed on the system
        // 2) ECU started and AP machine booted with all configured apps running
        // 3) KeyStorageProvider instantiated
        mKeyStorageProvider = ara::crypto::LoadKeyStorageProvider();
        ASSERT_NE(mKeyStorageProvider, nullptr);
    }

    virtual void TearDown()
    {
        // restore all key slots for next test
        clearKeySlotContent("CryptoQTExecutable/RSCP_CryptoQTUser/RP_EmptyFile");
    }

private:
    void clearKeySlotContent(ara::core::StringView targetKeySlotPath)
    {
        ara::core::InstanceSpecifier targetKeySlot{targetKeySlotPath};
        auto targetKeySlotRes = mKeyStorageProvider->LoadKeySlot(targetKeySlot);

        // Valid KeySlot is returned via unique_ptr
        ASSERT_TRUE(targetKeySlotRes.HasValue()) << targetKeySlotRes.Error().Message();
        ASSERT_NE(targetKeySlotRes.Value(), nullptr);

        // Call Clear on the target KeySlot
        auto clearRes = targetKeySlotRes.Value()->Clear();

        // Result without error is returned
        ASSERT_TRUE(clearRes.HasValue()) << clearRes.Error().Message();
    }
};

TEST_F(KeySlot, QT_1_Load_well_known_KeySlot)
{
    // [TS1]
    // Load a KeySlot with instance specifier C1 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey2");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot is returned via unique_ptr
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Call GetPrototypedProps on the KeySlot
    auto protoPropsResult = keySlotRes.Value()->GetPrototypedProps();

    // Returned Result contains KeySlotPrototypeProps matching C1 PrototypeProps
    // SlotType: kApplication
    // AlgId: kAlgIdAny
    // SlotCapacity: 100U
    // ObjectType: kPrivateKey
    // AllocateSpareSlot: false
    // AllowContentTypeChange”: false
    // MaxUpdateAllowed: 100
    // ExportAllowed: false
    // ContentAllowedUsage: kAllowSignature
    ASSERT_TRUE(protoPropsResult.HasValue()) << protoPropsResult.Error().Message();
    ASSERT_EQ(protoPropsResult.Value().mSlotType, ara::crypto::KeySlotType::kApplication);
    ASSERT_EQ(protoPropsResult.Value().mAlgId, ara::crypto::kAlgIdAny);
    ASSERT_EQ(protoPropsResult.Value().mSlotCapacity, 100U);
    ASSERT_EQ(protoPropsResult.Value().mObjectType, ara::crypto::CryptoObjectType::kPrivateKey);
    ASSERT_FALSE(protoPropsResult.Value().mAllocateSpareSlot);
    ASSERT_FALSE(protoPropsResult.Value().mAllowContentTypeChange);
    ASSERT_EQ(protoPropsResult.Value().mMaxUpdateAllowed, 100);
    ASSERT_FALSE(protoPropsResult.Value().mExportAllowed);
    ASSERT_EQ(protoPropsResult.Value().mContentAllowedUsage, ara::crypto::kAllowSignature);

    // [TS3]
    // Call IsEmpty on the KeySlot
    auto isEmpty = keySlotRes.Value()->IsEmpty();

    // Shall return false
    ASSERT_FALSE(isEmpty);

    // [TS4]
    // Call GetContentProps on the KeySlot
    auto contentPropsResult = keySlotRes.Value()->GetContentProps();

    // Returned Result contains KeySlotContentProps matching C2 ContentProps
    // COUID.GeneratorUid.mQwordMs: 0x 1
    // COUID.GeneratorUid.mQwordLs: 0x 2
    // COUID.VersionStamp: 0
    // AlgId: kEd25519
    // ObjectSize: 64U
    // ContentAllowedUsage: kAllowSignature
    // ObjectType: kPrivateKey

    ASSERT_TRUE(contentPropsResult.HasValue()) << contentPropsResult.Error().Message();
    ASSERT_EQ(contentPropsResult.Value().mObjectUid.mGeneratorUid.mQwordMs, 0x1U);
    ASSERT_EQ(contentPropsResult.Value().mObjectUid.mGeneratorUid.mQwordLs, 0x02U);
    ASSERT_EQ(contentPropsResult.Value().mObjectUid.mVersionStamp, 0U);
    ASSERT_EQ(contentPropsResult.Value().mAlgId, ara::crypto::KeyAlgId::kEd25519);
    ASSERT_EQ(contentPropsResult.Value().mObjectSize, 64U);
    ASSERT_EQ(contentPropsResult.Value().mContentAllowedUsage, ara::crypto::kAllowSignature);
    ASSERT_EQ(contentPropsResult.Value().mObjectType, ara::crypto::CryptoObjectType::kPrivateKey);

    // [TS5]
    // Load the key in a CryptoProvider according to C4.
    auto cryptoProvider = LoadCryptoProvider(c4CryptoProviderInstanceSpecifier);
    ASSERT_NE(cryptoProvider, nullptr);

    // Create a SignerPrivateCtx according to C9.
    std::uint64_t algId = cryptoProvider->ConvertToAlgId(c9AlgId);
    ASSERT_EQ(algId, ara::crypto::CtxAlgId::EDDSA_ED25519);

    auto signerCtxRes = cryptoProvider->CreateSignerPrivateCtx(algId);
    ASSERT_TRUE(signerCtxRes.HasValue()) << signerCtxRes.Error().Message();
    ASSERT_NE(signerCtxRes.Value(), nullptr);

    // Use the loaded key and C10 to generate a signature.
    auto ioiRes = keySlotRes.Value()->Open(false, false);
    ASSERT_TRUE(ioiRes) << ioiRes.Error().Message();
    ASSERT_NE(ioiRes.Value(), nullptr);

    auto keyRes = cryptoProvider->LoadPrivateKey(*ioiRes.Value());
    ASSERT_TRUE(keyRes) << keyRes.Error().Message();
    ASSERT_NE(keyRes.Value(), nullptr);

    auto setKeyRes = signerCtxRes.Value()->SetKey(*keyRes.Value());
    ASSERT_TRUE(setKeyRes) << setKeyRes.Error().Message();

    auto signatureRes = signerCtxRes.Value()->Sign(c10Message);
    ASSERT_TRUE(signatureRes) << signatureRes.Error().Message();

    // The returned signature shall match C11
    core::Vector<core::Byte> expectedSignatureBytes{c11ExpectedSignature.begin(),
                                                    c11ExpectedSignature.end()};
    EXPECT_EQ(expectedSignatureBytes, signatureRes.Value());
}

TEST_F(KeySlot, QT_2_Load_empty_KeySlot)
{
    // [TS1]
    // Load a KeySlot with instance specifier C2 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_EmptyFile");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot is returned via unique_ptr
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Call GetPrototypedProps on the KeySlot
    auto protoPropsResult = keySlotRes.Value()->GetPrototypedProps();

    // Returned Result contains KeySlotPrototypeProps matching C2 InstanceSpecifier
    // SlotType: kApplication
    // AlgId: kAlgIdAny
    // SlotCapacity: 100U
    // ObjectType: kPrivateKey
    // AllocateSpareSlot: false
    // AllowContentTypeChange”: false
    // MaxUpdateAllowed: 100
    // ExportAllowed: false
    // ContentAllowedUsage: kAllowSignature
    ASSERT_TRUE(protoPropsResult.HasValue()) << protoPropsResult.Error().Message();
    ASSERT_EQ(protoPropsResult.Value().mSlotType, ara::crypto::KeySlotType::kApplication);
    ASSERT_EQ(protoPropsResult.Value().mAlgId, ara::crypto::kAlgIdAny);
    ASSERT_EQ(protoPropsResult.Value().mSlotCapacity, 100U);
    ASSERT_EQ(protoPropsResult.Value().mObjectType, ara::crypto::CryptoObjectType::kPrivateKey);
    ASSERT_FALSE(protoPropsResult.Value().mAllocateSpareSlot);
    ASSERT_FALSE(protoPropsResult.Value().mAllowContentTypeChange);
    ASSERT_EQ(protoPropsResult.Value().mMaxUpdateAllowed, 100);
    ASSERT_FALSE(protoPropsResult.Value().mExportAllowed);
    ASSERT_EQ(protoPropsResult.Value().mContentAllowedUsage, ara::crypto::kAllowSignature);

    // [TS3]
    // Call IsEmpty on the KeySlot
    auto isEmpty = keySlotRes.Value()->IsEmpty();

    // Shall return true
    ASSERT_TRUE(isEmpty);

    // [TS4]
    // Call GetContentProps on the KeySlot
    auto contentPropsResult = keySlotRes.Value()->GetContentProps();

    // An kEmptyContainer error shall be returned
    ASSERT_FALSE(contentPropsResult.HasValue());
    ASSERT_TRUE(contentPropsResult.CheckError(CryptoErrc::kEmptyContainer));
}

TEST_F(KeySlot, QT_3_Opening_a_well_known_KeySlot)
{
    // [TS1]
    // Load a KeySlot with instance specifier C1 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey2");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot is returned via unique_ptr
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Call Open on the KeySlot with default parameter
    auto ioInterfaceRes = keySlotRes.Value()->Open();

    // Returned Result contains and IOInterface
    ASSERT_TRUE(ioInterfaceRes.HasValue()) << ioInterfaceRes.Error().Message();
    ASSERT_NE(ioInterfaceRes.Value(), nullptr);
}

TEST_F(KeySlot, QT_4_Opening_a_KeySlot_and_subscribing_for_Update_with_no_registered_Observer)
{
    // [TS1]
    // Load a KeySlot with instance specifier C1 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey2");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot is returned via unique_ptr
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Call Open API with subscribeForUpdates flag as true on the created KeySlot
    auto ioInterfaceRes = keySlotRes.Value()->Open(true, false);

    // It shall return kInvalidUsageOrder
    ASSERT_FALSE(ioInterfaceRes.HasValue());
    ASSERT_TRUE(ioInterfaceRes.CheckError(CryptoErrc::kInvalidUsageOrder));
}

TEST_F(KeySlot, QT_5_Opening_a_KeySlot_multiple_times_writeabler)
{
    // [TS1]
    // Load a KeySlot with instance specifier C1 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey2");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot is returned via unique_ptr
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Call Open API with writeable flag as true on the KeySlot
    auto ioInterfaceRes = keySlotRes.Value()->Open(false, true);

    // It shall return a valid IOInterface.
    ASSERT_TRUE(ioInterfaceRes.HasValue()) << ioInterfaceRes.Error().Message();
    ASSERT_NE(ioInterfaceRes.Value(), nullptr);

    // [TS3]
    // Call Open API again with writeable flag as true on the KeySlot
    auto ioInterfaceRes2 = keySlotRes.Value()->Open(false, true);

    // It shall return kBusyResource since the KeySlot is already opened writable
    ASSERT_FALSE(ioInterfaceRes2.HasValue());
    ASSERT_TRUE(ioInterfaceRes2.CheckError(CryptoErrc::kBusyResource));
}

TEST_F(KeySlot, QT_6_Opening_a_KeySlot_which_was_modified)
{
    // [TS1]
    // load KeySlot according to C3 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot is returned via unique_ptr
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Load a second instance of the KeySlot according to C3 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier2(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto keySlot2Res = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier2);

    // Valid KeySlot is returned via unique_ptr
    ASSERT_TRUE(keySlot2Res.HasValue()) << keySlot2Res.Error().Message();
    ASSERT_NE(keySlot2Res.Value(), nullptr);

    // [TS3]
    // Call Clear on the KeySlot instance of TS2
    auto clearRes = keySlot2Res.Value()->Clear();

    // Result without error is returned
    ASSERT_TRUE(clearRes.HasValue()) << clearRes.Error().Message();

    // [TS4]
    // Call Open on the KeySlot instance of TS1
    auto ioInterfaceRes = keySlotRes.Value()->Open(false, true);

    // It shall return kModifiedResource
    ASSERT_FALSE(ioInterfaceRes.HasValue());
    ASSERT_TRUE(ioInterfaceRes.CheckError(CryptoErrc::kModifiedResource));
}

TEST_F(KeySlot, QT_7_Clearing_a_KeySlot)
{
    {
        // [TS1]
        // Load KeySlot according to C3 InstanceSpecifier
        ara::core::InstanceSpecifier keySlotInstSpecifier(
            "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
        auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

        // Valid KeySlot Object is returned
        ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
        ASSERT_NE(keySlotRes.Value(), nullptr);

        // [TS2]
        // Call Clear on the KeySlot
        auto clearRes = keySlotRes.Value()->Clear();

        // Result without error is returned
        ASSERT_TRUE(clearRes.HasValue()) << clearRes.Error().Message();

        // [TS3]
        // Call IsEmpty on the KeySlot
        auto isEmpty = keySlotRes.Value()->IsEmpty();

        // True shall be returned
        ASSERT_TRUE(isEmpty);
    }
    // [TS4]
    // Destroy the existing KeySlot instance and repeat TS1
    // Load KeySlot according to C3 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot Object is returned
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS5]
    // Repeat TS3 with the new KeySlot object.
    // Call IsEmpty on the KeySlot
    auto isEmpty = keySlotRes.Value()->IsEmpty();

    // True shall be returned
    ASSERT_TRUE(isEmpty);
}

TEST_F(KeySlot, QT_8_Attempting_to_clear_a_KeySlot_which_is_busy)
{
    // [TS1]
    // Load KeySlot according to C2 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_EmptyFile");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot Object is returned
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Call Open on the KeySlot with the writable flag set to True
    auto ioInterfaceRes = keySlotRes.Value()->Open(false, true);

    // Result containing a IOInterface shall be returned.
    ASSERT_TRUE(ioInterfaceRes.HasValue()) << ioInterfaceRes.Error().Message();
    ASSERT_NE(ioInterfaceRes.Value(), nullptr);

    // [TS3]
    // Call Clear on the KeySlot
    auto clearRes = keySlotRes.Value()->Clear();

    // A result containing a kBusyResource error shall be returned.
    ASSERT_FALSE(clearRes.HasValue());
    ASSERT_TRUE(clearRes.CheckError(CryptoErrc::kBusyResource));
}

TEST_F(KeySlot, QT_9_Saving_from_a_VolatileTrustedContainer_to_a_KeySlot_via_SaveCopy)
{
    // [TS1]
    // Load KeySlot according to C3 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot is returned via unique_ptr
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Load a CryptoProvider as per C4.
    auto cryptoProvider = LoadCryptoProvider(c4CryptoProviderInstanceSpecifier);
    ASSERT_NE(cryptoProvider, nullptr);

    // Allocate a VolatileTrustedContainer via the CryptoProvider.
    auto containerRes = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(containerRes.HasValue()) << containerRes.Error().Message();
    ASSERT_NE(containerRes.Value(), nullptr);

    // Import in the VolatileTrustedContainer C6 ASN
    auto& ioInterface = (containerRes.Value())->GetIOInterface();

    ara::crypto::ReadOnlyMemRegion objectData{c6ImportDataSymKey.data(), c6ImportDataSymKey.size()};
    auto importRes = cryptoProvider->ImportPublicObject(ioInterface, objectData);
    ASSERT_TRUE(importRes.HasValue()) << importRes.Error().Message();

    //[TS3] Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from
    // TS2
    auto saveCopyRes = (keySlotRes.Value())->SaveCopy(ioInterface);

    // A Result without error shall be returned.
    ASSERT_TRUE(saveCopyRes.HasValue()) << saveCopyRes.Error().Message();

    //[TS4]

    // TODO
    // REMOVE THIS LINE; WORKAROUND FOR BUG
    //  keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);
    // END TODO

    // Get the GetContentProps of the KeySlot via GetContentProps and compare them to C6
    auto contentPropsResult = keySlotRes.Value()->GetContentProps();

    // The ContentProps shall match
    // "metadataVersionNumber": 0,
    // "mObjectUidQwordMs": 124,
    // "mObjectUidQwordLs": 344,
    // "mObjectUidVersionStamp": 564,
    // "mObjectSize": 16,
    // "mObjectType": "kSymmetricKey",
    // "mAlgId": "aes-128",
    // "mContentAllowedUsage": 4,
    // "mObjectEncoding": "raw",
    // "mSessionFlag": false,
    // "mObject": "2b7e151628aed2a6abf7158809cf4f3c"

    ASSERT_TRUE(contentPropsResult.HasValue()) << contentPropsResult.Error().Message();
    ASSERT_EQ(contentPropsResult.Value().mObjectUid.mGeneratorUid.mQwordMs, 124U);
    ASSERT_EQ(contentPropsResult.Value().mObjectUid.mGeneratorUid.mQwordLs, 344U);
    ASSERT_EQ(contentPropsResult.Value().mObjectUid.mVersionStamp, 564U);
    ASSERT_EQ(contentPropsResult.Value().mAlgId, ara::crypto::KeyAlgId::kAes128);
    ASSERT_EQ(contentPropsResult.Value().mObjectSize, 16U);
    ASSERT_EQ(contentPropsResult.Value().mContentAllowedUsage, 4U);
    ASSERT_EQ(contentPropsResult.Value().mObjectType, ara::crypto::CryptoObjectType::kSymmetricKey);
}

TEST_F(KeySlot, QT_10_Saving_from_a_KeySlot_to_another_KeySlot_via_SaveCopy)
{
    // [TS1]
    // Load KeySlot according to C1 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey2");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot is returned via unique_ptr
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Load KeySlot according to C2 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier2(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_EmptyFile");
    auto keySlot2Res = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier2);

    // Valid KeySlot is returned via unique_ptr
    ASSERT_TRUE(keySlot2Res.HasValue()) << keySlot2Res.Error().Message();
    ASSERT_NE(keySlot2Res.Value(), nullptr);

    // [TS3]
    // Open the KeySlot from TS1.
    auto ioInterfaceRes = keySlotRes.Value()->Open();

    // A Result containing a IOInterface shall be returned.
    ASSERT_TRUE(ioInterfaceRes.HasValue()) << ioInterfaceRes.Error().Message();
    ASSERT_NE(ioInterfaceRes.Value(), nullptr);

    //[TS4]
    // Call SaveCopy on the KeySlot from TS2 with the IOInterface of TS3.
    auto saveCopyRes = (keySlot2Res.Value())->SaveCopy(*ioInterfaceRes.Value());

    // A Result without error shall be returned.
    ASSERT_TRUE(saveCopyRes.HasValue()) << saveCopyRes.Error().Message();

    //[TS5]

    // TODO
    // REMOVE THIS LINE; WORKAROUND FOR BUG
    //  keySlot2Res = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier2);
    // END TODO

    // Get the GetContentProps of the KeySlot via GetContentProps and compare them to C2
    // ContentProps
    auto contentPropsResult = keySlot2Res.Value()->GetContentProps();

    // COUID.GeneratorUid.mQwordMs: 0x 1
    // COUID.GeneratorUid.mQwordLs: 0x 2
    // COUID.VersionStamp: 0
    // AlgId: kEd25519
    // ObjectSize: 64U
    // ContentAllowedUsage: kAllowSignature
    // ObjectType: kPrivateKey

    ASSERT_TRUE(contentPropsResult.HasValue()) << contentPropsResult.Error().Message();
    ASSERT_EQ(contentPropsResult.Value().mObjectUid.mGeneratorUid.mQwordMs, 0x1U);
    ASSERT_EQ(contentPropsResult.Value().mObjectUid.mGeneratorUid.mQwordLs, 0x02U);
    ASSERT_EQ(contentPropsResult.Value().mObjectUid.mVersionStamp, 0U);
    ASSERT_EQ(contentPropsResult.Value().mAlgId, ara::crypto::KeyAlgId::kEd25519);
    ASSERT_EQ(contentPropsResult.Value().mObjectSize, 64U);
    ASSERT_EQ(contentPropsResult.Value().mContentAllowedUsage, ara::crypto::kAllowSignature);
    ASSERT_EQ(contentPropsResult.Value().mObjectType, ara::crypto::CryptoObjectType::kPrivateKey);
}

TEST_F(KeySlot, QT_11_Attempt_to_save_from_an_empty_container_to_a_KeySlot_via_SaveCopy)
{
    // [TS1]
    // Load KeySlot according to C3 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot Object is returned
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Load the key in a CryptoProvider according to C4.
    auto cryptoProvider = LoadCryptoProvider(c4CryptoProviderInstanceSpecifier);
    ASSERT_NE(cryptoProvider, nullptr);

    // Allocate a VolatileTrustedContainer via the CryptoProvider.
    auto containerRes = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(containerRes.HasValue()) << containerRes.Error().Message();
    ASSERT_NE(containerRes.Value(), nullptr);

    //[TS3]
    // Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2
    auto& ioInterface = (containerRes.Value())->GetIOInterface();
    auto saveCopyRes = (keySlotRes.Value())->SaveCopy(ioInterface);

    // A Result with a kEmptyContainer error shall be returned.
    ASSERT_FALSE(saveCopyRes.HasValue());
    ASSERT_TRUE(saveCopyRes.CheckError(CryptoErrc::kEmptyContainer))
        << saveCopyRes.Error().Message();
}

TEST_F(KeySlot, QT_12_Attempt_to_save_to_a_busy_KeySlot_via_SaveCopy)
{
    // [TS1]
    // Load KeySlot according to C3 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot Object is returned
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Load a CryptoProvider as per C4.
    auto cryptoProvider = LoadCryptoProvider(c4CryptoProviderInstanceSpecifier);
    ASSERT_NE(cryptoProvider, nullptr);

    //  Allocate a VolatileTrustedContainer via the CryptoProvider.
    auto containerRes = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(containerRes.HasValue()) << containerRes.Error().Message();
    ASSERT_NE(containerRes.Value(), nullptr);

    // Import in the VolatileTrustedContainer C6
    auto& ioInterface = (containerRes.Value())->GetIOInterface();

    ara::crypto::ReadOnlyMemRegion objectData{c6ImportDataSymKey.data(), c6ImportDataSymKey.size()};
    auto importRes = cryptoProvider->ImportPublicObject(ioInterface, objectData);

    // Import shall return a Result without an error.
    ASSERT_TRUE(importRes.HasValue()) << importRes.Error().Message();

    // [TS3]
    // Call Open on the KeySlot with the writable flag set to true.
    auto ioInterfaceRes = keySlotRes.Value()->Open(false, true);

    // A Result with an IOInterface shall be returned
    ASSERT_TRUE(ioInterfaceRes.HasValue()) << ioInterfaceRes.Error().Message();

    //[TS4]
    // Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2
    auto saveCopyRes = (keySlotRes.Value())->SaveCopy(ioInterface);

    // A Result with a kBusyResource error shall be returned.
    ASSERT_FALSE(saveCopyRes.HasValue());
    ASSERT_TRUE(saveCopyRes.CheckError(CryptoErrc::kBusyResource));
}

TEST_F(KeySlot, QT_13_Attempt_to_save_a_session_object_to_a_KeySlot_via_SaveCopy)
{
    // [TS1]
    // Load KeySlot according to C3 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot Object is returned
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Load a CryptoProvider as per C4
    auto cryptoProvider = LoadCryptoProvider(c4CryptoProviderInstanceSpecifier);
    ASSERT_NE(cryptoProvider, nullptr);

    // Allocate a VolatileTrustedContainer via the CryptoProvider.
    auto containerRes = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(containerRes.HasValue()) << containerRes.Error().Message();
    ASSERT_NE(containerRes.Value(), nullptr);

    // Import in the VolatileTrustedContainer C5
    auto& ioInterface = (containerRes.Value())->GetIOInterface();

    ara::crypto::ReadOnlyMemRegion objectData{c5ImportDataSessionObject.data(),
                                              c5ImportDataSessionObject.size()};
    auto importRes = cryptoProvider->ImportPublicObject(ioInterface, objectData);

    // Import shall return a Result without an error.
    ASSERT_TRUE(importRes.HasValue()) << importRes.Error().Message();

    //[TS3]
    // Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2
    auto saveCopyRes = (keySlotRes.Value())->SaveCopy(ioInterface);

    // A Result with a kIncompatibleObject error shall be returned.
    ASSERT_FALSE(saveCopyRes.HasValue());
    ASSERT_TRUE(saveCopyRes.CheckError(CryptoErrc::kIncompatibleObject));
}

TEST_F(KeySlot,
       QT_14_Attempt_to_save_a_object_to_a_KeySlot_which_does_not_allow_the_type_via_SaveCopy)
{
    // [TS1]
    // Load KeySlot according to C3 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot Object is returned
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Load a CryptoProvider as per C4
    auto cryptoProvider = LoadCryptoProvider(c4CryptoProviderInstanceSpecifier);
    ASSERT_NE(cryptoProvider, nullptr);

    // Allocate a VolatileTrustedContainer via the CryptoProvider
    auto containerRes = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(containerRes.HasValue()) << containerRes.Error().Message();
    ASSERT_NE(containerRes.Value(), nullptr);

    // Import in the VolatileTrustedContainer C7
    auto& ioInterface = (containerRes.Value())->GetIOInterface();

    ara::crypto::ReadOnlyMemRegion objectData{c7ImportDataPublicKey.data(),
                                              c7ImportDataPublicKey.size()};
    auto importRes = cryptoProvider->ImportPublicObject(ioInterface, objectData);

    // Import shall return a Result without an error.
    ASSERT_TRUE(importRes.HasValue()) << importRes.Error().Message();

    //[TS3]
    // Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2
    auto saveCopyRes = (keySlotRes.Value())->SaveCopy(ioInterface);

    // A Result with a kContentRestrictions error shall be returned
    ASSERT_FALSE(saveCopyRes.HasValue());
    ASSERT_TRUE(saveCopyRes.CheckError(CryptoErrc::kContentRestrictions));
}

TEST_F(KeySlot,
       QT_15_Saving_an_object_to_a_KeySlot_which_does_not_allow_the_usageFlags_via_SaveCopy)
{
    // [TS1]
    // Load KeySlot according to C3 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot Object is returned
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Load a CryptoProvider as per C4
    auto cryptoProvider = LoadCryptoProvider(c4CryptoProviderInstanceSpecifier);
    ASSERT_NE(cryptoProvider, nullptr);

    // Allocate a VolatileTrustedContainer via the CryptoProvider
    auto containerRes = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(containerRes.HasValue()) << containerRes.Error().Message();
    ASSERT_NE(containerRes.Value(), nullptr);

    // Import in the VolatileTrustedContainer C8
    auto& ioInterface = (containerRes.Value())->GetIOInterface();

    ara::crypto::ReadOnlyMemRegion objectData{c8ImportDataSymKeyExtendedUsageFlags.data(),
                                              c8ImportDataSymKeyExtendedUsageFlags.size()};
    auto importRes = cryptoProvider->ImportPublicObject(ioInterface, objectData);

    // Import shall return a Result without an error.
    ASSERT_TRUE(importRes.HasValue()) << importRes.Error().Message();

    //[TS3]
    // Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2
    auto saveCopyRes = (keySlotRes.Value())->SaveCopy(ioInterface);

    // A Result without error shall be returned.
    ASSERT_TRUE(saveCopyRes.HasValue()) << saveCopyRes.Error().Message();
}
TEST_F(KeySlot, QT_16_Saving_an_object_to_a_KeySlot_with_different_AlgId_via_SaveCopy)
{
    // [TS1]
    // Load KeySlot according to C3 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot Object is returned
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Load a CryptoProvider as per C4
    auto cryptoProvider = LoadCryptoProvider(c4CryptoProviderInstanceSpecifier);
    ASSERT_NE(cryptoProvider, nullptr);

    // Allocate a VolatileTrustedContainer via the CryptoProvider
    auto containerRes = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(containerRes.HasValue()) << containerRes.Error().Message();
    ASSERT_NE(containerRes.Value(), nullptr);

    // Import in the VolatileTrustedContainer C12
    auto& ioInterface = (containerRes.Value())->GetIOInterface();

    ara::crypto::ReadOnlyMemRegion objectData{c12ImportDataSymKeydiffAlgID.data(),
                                              c12ImportDataSymKeydiffAlgID.size()};
    auto importRes = cryptoProvider->ImportPublicObject(ioInterface, objectData);

    // Import shall return a Result without an error.
    ASSERT_TRUE(importRes.HasValue()) << importRes.Error().Message();

    //[TS3]
    // Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2
    auto saveCopyRes = (keySlotRes.Value())->SaveCopy(ioInterface);

    // A Result without error shall be returned.
    ASSERT_TRUE(saveCopyRes.HasValue()) << saveCopyRes.Error().Message();
}
TEST_F(KeySlot, QT_17_Saving_an_object_to_a_KeySlot_with_CryptoProvider_fetched_from_MyProvider)
{
    // [TS1]
    // Load KeySlot according to C3 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto keySlotRes = mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier);

    // Valid KeySlot Object is returned
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);

    // [TS2]
    // Load a CryptoProvider with MyProvider API for the previously loaded KeySlot
    auto cryptoProvider = (*keySlotRes)->MyProvider().Value();
    ASSERT_NE(cryptoProvider, nullptr);

    // Allocate a VolatileTrustedContainer via the CryptoProvider
    auto containerRes = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(containerRes.HasValue()) << containerRes.Error().Message();
    ASSERT_NE(containerRes.Value(), nullptr);

    // Import in the VolatileTrustedContainer C12
    auto& ioInterface = (containerRes.Value())->GetIOInterface();

    ara::crypto::ReadOnlyMemRegion objectData{c12ImportDataSymKeydiffAlgID.data(),
                                              c12ImportDataSymKeydiffAlgID.size()};
    auto importRes = cryptoProvider->ImportPublicObject(ioInterface, objectData);

    // Import shall return a Result without an error.
    ASSERT_TRUE(importRes.HasValue()) << importRes.Error().Message();

    //[TS3]
    // Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2
    auto saveCopyRes = (keySlotRes.Value())->SaveCopy(ioInterface);

    // A Result without error shall be returned.
    ASSERT_TRUE(saveCopyRes.HasValue()) << saveCopyRes.Error().Message();
}

TEST_F(KeySlot, QT_18_LoadKeySlot_MachineTypeMapping)
{
    // [TS1]
    // Load a KeySlot with instance specifier C1 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier("RB/VRTE/MySecOcKeySlotMapping");
    auto keySlotRes =
        mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier, FunctionalCluster::kAraCom);

    // Valid KeySlot is returned via unique_ptr
    ASSERT_TRUE(keySlotRes.HasValue()) << keySlotRes.Error().Message();
    ASSERT_NE(keySlotRes.Value(), nullptr);
}

} // namespace keys
} // namespace qt
} // namespace crypto
} // namespace ara
