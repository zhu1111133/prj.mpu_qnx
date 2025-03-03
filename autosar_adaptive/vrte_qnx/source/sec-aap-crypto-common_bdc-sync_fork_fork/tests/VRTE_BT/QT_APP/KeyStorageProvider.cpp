/// @copyright 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <fstream>

#include "ara/core/instance_specifier.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/entry_point.h"

#include "BytesUtil.hpp"
#include "QT_Utils.hpp"

#include "gtest/gtest.h"
namespace ara
{
namespace crypto
{
namespace qt
{
extern void CmacTestWithKeySlotISpec(const std::vector<std::uint8_t>& message2compute,
                                     const std::vector<std::uint8_t>& cmac2expect,
                                     ara::core::InstanceSpecifier& instanceSpec);

TEST(KeyStorageProvider, SuccessfullLoadAndOpenOfKey)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    ara::core::InstanceSpecifier privKeySlotInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey");
    auto privKeySlot = keyStr->LoadKeySlot(privKeySlotInstance).Value();
    auto ioi = privKeySlot->Open(false, false).Value();
    ASSERT_TRUE(ioi != nullptr);
}

TEST(KeyStorageProvider, LoadingNonExistingKeySlot)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    ara::core::InstanceSpecifier lessExisting("lessExistingKey");
    auto lessExistingKeySlot = keyStr->LoadKeySlot(lessExisting);
    ASSERT_FALSE(lessExistingKeySlot.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, lessExistingKeySlot.Error());
}

TEST(KeyStorageProvider, LoadingEmptyFile)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    ara::core::InstanceSpecifier EmptyFileInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_EmptyFile");
    auto EmptyFileSlot = keyStr->LoadKeySlot(EmptyFileInstance);
    ASSERT_TRUE(EmptyFileSlot.HasValue());

    auto contentProps = (*EmptyFileSlot)->GetContentProps();
    ASSERT_FALSE(contentProps);
    ASSERT_EQ(CryptoErrc::kEmptyContainer,
              static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value()));
}

TEST(KeyStorageProvider, LoadingFileWithNoKey)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    ara::core::InstanceSpecifier NoKeyValInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_NoKeyVal");
    auto NoKeyValSlot = keyStr->LoadKeySlot(NoKeyValInstance);
    ASSERT_FALSE(NoKeyValSlot.HasValue());
}

TEST(KeyStorageProvider, ImportPublicObject)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();
    const ara::core::InstanceSpecifier wolfsslInstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(wolfsslInstanceSpecifier);

    auto volCtr = cryptoProvider->AllocVolatileContainer(1024);
    ASSERT_TRUE(volCtr.HasValue());

    auto& ioi = volCtr.Value()->GetIOInterface();
    ASSERT_TRUE(ioi.GetCapacity() == 1024);

    /*
    "metadataVersionNumber": 0,
    "mObjectUidQwordMs": 12,
    "mObjectUidQwordLs": 34,
    "mObjectUidVersionStamp": 56,
    "mObjectSize": 32,
    "mObjectType": "kPublicKey",
    "mAlgId": "ED25519",
    "mContentAllowedUsage": 8,
    "mObjectEncoding": "raw",
    "mSessionFlag": false,
    "mObject": "3d4017c3e843895a92b70aa74d1b7ebc9c982ccf2ec4968cc0cd55f12af4660c"
    */
    const std::vector<std::uint8_t> input{
        0x30, 0x40, 0x81, 0x01, 0x00, 0x82, 0x01, 0x0c, 0x83, 0x01, 0x22, 0x84, 0x01, 0x38,
        0x85, 0x01, 0x20, 0x86, 0x01, 0x03, 0x87, 0x01, 0x07, 0x88, 0x01, 0x08, 0x89, 0x01,
        0x00, 0x8a, 0x01, 0x00, 0x8b, 0x20, 0x3d, 0x40, 0x17, 0xc3, 0xe8, 0x43, 0x89, 0x5a,
        0x92, 0xb7, 0x0a, 0xa7, 0x4d, 0x1b, 0x7e, 0xbc, 0x9c, 0x98, 0x2c, 0xcf, 0x2e, 0xc4,
        0x96, 0x8c, 0xc0, 0xcd, 0x55, 0xf1, 0x2a, 0xf4, 0x66, 0x0c};
    ara::crypto::ReadOnlyMemRegion inData{input.data(), input.size()};

    auto importResult =
        cryptoProvider->ImportPublicObject(ioi, inData, ara::crypto::CryptoObjectType::kUndefined);
    ASSERT_TRUE(importResult.HasValue());

    ASSERT_EQ(1024, ioi.GetCapacity());
    ASSERT_TRUE(ioi.IsVolatile());
    ASSERT_TRUE(ioi.IsValid());
    ASSERT_TRUE(ioi.IsWritable());
    ASSERT_EQ(ara::crypto::CryptoObjectType::kUndefined, ioi.GetTypeRestriction());

    ASSERT_EQ(32, ioi.GetPayloadSize());
    ASSERT_EQ(ara::crypto::CryptoObjectType::kPublicKey, ioi.GetCryptoObjectType());

    ASSERT_EQ(ara::crypto::kAllowVerification, ioi.GetAllowedUsage());
    ASSERT_EQ(cryptoProvider->ConvertToAlgId("ED25519"), ioi.GetPrimitiveId());

    auto publicKey = cryptoProvider->LoadPublicKey(ioi).Value();
    auto algId = cryptoProvider->ConvertToAlgId("EDDSA/ED25519");
    auto publicVerifierCtx = cryptoProvider->CreateVerifierPublicCtx(algId).Value();

    std::uint8_t inDataForSign[] = {0x72};

    std::uint8_t expectedSignature[] = {
        0x92, 0xa0, 0x09, 0xa9, 0xf0, 0xd4, 0xca, 0xb8, 0x72, 0x0e, 0x82, 0x0b, 0x5f,
        0x64, 0x25, 0x40, 0xa2, 0xb2, 0x7b, 0x54, 0x16, 0x50, 0x3f, 0x8f, 0xb3, 0x76,
        0x22, 0x23, 0xeb, 0xdb, 0x69, 0xda, 0x08, 0x5a, 0xc1, 0xe4, 0x3e, 0x15, 0x99,
        0x6e, 0x45, 0x8f, 0x36, 0x13, 0xd0, 0xf1, 0x1d, 0x8c, 0x38, 0x7b, 0x2e, 0xae,
        0xb4, 0x30, 0x2a, 0xee, 0xb0, 0x0d, 0x29, 0x16, 0x12, 0xbb, 0x0c, 0x00};

    auto setkeyres = publicVerifierCtx->SetKey(*publicKey);
    ASSERT_TRUE(setkeyres.HasValue());

    auto verificationResult =
        publicVerifierCtx->Verify(ara::crypto::ReadOnlyMemRegion(inDataForSign),
                                  ara::crypto::ReadOnlyMemRegion(expectedSignature));
    ASSERT_TRUE(verificationResult.HasValue());
    ASSERT_TRUE(verificationResult.Value());

    // FIXME: The return value of wolfssl api is ambiguous for negative case
    // expectedSignature[0] = 0;
    // publicVerifierCtx->SetKey( *publicKey );
    // verificationResult = publicVerifierCtx->Verify(ara::crypto::ReadOnlyMemRegion(),
    //     ara::crypto::ReadOnlyMemRegion(expectedSignature));
    // ASSERT_TRUE( verificationResult.HasValue() );
    // ASSERT_FALSE( verificationResult.Value() );
}

TEST(KeyStorageProvider, ImportPublicObjectToKeySlot)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();
    const ara::core::InstanceSpecifier wolfsslInstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(wolfsslInstanceSpecifier);
    ara::core::InstanceSpecifier testInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_importTestKey");

    // Below code is put into separate block scope, such that the keyslot objects is deleted
    // Thus caching on the daemon side is prevent, and the content is acutally loaded from
    // persistent memory during the later part of the test
    {
        auto keySlot = keyStr->LoadKeySlot(testInstance).Value();
        auto ioi = keySlot->Open(false, true).Value();

        /*
        "metadataVersionNumber": 0,
        "mObjectUidQwordMs": 12,
        "mObjectUidQwordLs": 34,
        "mObjectUidVersionStamp": 56,
        "mObjectSize": 32,
        "mObjectType": "kPublicKey",
        "mAlgId": "ED25519",
        "mContentAllowedUsage": 8,
        "mObjectEncoding": "raw",
        "mSessionFlag": false,
        "mObject": "3d4017c3e843895a92b70aa74d1b7ebc9c982ccf2ec4968cc0cd55f12af4660c"
        */
        const std::vector<std::uint8_t> input{
            0x30, 0x40, 0x81, 0x01, 0x00, 0x82, 0x01, 0x0c, 0x83, 0x01, 0x22, 0x84, 0x01, 0x38,
            0x85, 0x01, 0x20, 0x86, 0x01, 0x03, 0x87, 0x01, 0x07, 0x88, 0x01, 0x08, 0x89, 0x01,
            0x00, 0x8a, 0x01, 0x00, 0x8b, 0x20, 0x3d, 0x40, 0x17, 0xc3, 0xe8, 0x43, 0x89, 0x5a,
            0x92, 0xb7, 0x0a, 0xa7, 0x4d, 0x1b, 0x7e, 0xbc, 0x9c, 0x98, 0x2c, 0xcf, 0x2e, 0xc4,
            0x96, 0x8c, 0xc0, 0xcd, 0x55, 0xf1, 0x2a, 0xf4, 0x66, 0x0c};
        ara::crypto::ReadOnlyMemRegion inData{input.data(), input.size()};

        auto importResult =
            cryptoProvider->ImportPublicObject(*ioi,
                                               inData,
                                               ara::crypto::CryptoObjectType::kUndefined);
        ASSERT_TRUE(importResult.HasValue());

        ASSERT_FALSE(ioi->IsVolatile());
        ASSERT_TRUE(ioi->IsValid());
        ASSERT_TRUE(ioi->IsWritable());
        ASSERT_EQ(ara::crypto::CryptoObjectType::kUndefined, ioi->GetTypeRestriction());

        ASSERT_EQ(32, ioi->GetPayloadSize());
        ASSERT_EQ(ara::crypto::CryptoObjectType::kPublicKey, ioi->GetCryptoObjectType());

        ASSERT_EQ(ara::crypto::kAllowVerification, ioi->GetAllowedUsage());
        ASSERT_EQ(cryptoProvider->ConvertToAlgId("ED25519"), ioi->GetPrimitiveId());
    }

    {
        auto keySlot = keyStr->LoadKeySlot(testInstance).Value();
        auto ioi = keySlot->Open(false, true).Value();
        ASSERT_TRUE(ioi != nullptr);

        auto publicKey = cryptoProvider->LoadPublicKey(*ioi).Value();
        auto algId = cryptoProvider->ConvertToAlgId("EDDSA/ED25519");
        auto publicVerifierCtx = cryptoProvider->CreateVerifierPublicCtx(algId).Value();

        std::uint8_t inDataForSign[] = {0x72};

        std::uint8_t expectedSignature[] = {
            0x92, 0xa0, 0x09, 0xa9, 0xf0, 0xd4, 0xca, 0xb8, 0x72, 0x0e, 0x82, 0x0b, 0x5f,
            0x64, 0x25, 0x40, 0xa2, 0xb2, 0x7b, 0x54, 0x16, 0x50, 0x3f, 0x8f, 0xb3, 0x76,
            0x22, 0x23, 0xeb, 0xdb, 0x69, 0xda, 0x08, 0x5a, 0xc1, 0xe4, 0x3e, 0x15, 0x99,
            0x6e, 0x45, 0x8f, 0x36, 0x13, 0xd0, 0xf1, 0x1d, 0x8c, 0x38, 0x7b, 0x2e, 0xae,
            0xb4, 0x30, 0x2a, 0xee, 0xb0, 0x0d, 0x29, 0x16, 0x12, 0xbb, 0x0c, 0x00};

        publicVerifierCtx->SetKey(*publicKey);
        auto verificationResult =
            publicVerifierCtx->Verify(ara::crypto::ReadOnlyMemRegion(inDataForSign),
                                      ara::crypto::ReadOnlyMemRegion(expectedSignature));
        ASSERT_TRUE(verificationResult.HasValue());
        ASSERT_TRUE(verificationResult.Value());

        // FIXME: The return value of wolfssl api is ambiguous for negative case
        // expectedSignature[0] = 0;
        // publicVerifierCtx->SetKey( *publicKey );
        // verificationResult = publicVerifierCtx->Verify(ara::crypto::ReadOnlyMemRegion(),
        // ara::crypto::ReadOnlyMemRegion(expectedSignature)); ASSERT_TRUE(
        // verificationResult.HasValue() ); ASSERT_FALSE( verificationResult.Value() );
    }
}

TEST(KeyStorageProvider, AllowContentTypeChange)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();
    const ara::core::InstanceSpecifier wolfsslInstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(wolfsslInstanceSpecifier);

    // load a key slot with type kPublicKey, with type change possibility
    ara::core::InstanceSpecifier testInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_Customkeyslot1");
    auto keySlotResult = keyStr->LoadKeySlot(testInstance);
    ASSERT_TRUE(keySlotResult) << keySlotResult.Error().Message();
    auto keySlot = std::move(keySlotResult).Value();

    auto ioiResult = keySlot->Open(false, true);
    ASSERT_TRUE(ioiResult) << ioiResult.Error().Message();
    auto ioi = std::move(ioiResult).Value();

    // positive case: load a new public key into a key slot with type kPublicKey
    {
        //   metadataVersionNumber INTEGER: tag = [1] primitive; length = 1
        //     0
        //   mObjectUidQwordMs INTEGER: tag = [2] primitive; length = 1
        //     12
        //   mObjectUidQwordLs INTEGER: tag = [3] primitive; length = 1
        //     34
        //   mObjectUidVersionStamp INTEGER: tag = [4] primitive; length = 1
        //     56
        //   mObjectSize INTEGER: tag = [5] primitive; length = 1
        //     32
        //   mObjectType ENUMERATED: tag = [6] primitive; length = 1
        //     3 --> kPublicKey
        //   mAlgId INTEGER: tag = [7] primitive; length = 1
        //     47
        //   mContentAllowedUsage INTEGER: tag = [8] primitive; length = 1
        //     8
        //   mObjectEncoding ENUMERATED: tag = [9] primitive; length = 1
        //     0
        //   mSessionFlag BOOLEAN: tag = [10] primitive; length = 1
        //     FALSE
        //   mObject OCTET STRING: tag = [11] primitive; length = 32
        //     0x3d4017c3e843895a92b70aa74d1b7ebc9c982ccf2ec4968cc0cd55f12af4660c

        const std::vector<std::uint8_t> input{
            0x30, 0x40, 0x81, 0x01, 0x00, 0x82, 0x01, 0x0c, 0x83, 0x01, 0x22, 0x84, 0x01, 0x38,
            0x85, 0x01, 0x20, 0x86, 0x01, 0x03, 0x87, 0x01, 0x2f, 0x88, 0x01, 0x08, 0x89, 0x01,
            0x00, 0x8a, 0x01, 0x00, 0x8b, 0x20, 0x3d, 0x40, 0x17, 0xc3, 0xe8, 0x43, 0x89, 0x5a,
            0x92, 0xb7, 0x0a, 0xa7, 0x4d, 0x1b, 0x7e, 0xbc, 0x9c, 0x98, 0x2c, 0xcf, 0x2e, 0xc4,
            0x96, 0x8c, 0xc0, 0xcd, 0x55, 0xf1, 0x2a, 0xf4, 0x66, 0x0c};
        ara::crypto::ReadOnlyMemRegion inData{input.data(), input.size()};

        auto importResult =
            cryptoProvider->ImportPublicObject(*ioi,
                                               inData,
                                               ara::crypto::CryptoObjectType::kUndefined);
        ASSERT_TRUE(importResult);
    }

    // positive case: load a new symmetric key into a key slot with type kPublicKey
    {
        // value ImportFormat ::= {
        // metadataVersionNumber 0,
        // mObjectUidQwordMs 124,
        // mObjectUidQwordLs  344,
        // mObjectUidVersionStamp 564,
        // mObjectSize 16,
        // mObjectType kSymmetricKey,
        // mAlgId 47,
        // mContentAllowedUsage 8,
        // mObjectEncoding raw,
        // mSessionFlag FALSE,
        // mObject '2b7e151628aed2a6abf7158809cf4f3c'H
        // }

        const std::vector<std::uint8_t> input{
            0x30, 0x32, 0x81, 0x01, 0x00, 0x82, 0x01, 0x7C, 0x83, 0x02, 0x01, 0x58, 0x84,
            0x02, 0x02, 0x34, 0x85, 0x01, 0x10, 0x86, 0x01, 0x01, 0x87, 0x01, 0x2F, 0x88,
            0x01, 0x08, 0x89, 0x01, 0x00, 0x8A, 0x01, 0x00, 0x8B, 0x10, 0x2B, 0x7E, 0x15,
            0x16, 0x28, 0xAE, 0xD2, 0xA6, 0xAB, 0xF7, 0x15, 0x88, 0x09, 0xCF, 0x4F, 0x3C};
        ara::crypto::ReadOnlyMemRegion inData{input.data(), input.size()};

        auto importResult =
            cryptoProvider->ImportPublicObject(*ioi,
                                               inData,
                                               ara::crypto::CryptoObjectType::kUndefined);
        ASSERT_TRUE(importResult);
    }

    // load a key slot with type kPublicKey, but without type change possibility
    //Hardcoded Keyslot is used by UCM and QT app.
    auto negInstance = ara::core::InstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ucm_VerifierPublicKey");
    keySlotResult = keyStr->LoadKeySlot(negInstance);
    ASSERT_TRUE(keySlotResult) << keySlotResult.Error().Message();
    keySlot = std::move(keySlotResult).Value();

    ioiResult = keySlot->Open(false, true);
    ASSERT_TRUE(ioiResult) << ioiResult.Error().Message();
    ioi = std::move(ioiResult).Value();

    // negative case: load a new symmetric key into a key slot with type kPublicKey
    {
        // value ImportFormat ::= {
        // metadataVersionNumber 0,
        // mObjectUidQwordMs 124,
        // mObjectUidQwordLs  344,
        // mObjectUidVersionStamp 564,
        // mObjectSize 16,
        // mObjectType kSymmetricKey,
        // mAlgId 47,
        // mContentAllowedUsage 8,
        // mObjectEncoding raw,
        // mSessionFlag FALSE,
        // mObject '2b7e151628aed2a6abf7158809cf4f3c'H
        // }

        const std::vector<std::uint8_t> input{
            0x30, 0x32, 0x81, 0x01, 0x00, 0x82, 0x01, 0x7C, 0x83, 0x02, 0x01, 0x58, 0x84,
            0x02, 0x02, 0x34, 0x85, 0x01, 0x10, 0x86, 0x01, 0x01, 0x87, 0x01, 0x2F, 0x88,
            0x01, 0x08, 0x89, 0x01, 0x00, 0x8A, 0x01, 0x00, 0x8B, 0x10, 0x2B, 0x7E, 0x15,
            0x16, 0x28, 0xAE, 0xD2, 0xA6, 0xAB, 0xF7, 0x15, 0x88, 0x09, 0xCF, 0x4F, 0x3C};
        ara::crypto::ReadOnlyMemRegion inData{input.data(), input.size()};

        auto importResult =
            cryptoProvider->ImportPublicObject(*ioi,
                                               inData,
                                               ara::crypto::CryptoObjectType::kUndefined);
        ASSERT_FALSE(importResult);
    }
}

TEST(KeyStorageProvider, AllowPrototypedOnly)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();
    const ara::core::InstanceSpecifier wolfsslInstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(wolfsslInstanceSpecifier);

    ara::core::InstanceSpecifier testInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_AllowPrototypedOnly");
    auto keySlot = keyStr->LoadKeySlot(testInstance);
    ASSERT_TRUE(keySlot);
    auto ioi = (*keySlot)->Open(false, true).Value();
    ASSERT_TRUE(ioi);

    {
        // positive case
        /* Select a keyslot with allowed usage as signature.
         * Import a key object with content props set to kAllowPrototypedOnly.
         * try to perform a signature operation, it should pass.
         */
        // value ImportFormat ::= {
        // metadataVersionNumber 0,
        // mObjectUidQwordMs 12,
        //     56
        //   mObjectSize INTEGER: tag = [5] primitive; length = 1
        //   mObjectType ENUMERATED: tag = [6] primitive; length = 1
        //   mAlgId INTEGER: tag = [7] primitive; length = 1
        //     47
        //   mContentAllowedUsage INTEGER: tag = [8] primitive; length = 1
        //   mSessionFlag BOOLEAN: tag = [10] primitive; length = 1
        //   mObject OCTET STRING: tag = [11] primitive; length = 32
        /*
        "metadataVersionNumber": 0,
        "mObjectUidQwordMs": 12,
        "mObjectUidQwordLs": 34,
        "mObjectUidVersionStamp": 56,
        "mObjectSize": 32,
        "mObjectType": "kPublicKey",
        "mAlgId": "ED25519",
        "mContentAllowedUsage": 0,
        "mObjectEncoding": "raw",
        "mSessionFlag": false,
        "mObject": "3d4017c3e843895a92b70aa74d1b7ebc9c982ccf2ec4968cc0cd55f12af4660c"
        */
        const auto input = api::utils::bytes::fromHex(
            "304081010082010c8301228401388501208601038701078801008901008a01008b203d4017c3e843895a92"
            "b70aa74d1b7ebc9c982ccf2ec4968cc0cd55f12af4660c");

        auto importResult =
            cryptoProvider->ImportPublicObject(*ioi,
                                               input,
                                               ara::crypto::CryptoObjectType::kUndefined);
        ASSERT_TRUE(importResult);

        // set key
        std::uint64_t algId = cryptoProvider->ConvertToAlgId("EDDSA/ED25519");
        auto verifierCtx = cryptoProvider->CreateVerifierPublicCtx(algId).Value();
        auto pubKey = cryptoProvider->LoadPublicKey(*ioi).Value();
        auto res = verifierCtx->SetKey(*pubKey);
        ASSERT_TRUE(res) << res.Error().Message();

        // invoke verifier operation
        const auto signature = api::utils::bytes::fromHex(
            "e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39"
            "701cf9b46bd25bf5f0595bbe24655141438e7a100b");
        const std::vector<std::uint8_t> message{0x72};
        auto result = verifierCtx->Verify(message, signature);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    {
        // negative case
        /* Select a keyslot with allowed usage as signature.
         * Import a key object with content props set to allow encryption.
         * try to perform a signature operation, it should fail.
         */

        // value ImportFormat ::= {
        // metadataVersionNumber 0,
        // mObjectUidQwordMs 12,
        // mObjectUidQwordLs  34,
        // mObjectUidVersionStamp 56,
        // mObjectSize 32,
        // mObjectType kPublicKey,
        // mAlgId ed25519,
        // mContentAllowedUsage 1, --> kAllowDataEncryption
        // mObjectEncoding raw,
        // mSessionFlag FALSE,
        // mObject 'd75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a'H
        // }
        const std::vector<std::uint8_t> inputNeg{
            0x30, 0x40, 0x81, 0x01, 0x00, 0x82, 0x01, 0x0C, 0x83, 0x01, 0x22, 0x84, 0x01, 0x38,
            0x85, 0x01, 0x20, 0x86, 0x01, 0x03, 0x87, 0x01, 0x07, 0x88, 0x01, 0x01, 0x89, 0x01,
            0x00, 0x8A, 0x01, 0x00, 0x8B, 0x20, 0xD7, 0x5A, 0x98, 0x01, 0x82, 0xB1, 0x0A, 0xB7,
            0xD5, 0x4B, 0xFE, 0xD3, 0xC9, 0x64, 0x07, 0x3A, 0x0E, 0xE1, 0x72, 0xF3, 0xDA, 0xA6,
            0x23, 0x25, 0xAF, 0x02, 0x1A, 0x68, 0xF7, 0x07, 0x51, 0x1A};
        ara::crypto::ReadOnlyMemRegion inDataNeg{inputNeg.data(), inputNeg.size()};
        auto importResult =
            cryptoProvider->ImportPublicObject(*ioi,
                                               inDataNeg,
                                               ara::crypto::CryptoObjectType::kUndefined);
        ASSERT_TRUE(importResult);

        // set key
        std::uint64_t algId = cryptoProvider->ConvertToAlgId("EDDSA/ED25519");
        auto verifierCtx = cryptoProvider->CreateVerifierPublicCtx(algId).Value();
        auto pubKey = cryptoProvider->LoadPublicKey(*ioi).Value();
        auto res =
            verifierCtx->SetKey(*pubKey); // usage violation error will be thrown by crypto API
        ASSERT_FALSE(res) << res.Error().Message();
    }
}

TEST(KeyStorageProvider, UCMKeyLoad)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    //Hardcoded Keyslot is used by UCM and QT app.
    ara::core::InstanceSpecifier privKeySlotInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ucm_VerifierPublicKey");

    auto privKeySlotResult = keyStr->LoadKeySlot(privKeySlotInstance);
    ASSERT_TRUE(privKeySlotResult) << privKeySlotResult.Error().Message();

    auto ioiResult = privKeySlotResult.Value()->Open(false, false);
    ASSERT_TRUE(ioiResult) << ioiResult.Error().Message();

    ASSERT_TRUE(*ioiResult != nullptr);
}

TEST(KeyStorageProvider, FindPublicKeyCouidMismatch)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    ara::core::InstanceSpecifier privKeySlotInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey");
    auto privKeySlot = keyStr->LoadKeySlot(privKeySlotInstance).Value();
    auto ioiPriv = privKeySlot->Open(false, false).Value();
    ASSERT_TRUE(ioiPriv != nullptr);

    ara::core::InstanceSpecifier pubKeySlotInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_publicKey_mismatch");
    auto pubKeySlot = keyStr->LoadKeySlot(pubKeySlotInstance).Value();
    auto ioiPub = pubKeySlot->Open(false, false).Value();
    ASSERT_TRUE(ioiPub != nullptr);

    const ara::core::InstanceSpecifier wolfsslInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    ara::crypto::cryp::CryptoProvider::Uptr cryptoProvider =
        ara::crypto::LoadCryptoProvider(wolfsslInstance);
    ASSERT_TRUE(cryptoProvider != nullptr);

    std::uint64_t aAlgId = cryptoProvider->ConvertToAlgId("EDDSA/ED25519");
    ASSERT_TRUE(aAlgId != 0);
    auto privKey = cryptoProvider->LoadPrivateKey(*ioiPriv).Value();
    ASSERT_TRUE(ioiPriv != nullptr);
}

TEST(KeyStorageProvider, FindPublicKey)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    ara::core::InstanceSpecifier privKeySlotInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey");
    auto privKeySlot = keyStr->LoadKeySlot(privKeySlotInstance).Value();
    auto ioiPriv = privKeySlot->Open(false, false).Value();
    ASSERT_TRUE(ioiPriv != nullptr);

    ara::core::InstanceSpecifier pubKeySlotInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_publicKey");
    auto pubKeySlot = keyStr->LoadKeySlot(pubKeySlotInstance).Value();
    auto ioiPub = pubKeySlot->Open(false, false).Value();
    ASSERT_TRUE(ioiPub != nullptr);

    const ara::core::InstanceSpecifier wolfsslInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    ara::crypto::cryp::CryptoProvider::Uptr cryptoProvider =
        ara::crypto::LoadCryptoProvider(wolfsslInstance);
    ASSERT_TRUE(cryptoProvider != nullptr);

    std::uint64_t aAlgId = cryptoProvider->ConvertToAlgId("EDDSA/ED25519");
    ASSERT_TRUE(aAlgId != 0);
    auto privKey = cryptoProvider->LoadPrivateKey(*ioiPriv).Value();
    ASSERT_TRUE(ioiPriv != nullptr);
}
TEST(KeyStorageProvider, SaveCopy)
{
    /* prepare the target key slot */
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    ara::core::InstanceSpecifier targetISpec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto targetKeySlot = ksp->LoadKeySlot(targetISpec);
    ASSERT_TRUE(targetKeySlot);

    ASSERT_TRUE((*targetKeySlot)->Clear().HasValue());

    /* prepare a crypto provider */
    const ara::core::InstanceSpecifier cryptoProviderIspec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(cryptoProviderIspec);

    // source is volatile container
    {
        /* create a volatile container */
        auto volContainer = cryptoProvider->AllocVolatileContainer();
        ASSERT_TRUE(volContainer);
        auto& srcIoi = (*volContainer)->GetIOInterface();

        /* Import key material into volatile container */
        /*
        "metadataVersionNumber": 0,
        "mObjectUidQwordMs": 71,
        "mObjectUidQwordLs": 7111,
        "mObjectUidVersionStamp": 71111,
        "mObjectSize": 16,
        "mObjectType": "kSymmetricKey",
        "mAlgId": "AES-128",
        "mContentAllowedUsage": 12,
        "mObjectEncoding": "raw",
        "mSessionFlag": false,
        "mObject": "5468617473206d79204b756e67204675"
        */
        ara::core::Vector<uint8_t> der{
            0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B, 0xC7, 0x84, 0x03,
            0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01, 0x01, 0x87, 0x01, 0x01, 0x88, 0x01,
            0x0C, 0x89, 0x01, 0x00, 0x8A, 0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73,
            0x20, 0x6D, 0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
        ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};
        ASSERT_TRUE(cryptoProvider->ImportPublicObject(srcIoi, srcObject));

        /* copy from volatile container into target key slot */
        ASSERT_TRUE((*targetKeySlot)->SaveCopy(srcIoi));

        /* use the new key to perform a Cmac operation */
        const std::vector<std::uint8_t> message2compute{
            0x6b,
            0xc1,
            0xbe,
            0xe2,
            0x2e,
            0x40,
            0x9f,
            0x96,
            0xe9,
            0x3d,
            0x7e,
            0x11,
            0x73,
            0x93,
            0x17,
            0x2a,
        };
        const std::vector<std::uint8_t> cmac2expect{
            0x94,
            0xe3,
            0xc9,
            0xcb,
            0x21,
            0xf9,
            0xf5,
            0xcf,
            0x62,
            0xaa,
            0x62,
            0x9e,
            0x13,
            0x66,
            0xd7,
            0xc2,
        };
        CmacTestWithKeySlotISpec(message2compute, cmac2expect, targetISpec);
    }

    // TODO: source is key slot
    {
    }

    // TODO: negative tests
}

TEST(KeyStorageProvider, SaveCopy_IncompatibleObject_ObjectIsSession)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    ara::core::InstanceSpecifier targetKsISpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto targetKeySlot = ksp->LoadKeySlot(targetKsISpecifier);
    ASSERT_TRUE(targetKeySlot);

    const ara::core::InstanceSpecifier cryptoProviderIspec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(cryptoProviderIspec);

    auto volContainer = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(volContainer);
    auto& volIoi = (*volContainer)->GetIOInterface();

    /* Import key material into volatile container */
    /* Session flag set to true */
    /*
    "metadataVersionNumber": 0,
    "mObjectUidQwordMs": 71,
    "mObjectUidQwordLs": 7111,
    "mObjectUidVersionStamp": 71111,
    "mObjectSize": 16,
    "mObjectType": "kSymmetricKey",
    "mAlgId": "AES-128",
    "mContentAllowedUsage": 12,
    "mObjectEncoding": "raw",
    "mSessionFlag": true,
    "mObject": "5468617473206d79204b756e67204675"
    */
    ara::core::Vector<uint8_t> derEncodedObject{
        0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1b, 0xc7, 0x84, 0x03,
        0x01, 0x15, 0xc7, 0x85, 0x01, 0x10, 0x86, 0x01, 0x01, 0x87, 0x01, 0x01, 0x88, 0x01,
        0x0c, 0x89, 0x01, 0x00, 0x8a, 0x01, 0xff, 0x8b, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73,
        0x20, 0x6d, 0x79, 0x20, 0x4b, 0x75, 0x6e, 0x67, 0x20, 0x46, 0x75};

    ara::crypto::ReadOnlyMemRegion importObject{derEncodedObject.data(), derEncodedObject.size()};
    ASSERT_TRUE(cryptoProvider->ImportPublicObject(volIoi, importObject));

    auto saveRes = (*targetKeySlot)->SaveCopy(volIoi);
    ASSERT_FALSE(saveRes.HasValue());
    ASSERT_EQ(CryptoErrc::kIncompatibleObject, saveRes.Error());
}

TEST(KeyStorageProvider, SaveCopy_SourceIsEmptyVolContainer)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    ara::core::InstanceSpecifier targetKsISpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto targetKeySlot = ksp->LoadKeySlot(targetKsISpecifier);
    ASSERT_TRUE(targetKeySlot);

    const ara::core::InstanceSpecifier cryptoProviderIspec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(cryptoProviderIspec);

    auto volContainer = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(volContainer);
    auto& volIoi = (*volContainer)->GetIOInterface();

    auto saveRes = (*targetKeySlot)->SaveCopy(volIoi);
    ASSERT_FALSE(saveRes.HasValue());
    ASSERT_EQ(CryptoErrc::kEmptyContainer, saveRes.Error());
}

TEST(KeyStorageProvider, SaveCopy_SourceIsEmptyKeySlot)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    ara::core::InstanceSpecifier targetKsISpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto targetKeySlot = ksp->LoadKeySlot(targetKsISpecifier);
    ASSERT_TRUE(targetKeySlot);

    ara::core::InstanceSpecifier emptyKsISpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_EmptyFile");
    auto emptyKeySlot = ksp->LoadKeySlot(emptyKsISpecifier);
    ASSERT_TRUE(emptyKeySlot.HasValue());

    auto emptyIoi = emptyKeySlot.Value()->Open(false, false).Value();
    ASSERT_TRUE(emptyIoi != nullptr);

    auto saveRes = targetKeySlot.Value()->SaveCopy(*emptyIoi);
    ASSERT_FALSE(saveRes.HasValue());
    ASSERT_EQ(CryptoErrc::kEmptyContainer, saveRes.Error());
}

TEST(KeyStorageProvider, SaveCopy_ContentRestrictions_TypeNotMatching)
{
    /* prepare the target key slot */
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    ara::core::InstanceSpecifier targetKeySlotISpec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey");
    auto targetKeySlot = ksp->LoadKeySlot(targetKeySlotISpec);
    ASSERT_TRUE(targetKeySlot);

    /* prepare a crypto provider */
    const ara::core::InstanceSpecifier cryptoProviderIspec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(cryptoProviderIspec);

    /* create a volatile container */
    auto volContainer = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(volContainer);
    auto& srcIoi = (*volContainer)->GetIOInterface();

    /* Import key material into volatile container */
    /* Symmetric Key */
    /*
    "metadataVersionNumber": 0,
    "mObjectUidQwordMs": 71,
    "mObjectUidQwordLs": 7111,
    "mObjectUidVersionStamp": 71111,
    "mObjectSize": 16,
    "mObjectType": "kSymmetricKey",
    "mAlgId": "AES-128",
    "mContentAllowedUsage": 12,
    "mObjectEncoding": "raw",
    "mSessionFlag": false,
    "mObject": "5468617473206d79204b756e67204675"
    */
    ara::core::Vector<uint8_t> derEncodedObject{
        0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B, 0xC7, 0x84, 0x03,
        0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01, 0x01, 0x87, 0x01, 0x01, 0x88, 0x01,
        0x0C, 0x89, 0x01, 0x00, 0x8A, 0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73,
        0x20, 0x6D, 0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion importObject{derEncodedObject.data(), derEncodedObject.size()};
    ASSERT_TRUE(cryptoProvider->ImportPublicObject(srcIoi, importObject));

    /* copy from volatile container into target key slot */
    /* Imported Object is SymmetricKey and is tried to save to KeySlot for PrivateKeys only */
    auto saveRes = (*targetKeySlot)->SaveCopy(srcIoi);
    ASSERT_FALSE(saveRes.HasValue());
    ASSERT_EQ(CryptoErrc::kContentRestrictions, saveRes.Error());
}

/* TODO: As per AR, If the target slot is not openend writeable
    kUnreservedResource shall be returned.
    But the Target of the Operation is a KeySlot, not a IOI. When a KeySlot is opened it returns
    an IOI. So I would only epxect this kind of error when saving via an IOI not via a KeySlot.

    I would not expect, that we should need to have an open (writeable) IOI and still
    call the SaveCopy on the KeySlot object. That seems wierd from API perspective.

    What currently happens is, that if the KeySlot is not openend by any IOI writeable
    we cann succesfully import to it via the KeySlot object. But when another IOI is
    opened writeable, the KeySlot is marked as busy and we can not import into it
    via the KeySlot object (only via the writeable IOI).

    If we try to call SaveCopy on KeySlot object, and it is busy, we get a kBusyResource error.

    Thus (when not using the IOI), the KeySlot is never opened writable (from KeySlot view).
    I implemented this as follows:
        kUnreservedResource is returned, if the keyslot cannot be opened writable
    This is the case if the keyslot is already opened writeable by an IOI
*/
TEST(KeyStorageProvider, SaveCopy_UnreservedResource_KeySlotCannotBeOpenedWritable)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    ara::core::InstanceSpecifier targetKsISpec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto targetKeySlot = ksp->LoadKeySlot(targetKsISpec);
    ASSERT_TRUE(targetKeySlot);

    const ara::core::InstanceSpecifier cryptoProviderIspec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(cryptoProviderIspec);

    auto volContainer = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(volContainer);
    auto& srcIoi = (*volContainer)->GetIOInterface();

    /* Import key material into volatile container */
    /*
    "metadataVersionNumber": 0,
    "mObjectUidQwordMs": 71,
    "mObjectUidQwordLs": 7111,
    "mObjectUidVersionStamp": 71111,
    "mObjectSize": 16,
    "mObjectType": "kSymmetricKey",
    "mAlgId": "AES-128",
    "mContentAllowedUsage": 12,
    "mObjectEncoding": "raw",
    "mSessionFlag": false,
    "mObject": "5468617473206d79204b756e67204675"
    */
    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};
    ASSERT_TRUE(cryptoProvider->ImportPublicObject(srcIoi, srcObject));

    auto targetKsWriteableIoi = (*targetKeySlot)->Open(false, true);
    ASSERT_TRUE(targetKsWriteableIoi.HasValue());

    auto saveRes = (*targetKeySlot)->SaveCopy(srcIoi);
    ASSERT_FALSE(saveRes.HasValue());
    ASSERT_EQ(CryptoErrc::kBusyResource, saveRes.Error());
}

TEST(KeyStorageProvider, Clear)
{
    /* prepare the target key slot */
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    ara::core::InstanceSpecifier targetISpec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto targetKeySlot = ksp->LoadKeySlot(targetISpec);
    ASSERT_TRUE(targetKeySlot);

    ASSERT_TRUE((*targetKeySlot)->Clear().HasValue());
}

TEST(KeyStorageProvider, Export)
{
    /* key slot to be exported */
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    // The SaveCopy test must run before this
    ara::core::InstanceSpecifier keyISpec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_keyDataToWrap_symkey");
    auto keySlot = ksp->LoadKeySlot(keyISpec);
    ASSERT_TRUE(keySlot);
    auto ioi = (*keySlot)->Open(false, true);
    ASSERT_TRUE(ioi);

    /* get crypto provider and invoke export api */
    const ara::core::InstanceSpecifier wolfsslISpec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(wolfsslISpec);
    auto exported = cryptoProvider->ExportPublicObject(*(ioi.Value()));
    ASSERT_TRUE(exported);

    /* verify the result */
    /*{
        "metadataVersionNumber": 0,
        "mObjectUidQwordMs": 1,
        "mObjectUidQwordLs": 2,
        "mObjectUidVersionStamp": 0,
        "mObjectSize": 16,
        "mObjectType": "kSignature",
        "mAlgId": "AES-128",
        "mContentAllowedUsage": 12,
        "mObjectEncoding": "raw",
        "mSessionFlag": false,
        "mObject": "00112233445566778899aabbccddeeff"
    }*/
    std::string expected =
        "303081010182010183010284010085011086010487010188010c8901008a01008b1000112233445566778899aa"
        "bbccddeeff";
    ASSERT_EQ(api::utils::bytes::toHex(*exported), expected);

    /* TODO: More test cases:
        1. export a key from a slot which is not exportable
        2. export from volatile container
        3. export from empty key slot
     */
}

TEST(KeyStorageProvider, OpenErrorHandle_kInvalidUsageOrder)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    //Hardcoded Keyslot is used by UCM and QT app.
    ara::core::InstanceSpecifier privKeySlotInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ucm_VerifierPublicKey");

    auto privKeySlotResult = keyStr->LoadKeySlot(privKeySlotInstance);
    ASSERT_TRUE(privKeySlotResult) << privKeySlotResult.Error().Message();

    auto ioi = privKeySlotResult.Value()->Open(true, false);
    ASSERT_FALSE(ioi) << "want error, have value";
    ASSERT_TRUE(ioi.CheckError(CryptoErrc::kInvalidUsageOrder)) << ioi.Error().Message();
}

TEST(KeyStorageProvider, OpenErrorHandle_kBusyResource)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    //Hardcoded Keyslot is used by UCM and QT app.
    ara::core::InstanceSpecifier privKeySlotInstance(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ucm_VerifierPublicKey");

    auto privKeySlotResult = keyStr->LoadKeySlot(privKeySlotInstance);
    ASSERT_TRUE(privKeySlotResult) << privKeySlotResult.Error().Message();

    auto ioiFirst = privKeySlotResult.Value()->Open(false, true);

    auto ioi = privKeySlotResult.Value()->Open(false, true);
    ASSERT_FALSE(ioi) << "want error, have value";
    ASSERT_TRUE(ioi.CheckError(CryptoErrc::kBusyResource)) << ioi.Error().Message();
}

TEST(KeyStorageProvider, OpenErrorHandle_kModifiedResource)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    ara::core::InstanceSpecifier targetKsISpec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto targetKeySlot = ksp->LoadKeySlot(targetKsISpec);
    auto targetKeySlot2 = ksp->LoadKeySlot(targetKsISpec);
    ASSERT_TRUE(targetKeySlot);

    const ara::core::InstanceSpecifier cryptoProviderIspec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(cryptoProviderIspec);

    auto volContainer = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(volContainer);
    auto& srcIoi = (*volContainer)->GetIOInterface();

    /* Import key material into volatile container */
    /*
    "metadataVersionNumber": 0,
    "mObjectUidQwordMs": 71,
    "mObjectUidQwordLs": 7111,
    "mObjectUidVersionStamp": 71111,
    "mObjectSize": 16,
    "mObjectType": "kSymmetricKey",
    "mAlgId": "AES-128",
    "mContentAllowedUsage": 12,
    "mObjectEncoding": "raw",
    "mSessionFlag": false,
    "mObject": "5468617473206d79204b756e67204675"
    */
    ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                   0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                   0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x00, 0x8A,
                                   0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                   0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    ara::crypto::ReadOnlyMemRegion srcObject{der.data(), der.size()};
    ASSERT_TRUE(cryptoProvider->ImportPublicObject(srcIoi, srcObject));

    auto saveRes = (*targetKeySlot)->SaveCopy(srcIoi);
    ASSERT_TRUE(saveRes.HasValue());

    auto targetKsWriteableIoi = (*targetKeySlot2)->Open(false, false);
    ASSERT_FALSE(targetKsWriteableIoi.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, targetKsWriteableIoi.Error());
}

} // namespace qt
} // namespace crypto
} // namespace ara
