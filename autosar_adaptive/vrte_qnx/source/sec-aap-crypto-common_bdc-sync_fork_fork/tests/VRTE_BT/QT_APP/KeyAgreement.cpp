/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AdaptiveCryptoUtils.hpp"
#include "BytesUtil.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{
using namespace api::utils;

TEST(CrypKeyAgreement, KeyAgree)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto ctxAlgId = cryptoProvider->ConvertToAlgId("ECDH-256");

    auto keyAgree = cryptoProvider->CreateKeyAgreementPrivateCtx(ctxAlgId).Value();

    auto keyAlgId = cryptoProvider->ConvertToAlgId("CURVE25519");

    auto aliceKeyRes = cryptoProvider->GeneratePrivateKey(keyAlgId, kAllowKeyAgreement);
    ASSERT_TRUE(aliceKeyRes) << aliceKeyRes.Error().Message();
    auto& aliceKey = aliceKeyRes.Value();

    auto bobKeyRes = cryptoProvider->GeneratePrivateKey(keyAlgId, kAllowKeyAgreement);
    ASSERT_TRUE(bobKeyRes) << bobKeyRes.Error().Message();
    auto& bobKey = bobKeyRes.Value();

    auto kfdAlgId = cryptoProvider->ConvertToAlgId("PBKDF2,SHA-1");

    auto keyDerivFunc = cryptoProvider->CreateKeyDerivationFunctionCtx(kfdAlgId).Value();

    keyDerivFunc->ConfigIterations(0);

    std::uint8_t salt[] = "salt";
    ReadOnlyMemRegion saltInput(salt, sizeof(salt) - 1);

    keyAgree->SetKey(*aliceKey);

    auto targetAlgId = cryptoProvider->ConvertToAlgId("AES-128");

    const auto bobPub = bobKey->GetPublicKey();
    ASSERT_TRUE(bobPub) << bobPub.Error().Message();
    auto agreeRes1 = keyAgree->AgreeKey(*bobPub.Value(),
                                        keyDerivFunc.get(),
                                        targetAlgId,
                                        kAllowKdfMaterial,
                                        saltInput,
                                        ara::core::nullopt);
    ASSERT_TRUE(agreeRes1) << agreeRes1.Error().Message();
    auto& bobAgreedKey = agreeRes1.Value();

    keyAgree->SetKey(*bobKey);

    const auto alicePub = aliceKey->GetPublicKey().Value();
    auto agreeRes2 = keyAgree->AgreeKey(*alicePub,
                                        keyDerivFunc.get(),
                                        targetAlgId,
                                        kAllowKdfMaterial,
                                        saltInput,
                                        ara::core::nullopt);
    ASSERT_TRUE(agreeRes2) << agreeRes2.Error().Message();
    auto& aliceAgreedKey = agreeRes2.Value();

    ASSERT_TRUE(bobAgreedKey);
    ASSERT_TRUE(aliceAgreedKey);
}

TEST(CrypKeyAgreement, KeyAgreeSeed)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto ctxAlgId = cryptoProvider->ConvertToAlgId("ECDH-256");

    auto keyAgree = cryptoProvider->CreateKeyAgreementPrivateCtx(ctxAlgId).Value();

    auto keyAlgId = cryptoProvider->ConvertToAlgId("CURVE25519");

    auto aliceKeyRes = cryptoProvider->GeneratePrivateKey(keyAlgId, kAllowKeyAgreement);
    ASSERT_TRUE(aliceKeyRes) << aliceKeyRes.Error().Message();
    auto& aliceKey = aliceKeyRes.Value();

    auto bobKeyRes = cryptoProvider->GeneratePrivateKey(keyAlgId, kAllowKeyAgreement);
    ASSERT_TRUE(bobKeyRes) << bobKeyRes.Error().Message();
    auto& bobKey = bobKeyRes.Value();

    auto res = keyAgree->SetKey(*aliceKey);
    ASSERT_TRUE(res) << res.Error().Message();

    const auto bobPub = bobKey->GetPublicKey();
    ASSERT_TRUE(bobPub) << bobPub.Error().Message();

    auto bobAgreedKey = keyAgree->AgreeSeed(*bobPub.Value(), kAllowDataEncryption);
    ASSERT_TRUE(bobAgreedKey) << bobAgreedKey.Error().Message();

    res = keyAgree->SetKey(*bobKey);
    ASSERT_TRUE(res) << res.Error().Message();

    const auto alicePub = aliceKey->GetPublicKey();
    ASSERT_TRUE(alicePub) << alicePub.Error().Message();

    auto aliceAgreedKey = keyAgree->AgreeSeed(*alicePub.Value(), kAllowDataEncryption);
    ASSERT_TRUE(aliceAgreedKey) << aliceAgreedKey.Error().Message();

    ASSERT_TRUE(bobAgreedKey.Value());
    ASSERT_TRUE(aliceAgreedKey.Value());
}

} // namespace qt
} // namespace crypto
} // namespace ara
