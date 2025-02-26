#include "AlgId.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{

using namespace api::utils;

namespace
{
const int kCurve25519Keysize = 32;
}

TEST(CrypCryptoProvider, AcquireObjectId)
{
    // (1) Prepare the provider
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    // (2) Prepare required context(s)
    const auto ctxAlgId = cryptoProvider->ConvertToAlgId("CBC/AES-128/PKCS7");
    auto streamCipher = cryptoProvider->CreateStreamCipherCtx(ctxAlgId).Value();
    auto rng = cryptoProvider->CreateRandomGeneratorCtx().Value();

    // (4)Generate a key
    const auto keyAlgId = cryptoProvider->ConvertToAlgId("AES-128");
    auto symmKeyEncryptRes = cryptoProvider->GenerateSymmetricKey(keyAlgId, kAllowDataEncryption);
    ASSERT_TRUE(symmKeyEncryptRes) << symmKeyEncryptRes.Error().Message();
    auto& symmKeyEncrypt = symmKeyEncryptRes.Value();

    // (5)Acquire object ID
    bool isObjValid = !symmKeyEncrypt->GetObjectId().mCouid.IsNil();
    ASSERT_TRUE(isObjValid);
}

TEST(CrypCryptoProvider, CryptoProviders)
{
    // Wolfsll crypto provider
    auto wolfsslCryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(wolfsslCryptoProvider);

    // Any other crypto provider is not valid
    auto wrongCryptoProvider = LoadCryptoProvider(ara::core::InstanceSpecifier{"dummy"});
    ASSERT_FALSE(wrongCryptoProvider);
}

TEST(CrypCryptoProvider, PrivateKeysWithRng)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto algId = cryptoProvider->ConvertToAlgId("RSA-2048");

    auto rng = cryptoProvider->CreateRandomGeneratorCtx().Value();

    // Generate Private/Public key in RNG context
    auto privateKeyRes = cryptoProvider->GeneratePrivateKey(algId, kAllowSignature);
    ASSERT_TRUE(privateKeyRes) << privateKeyRes.Error().Message();
    auto& privateKey = privateKeyRes.Value();
    ASSERT_TRUE(privateKey);

    auto publicKey = privateKey->GetPublicKey();
    ASSERT_TRUE(publicKey);

    // Generate Elliptic Private/Public key with no RNG context
    algId = cryptoProvider->ConvertToAlgId("CURVE25519");

    auto ellipticKeyRes = cryptoProvider->GeneratePrivateKey(algId, kAllowKeyAgreement);
    ASSERT_TRUE(ellipticKeyRes) << ellipticKeyRes.Error().Message();
    auto& ellipticKey = ellipticKeyRes.Value();
    ASSERT_TRUE(ellipticKey);
}

TEST(CrypCryptoProvider, GenerateSecredSeed)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    auto algId = cryptoProvider->ConvertToAlgId("CURVE25519");

    auto seedRes = cryptoProvider->GenerateSeed(algId, kAllowPrototypedOnly);
    ASSERT_TRUE(seedRes) << seedRes.Error().Message();
    auto& seed = seedRes.Value();
    ASSERT_TRUE(seed);

    std::size_t size = seed->GetPayloadSize();
    CLOG_INFO("generateSecredSeed size = %zu", size);
}

TEST(CrypCryptoProvider, InvalidAlgForCryObj)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    // Test wrong symmetric ky generation
    auto invalidAlgId = cryptoProvider->ConvertToAlgId("WRONG");
    CLOG_INFO("invalidAlgId = %lu", invalidAlgId);

    auto nullSymmKey = cryptoProvider->GenerateSymmetricKey(invalidAlgId, kAllowDataEncryption);
    ASSERT_TRUE(nullSymmKey.CheckError(CryptoErrc::kUnknownIdentifier));

    // Test wrong symmetric ky generation
    auto nullPrivKey = cryptoProvider->GeneratePrivateKey(invalidAlgId, kAllowDataEncryption);
    ASSERT_TRUE(nullPrivKey.CheckError(CryptoErrc::kUnknownIdentifier));

    // Test wrong symmetric ky generation
    auto nullSeed = cryptoProvider->GenerateSeed(invalidAlgId, kAllowDataEncryption);
    ASSERT_TRUE(nullSeed.CheckError(CryptoErrc::kUnknownIdentifier));
}

TEST(CrypCryptoProvider, GenerateSignature)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    auto keyAlgId = cryptoProvider->ConvertToAlgId("AES-128");
    auto signAlgId = cryptoProvider->ConvertToAlgId("GMAC/AES-128");

    auto symmKeyRes = cryptoProvider->GenerateSymmetricKey(keyAlgId, kAllowSignature);
    ASSERT_TRUE(symmKeyRes) << symmKeyRes.Error().Message();
    auto& symmKey = symmKeyRes.Value();
    ASSERT_TRUE(symmKey);

    const std::uint8_t value[16] = {0};

    auto signatureRes = cryptoProvider->CreateSignature(signAlgId, value, *symmKey);
    ASSERT_TRUE(signatureRes) << signatureRes.Error().Message();
    auto& signature = signatureRes.Value();
    ASSERT_TRUE(signature);
}

TEST(CrypCryptoProvider, CreateHashDigest)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto hashAlgId = cryptoProvider->ConvertToAlgId("SHA-1");

    const std::vector<std::uint8_t> invalidDigest{0x00, 0x01, 0x02, 0x03, 0x04};

    const std::vector<std::uint8_t> digest{
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x00, 0x01,
        0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x00, 0x01, 0x02, 0x03,
    };

    auto res = cryptoProvider->CreateHashDigest(hashAlgId, invalidDigest);
    ASSERT_TRUE(res.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));

    res = cryptoProvider->CreateHashDigest(hashAlgId, digest);
    ASSERT_TRUE(res) << res.Error().Message();

    auto& sig = res.Value();

    CLOG_INFO("hash alg: %lu", sig->GetHashAlgId());
    CLOG_INFO("payload size: %zu", sig->GetPayloadSize());

    auto objId = sig->GetObjectId();
    CLOG_INFO("obj id: {%d, {%lu:%lu, %lu}}",
              (int)objId.mCOType,
              objId.mCouid.mGeneratorUid.mQwordMs,
              objId.mCouid.mGeneratorUid.mQwordLs,
              objId.mCouid.mVersionStamp);
}

class CrypCryptoProviderSHE : public ::testing::Test
{
protected:
    static constexpr auto kAuthKeyIspec =
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_SHE_Master";
    static constexpr auto kTargetKeyIspec =
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_SHE_Key1";

    cryp::CryptoProvider::Uptr mProvider;
    keys::KeyStorageProvider::Uptr mKsp;

    void SetUp() override
    {
        mProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
        ASSERT_TRUE(mProvider);

        mKsp = LoadKeyStorageProvider();
        ASSERT_TRUE(mKsp);
    }

    void updateKey(ReadOnlyMemRegion input, ReadOnlyMemRegion expectedOutput = {})
    {
        auto algId = mProvider->ConvertToAlgId("SHE/LOAD-KEY");
        ASSERT_TRUE(algId == CtxAlgId::SHE_LOAD_KEY);

        // Used for auth
        ara::core::InstanceSpecifier ksIs{kAuthKeyIspec}; // /SHE/MASTER-ECU-Key
        auto ks = mKsp->LoadKeySlot(ksIs);
        ASSERT_TRUE(ks);

        auto ioi = ks.Value()->Open(false, false);
        ASSERT_TRUE(ioi);

        // Key to be updated
        ara::core::InstanceSpecifier targetIs{kTargetKeyIspec}; // /SHE/Key1
        auto targetKs = mKsp->LoadKeySlot(targetIs);
        ASSERT_TRUE(targetKs);
        auto targetIoi = targetKs.Value()->Open(false, true);
        ASSERT_TRUE(targetIoi);

        auto symmKey = mProvider->LoadSymmetricKey(*ioi.Value());
        ASSERT_TRUE(symmKey);
        auto ctx = mProvider->CreateSymmetricKeyWrapperCtx(algId);
        ASSERT_TRUE(ctx);

        {
            auto res = ctx.Value()->SetKey(*symmKey.Value(), CryptoTransform::kDecrypt);
            ASSERT_TRUE(res) << res.Error().Message();
        }

        auto res = mProvider->ImportSecuredObject(*targetIoi.Value(), input, *ctx.Value());
        ASSERT_TRUE(res);

        if (!expectedOutput.empty())
        {
            ASSERT_TRUE(bytes::eq(*res.Value(), expectedOutput));
        }
    }
};

TEST_F(CrypCryptoProviderSHE, UpdateKeyWithTestVectorsFromSpec)
{
    const auto input = bytes::fromHex(
        "00000000000000000000000000000141"                                 // M1
        "2b111e2d93f486566bcbba1d7f7a9797c94643b050fc5d4d7de14cff682203c3" // M2
        "b9d745e5ace7d41860bc63c2b9f5bb46"                                 // M3
    );
    ASSERT_EQ(input.size(), 64);

    const auto expectedOutput = bytes::fromHex(
        "00000000000000000000000000000141b472e8d8727d70d57295e74849a27917" // M4
        "820d8d95dc11b4668878160cb2a4e23e"                                 // M5
    );
    ASSERT_EQ(expectedOutput.size(), 48);

    updateKey(input, expectedOutput);
}

TEST_F(CrypCryptoProviderSHE, UpdateKeyThenECB)
{
    // Inputs:
    /*
{
  "uid": "000000000000000000000000000001",
  "authkey_id": 1,
  "authkey": "000102030405060708090a0b0c0d0e0f",
  "key_id": 4,
  "key": "2b7e151628aed2a6abf7158809cf4f3c",
  "counter": 1,
  "flags": {
    "WRITE_PROTECTION": false,
    "BOOT_PROTECTION": false,
    "DEBUGGER_PROTECTION": false,
    "KEY_USAGE": false,
    "WILDCARD": false
  }
}
     */
    const auto input = bytes::fromHex(
        "00000000000000000000000000000141"                                 // M1
        "2b111e2d93f486566bcbba1d7f7a979739e27808d7131bc6eb0abfcec98d5686" // M2
        "3804ead265dd11cacf56ca4236ac7025"                                 // M3
    );
    ASSERT_EQ(input.size(), 64);

    updateKey(input);

    auto ctx = mProvider->CreateSymmetricBlockCipherCtx(CtxAlgId::ECB_AES_128_PKCS7);
    ASSERT_TRUE(ctx) << ctx.Error().Message();

    auto key = util::LoadKeyFromInstance<cryp::SymmetricKey>(*mProvider, *mKsp, kTargetKeyIspec);
    ASSERT_TRUE(key) << key.Error().Message();

    auto res = ctx.Value()->SetKey(*key.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(res) << res.Error().Message();

    const auto plaintext = bytes::fromHex("6bc1bee22e409f96e93d7e117393172a");
    auto ciphertext = ctx.Value()->ProcessBlock(plaintext);
    ASSERT_TRUE(ciphertext) << ciphertext.Error().Message();

    const auto expectedCiphertext = bytes::fromHex("3ad77bb40d7a3660a89ecaf32466ef97");
    ASSERT_TRUE(bytes::eq(*ciphertext, expectedCiphertext))
        << "expected = " << bytes::toHex(expectedCiphertext) << "\n"
        << "have     = " << bytes::toHex(*ciphertext);
}

TEST_F(CrypCryptoProviderSHE, UpdateKeyThenCMAC)
{
    /* Inputs:
{
  "uid": "000000000000000000000000000001",
  "authkey_id": 1,
  "authkey": "000102030405060708090a0b0c0d0e0f",
  "key_id": 4,
  "key": "2b7e151628aed2a6abf7158809cf4f3c",
  "counter": 1,
  "flags": {
    "WRITE_PROTECTION": false,
    "BOOT_PROTECTION": false,
    "DEBUGGER_PROTECTION": false,
    "KEY_USAGE": true,
    "WILDCARD": false
  }
}
     */
    const auto input = bytes::fromHex(
        "00000000000000000000000000000141"                                 // M1
        "74c3a812bf192a6b52d89d79d9b04ac82043683083b77f01565e620d1513083d" // M2
        "f686aa6c7a97ba355e5a22a240189e68"                                 // M3
    );
    ASSERT_EQ(input.size(), 64);

    updateKey(input);

    auto ctx = mProvider->CreateMessageAuthCodeCtx(CtxAlgId::CMAC_AES_128);
    ASSERT_TRUE(ctx) << ctx.Error().Message();

    auto targetKey =
        util::LoadKeyFromInstance<cryp::SymmetricKey>(*mProvider, *mKsp, kTargetKeyIspec);
    ASSERT_TRUE(targetKey) << targetKey.Error().Message();

    {
        auto res = ctx.Value()->SetKey(*targetKey.Value(), CryptoTransform::kMacGenerate);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    {
        auto res = ctx.Value()->Start();
        ASSERT_TRUE(res) << res.Error().Message();
    }

    const auto msg = bytes::fromHex("6bc1bee22e409f96e93d7e117393172a");
    {
        auto res = ctx.Value()->Update(msg);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    {
        auto res = ctx.Value()->Finish();
        ASSERT_TRUE(res) << res.Error().Message();
    }

    auto digest = ctx.Value()->GetDigest();
    ASSERT_TRUE(digest) << digest.Error().Message();

    const auto expectedDigest = bytes::fromHex("070a16b46b4d4144f79bdd9dd04a287c");
    ASSERT_TRUE(bytes::eq(*digest, expectedDigest))
        << "expected = " << bytes::toHex(expectedDigest) << "\n"
        << "have     = " << bytes::toHex(*digest);
}

TEST(CrypCryptoProvider, ImportExportSecuredObj)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    //********************************
    // Create Symmetric key wrapper, set the key for wrapping and generated the other key
    // for transportation
    auto algId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");

    auto symmKeyWrapper = cryptoProvider->CreateSymmetricKeyWrapperCtx(algId).Value();

    // Master key use for wrap
    auto masterKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    ASSERT_TRUE(masterKey);

    symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kDecrypt);

    // Key to be wrapped
    auto keyToWrap = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_wrap_symmetric_key");
    ASSERT_TRUE(keyToWrap);

    // Export Secured Object usecase
    auto securedExportObjRes =
        cryptoProvider->ExportSecuredObject(*keyToWrap.Value(), *symmKeyWrapper);
    ASSERT_TRUE(securedExportObjRes) << securedExportObjRes.Error().Message();
    auto& securedExportObj = securedExportObjRes.Value();

    ASSERT_NE(securedExportObj.size(), 0);

    CLOG_INFO("securedExportObj->size() = %zu", securedExportObj.size());
    CLOG_INFO("securedExportObj: %s", bytes::toHex(securedExportObj).c_str());

    ReadOnlyMemRegion serializedKey(reinterpret_cast<const std::uint8_t*>(securedExportObj.data()),
                                    securedExportObj.size());

    auto container = cryptoProvider->AllocVolatileContainer().Value();

    auto& importKey = container->GetIOInterface();
    auto importRes =
        cryptoProvider->ImportSecuredObject(importKey, serializedKey, *symmKeyWrapper, true);
    ASSERT_TRUE(importRes.HasValue()) << importRes.Error().Message();

    ASSERT_NE(importKey.GetPayloadSize(), 0);

    CLOG_INFO(" GetPrimitiveId = %lu", importKey.GetPrimitiveId());
    CLOG_INFO(" GetAllowedUsage = %u", importKey.GetAllowedUsage());
    CLOG_INFO(" GetPayloadSize = %zu", importKey.GetPayloadSize());
    CLOG_INFO(" GetCryptoObjectType = %d", (int)importKey.GetCryptoObjectType());
    CLOG_INFO(" IsVolatile = %d", importKey.IsVolatile());

    ASSERT_EQ(importKey.GetCryptoObjectType(), keyToWrap.Value()->GetObjectId().mCOType);
    ASSERT_EQ(importKey.GetPrimitiveId(),
              keyToWrap.Value()->GetCryptoPrimitiveId()->GetPrimitiveId());
    ASSERT_EQ(importKey.GetPayloadSize(), keyToWrap.Value()->GetPayloadSize());
    ASSERT_EQ(importKey.GetAllowedUsage(), keyToWrap.Value()->GetAllowedUsage());
}

TEST(CrypCryptoProvider, ImportExportPublicObj)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto ksp = LoadKeyStorageProvider();

    // generate a CMAC signature

    auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "import_data/cmac_with_test_vectors_128.bin");

    const std::vector<std::uint8_t> plaintext{
        bytes::fromHex("6bc1bee22e409f96e93d7e117393172aae2d8a571e03ac9c9eb76fac45af8e5130c81c46a35"
                       "ce411e5fbc1191a0a52eff69f2445df4f9b17ad2b417be66c3710")};

    const auto cmacAlgId = cryptoProvider->ConvertToAlgId("CMAC/AES-128");
    ASSERT_NE(cmacAlgId, kAlgIdUndefined);

    auto macCtx = cryptoProvider->CreateMessageAuthCodeCtx(cmacAlgId);
    ASSERT_TRUE(macCtx) << macCtx.Error().Value();

    auto voidRes = macCtx.Value()->SetKey(**key, CryptoTransform::kMacGenerate);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    voidRes = macCtx.Value()->Start();
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    voidRes = macCtx.Value()->Update(plaintext);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto signature = macCtx.Value()->Finish(true);
    ASSERT_TRUE(signature) << signature.Error().Message();

    auto vtc = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(vtc) << vtc.Error().Message();

    auto& ioiForExport = vtc.Value()->GetIOInterface();

    {
        auto res = signature.Value()->Save(ioiForExport);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // Export Secured Object usecase
    auto exportObjRes = cryptoProvider->ExportPublicObject(ioiForExport);
    ASSERT_TRUE(exportObjRes) << exportObjRes.Error().Message();

    auto& exportObj = exportObjRes.Value();

    ASSERT_NE(exportObj.size(), 0);

    CLOG_INFO("securedExportObj->size() = %zu", exportObj.size());
    CLOG_INFO("securedExportObj: %s", bytes::toHex(exportObj).c_str());

    ReadOnlyMemRegion serializedKey(reinterpret_cast<const std::uint8_t*>(exportObj.data()),
                                    exportObj.size());

    auto container = cryptoProvider->AllocVolatileContainer();
    ASSERT_TRUE(container) << container.Error().Message();

    auto& importKey = container.Value()->GetIOInterface();
    auto importRes = cryptoProvider->ImportPublicObject(importKey, serializedKey);
    ASSERT_TRUE(importRes) << importRes.Error().Message();

    ASSERT_NE(importKey.GetPayloadSize(), 0);

    DEF_FUN_LOG;

    LOG_INFO(" GetPrimitiveId = ", importKey.GetPrimitiveId());
    LOG_INFO(" GetAllowedUsage = ", importKey.GetAllowedUsage());
    LOG_INFO(" GetPayloadSize = ", importKey.GetPayloadSize());
    LOG_INFO(" GetCryptoObjectType = ", (int)importKey.GetCryptoObjectType());
    LOG_INFO(" IsVolatile = ", importKey.IsVolatile());

    ASSERT_EQ(importKey.GetCryptoObjectType(), CryptoObjectType::kSignature);
}

TEST(CrypCryptoProvider, ImportSecuredObjAndUpdateSlot)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    // Create Symmetric key wrapper, set the key for wrapping and generated the other key for
    // transportation
    auto algId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");

    auto symmKeyWrapper = cryptoProvider->CreateSymmetricKeyWrapperCtx(algId).Value();

    // Master key use for wrap
    auto masterKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    ASSERT_TRUE(masterKey);

    {
        auto res = symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kDecrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // Key to be wrapped
    auto keyToWrap = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_wrap_symmetric_key");
    ASSERT_TRUE(keyToWrap);

    // Export Secured Object usecase
    auto securedExportObj =
        cryptoProvider->ExportSecuredObject(*keyToWrap.Value(), *symmKeyWrapper);
    ASSERT_TRUE(securedExportObj) << securedExportObj.Error().Message();

    ASSERT_NE(securedExportObj->size(), 0);

    CLOG_INFO("securedExportObj = %s", bytes::toHex(*securedExportObj).c_str());

    ReadOnlyMemRegion serializedKey(reinterpret_cast<const std::uint8_t*>(securedExportObj->data()),
                                    securedExportObj->size());

    // ====== Load Symmetric Key =====
    auto inst = ara::core::InstanceSpecifier::Create(
                    "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_key_from_trusted")
                    .Value();
    CLOG_INFO("inst = %s", inst.ToString().data());

    auto keySlot = ksp->LoadKeySlot(inst).Value();
    ASSERT_TRUE(keySlot);

    auto ksopenRes = keySlot->Open(false, true);
    ASSERT_TRUE(ksopenRes) << ksopenRes.Error().Message();
    auto& ioIf = ksopenRes.Value();
    ASSERT_TRUE(ioIf);

    CLOG_INFO(" Contents before import:");
    CLOG_INFO(" GetPrimitiveId = %lu", ioIf->GetPrimitiveId());
    CLOG_INFO(" GetAllowedUsage = %u", ioIf->GetAllowedUsage());
    CLOG_INFO(" GetPayloadSize = %zu", ioIf->GetPayloadSize());
    CLOG_INFO(" GetCryptoObjectType = %d", (int)ioIf->GetCryptoObjectType());
    CLOG_INFO(" IsVolatile = %d", ioIf->IsVolatile());

    auto importRes = cryptoProvider->ImportSecuredObject(*ioIf,
                                                         serializedKey,
                                                         *symmKeyWrapper,
                                                         true,
                                                         CryptoObjectType::kSymmetricKey);
    ASSERT_TRUE(importRes) << importRes.Error().Message();

    ASSERT_NE(ioIf->GetPayloadSize(), 0);

    CLOG_INFO(" Contents after import:");
    CLOG_INFO(" GetPrimitiveId = %lu", ioIf->GetPrimitiveId());
    CLOG_INFO(" GetAllowedUsage = %u", ioIf->GetAllowedUsage());
    CLOG_INFO(" GetPayloadSize = %zu", ioIf->GetPayloadSize());
    CLOG_INFO(" GetCryptoObjectType = %d", (int)ioIf->GetCryptoObjectType());
    CLOG_INFO(" IsVolatile = %d", ioIf->IsVolatile());

    ASSERT_EQ(ioIf->GetCryptoObjectType(), keyToWrap.Value()->GetObjectId().mCOType);
    ASSERT_EQ(ioIf->GetPrimitiveId(), keyToWrap.Value()->GetCryptoPrimitiveId()->GetPrimitiveId());
    ASSERT_EQ(ioIf->GetPayloadSize(), keyToWrap.Value()->GetPayloadSize());
    ASSERT_EQ(ioIf->GetAllowedUsage(), keyToWrap.Value()->GetAllowedUsage());
}

TEST(CrypCryptoProvider, ImportExportRSASecuredObj)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto algId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");

    auto symmKeyWrapper = cryptoProvider->CreateSymmetricKeyWrapperCtx(algId).Value();

    auto masterKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    ASSERT_TRUE(masterKey);

    {
        auto res = symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kDecrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // load public key slot, otherwise LoadPrivateKey+GetPublicKey will fail
    ara::core::InstanceSpecifier pubKeySlotInstance(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_public_key");
    auto ks = ksp->LoadKeySlot(pubKeySlotInstance);
    ASSERT_TRUE(ks) << ks.Error().Message();
    auto ioi = ks.Value()->Open(false, false);
    ASSERT_TRUE(ioi) << ioi.Error().Message();
    ASSERT_TRUE(ioi.Value());

    auto keyToWrap = util::LoadKeyFromInstance<cryp::PrivateKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_private_key");
    ASSERT_TRUE(keyToWrap);

    auto keyToWrapPub = keyToWrap.Value()->GetPublicKey();
    ASSERT_TRUE(keyToWrapPub) << keyToWrapPub.Error().Message();
    ASSERT_TRUE(keyToWrapPub.Value());

    CLOG_INFO(" GetPrimitiveId = %lu",
              keyToWrapPub.Value()->GetCryptoPrimitiveId()->GetPrimitiveId());
    CLOG_INFO(" GetAllowedUsage = %u", keyToWrapPub.Value()->GetAllowedUsage());
    CLOG_INFO(" GetPayloadSize = %zu", keyToWrapPub.Value()->GetPayloadSize());
    CLOG_INFO(" GetCryptoObjectType = %d", (int)keyToWrapPub.Value()->GetObjectId().mCOType);

    auto securedExportObj =
        cryptoProvider->ExportSecuredObject(*keyToWrap.Value(), *symmKeyWrapper);
    ASSERT_TRUE(securedExportObj) << securedExportObj.Error().Message();

    ASSERT_NE(securedExportObj->size(), 0);

    CLOG_INFO(" securedExportObj = %s", bytes::toHex(*securedExportObj).c_str());

    ReadOnlyMemRegion serializedKey(reinterpret_cast<const std::uint8_t*>(securedExportObj->data()),
                                    securedExportObj->size());

    auto volatileContainer = cryptoProvider->AllocVolatileContainer().Value();
    auto& ioIf = volatileContainer->GetIOInterface();
    cryptoProvider->ImportSecuredObject(ioIf, serializedKey, *symmKeyWrapper, true);

    ASSERT_NE(ioIf.GetPayloadSize(), 0);

    CLOG_INFO(" GetPrimitiveId = %lu", ioIf.GetPrimitiveId());
    CLOG_INFO(" GetAllowedUsage = %u", ioIf.GetAllowedUsage());
    CLOG_INFO(" GetPayloadSize = %zu", ioIf.GetPayloadSize());
    CLOG_INFO(" GetCryptoObjectType = %d", (int)ioIf.GetCryptoObjectType());
    CLOG_INFO(" IsVolatile = %d", ioIf.IsVolatile());

    auto privateKey = util::LoadConcreteObject<cryp::PrivateKey>(*cryptoProvider, ioIf).Value();
    ASSERT_TRUE(privateKey);

    auto pubKeyFromPriv = privateKey->GetPublicKey().Value();
    ASSERT_TRUE(pubKeyFromPriv);

    ASSERT_EQ(ioIf.GetCryptoObjectType(), CryptoObjectType::kPrivateKey);
}

TEST(CrypCryptoProvider, LoadKeyConcreteObject)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    // ===== Load Private Key =====
    auto inst = ara::core::InstanceSpecifier::Create(
                    "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_private_key")
                    .Value();
    auto keyStorageProvider = LoadKeyStorageProvider();
    auto slotPriv = keyStorageProvider->LoadKeySlot(inst).Value();
    ASSERT_TRUE(slotPriv);

    auto ioIfPriv = slotPriv->Open().Value();
    ASSERT_TRUE(ioIfPriv);

    auto privateKey =
        util::LoadConcreteObject<cryp::PrivateKey>(*cryptoProvider, *ioIfPriv).Value();
    ASSERT_TRUE(privateKey);
}

TEST(CrypCryptoProvider, LoadKeyConcreteObjectMultipleTimes)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    // ===== Load Private Key =====
    auto inst = ara::core::InstanceSpecifier::Create(
                    "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_private_key")
                    .Value();
    auto keyStorageProvider = LoadKeyStorageProvider();
    auto slotPriv = keyStorageProvider->LoadKeySlot(inst).Value();
    ASSERT_TRUE(slotPriv);

    auto ioIfPriv = slotPriv->Open().Value();
    ASSERT_TRUE(ioIfPriv);

    std::vector<cryp::PrivateKey::Uptrc> keys;
    for (auto i = 0; i < 3; i++)
    {
        auto privateKey =
            util::LoadConcreteObject<cryp::PrivateKey>(*cryptoProvider, *ioIfPriv).Value();
        ASSERT_TRUE(privateKey);

        CLOG_INFO("allowedUsage=%d", privateKey->GetAllowedUsage());
        CLOG_INFO("payloadSize=%lu", privateKey->GetPayloadSize());
        CLOG_INFO("isSession=%d", privateKey->IsSession());
        CLOG_INFO("isExportable=%d", privateKey->IsExportable());

        keys.push_back(std::move(privateKey));
    }
}

#ifdef USE_LOCAL_PROVIDER
TEST(CrypCryptoProvider, NotAllowedLoadKey_UntrustedProvider)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslLocalInstanceSpecifier);

    // ===== Load Private Key =====
    auto inst = ara::core::InstanceSpecifier::Create(
                    "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_private_key")
                    .Value();
    auto keyStorageProvider = LoadKeyStorageProvider();
    auto slotPriv = keyStorageProvider->LoadKeySlot(inst).Value();
    ASSERT_TRUE(slotPriv);

    auto ioIfPriv = slotPriv->Open().Value();
    ASSERT_TRUE(ioIfPriv);

    auto objectResult = cryptoProvider->LoadObject(*ioIfPriv);

    CLOG_INFO(" Error: %s", objectResult.Error().Message().data());

    ASSERT_FALSE(objectResult);
    ASSERT_TRUE(objectResult.CheckError(CryptoErrc::kIncompatibleObject))
        << objectResult.Error().Value() << ": " << objectResult.Error().Message();
}
#endif

TEST(CrypCryptoProvider, ExportImportPrivateECDH25519Key)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto keyAlgId = cryptoProvider->ConvertToAlgId("CURVE25519");
    auto wrapperAlgId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");

    auto privKeyRes = cryptoProvider->GeneratePrivateKey(keyAlgId, kAllowKeyAgreement, false, true);
    ASSERT_TRUE(privKeyRes.HasValue()) << privKeyRes.Error().Message();
    auto& privKey = privKeyRes.Value();
    ASSERT_TRUE(privKey);

    auto symmKeyWrapperRes = cryptoProvider->CreateSymmetricKeyWrapperCtx(wrapperAlgId);
    ASSERT_TRUE(symmKeyWrapperRes.HasValue()) << symmKeyWrapperRes.Error().Message();
    auto& symmKeyWrapper = symmKeyWrapperRes.Value();

    auto masterKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    ASSERT_TRUE(masterKey);

    symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kEncrypt);

    // Export Secured Object usecase
    auto securedExportObjRes = cryptoProvider->ExportSecuredObject(*privKey, *symmKeyWrapper);
    ASSERT_TRUE(securedExportObjRes) << securedExportObjRes.Error().Message();
    auto& securedExportObj = securedExportObjRes.Value();
    CLOG_INFO(" securedExportObj = %s", bytes::toHex(securedExportObj).c_str());

    ASSERT_NE(securedExportObj.size(), 0);

    ReadOnlyMemRegion serializedKey(reinterpret_cast<const std::uint8_t*>(securedExportObj.data()),
                                    securedExportObj.size());

    auto volatileContainer = cryptoProvider->AllocVolatileContainer().Value();
    auto& ioIf = volatileContainer->GetIOInterface();
    cryptoProvider->ImportSecuredObject(ioIf, serializedKey, *symmKeyWrapper, true);

    CLOG_INFO(" GetPrimitiveId = %lu", ioIf.GetPrimitiveId());
    CLOG_INFO(" GetAllowedUsage = %u", ioIf.GetAllowedUsage());
    CLOG_INFO(" GetPayloadSize = %zu", ioIf.GetPayloadSize());
    CLOG_INFO(" GetCryptoObjectType = %d", (int)ioIf.GetCryptoObjectType());
    CLOG_INFO(" IsVolatile = %d", ioIf.IsVolatile());

    ASSERT_EQ(kCurve25519Keysize, ioIf.GetPayloadSize());
    ASSERT_EQ(ioIf.GetCryptoObjectType(), CryptoObjectType::kPrivateKey);
    ASSERT_EQ(ioIf.GetPrimitiveId(), keyAlgId);
}

TEST(CrypCryptoProvider, ExportImportPublicECDH22519Key)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto keyAlgId = cryptoProvider->ConvertToAlgId("CURVE25519");
    auto wrapperAlgId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");

    auto privKeyRes = cryptoProvider->GeneratePrivateKey(keyAlgId, kAllowKeyAgreement, false, true);
    ASSERT_TRUE(privKeyRes.HasValue()) << privKeyRes.Error().Message();
    auto publicKeyRes = privKeyRes.Value()->GetPublicKey();
    ASSERT_TRUE(publicKeyRes) << publicKeyRes.Error().Message();
    auto& publicKey = publicKeyRes.Value();
    ASSERT_TRUE(publicKey);

    auto symmKeyWrapperRes = cryptoProvider->CreateSymmetricKeyWrapperCtx(wrapperAlgId);
    ASSERT_TRUE(symmKeyWrapperRes.HasValue()) << symmKeyWrapperRes.Error().Message();
    auto& symmKeyWrapper = symmKeyWrapperRes.Value();

    auto masterKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    ASSERT_TRUE(masterKey);

    symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kEncrypt);

    auto securedExportObjRes = cryptoProvider->ExportSecuredObject(*publicKey, *symmKeyWrapper);
    ASSERT_TRUE(securedExportObjRes) << securedExportObjRes.Error().Message();
    auto& securedExportObj = securedExportObjRes.Value();
    CLOG_INFO(" securedExportObj = %s", bytes::toHex(securedExportObj).c_str());

    ASSERT_NE(securedExportObj.size(), 0);

    ReadOnlyMemRegion serializedKey(reinterpret_cast<const std::uint8_t*>(securedExportObj.data()),
                                    securedExportObj.size());

    auto volatileContainer = cryptoProvider->AllocVolatileContainer().Value();
    auto& ioIf = volatileContainer->GetIOInterface();
    cryptoProvider->ImportSecuredObject(ioIf, serializedKey, *symmKeyWrapper, true);

    CLOG_INFO(" GetPrimitiveId = %lu", ioIf.GetPrimitiveId());
    CLOG_INFO(" GetAllowedUsage = %u", ioIf.GetAllowedUsage());
    CLOG_INFO(" GetPayloadSize = %zu", ioIf.GetPayloadSize());
    CLOG_INFO(" GetCryptoObjectType = %d", (int)ioIf.GetCryptoObjectType());
    CLOG_INFO(" IsVolatile = %d", ioIf.IsVolatile());

    ASSERT_EQ(kCurve25519Keysize, ioIf.GetPayloadSize());
    ASSERT_EQ(ioIf.GetCryptoObjectType(), CryptoObjectType::kPublicKey);
    ASSERT_EQ(ioIf.GetPrimitiveId(), keyAlgId);
}

TEST(CrypCryptoProvider, ImportSecuredObjectWithUnexpectedValue)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto algId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");

    auto symmKeyWrapper = cryptoProvider->CreateSymmetricKeyWrapperCtx(algId).Value();

    auto masterKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    ASSERT_TRUE(masterKey);

    {
        auto res = symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kDecrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    auto ioIf = cryptoProvider->AllocVolatileContainer();

    ASSERT_TRUE(ioIf) << ioIf.Error().Message();
    {
        const auto serializedKey = bytes::fromHex("000111");

        auto importRes = cryptoProvider->ImportSecuredObject(ioIf.Value()->GetIOInterface(),
                                                             serializedKey,
                                                             *symmKeyWrapper,
                                                             true,
                                                             CryptoObjectType::kSymmetricKey);

        ASSERT_TRUE(importRes.CheckError(CryptoErrc::kUnexpectedValue));
    }

    {
        const auto serializedKey = bytes::fromHex(
            "608b5b357f749eab35c9d65901212834"); // = 0011223344 wrapped with Master Symmetric Key

        auto importRes = cryptoProvider->ImportSecuredObject(ioIf.Value()->GetIOInterface(),
                                                             serializedKey,
                                                             *symmKeyWrapper,
                                                             true,
                                                             CryptoObjectType::kSymmetricKey);

        ASSERT_TRUE(importRes.CheckError(CryptoErrc::kUnexpectedValue));
    }
}

TEST(CrypCryptoProvider, ClearKeySlot)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto ksInstSpec = core::InstanceSpecifier(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_keyslot_to_be_cleared");

    // clear keyslot
    {
        auto ks = ksp->LoadKeySlot(ksInstSpec);
        ASSERT_TRUE(ks) << ks.Error().Message();

        auto res = ks.Value()->Clear();
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // load keyslot and see if it's empty
    {
        auto ks = ksp->LoadKeySlot(ksInstSpec);
        ASSERT_TRUE(ks) << ks.Error().Message();

        auto ioi = ks.Value()->Open();
        ASSERT_TRUE(ioi) << ioi.Error().Message();

        ASSERT_EQ(ioi.Value()->GetPayloadSize(), 0);
        ASSERT_EQ(ioi.Value()->GetCryptoObjectType(), CryptoObjectType::kUndefined);
        ASSERT_EQ(ioi.Value()->GetPrimitiveId(), kAlgIdUndefined);
        ASSERT_EQ(ioi.Value()->GetAllowedUsage(), 0);
        ASSERT_TRUE(ioi.Value()->GetObjectId().IsNil());
    }
}

namespace
{

void TestECB(cryp::CryptoProvider& cp, const cryp::SymmetricKey& key)
{
    auto ctx = cp.CreateSymmetricBlockCipherCtx(CtxAlgId::ECB_AES_128_PKCS7);
    ASSERT_TRUE(ctx);

    auto res = ctx.Value()->SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(res);

    const auto plaintext = bytes::fromHex("00000000000000000000000000000000");
    auto ciphertext = ctx.Value()->ProcessBlock(plaintext);
    ASSERT_TRUE(ciphertext);
}

} // namespace

// This is a smoke test for the new MCP implementation and it only works
// with the config file generated from the ARXMLs from
// tools/dn-keystore/internal/cmd/genCpMap/testdata.
//
// The following mappings are defined in those files:
// "DN/XAAP/SWC1/RP_CP1" -> WOLFCRYPT_PROVIDER
// "DN/XAAP/SWC2/RP_CP2" -> WOLFCRYPT_PROVIDER
// "DN/XAAP/SWC3/RP_CP3" -> DUMMY_LCP
TEST(MultiCyptoProvider, SmokeTest)
{
    // nullptr will be returned from a InstanceSpecifier which is not configured
    ASSERT_FALSE(LoadCryptoProvider(core::InstanceSpecifier{"some_random_string"}));

    // for configured InstanceSpecifiers we get a valid CryptoProvider pointer
    auto cp1 = LoadCryptoProvider(core::InstanceSpecifier{"DN/XAAP/SWC1/RP_CP1"});
    ASSERT_TRUE(cp1);
    auto cp2 = LoadCryptoProvider(core::InstanceSpecifier{"DN/XAAP/SWC2/RP_CP2"});
    ASSERT_TRUE(cp2);
    auto cp3 = LoadCryptoProvider(core::InstanceSpecifier{"DN/XAAP/SWC2/RP_CP3"});
    ASSERT_TRUE(cp3);

    // do some operation with cp1 and cp2

    auto key1 = cp1->GenerateSymmetricKey(KeyAlgId::kAes128, kAllowDataEncryption);
    TestECB(*cp1, *key1.Value());

    auto key2 = cp2->GenerateSymmetricKey(KeyAlgId::kAes128, kAllowDataEncryption);
    TestECB(*cp2, *key2.Value());
}

} // namespace qt
} // namespace crypto
} // namespace ara
