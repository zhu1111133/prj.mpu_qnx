/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AdaptiveCryptoUtils.hpp"
#include "AlgId.hpp"
#include "BytesUtil.hpp"
#include "CryptoLog.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{
using namespace api::utils;

static void EncryptorPubDecryptorPriv(const char* keyAlgIdStr);

TEST(CrypEncryptorPubDecryptorPriv, RSA2048)
{
    EncryptorPubDecryptorPriv("RSA-2048");
}

// Tests for encryption/decryption fail for 3072 and 4096 key sizes because of a
// bug with wolfssl.Bug is fixed for versions 4.4.0 and newer

// TEST(Rsa, EncryptDecryptRSA3072)
//{
//    EncryptDecrypt("RSA-3072");
//}

// TEST(Rsa, EncryptDecryptRSA4096)
//{
//    EncryptDecrypt("RSA-4096");
//}

static void EncryptorPubDecryptorPriv(const char* keyAlgIdStr)
{
    const std::vector<std::uint8_t> expectedMsg{0x42, 0x23, 0x05, 0x50, 0x42};

    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    const auto keyAlgId = provider->ConvertToAlgId(keyAlgIdStr);
    ASSERT_NE(keyAlgId, kAlgIdUndefined);

    CryptoAlgId encAlgId;
    CryptoAlgId decAlgId;
    switch (keyAlgId)
    {
    case KeyAlgId::kRsa2048:
        encAlgId = CtxAlgId::ENC_RSA_2048_PKCS1_v1_5;
        decAlgId = CtxAlgId::DEC_RSA_2048_PKCS1_v1_5;
        break;
    default:
        ASSERT_TRUE(false) << "key alg id not supported";
    }

    auto privateKeyRes =
        provider->GeneratePrivateKey(keyAlgId, kAllowDataDecryption | kAllowDataEncryption);
    ASSERT_TRUE(privateKeyRes) << privateKeyRes.Error().Message();
    auto& privateKey = privateKeyRes.Value();
    ASSERT_TRUE(privateKey);

    auto publicKey = privateKey->GetPublicKey();
    ASSERT_TRUE(publicKey) << publicKey.Error().Message();
    ASSERT_TRUE(publicKey.Value());

    // encryption
    cryp::EncryptorPublicCtx::Uptr encCtx = provider->CreateEncryptorPublicCtx(encAlgId).Value();

    {
        auto res = encCtx->SetKey(*publicKey.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    auto cipher = encCtx->ProcessBlock(expectedMsg);
    ASSERT_TRUE(cipher) << cipher.Error().Message();
    LOG_INFO << "cipher size = " << cipher->size();

    // decryption
    cryp::DecryptorPrivateCtx::Uptr decCtx = provider->CreateDecryptorPrivateCtx(decAlgId).Value();

    {
        auto res = decCtx->SetKey(*privateKey);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    ReadOnlyMemRegion inDec(reinterpret_cast<const std::uint8_t*>(cipher->data()), cipher->size());

    auto msg = decCtx->ProcessBlock(inDec);
    ASSERT_TRUE(msg) << msg.Error().Message();
    LOG_INFO << "msg size = " << msg->size();

    // check result

    bool aStatus = bytes::eq(*msg, expectedMsg);
    ASSERT_TRUE(aStatus);
}

TEST(CrypEncryptorPubDecryptorPriv, NoPadding_AlgIds)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    const auto keyAlgId = provider->ConvertToAlgId("RSA-2048");
    ASSERT_NE(keyAlgId, kAlgIdUndefined);

    auto privateKeyRes =
        provider->GeneratePrivateKey(keyAlgId, kAllowDataDecryption | kAllowDataEncryption);
    ASSERT_TRUE(privateKeyRes) << privateKeyRes.Error().Message();

    auto& privateKey = privateKeyRes.Value();
    ASSERT_TRUE(privateKey);

    auto publicKey = privateKey->GetPublicKey();
    ASSERT_TRUE(publicKey) << publicKey.Error().Message();
    ASSERT_TRUE(publicKey.Value());

    // encryption
    const auto encAlgId = provider->ConvertToAlgId("ENC/RSA-2048");
    ASSERT_NE(encAlgId, kAlgIdUndefined);

    cryp::EncryptorPublicCtx::Uptr encCtx = provider->CreateEncryptorPublicCtx(encAlgId).Value();

    {
        auto res = encCtx->SetKey(*publicKey.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    const std::vector<std::uint8_t> msgVector(256, 0x43);

    ReadOnlyMemRegion in{msgVector.data(), msgVector.size()};

    auto cipher = encCtx->ProcessBlock(in);
    ASSERT_TRUE(cipher) << cipher.Error().Message();
    LOG_INFO << "cipher size = " << cipher->size();

    // decryption
    const auto decAlgId = provider->ConvertToAlgId("DEC/RSA-2048");
    ASSERT_NE(decAlgId, kAlgIdUndefined);
    cryp::DecryptorPrivateCtx::Uptr decCtx = provider->CreateDecryptorPrivateCtx(decAlgId).Value();

    {
        auto res = decCtx->SetKey(*privateKey);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    ReadOnlyMemRegion inDec(reinterpret_cast<const std::uint8_t*>(cipher->data()), cipher->size());

    auto msg = decCtx->ProcessBlock(inDec);
    ASSERT_TRUE(msg) << msg.Error().Message();
    LOG_INFO << "msg size = " << msg->size();

    // check result
    ASSERT_TRUE(api::utils::bytes::eq(*msg, msgVector))
        << "expected decrypted = " << api::utils::bytes::toHex(*msg) << "\n"
        << "actual  text = " << api::utils::bytes::toHex(msgVector);
}

TEST(CrypEncryptorPubDecryptorPriv, Padding_AlgId_SupressPadding_True)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    const auto keyAlgId = provider->ConvertToAlgId("RSA-2048");
    ASSERT_NE(keyAlgId, kAlgIdUndefined);

    auto privateKeyRes =
        provider->GeneratePrivateKey(keyAlgId, kAllowDataDecryption | kAllowDataEncryption);
    ASSERT_TRUE(privateKeyRes) << privateKeyRes.Error().Message();

    auto& privateKey = privateKeyRes.Value();
    ASSERT_TRUE(privateKey);

    auto publicKey = privateKey->GetPublicKey();
    ASSERT_TRUE(publicKey) << publicKey.Error().Message();
    ASSERT_TRUE(publicKey.Value());

    // encryption
    const auto encAlgId = provider->ConvertToAlgId("ENC/RSA-2048/PKCS1-v1_5");
    ASSERT_NE(encAlgId, kAlgIdUndefined);

    cryp::EncryptorPublicCtx::Uptr encCtx = provider->CreateEncryptorPublicCtx(encAlgId).Value();

    {
        auto res = encCtx->SetKey(*publicKey.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    const std::vector<std::uint8_t> msgVector(256, 0x43);

    ReadOnlyMemRegion in{msgVector.data(), msgVector.size()};

    auto cipher = encCtx->ProcessBlock(in, true);
    ASSERT_TRUE(cipher) << cipher.Error().Message();
    LOG_INFO << "cipher size = " << cipher->size();

    // decryption
    const auto decAlgId = provider->ConvertToAlgId("DEC/RSA-2048/PKCS1-v1_5");
    ASSERT_NE(decAlgId, kAlgIdUndefined);
    cryp::DecryptorPrivateCtx::Uptr decCtx = provider->CreateDecryptorPrivateCtx(decAlgId).Value();

    {
        auto res = decCtx->SetKey(*privateKey);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    ReadOnlyMemRegion inDec(reinterpret_cast<const std::uint8_t*>(cipher->data()), cipher->size());

    auto msg = decCtx->ProcessBlock(inDec, true);
    ASSERT_TRUE(msg) << msg.Error().Message();
    LOG_INFO << "msg size = " << msg->size();

    // check result
    ASSERT_TRUE(api::utils::bytes::eq(*msg, msgVector))
        << "expected decrypted = " << api::utils::bytes::toHex(*msg) << "\n"
        << "actual  text = " << api::utils::bytes::toHex(msgVector);
}

} // namespace qt
} // namespace crypto
} // namespace ara
