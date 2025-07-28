/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/crypto_provider.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

using namespace ara::crypto::cryp;
using namespace ara::crypto;
using namespace api::utils;

namespace ara
{
namespace crypto
{
namespace qt
{

namespace
{
// Configuration

// C1
const auto kC1 = api::utils::kWolfsslInstanceSpecifier;

// C2
auto kC2 = core::InstanceSpecifier{"CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key"};

// C3
const auto kC3 = "KEYWRAP/AES-128";

// C4
const auto kC4 = "AES-128";

// C5
auto kC5 = core::InstanceSpecifier{"CryptoQTExecutable/RSCP_CryptoQTUser/RP_empty_keyslot"};

// C6
const auto kC6 = util::ReadFile("import_data/txt/key_to_import.txt");

// C7
const auto kC7 = api::utils::bytes::fromHex("0011223344556677");

// C8
const auto kC8 = util::ReadFile("import_data/txt/key_to_import_too_big.txt");

// C9
const auto kC9 = "ECB/AES-128/PKCS7";

// C10
const auto kC10 = api::utils::bytes::fromHex("6bc1bee22e409f96e93d7e117393172a");

// C11
const auto kC11 = api::utils::bytes::fromHex("3ad77bb40d7a3660a89ecaf32466ef97");

// C12
const auto kC12 = api::utils::bytes::fromHex(
    "3042810100820204d28302162e8401008501208601038701078801088901008a01008b203d4017c3e843895a92b70a"
    "a74d1b7ebc9c982ccf2ec4968cc0cd55f12af4660c");

// C13
const auto kC13 = api::utils::bytes::fromHex(
    "308213b981010082080692a701a617d8f7830801ef1bb80d0be0b984010085021388860101870101880103890100"
    "8a01008b821388ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
    "ffffffffffffffffffffffffffffffffffffffffffffffffff");

const ReadOnlyMemRegion kMemRegionC13(kC13.data(), kC13.size());

} // namespace

TEST(CryptoProviderImportAPIs, QT_1)
{
    // CTS1
    auto provider = LoadCryptoProvider(kC1);
    ASSERT_TRUE(provider);

    // CTS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // CTS3
    auto keySlot = ksp->LoadKeySlot(kC2);
    ASSERT_TRUE(keySlot.HasValue()) << "Error : " << keySlot.Error().Message();

    auto ioikeySlotTS9 = keySlot.Value()->Open();
    ASSERT_TRUE(ioikeySlotTS9.HasValue()) << "Error : " << ioikeySlotTS9.Error().Message();

    auto symmKeyTS17 = provider->LoadSymmetricKey(*ioikeySlotTS9.Value());
    ASSERT_TRUE(symmKeyTS17);

    // CTS4
    auto keyWrapperAlgId = provider->ConvertToAlgId(kC3);
    ASSERT_NE(keyWrapperAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapperAlgId);
    ASSERT_TRUE(keyWrapper.HasValue()) << "Error : " << keyWrapper.Error().Message();

    const auto& keyWrapperCtx = keyWrapper.Value();

    // TS1
    auto keySlotTS8 = ksp->LoadKeySlot(kC5);
    ASSERT_TRUE(keySlotTS8.HasValue()) << "Error : " << keySlotTS8.Error().Message();

    // TS2
    auto clearRes = keySlotTS8.Value()->Clear();
    ASSERT_TRUE(clearRes.HasValue()) << "Error : " << clearRes.Error().Message();

    // TS3
    auto ioInterface = keySlotTS8.Value()->Open();
    ASSERT_TRUE(ioInterface.HasValue()) << "Error : " << ioInterface.Error().Message();

    // TS4
    ASSERT_TRUE(kC6);
    const auto kC6KeyData = api::utils::bytes::fromHex(*kC6);

    auto importSecuredRes =
        provider->ImportSecuredObject(*ioInterface.Value(), kC6KeyData, *keyWrapperCtx);
    ASSERT_TRUE(importSecuredRes.CheckError(CryptoErrc::kIncompleteArgState));

    // TS5
    auto aesAlgId = provider->ConvertToAlgId(kC4);
    ASSERT_NE(aesAlgId, kAlgIdUndefined);

    auto symmetricKey = provider->GenerateSymmetricKey(aesAlgId, kAllowKeyExporting);
    ASSERT_TRUE(symmetricKey.HasValue()) << "Error : " << symmetricKey.Error().Message();

    const auto& key = symmetricKey.Value();
    ASSERT_TRUE(key);

    // TS6
    auto setKeyRes = keyWrapperCtx->SetKey(*key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
    ASSERT_TRUE(keyWrapperCtx->IsInitialized());

    // TS7
    importSecuredRes =
        provider->ImportSecuredObject(*ioInterface.Value(), kC6KeyData, *keyWrapperCtx);
    ASSERT_TRUE(importSecuredRes.CheckError(CryptoErrc::kUnreservedResource));

    // TS8
    keySlotTS8 = ksp->LoadKeySlot(kC5);

    ASSERT_TRUE(keySlotTS8.HasValue()) << "Error : " << keySlotTS8.Error().Message();

    // TS9
    ioikeySlotTS9 = keySlotTS8.Value()->Open(false, true);
    ASSERT_TRUE(ioikeySlotTS9.HasValue()) << "Error : " << ioikeySlotTS9.Error().Message();

    // TS10
    importSecuredRes =
        provider->ImportSecuredObject(*ioikeySlotTS9.Value(), kC6KeyData, *keyWrapperCtx);
    ASSERT_TRUE(importSecuredRes.CheckError(CryptoErrc::kIncompatibleObject));

    // TS11
    setKeyRes = keyWrapperCtx->SetKey(*symmKeyTS17.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    // TS12
    ASSERT_TRUE(keyWrapperCtx->IsInitialized());
    importSecuredRes = provider->ImportSecuredObject(*ioikeySlotTS9.Value(), kC7, *keyWrapperCtx);
    ASSERT_FALSE(importSecuredRes.HasValue()) << "Value not an Error ! ";
    ASSERT_TRUE(importSecuredRes.CheckError(CryptoErrc::kUnexpectedValue))
        << "Error : " << importSecuredRes.Error().Message();

    // TS13
    importSecuredRes = provider->ImportSecuredObject(*ioikeySlotTS9.Value(),
                                                     kC6KeyData,
                                                     *keyWrapperCtx,
                                                     false,
                                                     CryptoObjectType::kPrivateKey);
    ASSERT_TRUE(importSecuredRes.CheckError(CryptoErrc::kBadObjectType));

    // TS14
    ASSERT_TRUE(kC8);
    const auto kC8KeyData = api::utils::bytes::fromHex(*kC8);

    importSecuredRes =
        provider->ImportSecuredObject(*ioikeySlotTS9.Value(), kC8KeyData, *keyWrapperCtx);
    ASSERT_TRUE(importSecuredRes.CheckError(CryptoErrc::kInsufficientCapacity))
        << "Error : " << importSecuredRes.Error().Message();

    // TS15
    importSecuredRes =
        provider->ImportSecuredObject(*ioikeySlotTS9.Value(), kC6KeyData, *keyWrapperCtx);
    ASSERT_TRUE(importSecuredRes.HasValue()) << "Error : " << importSecuredRes.Error().Message();

    // TS16
    auto keySlotEmptyTS16 = ksp->LoadKeySlot(kC5);
    ASSERT_TRUE(keySlotEmptyTS16.HasValue()) << "Error : " << keySlotEmptyTS16.Error().Message();

    auto ioInterfaceTS16 = keySlotEmptyTS16.Value()->Open(false, false);
    ASSERT_TRUE(ioInterfaceTS16.HasValue()) << "Error : " << ioInterfaceTS16.Error().Message();

    // TS17
    symmKeyTS17 = provider->LoadSymmetricKey(*ioInterfaceTS16.Value());
    ASSERT_TRUE(symmKeyTS17.HasValue()) << "Error : " << symmKeyTS17.Error().Message();

    // TS18
    auto ecbAlgId = provider->ConvertToAlgId(kC9);
    ASSERT_NE(ecbAlgId, kAlgIdUndefined);

    auto blockCipher = provider->CreateSymmetricBlockCipherCtx(ecbAlgId);
    ASSERT_TRUE(blockCipher.HasValue()) << "Error :" << blockCipher.Error().Message();

    const auto& blockCipherCtx = blockCipher.Value();
    ASSERT_TRUE(blockCipherCtx);

    setKeyRes = blockCipherCtx->SetKey(*symmKeyTS17.Value());
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    // TS19
    auto cipherText = blockCipherCtx->ProcessBlock(kC10);
    ASSERT_TRUE(cipherText.HasValue());

    // TS20
    ASSERT_EQ(cipherText->size(), kC11.size());

    ASSERT_TRUE(api::utils::bytes::eq(cipherText.Value(), kC11));
    {
        auto res = keySlotEmptyTS16.Value()->Clear();
        ASSERT_TRUE(res) << res.Error().Message();
    }
}

TEST(CryptoProviderImportAPIs, QT_2)
{
    // CTS1
    auto provider = LoadCryptoProvider(kC1);
    ASSERT_TRUE(provider);

    // CTS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    {
        // TS1
        auto keySlotEmpty = ksp->LoadKeySlot(kC5);
        ASSERT_TRUE(keySlotEmpty.HasValue()) << "Error : " << keySlotEmpty.Error().Message();

        // TS2
        auto clearRes = keySlotEmpty.Value()->Clear();
        ASSERT_TRUE(clearRes.HasValue()) << "Error : " << clearRes.Error().Message();

        // TS3
        auto ioInterface = keySlotEmpty.Value()->Open(false, false);
        ASSERT_TRUE(ioInterface.HasValue()) << "Error : " << ioInterface.Error().Message();

        // TS4
        auto importPublicObjRes = provider->ImportPublicObject(*ioInterface.Value(), kC12);
        ASSERT_FALSE(importPublicObjRes.HasValue()) << "Value not an error !";
        ASSERT_TRUE(importPublicObjRes.CheckError(CryptoErrc::kUnreservedResource))
            << "Error : " << importPublicObjRes.Error().Message();
    }

    {
        // TS5
        auto keySlot = ksp->LoadKeySlot(kC5);
        ASSERT_TRUE(keySlot.HasValue()) << "Error : " << keySlot.Error().Message();

        // TS6
        auto ioInterface = keySlot.Value()->Open(false, true);
        ASSERT_TRUE(ioInterface.HasValue()) << "Error : " << ioInterface.Error().Message();

        // TS7
        auto importPublicObjRes = provider->ImportPublicObject(*ioInterface.Value(), kC7);
        ASSERT_FALSE(importPublicObjRes.HasValue()) << "Value not an Error ! ";
        ASSERT_TRUE(importPublicObjRes.CheckError(CryptoErrc::kUnexpectedValue))
            << "Error : " << importPublicObjRes.Error().Message();

        // TS8
        importPublicObjRes =
            provider->ImportPublicObject(*ioInterface.Value(), kC12, CryptoObjectType::kPrivateKey);
        ASSERT_FALSE(importPublicObjRes.HasValue()) << "Value not an Error ! ";
        ASSERT_TRUE(importPublicObjRes.CheckError(CryptoErrc::kBadObjectType))
            << "Error : " << importPublicObjRes.Error().Message();

        // TS9
        importPublicObjRes = provider->ImportPublicObject(*ioInterface.Value(), kMemRegionC13);
        ASSERT_FALSE(importPublicObjRes.HasValue()) << "Value not an Error ! ";
        ASSERT_TRUE(importPublicObjRes.CheckError(CryptoErrc::kInsufficientCapacity))
            << "Error : " << importPublicObjRes.Error().Message();

        // TS10
        importPublicObjRes = provider->ImportPublicObject(*ioInterface.Value(), kC12);
        ASSERT_TRUE(importPublicObjRes.HasValue())
            << "Error :" << importPublicObjRes.Error().Message();
    }

    {
        // TS11
        auto keySlot = ksp->LoadKeySlot(kC5);
        ASSERT_TRUE(keySlot.HasValue()) << "Error : " << keySlot.Error().Message();

        // T12
        const auto contentProps = keySlot.Value()->GetContentProps();
        ASSERT_TRUE(contentProps) << "Error : " << contentProps.Error().Message();

        ASSERT_EQ(contentProps->mContentAllowedUsage, kAllowVerification);
        ASSERT_EQ(contentProps->mAlgId, KeyAlgId::kEd25519);
        ASSERT_EQ(contentProps->mObjectSize, 32);
        ASSERT_EQ(contentProps->mObjectType, CryptoObjectType::kPublicKey);

        CryptoObjectUid expectedObjectUid{};
        CryptoObjectUid objectUid{};
        Uuid uuid{};
        uuid.mQwordMs = 1234;
        uuid.mQwordLs = 5678;

        objectUid.mGeneratorUid = uuid;
        objectUid.mVersionStamp = 0;

        expectedObjectUid = objectUid;
        ASSERT_TRUE(contentProps->mObjectUid == expectedObjectUid);

        // TS13
        {
            auto res = keySlot.Value()->Clear();
            ASSERT_TRUE(res) << res.Error().Message();
        }
    }
}

} // namespace qt
} // namespace crypto
} // namespace ara
