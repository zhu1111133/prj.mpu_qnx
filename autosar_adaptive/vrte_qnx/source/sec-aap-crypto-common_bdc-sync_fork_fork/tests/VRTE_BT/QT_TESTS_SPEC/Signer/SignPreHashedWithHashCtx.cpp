/// @copyright 2022 DENSO CORPORATION. All rights reserved.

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

const char* kC2 = "import_data/txt/sign_ed25519ph.txt";

const auto kC3 = "RSASSA/PKCS1-v1_5,SHA-256,RSA-2048";

const auto kC4 = "EDDSA/ED25519";

const auto kC5 = "SHA-256";

const auto kC6 = api::utils::bytes::fromHex(
    "f866ae4a8c37ce71c0e047ecdf0b6bd07f8b11adbd92f363ca245536a7cbe8242c8ded754f1b9d95a34bc91f1fc8be"
    "3a21086b28b27fc61c0c136b4c5acf8648bedbf48a98aca54e067845a4a7ed1bc3a52231a0f2ceb5bfd1b89f49996e"
    "9460b53a0aaff052ae45f04f02a3ffe04b1312c0aa3c03e589f422fb3855ec10d813");

const auto kC7 = api::utils::bytes::fromHex(
    "bd4d7db1d17c3f56062a1dd4307d939ddd403cbf04b0866603541fa8de37ce80bf06d796efdead6963f603d81e376d"
    "ac20454c4964c1e6fa347c8dd7684215580779be97f94c8279efd0169ea0cfdd282d3538bafe067ff5ad9e624cbb24"
    "f42f1811287fda0903afd3b516875a8ebdbc81b4a63286a35bd66156f657f110b9909e983043133cbf0d0fd1cddb4a"
    "3e1fe0962e412af91682e44262869524c92557f5d8fb385fa16e87304aaf534e90d256684600381770b77629d1a7e8"
    "f4cbc9f956a1e0d2e41bf57207c677abf6f38094ed0e6ad4810d49eb09b51ed29ad6087f72ee019a4f99a816d142c1"
    "55fe91c93c38f928fb1558e3743d545ec3cf8ff4b8");

const auto kC8 = api::utils::bytes::fromHex(
    "98a70222f0b8121aa9d30f813d683f809e462b469c7ff87639499bb94e6dae4131f85042463c2a355a2003d062adf5"
    "aaa10b8c61e636062aaad11c2a26083406");

const auto kC9 = api::utils::bytes::fromHex("616263");

const auto kC10 = "SHA-1";

const auto kC11 = "SHA-512";

} // namespace

TEST(SignatureGenerationWithHashCtx, QT_1)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    const auto c3 = cryptoProvider->ConvertToAlgId(kC3);
    ASSERT_NE(c3, kAlgIdUndefined);

    const auto c10 = cryptoProvider->ConvertToAlgId(kC10);
    ASSERT_NE(c10, kAlgIdUndefined);

    // [TS1]
    auto signerRes = cryptoProvider->CreateSignerPrivateCtx(c3);
    ASSERT_TRUE(signerRes) << signerRes.Error().Message();
    auto& signer = signerRes.Value();
    ASSERT_TRUE(signer);

    // [TS2]
    auto hashCtxRes = cryptoProvider->CreateHashFunctionCtx(c10);
    ASSERT_TRUE(hashCtxRes) << hashCtxRes.Error().Message();
    auto& hashCtx = hashCtxRes.Value();
    ASSERT_TRUE(hashCtx);
    {
        auto voidRes = hashCtx->Start();
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();

        voidRes = hashCtx->Update(kC6);
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();

        auto finishRes = hashCtx->Finish();
        ASSERT_TRUE(finishRes) << finishRes.Error().Message();
    }

    // [TS3]
    {
        auto signRes = signer->SignPreHashed(*hashCtx);
        ASSERT_FALSE(signRes);
        ASSERT_TRUE(signRes.CheckError(CryptoErrc::kUninitializedContext))
            << signRes.Error().Message();
    }

    {
        // [TS4]
        auto key = util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kC1);
        ASSERT_TRUE(key) << key.Error().Message();
        ASSERT_TRUE(*key);

        // [TS5]
        auto res = signer->SetKey(*key.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // [TS6]
    {
        auto voidRes = hashCtx->Start();
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();

        voidRes = hashCtx->Update(kC6);
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();
    }

    // [TS7]
    {
        auto signRes = signer->SignPreHashed(*hashCtx);
        ASSERT_FALSE(signRes);
        ASSERT_TRUE(signRes.CheckError(CryptoErrc::kProcessingNotFinished))
            << signRes.Error().Message();
    }

    // [TS8]
    {
        auto finishRes = hashCtx->Finish();
        ASSERT_TRUE(finishRes) << finishRes.Error().Message();
    }

    // [TS9]
    {
        auto signRes = signer->SignPreHashed(*hashCtx);
        ASSERT_FALSE(signRes);
        ASSERT_TRUE(signRes.CheckError(CryptoErrc::kInvalidArgument)) << signRes.Error().Message();
    }
}

TEST(SignatureGenerationWithHashCtx, QT_2)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    const auto c3 = cryptoProvider->ConvertToAlgId(kC3);
    ASSERT_NE(c3, kAlgIdUndefined);

    const auto c5 = cryptoProvider->ConvertToAlgId(kC5);
    ASSERT_NE(c5, kAlgIdUndefined);

    // [TS1]
    auto signerRes = cryptoProvider->CreateSignerPrivateCtx(c3);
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
    auto hashCtxRes = cryptoProvider->CreateHashFunctionCtx(c5);
    ASSERT_TRUE(hashCtxRes) << hashCtxRes.Error().Message();
    auto& hashCtx = hashCtxRes.Value();
    ASSERT_TRUE(hashCtx);
    {
        auto voidRes = hashCtx->Start();
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();

        voidRes = hashCtx->Update(kC6);
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();

        auto finishRes = hashCtx->Finish();
        ASSERT_TRUE(finishRes) << finishRes.Error().Message();
    }

    // [TS5]
    auto signRes = signer->SignPreHashed(*hashCtx);
    ASSERT_TRUE(signRes) << signRes.Error().Message();
    auto& signature = signRes.Value();

    auto exportedSignature = signature->ExportPublicly();
    ASSERT_TRUE(exportedSignature) << exportedSignature.Error().Message();

    // [TS6]
    ASSERT_TRUE(api::utils::bytes::eq(*exportedSignature, kC7))
        << "expected=" << api::utils::bytes::toHex(kC7) << "\n"
        << "actual=" << api::utils::bytes::toHex(*exportedSignature);
}

TEST(SignatureGenerationWithHashCtx, QT_3)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    const auto c4 = cryptoProvider->ConvertToAlgId(kC4);
    ASSERT_NE(c4, kAlgIdUndefined);

    const auto c11 = cryptoProvider->ConvertToAlgId(kC11);
    ASSERT_NE(c11, kAlgIdUndefined);

    // [TS1]
    auto signerRes = cryptoProvider->CreateSignerPrivateCtx(c4);
    ASSERT_TRUE(signerRes) << signerRes.Error().Message();
    auto& signer = signerRes.Value();
    ASSERT_TRUE(signer);

    {
        // [TS2]
        auto key = util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kC2);
        ASSERT_TRUE(key) << key.Error().Message();
        ASSERT_TRUE(*key);

        // [TS3]
        auto res = signer->SetKey(*key.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // [TS4]
    auto hashCtxRes = cryptoProvider->CreateHashFunctionCtx(c11);
    ASSERT_TRUE(hashCtxRes) << hashCtxRes.Error().Message();
    auto& hashCtx = hashCtxRes.Value();
    ASSERT_TRUE(hashCtx);
    {
        auto voidRes = hashCtx->Start();
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();

        voidRes = hashCtx->Update(kC9);
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();

        auto finishRes = hashCtx->Finish();
        ASSERT_TRUE(finishRes) << finishRes.Error().Message();
    }

    // [TS5]
    auto signRes = signer->SignPreHashed(*hashCtx);
    ASSERT_TRUE(signRes) << signRes.Error().Message();
    auto& signature = signRes.Value();

    auto exportedSignature = signature->ExportPublicly();
    ASSERT_TRUE(exportedSignature) << exportedSignature.Error().Message();

    // [TS6]
    ASSERT_TRUE(api::utils::bytes::eq(*exportedSignature, kC8))
        << "expected = " << api::utils::bytes::toHex(kC8) << "\n"
        << "actual   = " << api::utils::bytes::toHex(*exportedSignature);
}

} // namespace qt
} // namespace crypto
} // namespace ara
