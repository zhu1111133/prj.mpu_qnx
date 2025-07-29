/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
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
const auto kC1 = api::utils::kWolfsslInstanceSpecifier;

const char* kC2{"RSA-2048"};

const char* kC3{"SHA-256"};

const char* kC4{"RSASSA/PKCS1-v1_5,SHA-256,RSA-2048"};

const AllowedUsageFlags kC5 = kAllowSignature;

const auto kC6 = api::utils::bytes::fromHex(
    "bd4d7db1d17c3f56062a1dd4307d939ddd403cbf04b0866603541fa8de37ce80bf06d796efdead6963f603d81e376d"
    "ac20454c4964c1e6fa347c8dd7684215580779be97f94c8279efd0169ea0cfdd282d3538bafe067ff5ad9e624cbb24"
    "f42f1811287fda0903afd3b516875a8ebdbc81b4a63286a35bd66156f657f110b9909e983043133cbf0d0fd1cddb4a"
    "3e1fe0962e412af91682e44262869524c92557f5d8fb385fa16e87304aaf534e90d256684600381770b77629d1a7e8"
    "f4cbc9f956a1e0d2e41bf57207c677abf6f38094ed0e6ad4810d49eb09b51ed29ad6087f72ee019a4f99a816d142c1"
    "55fe91c93c38f928fb1558e3743d545ec3cf8ff4b8");

const char* kC7{"ECDSA/SECP256R1/SHA-256"};

const auto kC8 = api::utils::bytes::fromHex(
    "98a70222f0b8121aa9d30f813d683f809e462b469c7ff87639499bb94e6dae4131f85042463c2a355a2003d062adf5"
    "aaa10b8c61e636062aaad11c2a26083406");

const char* kC9{"SECP256R1"};

const auto kC10 = api::utils::bytes::fromHex(
    "304502210098a70222f0b8121aa9d30f813d683f809e462b469c7ff87639499bb94e6dae41022031f85042463c2a35"
    "5a2003d062adf5aaa10b8c61e636062aaad11c2a26083406");

const auto kC11 = api::utils::bytes::fromHex(
    "0382010100bd4d7db1d17c3f56062a1dd4307d939ddd403cbf04b0866603541fa8de37ce80bf06d796efdead6963f6"
    "03d81e376dac20454c4964c1e6fa347c8dd7684215580779be97f94c8279efd0169ea0cfdd282d3538bafe067ff5ad"
    "9e624cbb24f42f1811287fda0903afd3b516875a8ebdbc81b4a63286a35bd66156f657f110b9909e983043133cbf0d"
    "0fd1cddb4a3e1fe0962e412af91682e44262869524c92557f5d8fb385fa16e87304aaf534e90d256684600381770b7"
    "7629d1a7e8f4cbc9f956a1e0d2e41bf57207c677abf6f38094ed0e6ad4810d49eb09b51ed29ad6087f72ee019a4f99"
    "a816d142c155fe91c93c38f928fb1558e3743d545ec3cf8ff4b8");

const auto kC12 = api::utils::bytes::fromHex(
    "04820100bd4d7db1d17c3f56062a1dd4307d939ddd403cbf04b0866603541fa8de37ce80bf06d796efdead6963f603"
    "d81e376dac20454c4964c1e6fa347c8dd7684215580779be97f94c8279efd0169ea0cfdd282d3538bafe067ff5ad9e"
    "624cbb24f42f1811287fda0903afd3b516875a8ebdbc81b4a63286a35bd66156f657f110b9909e983043133cbf0d0f"
    "d1cddb4a3e1fe0962e412af91682e44262869524c92557f5d8fb385fa16e87304aaf534e90d256684600381770b776"
    "29d1a7e8f4cbc9f956a1e0d2e41bf57207c677abf6f38094ed0e6ad4810d49eb09b51ed29ad6087f72ee019a4f99a8"
    "16d142c155fe91c93c38f928fb1558e3743d545ec3cf8ff4b8");

} // namespace

class CryptoObjectSignature : public ::testing::Test
{
protected:
    cryp::CryptoProvider::Uptr mProvider{};

    void SetUp() override
    {
        // CTS1
        auto provider = LoadCryptoProvider(kC1);
        ASSERT_TRUE(provider);

        mProvider = std::move(provider);
    }
};

TEST_F(CryptoObjectSignature, QT_1)
{
    auto algIdKey = mProvider->ConvertToAlgId(kC2);
    ASSERT_NE(algIdKey, kAlgIdUndefined);

    auto algIdHash = mProvider->ConvertToAlgId(kC3);
    ASSERT_NE(algIdHash, kAlgIdUndefined);

    auto algIdSignature = mProvider->ConvertToAlgId(kC4);
    ASSERT_NE(algIdSignature, kAlgIdUndefined);

    // TS1
    auto key = mProvider->GeneratePrivateKey(algIdKey, kC5);
    ASSERT_TRUE(key.HasValue()) << "Error : " << key.Error().Message();
    auto& privKeyRes = key.Value();

    // TS2
    auto signRes = mProvider->CreateSignature(algIdSignature, kC6, *privKeyRes, algIdHash);
    ASSERT_TRUE(signRes.HasValue()) << "Error : " << signRes.Error().Message();
    auto& signature = signRes.Value();

    // TS3
    auto exportedSignature = signature->ExportPublicly(Serializable::kFormatRawValueOnly);
    ASSERT_TRUE(exportedSignature) << exportedSignature.Error().Message();

    // TS4
    ASSERT_TRUE(api::utils::bytes::eq(*exportedSignature, kC6))
        << "expected=" << api::utils::bytes::toHex(kC6) << "\n"
        << "actual=" << api::utils::bytes::toHex(*exportedSignature);
}

TEST_F(CryptoObjectSignature, QT_2)
{
    auto algIdKey = mProvider->ConvertToAlgId(kC9);
    ASSERT_NE(algIdKey, kAlgIdUndefined);

    auto algIdHash = mProvider->ConvertToAlgId(kC3);
    ASSERT_NE(algIdHash, kAlgIdUndefined);

    auto algIdSignature = mProvider->ConvertToAlgId(kC7);
    ASSERT_NE(algIdSignature, kAlgIdUndefined);

    // TS1
    auto key = mProvider->GeneratePrivateKey(algIdKey, kC5);
    ASSERT_TRUE(key.HasValue()) << "Error : " << key.Error().Message();
    auto& privKeyRes = key.Value();

    // TS2
    auto signRes = mProvider->CreateSignature(algIdSignature, kC8, *privKeyRes, algIdHash);
    ASSERT_TRUE(signRes.HasValue()) << "Error : " << signRes.Error().Message();
    auto& signature = signRes.Value();

    // TS3
    auto exportedSignature = signature->ExportPublicly(Serializable::kFormatDerEncoded);
    ASSERT_TRUE(exportedSignature) << exportedSignature.Error().Message();

    // TS4
    ASSERT_TRUE(api::utils::bytes::eq(*exportedSignature, kC10))
        << "expected=" << api::utils::bytes::toHex(kC10) << "\n"
        << "actual=" << api::utils::bytes::toHex(*exportedSignature);
}

TEST_F(CryptoObjectSignature, QT_3)
{
    auto algIdKey = mProvider->ConvertToAlgId(kC2);
    ASSERT_NE(algIdKey, kAlgIdUndefined);

    auto algIdHash = mProvider->ConvertToAlgId(kC3);
    ASSERT_NE(algIdHash, kAlgIdUndefined);

    auto algIdSignature = mProvider->ConvertToAlgId(kC4);
    ASSERT_NE(algIdSignature, kAlgIdUndefined);

    // TS1
    auto key = mProvider->GeneratePrivateKey(algIdKey, kC5);
    ASSERT_TRUE(key.HasValue()) << "Error : " << key.Error().Message();
    auto& privKeyRes = key.Value();

    // TS2
    auto signRes = mProvider->CreateSignature(algIdSignature, kC6, *privKeyRes, algIdHash);
    ASSERT_TRUE(signRes.HasValue()) << "Error : " << signRes.Error().Message();
    auto& signature = signRes.Value();

    // TS3
    auto exportedSignature = signature->ExportPublicly(Serializable::kFormatDerEncoded);
    ASSERT_TRUE(exportedSignature) << exportedSignature.Error().Message();

    // TS4
    ASSERT_TRUE(api::utils::bytes::eq(*exportedSignature, kC11))
        << "expected=" << api::utils::bytes::toHex(kC11) << "\n"
        << "actual=" << api::utils::bytes::toHex(*exportedSignature);
}

TEST_F(CryptoObjectSignature, QT_4)
{
    auto algIdKey = mProvider->ConvertToAlgId(kC2);
    ASSERT_NE(algIdKey, kAlgIdUndefined);

    auto algIdHash = mProvider->ConvertToAlgId(kC3);
    ASSERT_NE(algIdHash, kAlgIdUndefined);

    auto algIdSignature = mProvider->ConvertToAlgId(kC4);
    ASSERT_NE(algIdSignature, kAlgIdUndefined);

    // TS1
    auto key = mProvider->GeneratePrivateKey(algIdKey, kC5);
    ASSERT_TRUE(key.HasValue()) << "Error : " << key.Error().Message();
    auto& privKeyRes = key.Value();

    // TS2
    auto signRes = mProvider->CreateSignature(algIdSignature, kC6, *privKeyRes, algIdHash);
    ASSERT_TRUE(signRes.HasValue()) << "Error : " << signRes.Error().Message();
    auto& signature = signRes.Value();

    // TS3
    auto exportedSignature = signature->ExportPublicly(Serializable::kFormatPemEncoded);
    ASSERT_TRUE(exportedSignature) << exportedSignature.Error().Message();

    // TS4
    ASSERT_TRUE(api::utils::bytes::eq(*exportedSignature, kC12))
        << "expected=" << api::utils::bytes::toHex(kC12) << "\n"
        << "actual=" << api::utils::bytes::toHex(*exportedSignature);
}
} // namespace qt
} // namespace crypto
} // namespace ara
