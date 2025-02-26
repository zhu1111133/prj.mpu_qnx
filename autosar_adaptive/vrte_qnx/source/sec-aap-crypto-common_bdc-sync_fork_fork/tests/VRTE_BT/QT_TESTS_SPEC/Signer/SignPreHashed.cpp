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

const auto kC3 = "SHA-256";

const auto kC4 = "EDDSA/ED25519";

const auto kC5 = "RSASSA/PKCS1-v1_5,SHA-256,RSA-2048";

const auto kC6 = "AES-128";

const auto kC7 = api::utils::bytes::fromHex(
    "98a70222f0b8121aa9d30f813d683f809e462b469c7ff87639499bb94e6dae4131f85042463c2a355a2003d062adf5"
    "aaa10b8c61e636062aaad11c2a26083406");

const auto kC8 = api::utils::bytes::fromHex(
    "ddaf35a193617abacc417349ae20413112e6fa4e89a97ea20a9eeee64b55d39a2192992a274fc1a836ba3c23a3feeb"
    "bd454d4423643ce80e2a9ac94fa54ca49f");

const auto kC9 =
    api::utils::bytes::fromHex("863924e3e7a695f450cd3b9dd8c0382b1200a21d9d31a0d1a298ed2a36030b87");

const auto kC10 = api::utils::bytes::fromHex(
    "bd4d7db1d17c3f56062a1dd4307d939ddd403cbf04b0866603541fa8de37ce80bf06d796efdead6963f603d81e376d"
    "ac20454c4964c1e6fa347c8dd7684215580779be97f94c8279efd0169ea0cfdd282d3538bafe067ff5ad9e624cbb24"
    "f42f1811287fda0903afd3b516875a8ebdbc81b4a63286a35bd66156f657f110b9909e983043133cbf0d0fd1cddb4a"
    "3e1fe0962e412af91682e44262869524c92557f5d8fb385fa16e87304aaf534e90d256684600381770b77629d1a7e8"
    "f4cbc9f956a1e0d2e41bf57207c677abf6f38094ed0e6ad4810d49eb09b51ed29ad6087f72ee019a4f99a816d142c1"
    "55fe91c93c38f928fb1558e3743d545ec3cf8ff4b8");

const auto kC11 = "SHA-512";

const std::array<uint8_t, 32> kC12{0};

} // namespace

TEST(SignatureGenerationPreHashed, QT_1)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    const auto c5 = cryptoProvider->ConvertToAlgId(kC5);
    ASSERT_NE(c5, kAlgIdUndefined);

    const auto c3 = cryptoProvider->ConvertToAlgId(kC3);
    ASSERT_NE(c3, kAlgIdUndefined);

    const auto c6 = cryptoProvider->ConvertToAlgId(kC6);
    ASSERT_NE(c6, kAlgIdUndefined);

    // [TS1]
    auto signerRes = cryptoProvider->CreateSignerPrivateCtx(c5);
    ASSERT_TRUE(signerRes) << signerRes.Error().Message();
    auto& signer = signerRes.Value();
    ASSERT_TRUE(signer);

    // [TS2]
    {
        auto signRes = signer->SignPreHashed(c3, kC12);
        ASSERT_FALSE(signRes);
        ASSERT_TRUE(signRes.CheckError(CryptoErrc::kUninitializedContext))
            << signRes.Error().Message();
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
        auto signRes = signer->SignPreHashed(c6, kC12);
        ASSERT_FALSE(signRes);
        ASSERT_TRUE(signRes.CheckError(CryptoErrc::kInvalidArgument)) << signRes.Error().Message();
    }

    // [TS6]
    {
        auto signRes = signer->SignPreHashed(c3, {});
        ASSERT_FALSE(signRes);
        ASSERT_TRUE(signRes.CheckError(CryptoErrc::kInvalidInputSize)) << signRes.Error().Message();
    }
}

TEST(SignatureGenerationPreHashed, QT_2)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    const auto c5 = cryptoProvider->ConvertToAlgId(kC5);
    ASSERT_NE(c5, kAlgIdUndefined);

    const auto c3 = cryptoProvider->ConvertToAlgId(kC3);
    ASSERT_NE(c3, kAlgIdUndefined);

    // [TS1]
    auto signerRes = cryptoProvider->CreateSignerPrivateCtx(c5);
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
    auto signRes = signer->SignPreHashed(c3, kC9);
    ASSERT_TRUE(signRes) << signRes.Error().Message();
    auto& signature = signRes.Value();

    auto exportedSignature = signature->ExportPublicly();
    ASSERT_TRUE(exportedSignature) << exportedSignature.Error().Message();

    // [TS5]
    ASSERT_TRUE(api::utils::bytes::eq(*exportedSignature, kC10))
        << "expected=" << api::utils::bytes::toHex(kC10) << "\n"
        << "actual=" << api::utils::bytes::toHex(*exportedSignature);
}

TEST(SignatureGenerationPreHashed, QT_3)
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
    auto signRes = signer->SignPreHashed(c11, kC8);
    ASSERT_TRUE(signRes) << signRes.Error().Message();
    auto& signature = signRes.Value();

    auto exportedSignature = signature->ExportPublicly();
    ASSERT_TRUE(exportedSignature) << exportedSignature.Error().Message();

    // [TS5]
    ASSERT_TRUE(api::utils::bytes::eq(*exportedSignature, kC7))
        << "expected=" << api::utils::bytes::toHex(kC7) << "\n"
        << "actual=" << api::utils::bytes::toHex(*exportedSignature);
}

} // namespace qt
} // namespace crypto
} // namespace ara
