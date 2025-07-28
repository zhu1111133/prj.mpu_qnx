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
const auto kInstanceSpecifier = api::utils::kWolfsslInstanceSpecifier;

// C2
const std::string kKeySlot1 = "master/symmetric/key";

// C3
#define KEYWRAP_AES_ALGID "KEYWRAP/AES-128"

// C4
#define AES_ALGID "AES-128"

// C5
const std::string kKeySlot2 = "cp/load/empty";

// C6
const auto kKeyData21 = util::ReadFile("import_data/txt/key_to_import.txt");

// C7
const std::vector<uint8_t> kPlainTextC7 = api::utils::bytes::fromHex("0011223344556677");

const ReadOnlyMemRegion kMemRegionC7(kPlainTextC7.data(), kPlainTextC7.size());

// C8
const auto kKeyData23 = util::ReadFile("import_data/txt/key_to_import_too_big.txt");

// C9
#define ECB_AES_ALGID "ECB/AES-128/PKCS7"

// C10
const std::vector<uint8_t> kPlainTextC10 =
    api::utils::bytes::fromHex("6bc1bee22e409f96e93d7e117393172a");

const ReadOnlyMemRegion kMemRegionC10(kPlainTextC10.data(), kPlainTextC10.size());

// C11
const std::vector<uint8_t> kCipherTextC11 =
    api::utils::bytes::fromHex("3ad77bb40d7a3660a89ecaf32466ef97");

const ReadOnlyMemRegion kMemRegionC11(kCipherTextC11.data(), kCipherTextC11.size());

// C12
const std::vector<uint8_t> kPlainTextC12 = api::utils::bytes::fromHex(
    "303e81010082080692a701a617d8f7830801ef1bb80d0be0b98401008501108601018701018801038901008a0100"
    "8b102b7e151628aed2a6abf7158809cf4f3c");

const ReadOnlyMemRegion kMemRegionC12(kPlainTextC12.data(), kPlainTextC12.size());

// C13
const std::vector<uint8_t> kPlainTextC13 = api::utils::bytes::fromHex(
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

const ReadOnlyMemRegion kMemRegionC13(kPlainTextC13.data(), kPlainTextC13.size());

} // namespace

/*
|  CTS1) Load crypto provider using InstanceSpecifier from C1)
|  CTS2) Load key storage provider
|  CTS3) LoadKeySlot from C2), open it and load the SymmetricKey from it
|  CTS4) CreateSymmetricKeyWrapperCtx with C3) using CryptoProvider from CTS1)
*/

TEST(CryptoProviderImportAPIs, QT_1)
{
    // CTS1
    auto provider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(provider);

    // CTS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // CTS3
    auto instaceSpecifier = new core::InstanceSpecifier{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key"};

    auto keySlot = ksp->LoadKeySlot(*instaceSpecifier);
    ASSERT_TRUE(keySlot.HasValue()) << "Error : " << keySlot.Error().Message();

    auto ioikeySlotTS9 = keySlot.Value()->Open();
    ASSERT_TRUE(ioikeySlotTS9.HasValue()) << "Error : " << ioikeySlotTS9.Error().Message();

    auto symmKeyTS17 = provider->LoadSymmetricKey(*ioikeySlotTS9.Value());
    ASSERT_TRUE(symmKeyTS17);

    // CTS4
    auto keyWrapperAlgId = provider->ConvertToAlgId(KEYWRAP_AES_ALGID);
    ASSERT_NE(keyWrapperAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapperAlgId);
    ASSERT_TRUE(keyWrapper.HasValue()) << "Error : " << keyWrapper.Error().Message();

    auto& keyWrapperCtx = keyWrapper.Value();

    // TS1
    auto instaceSpecifierEmpty = new core::InstanceSpecifier{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_empty_keyslot"};

    auto keySlotTS8 = ksp->LoadKeySlot(*instaceSpecifierEmpty);
    ASSERT_TRUE(keySlotTS8.HasValue()) << "Error : " << keySlotTS8.Error().Message();

    // TS2
    auto clearRes = keySlotTS8.Value()->Clear();
    ASSERT_TRUE(clearRes.HasValue()) << "Error : " << clearRes.Error().Message();

    // TS3
    auto ioInterface = keySlotTS8.Value()->Open();
    ASSERT_TRUE(ioInterface.HasValue()) << "Error : " << ioInterface.Error().Message();

    // TS4
    ASSERT_TRUE(kKeyData21);
    const auto kC6KeyData = api::utils::bytes::fromHex(*kKeyData21);

    auto importSecuredRes =
        provider->ImportSecuredObject(*ioInterface.Value(), kC6KeyData, *keyWrapperCtx);
    ASSERT_TRUE(importSecuredRes.CheckError(CryptoErrc::kIncompleteArgState));

    // TS5
    auto aesAlgId = provider->ConvertToAlgId(AES_ALGID);
    ASSERT_NE(aesAlgId, kAlgIdUndefined);

    auto symmetricKey = provider->GenerateSymmetricKey(aesAlgId, kAllowKeyExporting);
    ASSERT_TRUE(symmetricKey.HasValue()) << "Error : " << symmetricKey.Error().Message();

    auto& key = symmetricKey.Value();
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
    keySlotTS8 = ksp->LoadKeySlot(*instaceSpecifierEmpty);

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
    importSecuredRes =
        provider->ImportSecuredObject(*ioikeySlotTS9.Value(), kPlainTextC7, *keyWrapperCtx);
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
    ASSERT_TRUE(kKeyData23);
    const auto kC8KeyData = api::utils::bytes::fromHex(*kKeyData23);

    importSecuredRes =
        provider->ImportSecuredObject(*ioikeySlotTS9.Value(), kC8KeyData, *keyWrapperCtx);
    ASSERT_TRUE(importSecuredRes.CheckError(CryptoErrc::kInsufficientCapacity))
        << "Error : " << importSecuredRes.Error().Message();

    // TS15
    importSecuredRes =
        provider->ImportSecuredObject(*ioikeySlotTS9.Value(), kC6KeyData, *keyWrapperCtx);
    ASSERT_TRUE(importSecuredRes.HasValue()) << "Error : " << importSecuredRes.Error().Message();

    // TS16
    auto keySlotEmptyTS16 = ksp->LoadKeySlot(*instaceSpecifierEmpty);
    ASSERT_TRUE(keySlotEmptyTS16.HasValue()) << "Error : " << keySlotEmptyTS16.Error().Message();

    auto ioInterfaceTS16 = keySlotEmptyTS16.Value()->Open(false, false);
    ASSERT_TRUE(ioInterfaceTS16.HasValue()) << "Error : " << ioInterfaceTS16.Error().Message();

    // TS17
    symmKeyTS17 = provider->LoadSymmetricKey(*ioInterfaceTS16.Value());
    ASSERT_TRUE(symmKeyTS17.HasValue()) << "Error : " << symmKeyTS17.Error().Message();

    // TS18
    auto ecbAlgId = provider->ConvertToAlgId(ECB_AES_ALGID);
    ASSERT_NE(ecbAlgId, kAlgIdUndefined);

    auto blockCipher = provider->CreateSymmetricBlockCipherCtx(ecbAlgId);
    ASSERT_TRUE(blockCipher.HasValue()) << "Error :" << blockCipher.Error().Message();

    auto& blockCipherCtx = blockCipher.Value();
    ASSERT_TRUE(blockCipherCtx);

    setKeyRes = blockCipherCtx->SetKey(*symmKeyTS17.Value());
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    // TS19
    auto cipherText = blockCipherCtx->ProcessBlock(kPlainTextC10);
    ASSERT_TRUE(cipherText.HasValue());

    // TS20
    ASSERT_EQ(cipherText->size(), kMemRegionC11.size());

    ASSERT_TRUE(
        api::utils::bytes::eq(reinterpret_cast<const std::uint8_t*>(cipherText.Value().data()),
                              cipherText.Value().size(),
                              kMemRegionC11.data(),
                              kMemRegionC11.size()));
    {
        auto res = keySlotEmptyTS16.Value()->Clear();
        ASSERT_TRUE(res) << res.Error().Message();
    }
}

TEST(CryptoProviderImportAPIs, QT_2)
{
    // CTS1
    auto provider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(provider);

    // CTS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // CTS3
    auto instaceSpecifier = new core::InstanceSpecifier{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key"};

    auto keySlot = ksp->LoadKeySlot(*instaceSpecifier);
    ASSERT_TRUE(keySlot.HasValue()) << "Error : " << keySlot.Error().Message();

    auto ioikeySlot = keySlot.Value()->Open();
    ASSERT_TRUE(ioikeySlot.HasValue()) << "Error : " << ioikeySlot.Error().Message();

    auto symmKey = provider->LoadSymmetricKey(*ioikeySlot.Value());
    ASSERT_TRUE(symmKey);

    // CTS4
    auto keyWrapperAlgId = provider->ConvertToAlgId(KEYWRAP_AES_ALGID);
    ASSERT_NE(keyWrapperAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapperAlgId);
    ASSERT_TRUE(keyWrapper.HasValue()) << "Error : " << keyWrapper.Error().Message();

    // TS1
    auto instaceSpecifierEmpty = new core::InstanceSpecifier{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_empty_keyslot"};

    auto keySlotEmpty = ksp->LoadKeySlot(*instaceSpecifierEmpty);
    ASSERT_TRUE(keySlotEmpty.HasValue()) << "Error : " << keySlotEmpty.Error().Message();

    // TS2
    auto clearRes = keySlotEmpty.Value()->Clear();
    ASSERT_TRUE(clearRes.HasValue()) << "Error : " << clearRes.Error().Message();

    // TS3
    auto ioInterface = keySlotEmpty.Value()->Open(false, false);
    ASSERT_TRUE(ioInterface.HasValue()) << "Error : " << ioInterface.Error().Message();

    // TS4
    auto importPublicObjRes = provider->ImportPublicObject(*ioInterface.Value(), kMemRegionC12);
    ASSERT_FALSE(importPublicObjRes.HasValue()) << "Value not an error !";
    ASSERT_TRUE(importPublicObjRes.CheckError(CryptoErrc::kUnreservedResource))
        << "Error : " << importPublicObjRes.Error().Message();

    // TS5
    auto keySlotTS5 = ksp->LoadKeySlot(*instaceSpecifierEmpty);
    ASSERT_TRUE(keySlotTS5.HasValue()) << "Error : " << keySlotTS5.Error().Message();

    // TS6
    auto ioInterfaceTS6 = keySlotTS5.Value()->Open(false, true);
    ASSERT_TRUE(ioInterfaceTS6.HasValue()) << "Error : " << ioInterface.Error().Message();

    // TS7
    importPublicObjRes = provider->ImportPublicObject(*ioInterfaceTS6.Value(), kMemRegionC7);
    ASSERT_FALSE(importPublicObjRes.HasValue()) << "Value not an Error ! ";
    ASSERT_TRUE(importPublicObjRes.CheckError(CryptoErrc::kUnexpectedValue))
        << "Error : " << importPublicObjRes.Error().Message();

    // TS8
    importPublicObjRes = provider->ImportPublicObject(*ioInterfaceTS6.Value(),
                                                      kMemRegionC12,
                                                      CryptoObjectType::kPrivateKey);
    ASSERT_FALSE(importPublicObjRes.HasValue()) << "Value not an Error ! ";
    ASSERT_TRUE(importPublicObjRes.CheckError(CryptoErrc::kBadObjectType))
        << "Error : " << importPublicObjRes.Error().Message();

    // TS9
    importPublicObjRes = provider->ImportPublicObject(*ioInterfaceTS6.Value(), kMemRegionC13);
    ASSERT_FALSE(importPublicObjRes.HasValue()) << "Value not an Error ! ";
    ASSERT_TRUE(importPublicObjRes.CheckError(CryptoErrc::kInsufficientCapacity))
        << "Error : " << importPublicObjRes.Error().Message();

    // TS10
    importPublicObjRes = provider->ImportPublicObject(*ioInterfaceTS6.Value(), kMemRegionC12);
    ASSERT_TRUE(importPublicObjRes.HasValue()) << "Error :" << importPublicObjRes.Error().Message();

    // TS11
    auto keySlotTS11 = ksp->LoadKeySlot(*instaceSpecifierEmpty);
    ASSERT_TRUE(keySlotTS11.HasValue()) << "Error : " << keySlotTS11.Error().Message();

    auto ioInterfaceTS11 = keySlotTS11.Value()->Open();
    ASSERT_TRUE(ioInterfaceTS11.HasValue()) << "Error : " << ioInterfaceTS11.Error().Message();

    // TS12
    auto symmKeyTS12 = provider->LoadSymmetricKey(*ioInterfaceTS11.Value());
    ASSERT_TRUE(symmKeyTS12.HasValue()) << "Error : " << symmKeyTS12.Error().Message();

    // TS13
    auto ecbAlgId = provider->ConvertToAlgId(ECB_AES_ALGID);
    ASSERT_NE(ecbAlgId, kAlgIdUndefined);

    auto blockCipher = provider->CreateSymmetricBlockCipherCtx(ecbAlgId);
    ASSERT_TRUE(blockCipher.HasValue());

    auto& blockCipherCtx = blockCipher.Value();
    ASSERT_TRUE(blockCipherCtx);

    auto setKeyRes = blockCipherCtx->SetKey(*symmKeyTS12.Value());
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
    ASSERT_TRUE(blockCipherCtx->IsInitialized());

    // TS14
    auto cipherText = blockCipherCtx->ProcessBlock(kMemRegionC10);
    ASSERT_TRUE(cipherText.HasValue()) << "Error : " << cipherText.Error().Message();

    // TS15
    ASSERT_EQ(cipherText->size(), kMemRegionC11.size());

    ASSERT_TRUE(
        api::utils::bytes::eq(reinterpret_cast<const std::uint8_t*>(cipherText.Value().data()),
                              cipherText.Value().size(),
                              kMemRegionC11.data(),
                              kMemRegionC11.size()));

    {
        auto res = keySlotTS11.Value()->Clear();
        ASSERT_TRUE(res) << res.Error().Message();
    }
}

} // namespace qt
} // namespace crypto
} // namespace ara
