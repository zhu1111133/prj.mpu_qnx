#include "QT_Utils.hpp"
#include "deps/json.hpp"
#include "util/AdaptiveCryptoUtils.hpp"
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
/*
| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1)  InstanceSpecifier = "wolfssl"
|	C2)  CryptoAlgId = "KEM/RSA-2048"
|	C3)  CryptoAlgId = "PBKDF2,SHA-224"
|	C4)  CryptoAlgId = "KEYWRAP/AES-128"
|	C5)  :ref:`KeyData-17`
|	C6)  :ref:`KeyData-11`
|	C7)  :ref:`KeyData-9`
|	C8)  :ref:`KeyData-18`
|	C9)  size_t = 0
|   C10) CryptoAlgId = "AES-128"
|   C11) AllowedUsageFlags = kAllowDataEncryption | kAllowDataDecryption |kAllowKdfMaterial |
kAllowDerivedDataEncryption | kAllowExport |   C12) AllowedUsageFlags = kAllowDataEncryption | C13)
empty ReadOnlyMemRegion |   C14) ReadOnlyMemRegion = {1, 22, 13, 74, 52, 66, 72, 38, 9, 10, 11, 12,
13, 149, 1, 122, 18, 19} |   C15) int = 9
*/
// C1
const ara::core::InstanceSpecifier kC1InstanceSpecifier{"wolfssl"};
// C2
#define C2ALGID "KEM/RSA-2048"
// C3
#define C3ALGID "PBKDF2,SHA-224"
// C4
#define C4ALGID "KEYWRAP/AES-128"
// C5
const std::string kKeyDataFile5 = "import_data/txt/kem_rsa_pks1.txt";
// C6
const std::string kKeyDataFile6 = "import_data/txt/verify_rsa_pkcs1.txt";
// C7
const std::string kKeyDataFile7 = "import_data/txt/verify_ed25519_key_encapsulator.txt";
// C8
const std::string kKeyDataFile8 = "import_data/txt/kem_rsa_pks1_kAllowExport.txt";
// C9
const size_t kC9Size = 0;
// C5
const std::string kKeyDataFile10 = "import_data/txt/aes_256.txt";
// C11
const auto kPrivateKeyC11 =
    "308204a40201000282010100e0b14b99cd61cd3db9c2076668841324fa3174f33ce66ffd514394d34178d29a494932"
    "76b6777233e7d46a3e68bc7ca7e899e901d54f6dee0749c3e48ddf68685867ee2ae66df88eb563f6db137a9f6b175a"
    "112e0eda8368e88e45efe1ce14bc6016d52639627066af1872c72f60b9161c1d237eeb34b0f841b3f0896f9fe0e16b"
    "0f74352d101292cc464a7e7861bbeb86f6df6151cb265417c66c565ed8974bd8fc984d5ddfd4eb91a3d5234ce1b546"
    "7f3ade375f802ec07293f1236efa3068bc91b158551c875c5dc0a9d6fa321bf9421f08deac910e35c1c28549ee8eed"
    "8330cf70595ff70b94b49907e27698a9d911f7ac0706afcb1a4a39feb38b0a80490203010001028201001dbca92e42"
    "45c2d57bfba76210cc06029b502753b7c821a32b799fbd33c98b49db10226b1eac0143c8574ef652833b96374d034e"
    "f84daa5559c693f3f028d49716b82e87a3f682f25424563bd9409dcf9d08110500f73f74076f28e75e0199b1f29fa2"
    "f70b9a31190dec54e872a740e7a1b1e38c3d11bca8267deb842cef4262237ac875725068f32563b478aca8d6a99f34"
    "cb8876b97145b2e8529ec8adea83ead4ec63e3ff2d17a2ffefb05c902ca7a92168378c89f75c928fc4f0707e43487a"
    "4f47df70cae87e24272c136d3e98cf59066d41a3d038857d073d8b4d2c27b8f0ea6bfa50d263091a4a18c63f446bc9"
    "a61e8c4a688347b2435ec8e72eddaea702818100ea758d47882feccf4826a11d4e808fa02138144caf142e3591d7e2"
    "5c91b8dec869145dd9ce604bdaad61a9d5b59f34ab151741638730ecc38df0711dfa70da6cb58ddba0bae1fa3561f2"
    "f20ae3a85a711a05828288109eb69b1226b12f057c5e554ad041539df3b5558d59c062a5f22f47c9bc9796a0c604e2"
    "f936fa5fb3b8db02818100f55608a0bbf228a3cac2075fcd51cee8dd66fe482592b5bc43052d21f2a585a9e662c4d2"
    "f8c31b9983c56aea0ee6065c2b7dba1b9e4c0b25c258c0ba29f9a20d832d8140c131778f7a5371cc8d02ea0b0827fa"
    "9e48b890446289fb9dc266b0e1126047d25e68b603e6c7b47070847dc829e431ba4b46f5b0ae47a9f54c6df2ab0281"
    "8100e3e066f53c5f6029c2f590a85c5145c71c22565085e5f657a8ad8bdbeee220dde68b9e0000bec55b0023291f86"
    "4bfbb3c066feedce4af603c72407bd5c596d62353f705492eee9f212863f4be8230bec5b9f394ec7126840110e1e3f"
    "1df5960055a3c62f8826bfe4e206e551c04f8bc8fa5c1009c1a3f7726e6c4c4c22d219fb02818100c1f40120295599"
    "615bf326e74b27a8bf1a01c9777a14d10e03a1fcfb409c30de8f9f77e11dff093bc51bf69911ac324cfda908cfbac6"
    "7d6d9d8692deda3e5b29f991a9046b7753012001060f634f717dc535ee00e296de9ee1941a52af14863379569a912a"
    "47f7d57fc653d52c6ee20db3688f13ab5d6ef0fde6f3eb543ffbbf02818015db5a4df68597f27d1b85a9a580797e5d"
    "a9f4c8cab81acf444b7b7bfe455f3cae97b82b99375cd994100e816b6ef033cdd87dcf12e215fe6a9ea3bb51572b52"
    "f82db695950f605e0aff91466003e4f4b7d8717327282bb69b691cf10f8adba8c751f008e5a8f77c6a49f0160cd6fe"
    "9571cf5ff90d144543aa3cce2c907a3e12";
// C12
const AllowedUsageFlags kAllowUsageC12 = kAllowDataEncryption;
// C13
ReadOnlyMemRegion romrC13{};
// C14
const std::uint8_t kDfSalt[18] =
    {1, 22, 13, 74, 52, 66, 72, 38, 9, 10, 11, 12, 13, 149, 1, 122, 18, 19};
ReadOnlyMemRegion kdfSaltC14(kDfSalt, sizeof(kDfSalt));
// C15
const uint8_t kIterationsC15 = 9;
// C16
const char* kAlgIdC16 = "AES-128";
// C17
const std::string kPubKeyAlgIdC17 = "RSA-2048";
// C18
ara::core::InstanceSpecifier kInstanceSpecifierDummy("dummyCP");

TEST(KeyEncapsulator, QT_1)
{
    //[TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    //[TS2]
    auto algId = provider->ConvertToAlgId(C2ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);
    auto ctx = provider->CreateKeyEncapsulatorPublicCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& ctxVal = ctx.Value();

    //[TS3]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto pubKeyUsaveViolation =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kKeyDataFile6);
    ASSERT_TRUE(pubKeyUsaveViolation);
    ASSERT_TRUE(pubKeyUsaveViolation.HasValue());

    //[TS4]
    auto setKeyResultUsageViolation = ctxVal->SetKey(*pubKeyUsaveViolation.Value());
    ASSERT_FALSE(setKeyResultUsageViolation.HasValue());
    ASSERT_TRUE(setKeyResultUsageViolation.CheckError(CryptoErrc::kUsageViolation));

    //[TS5]
    auto pubKeyIncompatible =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kKeyDataFile7);
    ASSERT_TRUE(pubKeyIncompatible);
    ASSERT_TRUE(pubKeyIncompatible.HasValue());

    //[TS6]
    auto setKeyResultIncompatible = ctxVal->SetKey(*pubKeyIncompatible.Value());
    ASSERT_FALSE(setKeyResultIncompatible.HasValue());
    ASSERT_TRUE(setKeyResultIncompatible.CheckError(CryptoErrc::kIncompatibleObject));

    //[TS7]
    auto pubKey = util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kKeyDataFile5);
    ASSERT_TRUE(pubKey);
    ASSERT_TRUE(pubKey.HasValue());

    //[TS8]
    auto setKeyResult = ctxVal->SetKey(*pubKey.Value());
    ASSERT_TRUE(setKeyResult.HasValue());
}

TEST(KeyEncapsulator, QT_2)
{
    //[TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    //[TS2]
    auto algId = provider->ConvertToAlgId(C2ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);
    auto ctx = provider->CreateKeyEncapsulatorPublicCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& ctxVal = ctx.Value();

    //[TS3]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto pubKeyCtx =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kKeyDataFile5);
    ASSERT_TRUE(pubKeyCtx);
    ASSERT_TRUE(pubKeyCtx.HasValue());

    //[TS4]
    auto setKeyResult = ctxVal->SetKey(*pubKeyCtx.Value());
    ASSERT_TRUE(setKeyResult.HasValue());

    //[TS5]
    auto pubKeyUsaveViolation =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kKeyDataFile5);
    ASSERT_TRUE(pubKeyUsaveViolation);
    ASSERT_TRUE(pubKeyUsaveViolation.HasValue());

    //[TS6]
    auto addKeingDataRes = ctxVal->AddKeyingData(*pubKeyUsaveViolation.Value());
    ASSERT_FALSE(addKeingDataRes.HasValue());
    ASSERT_TRUE(addKeingDataRes.CheckError(CryptoErrc::kUsageViolation));

    //[TS7]
    auto pubKey = util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kKeyDataFile8);
    ASSERT_TRUE(pubKey);
    ASSERT_TRUE(pubKey.HasValue());

    //[TS8]
    auto res = ctxVal->AddKeyingData(*pubKey.Value());
    ASSERT_TRUE(res.HasValue());
}

TEST(KeyEncapsulator, QT_3)
{
    //[TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    //[TS2]
    auto algId = provider->ConvertToAlgId(C2ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);
    auto ctx = provider->CreateKeyEncapsulatorPublicCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& ctxVal = ctx.Value();

    //[TS3]
    auto hashAlgId = provider->ConvertToAlgId(C3ALGID);
    auto kdfCtx = provider->CreateKeyDerivationFunctionCtx(hashAlgId);
    ASSERT_TRUE(kdfCtx.HasValue());
    auto& kdfCtxVal = kdfCtx.Value();

    //[TS4]
    auto ts4AlgId = provider->ConvertToAlgId(C4ALGID);
    ASSERT_NE(ts4AlgId, kAlgIdUndefined);
    auto ts4Res = ctxVal->Encapsulate(*kdfCtxVal, ts4AlgId);
    ASSERT_FALSE(ts4Res.HasValue());
    ASSERT_TRUE(ts4Res.CheckError(CryptoErrc::kUninitializedContext));

    //[TS5]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto pubKeyCtx =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kKeyDataFile5);
    ASSERT_TRUE(pubKeyCtx);
    ASSERT_TRUE(pubKeyCtx.HasValue());

    //[TS6]
    auto setKeyResult = ctxVal->SetKey(*pubKeyCtx.Value());
    ASSERT_TRUE(setKeyResult.HasValue());

    //[TS7]
    auto ts7Res = ctxVal->Encapsulate(*kdfCtxVal, ts4AlgId);
    ASSERT_FALSE(ts7Res.HasValue());
    ASSERT_TRUE(ts7Res.CheckError(CryptoErrc::kUninitializedContext));

    //[TS8]
    auto pubKeyKeyingData =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kKeyDataFile8);
    ASSERT_TRUE(pubKeyKeyingData);
    ASSERT_TRUE(pubKeyKeyingData.HasValue());

    //[TS9]
    auto keyingDataRes = ctxVal->AddKeyingData(*pubKeyKeyingData.Value());
    ASSERT_TRUE(keyingDataRes.HasValue());

    //[TS10]
    auto ts10Algid = provider->ConvertToAlgId(C2ALGID);
    ASSERT_NE(ts10Algid, kAlgIdUndefined);

    auto ts10Res = ctxVal->Encapsulate(*kdfCtxVal, ts10Algid);
    ASSERT_FALSE(ts10Res.HasValue());
    ASSERT_TRUE(ts10Res.CheckError(CryptoErrc::kInvalidArgument));
}

TEST(KeyEncapsulator, QT_4)
{
    //[TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    //[TS2]
    auto algId = provider->ConvertToAlgId(C2ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);
    auto ctx = provider->CreateKeyEncapsulatorPublicCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& ctxVal = ctx.Value();

    //[TS3]
    auto ts3Res = ctxVal->GetEncapsulatedSize();
    ASSERT_EQ(ts3Res, kC9Size);

    //[TS4]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto pubKeyCtx =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kKeyDataFile5);
    ASSERT_TRUE(pubKeyCtx);
    ASSERT_TRUE(pubKeyCtx.HasValue());

    //[TS5]
    auto setKeyResult = ctxVal->SetKey(*pubKeyCtx.Value());
    ASSERT_TRUE(setKeyResult.HasValue());

    //[TS6]
    auto keyingData =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kKeyDataFile10);
    ASSERT_TRUE(keyingData);
    ASSERT_TRUE(keyingData.HasValue());

    //[TS7]
    auto keyingDataRes = ctxVal->AddKeyingData(*keyingData.Value());
    ASSERT_TRUE(keyingDataRes.HasValue()) << keyingDataRes.Error().Message();

    //[TS8]
    auto kdfAlgId = provider->ConvertToAlgId(C3ALGID);
    ASSERT_NE(kdfAlgId, kAlgIdUndefined);
    auto kdfCtx = provider->CreateKeyDerivationFunctionCtx(kdfAlgId);
    ASSERT_TRUE(kdfCtx.HasValue());
    auto& kdfCtxVal = kdfCtx.Value();

    //[TS9]
    const auto keyingAlgId = provider->ConvertToAlgId(kAlgIdC16);
    ASSERT_NE(keyingAlgId, kAlgIdUndefined);

    auto voidRes = kdfCtxVal->Init(romrC13, keyingAlgId, kAllowUsageC12);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    //[TS10]
    voidRes = kdfCtxVal->AddSalt(kdfSaltC14);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    //[TS11]
    auto configRes = kdfCtxVal->ConfigIterations(kIterationsC15);
    ASSERT_EQ(configRes, kIterationsC15);

    //[TS12]
    auto ts9AlgId = provider->ConvertToAlgId(C4ALGID);
    ASSERT_NE(ts9AlgId, kAlgIdUndefined);
    auto ts9Res = ctxVal->Encapsulate(*kdfCtxVal, ts9AlgId);
    ASSERT_TRUE(ts9Res.HasValue());

    // [TS13] write input data for external validator
    nlohmann::json out;
    out["inputs"] = {
        {"private_key", kPrivateKeyC11},
        {"encrypted_keying_data", bytes::toHex(*ts9Res)},
        {"kdf_salt", bytes::toHex(kdfSaltC14)},
        {"kdf_iter", kIterationsC15},
        {"kdf_key_len", 16},        // based on keywrap ctx alg ID
        {"kdf_hash_fn", "SHA-224"}, // based on kdf ctx alg ID
    };
    out["expected"] = "823fa3ef1690aabf84b3b6d16d5d47e3"; // based on keying data given to kem ctx

    std::cout << "validate-" << test_info_->test_suite_name() << "." << test_info_->name() << ":"
              << out.dump() << "\n";
}

TEST(KeyEncapsulator, QT_5)
{
    //[TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    //[TS2]
    auto algId = provider->ConvertToAlgId(C2ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);
    auto ctx = provider->CreateKeyEncapsulatorPublicCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& ctxVal = ctx.Value();

    //[TS3]
    auto res = ctxVal->GetExtensionService();
    ASSERT_NE(res, nullptr);
}

TEST(KeyEncapsulator, QT_6)
{
    //[TS1]
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    //[TS2]
    auto algId = cryptoProvider->ConvertToAlgId(C2ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto createEncapsulatorRes = cryptoProvider->CreateKeyEncapsulatorPublicCtx(algId);
    ASSERT_TRUE(createEncapsulatorRes.HasValue())
        << "[TS2] CreateKeyEncapsulatorPrivateCtx failed: "
        << createEncapsulatorRes.Error().Message();

    auto encapsulator = std::move(createEncapsulatorRes).Value();
    ASSERT_TRUE(encapsulator) << "[TS1] Invalid KeyEncapsulator";

    // [TS3]
    auto dummyProvider = LoadCryptoProvider(kInstanceSpecifierDummy);
    ASSERT_TRUE(dummyProvider);

    // [TS4]
    auto generateRes =
        dummyProvider->GeneratePrivateKey(cryptoProvider->ConvertToAlgId(kPubKeyAlgIdC17),
                                          kAllowKeyExporting);
    ASSERT_TRUE(generateRes.HasValue())
        << "[TS1] GeneratePublicKey failed: " << generateRes.Error().Message();

    auto& privateKey = generateRes.Value();
    ASSERT_TRUE(privateKey);

    // [TS5]
    auto pubRes = privateKey->GetPublicKey();
    ASSERT_TRUE(pubRes) << pubRes.Error().Message();

    auto& pubKey = pubRes.Value();
    ASSERT_TRUE(pubKey);

    // [TS6]
    auto setKeyRes = encapsulator->SetKey(*pubKey);
    ASSERT_FALSE(setKeyRes.HasValue());
    ASSERT_TRUE(setKeyRes.CheckError(ara::crypto::CryptoErrc::kIncompatibleObject));
}

} // namespace qt
} // namespace crypto
} // namespace ara
