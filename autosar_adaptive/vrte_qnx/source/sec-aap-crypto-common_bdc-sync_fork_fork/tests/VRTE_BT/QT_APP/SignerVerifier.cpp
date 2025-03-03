/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "gtest/gtest.h"

#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"

namespace ara
{
namespace crypto
{
namespace qt
{
namespace elliptic
{
TEST(CrypSignerVerifier, Ed25519Verify)
{
    const std::vector<std::uint8_t> signature{
        0x92, 0xa0, 0x09, 0xa9, 0xf0, 0xd4, 0xca, 0xb8, 0x72, 0x0e, 0x82, 0x0b, 0x5f,
        0x64, 0x25, 0x40, 0xa2, 0xb2, 0x7b, 0x54, 0x16, 0x50, 0x3f, 0x8f, 0xb3, 0x76,
        0x22, 0x23, 0xeb, 0xdb, 0x69, 0xda, 0x08, 0x5a, 0xc1, 0xe4, 0x3e, 0x15, 0x99,
        0x6e, 0x45, 0x8f, 0x36, 0x13, 0xd0, 0xf1, 0x1d, 0x8c, 0x38, 0x7b, 0x2e, 0xae,
        0xb4, 0x30, 0x2a, 0xee, 0xb0, 0x0d, 0x29, 0x16, 0x12, 0xbb, 0x0c, 0x00,
    };
    const std::vector<std::uint8_t> message{0x72};

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    std::uint64_t algId = cryptoProvider->ConvertToAlgId("EDDSA/ED25519");

    auto verifierCtx = cryptoProvider->CreateVerifierPublicCtx(algId).Value();

    auto pubKey = util::ImportSecuredObjFromFile<cryp::PublicKey>(*cryptoProvider,
                                                                  *ksp,
                                                                  "import_data/ed25519_verify.bin");
    ASSERT_TRUE(pubKey) << pubKey.Error().Message();

    auto res = verifierCtx->SetKey(*pubKey.Value());
    ASSERT_TRUE(res) << res.Error().Message();

    ReadOnlyMemRegion sign(signature.data(), signature.size());
    ReadOnlyMemRegion value(message.data(), message.size());

    auto result = verifierCtx->Verify(value, sign);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_TRUE(*result);

    // Test verification fail
    const std::vector<std::uint8_t> wrongMessage{0x70};
    ReadOnlyMemRegion wrongValue(wrongMessage.data(), wrongMessage.size());

    result = verifierCtx->Verify(wrongValue, sign);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_FALSE(*result);
}

TEST(CrypSignerVerifier, Ed25519Sign)
{
    const std::vector<std::uint8_t> expectedSignature{
        0x92, 0xa0, 0x09, 0xa9, 0xf0, 0xd4, 0xca, 0xb8, 0x72, 0x0e, 0x82, 0x0b, 0x5f,
        0x64, 0x25, 0x40, 0xa2, 0xb2, 0x7b, 0x54, 0x16, 0x50, 0x3f, 0x8f, 0xb3, 0x76,
        0x22, 0x23, 0xeb, 0xdb, 0x69, 0xda, 0x08, 0x5a, 0xc1, 0xe4, 0x3e, 0x15, 0x99,
        0x6e, 0x45, 0x8f, 0x36, 0x13, 0xd0, 0xf1, 0x1d, 0x8c, 0x38, 0x7b, 0x2e, 0xae,
        0xb4, 0x30, 0x2a, 0xee, 0xb0, 0x0d, 0x29, 0x16, 0x12, 0xbb, 0x0c, 0x00,
    };
    const std::vector<std::uint8_t> message{0x72};

    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto algId = provider->ConvertToAlgId("EDDSA/ED25519");

    auto signer = provider->CreateSignerPrivateCtx(algId).Value();

    auto privKey = util::ImportSecuredObjFromFile<cryp::PrivateKey>(*provider,
                                                                    *ksp,
                                                                    "import_data/ed25519_sign.bin");
    ASSERT_TRUE(privKey) << privKey.Error().Message();

    auto res = signer->SetKey((*privKey.Value()));
    ASSERT_TRUE(res) << res.Error().Message();

    ReadOnlyMemRegion inMsg(message.data(), message.size());

    auto signRes = signer->Sign(inMsg);
    ASSERT_TRUE(signRes) << signRes.Error().Message();
    auto& signedMsg = signRes.Value();

    LOG_INFO << "expected size = " << expectedSignature.size();
    LOG_INFO << "sig size = " << signedMsg.size();

    int status = std::memcmp(signedMsg.data(), expectedSignature.data(), signedMsg.size());
    if (status != 0)
    {
        LOG_INFO << "expectedSignature: " << api::utils::bytes::toHex(expectedSignature).data();
        LOG_INFO << "signature: " << api::utils::bytes::toHex(signedMsg).data();
    }

    ASSERT_EQ(status, 0);
}

TEST(CrypSignerVerifier, EcdsaP256SignAndVerify)
{
    // test vectors from:
    // https://csrc.nist.gov/CSRC/media/Projects/Cryptographic-Algorithm-Validation-Program/documents/dss/186-2ecdsatestvectors.zip

    // clang-format off
    const std::vector<std::uint8_t> msg{api::utils::bytes::fromHex(
        "5ff1fa17c2a67ce599a34688f6fb2d4a8af17532d15fa1868a598a8e6a0daf9b11edcc483d11ae003ed645c0aaccfb1e51cf448b737376d531a6dcf0429005f5e7be626b218011c6218ff32d00f30480b024ec9a3370d1d30a9c70c9f1ce6c61c9abe508d6bc4d3f2a167756613af1778f3a94e7771d5989fe856fa4df8f8ae5"
    )};
    // clang-format on

    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    std::uint64_t algId = provider->ConvertToAlgId("ECDSA/SECP256R1/SHA-256");

    auto privKey =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*provider,
                                                         *ksp,
                                                         "import_data/ecdsa_p256_priv.bin");
    ASSERT_TRUE(privKey) << privKey.Error().Message();

    auto signerCtx = provider->CreateSignerPrivateCtx(algId).Value();

    {
        auto res = signerCtx->SetKey(*privKey.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    auto sig = signerCtx->Sign(msg);
    ASSERT_TRUE(sig) << sig.Error().Message();
    ASSERT_TRUE(sig->size() != 0);

    auto pubKey = util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider,
                                                                  *ksp,
                                                                  "import_data/ecdsa_p256_pub.bin");
    ASSERT_TRUE(pubKey) << pubKey.Error().Message();

    auto verifierCtx = provider->CreateVerifierPublicCtx(algId).Value();

    {
        auto res = verifierCtx->SetKey(*pubKey.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    ReadOnlyMemRegion sigMem{reinterpret_cast<const std::uint8_t*>(sig->data()), sig->size()};
    auto result = verifierCtx->Verify(msg, sigMem);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_TRUE(*result);

    // Test Verification failed
    const std::vector<std::uint8_t> wrongMsg{api::utils::bytes::fromHex("001122334466")};
    result = verifierCtx->Verify(wrongMsg, sigMem);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_FALSE(*result);
}

} // namespace elliptic

namespace rsa
{
namespace
{
const std::vector<std::uint8_t> kExpectedPlainText{
    0x71, 0x07, 0xf6, 0x95, 0x02, 0x2a, 0x78, 0x2b, 0xf6, 0x9f, 0x0b, 0xaa, 0x55, 0xc2, 0xf2, 0x94,
    0x39, 0xaa, 0x8a, 0x14, 0xef, 0x49, 0x1b, 0xf9, 0x9d, 0xd2, 0x3f, 0x1b, 0xf9, 0x9d, 0xd2, 0x3f,
};
static const ReadOnlyMemRegion kExpectedPlainTextMem{kExpectedPlainText.data(),
                                                     kExpectedPlainText.size()};

void SignAndVerify(const char* algStr, const char* filePathPriv, const char* filePathPub)
{
    const std::array<std::uint8_t, 128> message{
        0xf8, 0x66, 0xae, 0x4a, 0x8c, 0x37, 0xce, 0x71, 0xc0, 0xe0, 0x47, 0xec, 0xdf, 0x0b, 0x6b,
        0xd0, 0x7f, 0x8b, 0x11, 0xad, 0xbd, 0x92, 0xf3, 0x63, 0xca, 0x24, 0x55, 0x36, 0xa7, 0xcb,
        0xe8, 0x24, 0x2c, 0x8d, 0xed, 0x75, 0x4f, 0x1b, 0x9d, 0x95, 0xa3, 0x4b, 0xc9, 0x1f, 0x1f,
        0xc8, 0xbe, 0x3a, 0x21, 0x08, 0x6b, 0x28, 0xb2, 0x7f, 0xc6, 0x1c, 0x0c, 0x13, 0x6b, 0x4c,
        0x5a, 0xcf, 0x86, 0x48, 0xbe, 0xdb, 0xf4, 0x8a, 0x98, 0xac, 0xa5, 0x4e, 0x06, 0x78, 0x45,
        0xa4, 0xa7, 0xed, 0x1b, 0xc3, 0xa5, 0x22, 0x31, 0xa0, 0xf2, 0xce, 0xb5, 0xbf, 0xd1, 0xb8,
        0x9f, 0x49, 0x99, 0x6e, 0x94, 0x60, 0xb5, 0x3a, 0x0a, 0xaf, 0xf0, 0x52, 0xae, 0x45, 0xf0,
        0x4f, 0x02, 0xa3, 0xff, 0xe0, 0x4b, 0x13, 0x12, 0xc0, 0xaa, 0x3c, 0x03, 0xe5, 0x89, 0xf4,
        0x22, 0xfb, 0x38, 0x55, 0xec, 0x10, 0xd8, 0x13,
    };

    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    std::uint64_t algId = provider->ConvertToAlgId(algStr);

    auto privateKey =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*provider, *ksp, filePathPriv);
    ASSERT_TRUE(privateKey) << privateKey.Error().Message();
    auto publicKey = util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, filePathPub);
    ASSERT_TRUE(publicKey) << publicKey.Error().Message();

    auto sigCtx = provider->CreateSignerPrivateCtx(algId).Value();

    auto setKeyRes = sigCtx->SetKey((*privateKey.Value()));
    ASSERT_TRUE(setKeyRes) << setKeyRes.Error().Message();

    auto signRes = sigCtx->Sign(message);
    ASSERT_TRUE(signRes) << signRes.Error().Message();

    auto& sig = signRes.Value();
    ReadOnlyMemRegion sigToRoMR(reinterpret_cast<const std::uint8_t*>(sig.data()), sig.size());
    ASSERT_NE(sig.size(), 0);

    auto verCtx = provider->CreateVerifierPublicCtx(algId).Value();

    setKeyRes = verCtx->SetKey(*publicKey.Value());
    ASSERT_TRUE(setKeyRes) << setKeyRes.Error().Message();

    auto verifyRes = verCtx->Verify(message, sigToRoMR);
    ASSERT_TRUE(verifyRes) << verifyRes.Error().Message();

    bool isValid = verifyRes.Value();
    ASSERT_TRUE(isValid);
}

static void SignAndVerifyWithRsaBugVerification23686(const char* algStr)
{
    const std::vector<std::uint8_t> message{
        0xf8, 0x66, 0xae, 0x4a, 0x8c, 0x37, 0xce, 0x71, 0xc0, 0xe0, 0x47, 0xec, 0xdf, 0x0b, 0x6b,
        0xd0, 0x7f, 0x8b, 0x11, 0xad, 0xbd, 0x92, 0xf3, 0x63, 0xca, 0x24, 0x55, 0x36, 0xa7, 0xcb,
        0xe8, 0x24, 0x2c, 0x8d, 0xed, 0x75, 0x4f, 0x1b, 0x9d, 0x95, 0xa3, 0x4b, 0xc9, 0x1f, 0x1f,
        0xc8, 0xbe, 0x3a, 0x21, 0x08, 0x6b, 0x28, 0xb2, 0x7f, 0xc6, 0x1c, 0x0c, 0x13, 0x6b, 0x4c,
        0x5a, 0xcf, 0x86, 0x48, 0xbe, 0xdb, 0xf4, 0x8a, 0x98, 0xac, 0xa5, 0x4e, 0x06, 0x78, 0x45,
        0xa4, 0xa7, 0xed, 0x1b, 0xc3, 0xa5, 0x22, 0x31, 0xa0, 0xf2, 0xce, 0xb5, 0xbf, 0xd1, 0xb8,
        0x9f, 0x49, 0x99, 0x6e, 0x94, 0x60, 0xb5, 0x3a, 0x0a, 0xaf, 0xf0, 0x52, 0xae, 0x45, 0xf0,
        0x4f, 0x02, 0xa3, 0xff, 0xe0, 0x4b, 0x13, 0x12, 0xc0, 0xaa, 0x3c, 0x03, 0xe5, 0x89, 0xf4,
        0x22, 0xfb, 0x38, 0x55, 0xec, 0x10, 0xd8, 0x13,
    };

    ReadOnlyMemRegion inMsg(message.data(), message.size());

    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    std::uint64_t keyAlgId = provider->ConvertToAlgId("RSA-2048");
    std::uint64_t ctxAlgId = provider->ConvertToAlgId(algStr);

    auto privateKeyRes =
        provider->GeneratePrivateKey(keyAlgId, kAllowVerification | kAllowSignature);
    ASSERT_TRUE(privateKeyRes) << privateKeyRes.Error().Message();
    auto& privateKey = privateKeyRes.Value();
    ASSERT_TRUE(privateKey);

    // RefCount = 1
    auto publicKeyFirst = privateKey->GetPublicKey();

    // RefCount = 2
    auto publicKey = privateKey->GetPublicKey();
    {
        // RefCount = 1
        auto tempPublicKey = std::move(publicKeyFirst);
    }
    ASSERT_TRUE(publicKey) << publicKey.Error().Message();
    ASSERT_TRUE(publicKey.Value());

    auto sigCtx = provider->CreateSignerPrivateCtx(ctxAlgId).Value();

    {
        auto res = sigCtx->SetKey((*privateKey));
        ASSERT_TRUE(res) << res.Error().Message();
    }

    auto sig = sigCtx->Sign(inMsg);
    ASSERT_TRUE(sig) << sig.Error().Message();

    ReadOnlyMemRegion sigToRoMR(reinterpret_cast<const std::uint8_t*>(sig->data()), sig->size());
    ASSERT_NE(sig->size(), 0);

    auto verCtx = provider->CreateVerifierPublicCtx(ctxAlgId).Value();

    {
        auto res = verCtx->SetKey(*publicKey.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    auto res = verCtx->Verify(inMsg, sigToRoMR);
    ASSERT_TRUE(res) << res.Error().Message();

    ASSERT_TRUE(*res);
}

static void SignAndVerifyWithRsa(const char* keyAlgStr, const char* ctxAlgStr)
{
    const std::vector<std::uint8_t> message{
        0xf8, 0x66, 0xae, 0x4a, 0x8c, 0x37, 0xce, 0x71, 0xc0, 0xe0, 0x47, 0xec, 0xdf, 0x0b, 0x6b,
        0xd0, 0x7f, 0x8b, 0x11, 0xad, 0xbd, 0x92, 0xf3, 0x63, 0xca, 0x24, 0x55, 0x36, 0xa7, 0xcb,
        0xe8, 0x24, 0x2c, 0x8d, 0xed, 0x75, 0x4f, 0x1b, 0x9d, 0x95, 0xa3, 0x4b, 0xc9, 0x1f, 0x1f,
        0xc8, 0xbe, 0x3a, 0x21, 0x08, 0x6b, 0x28, 0xb2, 0x7f, 0xc6, 0x1c, 0x0c, 0x13, 0x6b, 0x4c,
        0x5a, 0xcf, 0x86, 0x48, 0xbe, 0xdb, 0xf4, 0x8a, 0x98, 0xac, 0xa5, 0x4e, 0x06, 0x78, 0x45,
        0xa4, 0xa7, 0xed, 0x1b, 0xc3, 0xa5, 0x22, 0x31, 0xa0, 0xf2, 0xce, 0xb5, 0xbf, 0xd1, 0xb8,
        0x9f, 0x49, 0x99, 0x6e, 0x94, 0x60, 0xb5, 0x3a, 0x0a, 0xaf, 0xf0, 0x52, 0xae, 0x45, 0xf0,
        0x4f, 0x02, 0xa3, 0xff, 0xe0, 0x4b, 0x13, 0x12, 0xc0, 0xaa, 0x3c, 0x03, 0xe5, 0x89, 0xf4,
        0x22, 0xfb, 0x38, 0x55, 0xec, 0x10, 0xd8, 0x13,
    };

    ReadOnlyMemRegion inMsg(message.data(), message.size());

    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    const auto keyAlgId = provider->ConvertToAlgId(keyAlgStr);

    auto privateKeyRes =
        provider->GeneratePrivateKey(keyAlgId, kAllowVerification | kAllowSignature);
    ASSERT_TRUE(privateKeyRes) << privateKeyRes.Error().Message();
    auto& privateKey = privateKeyRes.Value();
    ASSERT_TRUE(privateKey);

    auto publicKey = privateKey->GetPublicKey();
    ASSERT_TRUE(publicKey) << publicKey.Error().Message();
    ASSERT_TRUE(publicKey.Value());

    const auto ctxAlgId = provider->ConvertToAlgId(ctxAlgStr);

    auto sigCtx = provider->CreateSignerPrivateCtx(ctxAlgId).Value();

    {
        auto res = sigCtx->SetKey((*privateKey));
        ASSERT_TRUE(res) << res.Error().Message();
    }

    auto sig = sigCtx->Sign(inMsg);
    ASSERT_TRUE(sig) << sig.Error().Message();

    ReadOnlyMemRegion sigToRoMR(reinterpret_cast<const std::uint8_t*>(sig->data()), sig->size());
    ASSERT_NE(sig->size(), 0);

    auto verCtx = provider->CreateVerifierPublicCtx(ctxAlgId).Value();

    {
        auto res = verCtx->SetKey(*publicKey.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    auto res = verCtx->Verify(inMsg, sigToRoMR);
    ASSERT_TRUE(res) << res.Error().Message();

    ASSERT_TRUE(*res);
}

} // namespace

TEST(CrypSignerVerifier, SignAndVerifyRsaSsaPssSha256)
{
    SignAndVerify("RSASSA/PSS,SHA-256,RSA-2048",
                  "import_data/rsa_pss_ssa_priv_key.bin",
                  "import_data/rsa_pss_ssa_pub_key.bin");
}

TEST(CrypSignerVerifier, SignAndVerifyRsaSsaPkcs1V1x5Sha256)
{
    SignAndVerify("RSASSA/PKCS1-v1_5,SHA-256,RSA-2048",
                  "import_data/rsa_pkcs1_ssa_priv_key.bin",
                  "import_data/rsa_pkcs1_ssa_pub_key.bin");
}

TEST(CrypSignerVerifier, signAndVerifyWithRsa2048)
{
    SignAndVerifyWithRsa("RSA-2048", "RSASSA/PSS,SHA-256,RSA-2048");
}

TEST(CrypSignerVerifier, signAndVerifyWithRsa3072)
{
    SignAndVerifyWithRsa("RSA-3072", "RSASSA/PSS,SHA-256,RSA-3072");
}

TEST(CrypSignerVerifier, signAndVerifyWithRsa4096)
{
    SignAndVerifyWithRsa("RSA-4096", "RSASSA/PSS,SHA-256,RSA-4096");
}

TEST(CrypSignerVerifier, signAndVerifyWithRsa3072PKCS1)
{
    SignAndVerifyWithRsa("RSA-3072", "RSASSA/PKCS1-v1_5,SHA-256,RSA-3072");
}

TEST(CrypSignerVerifier, signAndVerifyWithRsa4096PKCS1)
{
    SignAndVerifyWithRsa("RSA-4096", "RSASSA/PKCS1-v1_5,SHA-256,RSA-4096");
}

TEST(CrypSignerVerifier, BugVerification23686)
{
    SignAndVerifyWithRsaBugVerification23686("RSASSA/PSS,SHA-256,RSA-2048");
}

} // namespace rsa

} // namespace qt
} // namespace crypto
} // namespace ara
