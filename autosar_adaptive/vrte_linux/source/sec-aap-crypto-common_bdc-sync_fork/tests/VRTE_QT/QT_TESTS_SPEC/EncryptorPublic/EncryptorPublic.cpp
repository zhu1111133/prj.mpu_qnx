#include "QT_Utils.hpp"
#include "base_id_types.h"
#include "crypto_error_domain.h"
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
|   C1) InstanceSpecifier = "wolfssl"
|   C2) StringView = "ENC/RSA-2048"
|   C3) :ref:`KeyData-46`
|   C4) :ref:`KeyData-47`
|   C5) ReadOnlyMemRegion empty ""
|   C6) ReadOnlyMemRegion plainText
"73087c9aa1d35b7479206cdc99134a3c68d1ae501022079f4f8ac9b7bc22efcb5ce0aae67b990017a442fa6f9f968268ec823639eddfc3176302306092a864886f70d010915311604147b32a5505d7f7d7efc9af563c9d82c2970728029304f06092a864886f70d01091431421e400056002e0056004f00430047002e005700570045002e0056004c00560043002e0031003100320032003300330034003400350035003600360037003700380038308201bc06092a864886f70d010701a08201ad048201a930820"
|   C7) ReadOnlyMemRegion expectedCipherText
"9526cd4e364249ee2a666cfecc41d5c25cfd1091f43474a04dd6497434f1800c679882e7d2144f83d575b3c1ba534694a19e6cf665535f8226d181cf61da2a48be83f7e65e838b6ff6adbfb7e2a60fd640703a873c0d81627b61f5e79317bf35ed8ff631c5fa264d7d6a2c9b3a0170e554d6282236c03ed85d08d7b3b0d33c8d85685e44ecccc579f0745c61f2f92f4402bdfe47f9e6e912e46444f7e7ee3a4298ca9409163c2f778de77c586573b4e296253db9a0c585ccc84a629302cf386258f3c5efd46d0dfb7a231e64417150cdbc3825b2f6ffadc88aecd04fdf2c0700d8c12b9235c986c7f2c86eace9d4aeec2c7b6b376e47faca0f338dc7d9255efc"

*/
// C1
const ara::core::InstanceSpecifier kC1InstanceSpecifier{"wolfssl"};
// C2
#define C2ALGID "ENC/RSA-2048"
// C3
const std::string kC3KeyDataFile = "import_data/txt/encryptor_pub_usageViolation.txt";
// C4
const std::string kC4KeyDataFile = "import_data/txt/encryptor_pub.txt";
// C5
ReadOnlyMemRegion kC5romr{};
// C6
const std::vector<std::uint8_t> kC6PlainText{api::utils::bytes::fromHex(
    "73087c9aa1d35b7479206cdc99134a3c68d1ae501022079f4f8ac9b7bc22efcb5ce0aae67b990017a442fa6f9f9682"
    "68ec823639eddfc3176302306092a864886f70d010915311604147b32a5505d7f7d7efc9af563c9d82c29707280293"
    "04f06092a864886f70d01091431421e400056002e0056004f00430047002e005700570045002e0056004c005600430"
    "02e0031003100320032003300330034003400350035003600360037003700380038308201bc06092a864886f70d010"
    "701a08201ad048201a930820")};
// C7
const std::vector<std::uint8_t> kC7CipherText{api::utils::bytes::fromHex(
    "9526cd4e364249ee2a666cfecc41d5c25cfd1091f43474a04dd6497434f1800c679882e7d2144f83d575b3c1ba5346"
    "94a19e6cf665535f8226d181cf61da2a48be83f7e65e838b6ff6adbfb7e2a60fd640703a873c0d81627b61f5e79317"
    "bf35ed8ff631c5fa264d7d6a2c9b3a0170e554d6282236c03ed85d08d7b3b0d33c8d85685e44ecccc579f0745c61f2"
    "f92f4402bdfe47f9e6e912e46444f7e7ee3a4298ca9409163c2f778de77c586573b4e296253db9a0c585ccc84a6293"
    "02cf386258f3c5efd46d0dfb7a231e64417150cdbc3825b2f6ffadc88aecd04fdf2c0700d8c12b9235c986c7f2c86e"
    "ace9d4aeec2c7b6b376e47faca0f338dc7d9255efc")};

// C8
const ara::core::InstanceSpecifier kC8InstanceSpecifier{"dummyCP"};

// C9
const std::string kC9PrivKeyAlgId = "RSA-2048";

TEST(EncryptorPublic, QT_1)
{
    //[TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    //[TS2]
    auto algId = provider->ConvertToAlgId(C2ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);
    auto ctx = provider->CreateEncryptorPublicCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& ctxVal = ctx.Value();

    //[TS3]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto pubKeyUsaveViolation =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kC3KeyDataFile);
    ASSERT_TRUE(pubKeyUsaveViolation);
    ASSERT_TRUE(pubKeyUsaveViolation.HasValue());

    //[TS4]
    auto setKeyResultUsageViolation = ctxVal->SetKey(*pubKeyUsaveViolation.Value());
    ASSERT_FALSE(setKeyResultUsageViolation.HasValue());
    ASSERT_TRUE(setKeyResultUsageViolation.CheckError(CryptoErrc::kUsageViolation));
}

TEST(EncryptorPublic, QT_2)
{
    //[TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    //[TS2]
    auto algId = provider->ConvertToAlgId(C2ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);
    auto ctx = provider->CreateEncryptorPublicCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& ctxVal = ctx.Value();

    //[TS3]
    auto res = ctxVal->ProcessBlock(kC6PlainText);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUninitializedContext));

    //[TS4]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto pubKeyCtx =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kC4KeyDataFile);
    ASSERT_TRUE(pubKeyCtx);
    ASSERT_TRUE(pubKeyCtx.HasValue());

    //[TS5]
    auto setKeyResult = ctxVal->SetKey(*pubKeyCtx.Value());
    ASSERT_TRUE(setKeyResult.HasValue());

    //[TS6]
    res = ctxVal->ProcessBlock(kC5romr);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidInputSize));
}

TEST(EncryptorPublic, QT_3)
{
    //[TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    //[TS2]
    auto algId = provider->ConvertToAlgId(C2ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);
    auto ctx = provider->CreateEncryptorPublicCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& ctxVal = ctx.Value();

    //[TS3]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto pubKeyCtx =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kC4KeyDataFile);
    ASSERT_TRUE(pubKeyCtx);
    ASSERT_TRUE(pubKeyCtx.HasValue());

    //[TS4]
    auto setKeyResult = ctxVal->SetKey(*pubKeyCtx.Value());
    ASSERT_TRUE(setKeyResult.HasValue());

    //[TS5]
    auto res = ctxVal->ProcessBlock(kC6PlainText);
    ASSERT_TRUE(res.HasValue()) << res.Error().Message();
    ASSERT_TRUE(api::utils::bytes::eq(res.Value(), kC7CipherText))
        << "CipherText =" << api::utils::bytes::toHex(res.Value());

    //[TS6]
    auto resGetService = ctxVal->GetCryptoService();
    ASSERT_TRUE(resGetService);

    //[TS7]
    auto resReset = ctxVal->Reset();
    ASSERT_FALSE(ctxVal->IsInitialized());
}

TEST(EncryptorPublic, QT_4)
{
    //[TS1]
    auto provider1 = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider1);

    //[TS2]
    auto provider2 = LoadCryptoProvider(kC8InstanceSpecifier);
    ASSERT_TRUE(provider2);

    //[TS3]
    auto algId = provider1->ConvertToAlgId(C2ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);
    auto ctxRes = provider1->CreateEncryptorPublicCtx(algId);
    ASSERT_TRUE(ctxRes.HasValue());
    auto& encryptorCtx = ctxRes.Value();

    //[TS4]
    auto generateKey = provider2->GeneratePrivateKey(provider2->ConvertToAlgId(kC9PrivKeyAlgId), kAllowDataEncryption);
    ASSERT_TRUE(generateKey.HasValue());
    auto& privKey = generateKey.Value();

    auto pubKeyRes = privKey->GetPublicKey();
    ASSERT_TRUE(pubKeyRes.HasValue());
    auto& pubKey = pubKeyRes.Value();

    //[TS4]
    auto setKeyRes = encryptorCtx->SetKey(*pubKey);
    ASSERT_TRUE(setKeyRes.CheckError(ara::crypto::CryptoErrc::kIncompatibleObject));
}

} // namespace qt
} // namespace crypto
} // namespace ara
