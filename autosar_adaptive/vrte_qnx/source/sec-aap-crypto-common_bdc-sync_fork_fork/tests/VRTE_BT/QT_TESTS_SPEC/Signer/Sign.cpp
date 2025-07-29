/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "QT_Utils.hpp"
#include "ara/core/string_view.h"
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

namespace
{

const char* kC1 = "import_data/txt/sign_rsa_pkcs1.txt";

const char* kC2 = "import_data/txt/sign_aes_128.txt";

const char* kC3 = "import_data/txt/sign_rsa_pkcs1_2.txt";

const char* kC4 = "import_data/txt/sign_ed25519.txt";

const auto kC5 = api::utils::bytes::fromHex(
    "f866ae4a8c37ce71c0e047ecdf0b6bd07f8b11adbd92f363ca245536a7cbe8242c8ded754f1b9d95a34bc91f1fc8be"
    "3a21086b28b27fc61c0c136b4c5acf8648bedbf48a98aca54e067845a4a7ed1bc3a52231a0f2ceb5bfd1b89f49996e"
    "9460b53a0aaff052ae45f04f02a3ffe04b1312c0aa3c03e589f422fb3855ec10d813");

const auto kC6 = api::utils::bytes::fromHex(
    "bd4d7db1d17c3f56062a1dd4307d939ddd403cbf04b0866603541fa8de37ce80bf06d796efdead6963f603d81e376d"
    "ac20454c4964c1e6fa347c8dd7684215580779be97f94c8279efd0169ea0cfdd282d3538bafe067ff5ad9e624cbb24"
    "f42f1811287fda0903afd3b516875a8ebdbc81b4a63286a35bd66156f657f110b9909e983043133cbf0d0fd1cddb4a"
    "3e1fe0962e412af91682e44262869524c92557f5d8fb385fa16e87304aaf534e90d256684600381770b77629d1a7e8"
    "f4cbc9f956a1e0d2e41bf57207c677abf6f38094ed0e6ad4810d49eb09b51ed29ad6087f72ee019a4f99a816d142c1"
    "55fe91c93c38f928fb1558e3743d545ec3cf8ff4b8");

const auto kC7 = "EDDSA/ED25519";

const auto kC8 = "RSASSA/PKCS1-v1_5,SHA-256,RSA-2048";

const auto kC9 = api::utils::bytes::fromHex("72");

const auto kC10 = api::utils::bytes::fromHex(
    "92a009a9f0d4cab8720e820b5f642540a2b27b5416503f8fb3762223ebdb69da085ac1e43e15996e458f3613d0f11d"
    "8c387b2eaeb4302aeeb00d291612bb0c00");

} // namespace

TEST(SignatureGeneration, QT_1)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    const auto c8 = cryptoProvider->ConvertToAlgId(kC8);
    ASSERT_NE(c8, kAlgIdUndefined);

    // [TS1]
    {
        auto res = cryptoProvider->CreateSignerPrivateCtx(12345);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();
    }

    // [TS2]
    auto ctxRes = cryptoProvider->CreateSignerPrivateCtx(c8);
    ASSERT_TRUE(ctxRes) << ctxRes.Error().Message();
    auto& ctx = ctxRes.Value();
    ASSERT_TRUE(ctx);

    {
        // [TS3]
        auto key = util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kC2);
        ASSERT_TRUE(key) << key.Error().Message();
        ASSERT_TRUE(*key);

        // [TS4]
        auto res = ctx->SetKey(*key.Value());
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompatibleArguments)) << res.Error().Message();
    }

    {
        // [TS5]
        auto key = util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kC3);
        ASSERT_TRUE(key) << key.Error().Message();
        ASSERT_TRUE(*key);

        // [TS6]
        auto res = ctx->SetKey(*key.Value());
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(CryptoErrc::kUsageViolation)) << res.Error().Message();
    }

    // [TS7]
    {
        auto otherProvider = LoadCryptoProvider(api::utils::kDummyCPInstanceSpecifier);
        ASSERT_TRUE(otherProvider) << "[TS7]";

        auto algId = KeyAlgId::kRsa2048;
        auto privateKeyResult =
            otherProvider->GeneratePrivateKey(algId, ara::crypto::kAllowSignature);
        ASSERT_TRUE(privateKeyResult) << "[TS7] " << privateKeyResult.Error().Message();
        auto& privateKey = privateKeyResult.Value();
        ASSERT_TRUE(privateKey) << "[TS7]";

        auto setKeyResult = ctx->SetKey(*privateKey);
        ASSERT_TRUE(setKeyResult.CheckError(CryptoErrc::kIncompatibleArguments))
            << "[TS7] "
            << ((setKeyResult) ? "expected error, got value" : setKeyResult.Error().Message());
    }
}

TEST(SignatureGeneration, QT_2)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    const auto c8 = cryptoProvider->ConvertToAlgId(kC8);
    ASSERT_NE(c8, kAlgIdUndefined);

    // [TS1]
    auto signerRes = cryptoProvider->CreateSignerPrivateCtx(c8);
    ASSERT_TRUE(signerRes) << signerRes.Error().Message();
    auto& signer = signerRes.Value();
    ASSERT_TRUE(signer);

    // [TS2]
    {
        auto res = signer->Sign(kC5);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(CryptoErrc::kUninitializedContext)) << res.Error().Message();
    }

    {
        // [TS3]
        auto key = util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kC1);
        ASSERT_TRUE(key) << key.Error().Message();
        ASSERT_TRUE(*key);

        // [TS4]
        auto res = signer->SetKey(*key.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // [TS5]
    {
        auto res = signer->Sign({});
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidInputSize)) << res.Error().Message();
    }
}

TEST(SignatureGeneration, QT_3)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    const auto c8 = cryptoProvider->ConvertToAlgId(kC8);
    ASSERT_NE(c8, kAlgIdUndefined);

    // [TS1]
    auto signerRes = cryptoProvider->CreateSignerPrivateCtx(c8);
    ASSERT_TRUE(signerRes) << signerRes.Error().Message();
    auto& signer = signerRes.Value();
    ASSERT_TRUE(signer);

    {
        // [TS2]
        auto key = util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kC1);
        ASSERT_TRUE(key) << key.Error().Message();
        ASSERT_TRUE(*key);

        // [TS3]
        auto res = signer->SetKey(*key.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // [TS4]
    auto signRes = signer->Sign(kC5);
    ASSERT_TRUE(signRes) << signRes.Error().Message();
    auto& signature = signRes.Value();

    // [TS5]
    ASSERT_TRUE(api::utils::bytes::eq(signature, kC6))
        << "expected = " << api::utils::bytes::toHex(kC6) << "\n"
        << "actual   = " << api::utils::bytes::toHex(signature);

    // [TS6]
    auto signatureService = signer->GetSignatureService();
    ASSERT_TRUE(signatureService);
}

TEST(SignatureGeneration, QT_4)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    const auto c7 = cryptoProvider->ConvertToAlgId(kC7);
    ASSERT_NE(c7, kAlgIdUndefined);

    // [TS1]
    auto signerRes = cryptoProvider->CreateSignerPrivateCtx(c7);
    ASSERT_TRUE(signerRes) << signerRes.Error().Message();
    auto& signer = signerRes.Value();
    ASSERT_TRUE(signer);

    {
        // [TS2]
        auto key = util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kC4);
        ASSERT_TRUE(key) << key.Error().Message();
        ASSERT_TRUE(*key);

        // [TS3]
        auto res = signer->SetKey(*key.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // [TS4]
    auto signRes = signer->Sign(kC9);
    ASSERT_TRUE(signRes) << signRes.Error().Message();
    auto& signature = signRes.Value();

    // [TS5]
    ASSERT_TRUE(api::utils::bytes::eq(signature, kC10))
        << "expected = " << api::utils::bytes::toHex(kC10) << "\n"
        << "actual   = " << api::utils::bytes::toHex(signature);
}

} // namespace qt
} // namespace crypto
} // namespace ara
