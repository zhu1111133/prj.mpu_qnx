/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/message_authn_code_ctx.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BitwiseUtil.hpp"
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

const core::StringView kC1 = "import_data/txt/cmac_aes_128.txt";

const core::StringView kC2 = "import_data/txt/gmac_aes_128.txt";

const core::StringView kC3 = "import_data/txt/cmac_aes_256.txt";

const core::StringView kC4 = "import_data/txt/cmac_aes_128_2.txt";

const core::StringView kC5 = "CMAC/AES-128";

const core::StringView kC6 = "GMAC/AES-128";

const core::StringView kC7 = "GMAC/AES-256";

const AllowedUsageFlags kC8 = kAllowDataEncryption;

const auto kC9 = bytes::fromHex(
    "6bc1bee22e409f96e93d7e117393172aae2d8a571e03ac9c9eb76fac45af8e5130c81c46a35ce41"
    "1e5fbc1191a0a52eff69f2445df4f9b17ad2b417be66c3710");

const auto kC10 = bytes::fromHex("51f0bebf7e3b9d92fc49741779363cfe");

const std::uint8_t kC11 = 1;

const auto kC12 = bytes::fromHex("cafebabefacedbaddecaf888");

const AllowedUsageFlags kC13 = kAllowSignature;

const std::vector<std::uint8_t> kC14 = {0x0000};

const core::StringView kC15 = "AES-256";

const core::StringView kC16 = "AES-128";

const core::StringView kC17 = "import_data/txt/hmac_key.txt";

const core::StringView kC18 = "HMAC/SHA-256";

const auto kC19 = bytes::fromHex("4869205468657265");

const auto kC20 =
    bytes::fromHex("b0344c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7");

const size_t kC21{0};

const auto kC22{bytes::fromHex("bebf7e3b9d92fc49741779363cfe")};

const auto kC23 = bytes::fromHex("4c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7");

const core::StringView kC24 = "import_data/txt/cmac_aes_128_allow_signature.txt";

const core::StringView kC25 = "import_data/txt/cmac_aes_128_allow_verification.txt";

const core::StringView kC26 = "import_data/txt/cmac_aes_128_allow_signature_and_verification.txt";

const auto kC27 = bytes::fromHex(
    "3ad77bb40d7a3660a89ecaf32466ef97f5d3d58503b9699de785895a96fdbaaf43b1cd7f598ece23881b00e3ed0306"
    "887b0c785e27e8ad3f8223207104725dd4");

const auto kC28 = bytes::fromHex("5f91d77123ef5eb9997913849b8dc1e9");

const auto kC29 = bytes::fromHex("9e5e061d6ae24bbbbe859ad9486e99cf");

const auto kC30 =
    bytes::fromHex("6bc1bee22e409f96e93d7e117393172aae2d8a571e03ac9c9eb76fac45af8e51");

const auto kC31 =
    bytes::fromHex("30c81c46a35ce411e5fbc1191a0a52eff69f2445df4f9b17ad2b417be66c3710");

} // namespace

TEST(MessageAuthenticationCode, QT_1)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Step 1
    auto symmKeyCmac = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC1);
    ASSERT_TRUE(symmKeyCmac);
    ASSERT_TRUE(symmKeyCmac.HasValue());

    auto algId = provider->ConvertToAlgId(kC5);
    ASSERT_NE(algId, kAlgIdUndefined);

    // Step 2
    auto mac = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(mac.HasValue());
    const auto& macCtx = mac.Value();

    // Step 3
    auto setKeyResult = macCtx->SetKey(*symmKeyCmac.Value(), CryptoTransform::kMacGenerate);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 4
    auto startResult = macCtx->Start();
    ASSERT_TRUE(startResult.HasValue()) << "Error : " << startResult.Error().Message();

    ReadOnlyMemRegion messageMemRegion(kC9.data(), kC9.size());

    auto updateResult = macCtx->Update(messageMemRegion);
    ASSERT_TRUE(updateResult.HasValue()) << "Error :" << updateResult.Error().Message();

    auto finishResult = macCtx->Finish();
    ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();

    // Step 5
    ReadOnlyMemRegion expectedMessage(kC10.data(), kC10.size());
    auto verifyDigest = macCtx->GetDigestService()->Compare(expectedMessage, kC21);
    ASSERT_TRUE(verifyDigest.HasValue()) << "Error : " << verifyDigest.Error().Message();
    ASSERT_TRUE(verifyDigest.Value());

    // Step 6
    {
        const size_t offset = 2;
        auto digest = macCtx->GetDigest(offset);
        ASSERT_TRUE(digest.HasValue()) << "Error : " << digest.Error().Message();
        const auto expected = core::Span<const uint8_t>{kC10}.subspan(offset);
        auto verifyDigest = macCtx->GetDigestService()->Compare(kC22, offset);
        ASSERT_TRUE(verifyDigest.HasValue()) << "Error : " << verifyDigest.Error().Message();
        ASSERT_TRUE(bytes::eq(*digest, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                                  << "have     = " << bytes::toHex(digest.Value());
    }

    // Step 7
    auto reset = macCtx->Reset();
    ASSERT_TRUE(reset.HasValue()) << "Error : " << reset.Error().Message();
    ASSERT_FALSE(macCtx->IsInitialized());
    ASSERT_EQ(macCtx->GetDigestService()->IsStarted(), false);
    ASSERT_EQ(macCtx->GetDigestService()->IsFinished(), false);
}

TEST(MessageAuthenticationCode, QT_2)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdCmac128 = provider->ConvertToAlgId(kC5);
    auto algIdGmac128 = provider->ConvertToAlgId(kC6);
    auto algIdGmac256 = provider->ConvertToAlgId(kC7);
    auto seedAlgId256 = provider->ConvertToAlgId(kC15);
    auto seedAlgId128 = provider->ConvertToAlgId(kC16);

    ASSERT_NE(algIdCmac128, kAlgIdUndefined);
    ASSERT_NE(algIdGmac128, kAlgIdUndefined);
    ASSERT_NE(algIdGmac256, kAlgIdUndefined);
    ASSERT_NE(seedAlgId256, kAlgIdUndefined);
    ASSERT_NE(seedAlgId128, kAlgIdUndefined);

    // Step 1

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKeyGmac = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC2);
    ASSERT_TRUE(symmKeyGmac);
    ASSERT_TRUE(symmKeyGmac.HasValue());

    // Step 2
    auto seedGmac256 = provider->GenerateSeed(seedAlgId256, kC13);
    ASSERT_TRUE(seedGmac256.HasValue()) << "Error : " << seedGmac256.Error().Message();
    const auto& seedGmaC256 = seedGmac256.Value();

    // Step 3
    auto mac = provider->CreateMessageAuthCodeCtx(algIdGmac128);
    ASSERT_TRUE(mac.HasValue()) << "Error : " << mac.Error().Message();
    const auto& macCtx = mac.Value();

    // Step 4
    ReadOnlyMemRegion ivMemRegion(kC12.data(), kC12.size());
    auto isStartedIV = macCtx->Start(ivMemRegion);
    ASSERT_FALSE(isStartedIV.HasValue());
    ASSERT_TRUE(isStartedIV.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));

    // Step 5
    auto isStartedSeed = macCtx->Start(*seedGmaC256);
    ASSERT_TRUE(!isStartedSeed.HasValue());
    ASSERT_TRUE(isStartedSeed.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));

    // Step 6
    auto setKeyResult = macCtx->SetKey(*symmKeyGmac.Value());
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 7
    auto invalidIvStart = macCtx->Start(kC14);
    ASSERT_FALSE(invalidIvStart.HasValue());
    ASSERT_TRUE(invalidIvStart.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));

    // Step 8
    auto seedGmac128 = provider->GenerateSeed(seedAlgId128, kC8);
    ASSERT_TRUE(seedGmac128.HasValue()) << "Error : " << seedGmac128.Error().Message();
    const auto& seedGmaC128 = seedGmac128.Value();

    // Step 9
    auto isStartedSeedGmaC128 = macCtx->Start(*seedGmaC128);
    ASSERT_FALSE(isStartedSeedGmaC128.HasValue());
    ASSERT_TRUE(isStartedSeedGmaC128.CheckError(CryptoErrorDomain::Errc::kUsageViolation));

    // Step 10
    auto macCmaC128 = provider->CreateMessageAuthCodeCtx(algIdCmac128);
    ASSERT_TRUE(macCmaC128.HasValue()) << "Error : " << macCmaC128.Error().Message();
    const auto& macCtxCmac128 = macCmaC128.Value();

    // Step 11
    auto symmKeyCmac128 = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC1);
    ASSERT_TRUE(symmKeyCmac128);
    ASSERT_TRUE(symmKeyCmac128.HasValue());

    // Step 12
    setKeyResult = macCtxCmac128->SetKey(*symmKeyCmac128.Value(), CryptoTransform::kMacGenerate);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 13
    auto isStartedIvCmac = macCtxCmac128->Start(ivMemRegion);
    ASSERT_FALSE(isStartedIvCmac.HasValue());
    ASSERT_TRUE(isStartedIvCmac.CheckError(CryptoErrorDomain::Errc::kUnsupported));

    // Step 14
    auto isStartedSeed256 = macCtxCmac128->Start(*seedGmaC256);
    ASSERT_FALSE(isStartedSeed256.HasValue());
    ASSERT_TRUE(isStartedSeed256.CheckError(CryptoErrorDomain::Errc::kUnsupported));
}

TEST(MessageAuthenticationCode, QT_3)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdCmac128 = provider->ConvertToAlgId(kC5);
    ASSERT_NE(algIdCmac128, kAlgIdUndefined);

    // Step 1
    auto mac = provider->CreateMessageAuthCodeCtx(algIdCmac128);
    ASSERT_TRUE(mac.HasValue()) << "Error : " << mac.Error().Message();
    const auto& macCtx = mac.Value();

    // Step 2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKeyCmac = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC1);
    ASSERT_TRUE(symmKeyCmac);
    ASSERT_TRUE(symmKeyCmac.HasValue());

    // Step 3
    {
        auto updateResult = macCtx->Update(*symmKeyCmac.Value());
        ASSERT_FALSE(updateResult.HasValue());
        ASSERT_TRUE(updateResult.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    }

    // Step 4
    {
        ReadOnlyMemRegion kText(kC9.data(), kC9.size());
        auto updateResult = macCtx->Update(kText);
        ASSERT_FALSE(updateResult.HasValue());
        ASSERT_TRUE(updateResult.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    }

    // Step 5
    // Test failing due to missing implementation
    {
        auto updateResult = macCtx->Update(kC11);
        ASSERT_FALSE(updateResult.HasValue());
        ASSERT_TRUE(updateResult.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    }
}

TEST(MessageAuthenticationCode, QT_4)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdCmac128 = provider->ConvertToAlgId(kC5);
    ASSERT_NE(algIdCmac128, kAlgIdUndefined);

    // Step 1
    auto mac = provider->CreateMessageAuthCodeCtx(algIdCmac128);
    ASSERT_TRUE(mac.HasValue()) << "Error : " << mac.Error().Message();
    const auto& macCtx = mac.Value();

    // Step 2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKeyCmac = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC1);
    ASSERT_TRUE(symmKeyCmac);
    ASSERT_TRUE(symmKeyCmac.HasValue());

    // Step 3

    auto finishResult = macCtx->Finish();
    ASSERT_FALSE(finishResult.HasValue());
    ASSERT_TRUE(finishResult.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));

    // Step 4
    auto setKeyResult = macCtx->SetKey(*symmKeyCmac.Value());
    ASSERT_TRUE(setKeyResult.HasValue()) << setKeyResult.Error().Message();

    // Step 5
    auto startResult = macCtx->Start();
    ASSERT_TRUE(startResult.HasValue()) << "Error : " << startResult.Error().Message();

    // Step 6
    finishResult = macCtx->Finish();
    ASSERT_FALSE(finishResult.HasValue());
    ASSERT_TRUE(finishResult.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
}

TEST(MessageAuthenticationCode, QT_5)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdCmac128 = provider->ConvertToAlgId(kC5);
    ASSERT_NE(algIdCmac128, kAlgIdUndefined);

    // Step 1
    auto mac = provider->CreateMessageAuthCodeCtx(algIdCmac128);
    ASSERT_TRUE(mac.HasValue()) << "Error : " << mac.Error().Message();
    const auto& macCtx = mac.Value();

    // Step 2
    auto digest = macCtx->GetDigest(kC11);
    ASSERT_FALSE(digest.HasValue());
    ASSERT_TRUE(digest.CheckError(CryptoErrorDomain::Errc::kProcessingNotFinished));
}

TEST(MessageAuthenticationCode, QT_6)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdCmac128 = provider->ConvertToAlgId(kC5);
    auto algIdGmac128 = provider->ConvertToAlgId(kC6);

    ASSERT_NE(algIdCmac128, kAlgIdUndefined);
    ASSERT_NE(algIdGmac128, kAlgIdUndefined);

    // Step 1
    auto mac = provider->CreateMessageAuthCodeCtx(algIdCmac128);
    ASSERT_TRUE(mac.HasValue()) << "Error : " << mac.Error().Message();
    const auto& macCtx = mac.Value();

    // Step 2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKeyGmac = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC3);
    ASSERT_TRUE(symmKeyGmac);
    ASSERT_TRUE(symmKeyGmac.HasValue());

    // Step 3
    auto setKeyResult = macCtx->SetKey(*symmKeyGmac.Value());
    ASSERT_FALSE(setKeyResult.HasValue());
    ASSERT_TRUE(setKeyResult.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));

    // Step 4
    auto symmKeyCmac = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC4);
    ASSERT_TRUE(symmKeyCmac);
    ASSERT_TRUE(symmKeyCmac.HasValue());

    // Step 5
    setKeyResult = macCtx->SetKey(*symmKeyCmac.Value());
    ASSERT_FALSE(setKeyResult.HasValue());
    ASSERT_TRUE(setKeyResult.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
}

TEST(MessageAuthenticationCode, QT_7)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC18);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Step 1
    auto symmKeyCmac = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC17);
    ASSERT_TRUE(symmKeyCmac);
    ASSERT_TRUE(symmKeyCmac.HasValue());

    // Step 2
    auto mac = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(mac.HasValue());
    const auto& macCtx = mac.Value();

    // Step 3
    auto setKeyResult = macCtx->SetKey(*symmKeyCmac.Value(), CryptoTransform::kMacGenerate);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 4
    auto startResult = macCtx->Start();
    ASSERT_TRUE(startResult.HasValue()) << "Error : " << startResult.Error().Message();

    auto updateResult = macCtx->Update(kC19);
    ASSERT_TRUE(updateResult.HasValue()) << "Error :" << updateResult.Error().Message();

    auto finishResult = macCtx->Finish();
    ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();

    // Step 5
    auto digest = macCtx->GetDigest();
    ASSERT_TRUE(digest.HasValue()) << "Error : " << digest.Error().Message();

    auto verifyDigest = macCtx->GetDigestService()->Compare(kC20, kC21);

    ASSERT_TRUE(verifyDigest.HasValue()) << "Error : " << verifyDigest.Error().Message();
    ASSERT_TRUE(verifyDigest.Value()) << "expected = " << bytes::toHex(kC20) << "\n"
                                      << "have     = " << bytes::toHex(digest.Value());

    // Step 6
    {
        const auto offset = 2;
        digest = macCtx->GetDigest(offset);
        ASSERT_TRUE(digest.HasValue()) << "Error : " << digest.Error().Message();

        const auto expected = ReadOnlyMemRegion{kC20}.subspan(2);
        ASSERT_TRUE(bytes::eq(*digest, expected)) << "want = " << bytes::toHex(expected) << "\n"
                                                  << "have = " << bytes::toHex(*digest);
    }

    // Step 7
    {
        const auto offset = macCtx->GetDigestService()->GetDigestSize() + 1;
        auto digest = macCtx->GetDigest(offset);
        ASSERT_TRUE(digest) << digest.Error().Message();
        ASSERT_TRUE(digest->empty());
    }

    // Step 8
    {
        ReadOnlyMemRegion expectedMessage(kC23.data(), kC23.size());
        const auto offset = 2;
        digest = macCtx->GetDigest(offset);
        ASSERT_TRUE(digest.HasValue()) << "Error : " << digest.Error().Message();
        auto expected = ReadOnlyMemRegion{kC20}.subspan(offset);
        verifyDigest = macCtx->GetDigestService()->Compare(kC23, offset);
        ASSERT_TRUE(verifyDigest.HasValue()) << "Error : " << verifyDigest.Error().Message();
        ASSERT_TRUE(bytes::eq(*digest, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                                  << "have     = " << bytes::toHex(digest.Value());
    }

    // Step 9
    auto reset = macCtx->Reset();
    ASSERT_TRUE(reset.HasValue()) << "Error : " << reset.Error().Message();
    ASSERT_FALSE(macCtx->IsInitialized());
    ASSERT_EQ(macCtx->GetDigestService()->IsStarted(), false);
    ASSERT_EQ(macCtx->GetDigestService()->IsFinished(), false);
}

TEST(MessageAuthenticationCode, QT8_VerifyAndGenerate_SetKeyNotCalled)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS1
    const auto algId = provider->ConvertToAlgId(kC5);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(ctx);

    // TS2
    {
        const auto result = ctx.Value()->Verify(kC9, kC10.size() * 8, kC10, core::nullopt);
        ASSERT_FALSE(result);
        ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidUsageOrder)) << result.Error().Message();
    }

    // TS3
    {
        core::Array<uint8_t, 1024> out{};
        const auto result = ctx.Value()->Generate(kC9, kC10.size() * 8, out, core::nullopt);
        ASSERT_FALSE(result);
        ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidUsageOrder)) << result.Error().Message();
    }
}

TEST(MessageAuthenticationCode, QT9_Verify_KeyIsMissingAllowVerification)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS1
    const auto algId = provider->ConvertToAlgId(kC5);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(ctx);

    {
        // TS2
        auto ksp = LoadKeyStorageProvider();
        ASSERT_TRUE(ksp);

        const auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC24);
        ASSERT_TRUE(key) << key.Error().Message();

        // TS3
        auto result = ctx.Value()->SetKey(**key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    // TS4
    const auto result = ctx.Value()->Verify(kC9, kC10.size() * 8, kC10, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation)) << result.Error().Message();
}

TEST(MessageAuthenticationCode, QT10_Generate_KeyIsMissingAllowSignature)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS1
    const auto algId = provider->ConvertToAlgId(kC5);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(ctx);

    {
        // TS1
        auto ksp = LoadKeyStorageProvider();
        ASSERT_TRUE(ksp);

        const auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC25);
        ASSERT_TRUE(key) << key.Error().Message();

        // TS3
        auto result = ctx.Value()->SetKey(**key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    // TS4
    core::Array<uint8_t, 1024> out{};
    const auto result = ctx.Value()->Generate(kC9, kC10.size() * 8, out, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation)) << result.Error().Message();
}

TEST(MessageAuthenticationCode, QT11_VerifyAndGenerate_WrongTransform)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS1
    const auto algId = provider->ConvertToAlgId(kC5);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(ctx);

    // TS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    const auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC26);
    ASSERT_TRUE(key) << key.Error().Message();

    // TS3
    {
        auto result = ctx.Value()->SetKey(**key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    // TS4
    {
        const auto result = ctx.Value()->Verify(kC9, kC10.size() * 8, kC10, core::nullopt);
        ASSERT_FALSE(result);
        ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation)) << result.Error().Message();
    }

    // TS5
    {
        auto result = ctx.Value()->SetKey(**key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    // TS6
    {
        core::Array<uint8_t, 1024> out{};
        const auto result = ctx.Value()->Generate(kC9, kC10.size() * 8, out, core::nullopt);
        ASSERT_FALSE(result);
        ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation)) << result.Error().Message();
    }
}

TEST(MessageAuthenticationCode, QT12_Verify_ExpectedMacNotOfTruncationLength)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS1
    const auto algId = provider->ConvertToAlgId(kC5);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(ctx);

    {
        // TS2
        auto ksp = LoadKeyStorageProvider();
        ASSERT_TRUE(ksp);

        const auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC25);
        ASSERT_TRUE(key) << key.Error().Message();

        // TS3
        auto result = ctx.Value()->SetKey(**key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    // TS4
    const auto result = ctx.Value()->Verify(kC9, kC10.size() * 8 - 16, kC10, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompatibleArguments)) << result.Error().Message();
}

TEST(MessageAuthenticationCode, QT13_Generate_OutputHasInsufficientCapacity)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS1
    const auto algId = provider->ConvertToAlgId(kC5);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(ctx);

    {
        // TS2
        auto ksp = LoadKeyStorageProvider();
        ASSERT_TRUE(ksp);

        const auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC24);
        ASSERT_TRUE(key) << key.Error().Message();

        // TS3
        auto result = ctx.Value()->SetKey(**key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    // TS4
    core::Array<uint8_t, 8> out{};
    const auto result = ctx.Value()->Generate(kC9, out.size() * 8 + 16, out, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInsufficientCapacity)) << result.Error().Message();
}

TEST(MessageAuthenticationCode, QT14_VerifyAndGenerate_IvExpectedButNotProvided)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS1
    const auto algId = provider->ConvertToAlgId(kC6);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(ctx);

    // TS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    const auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC2);
    ASSERT_TRUE(key) << key.Error().Message();

    // TS3
    {
        auto result = ctx.Value()->SetKey(**key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    // TS4
    {
        const auto result = ctx.Value()->Verify({}, 0, {}, core::nullopt);
        ASSERT_FALSE(result);
        ASSERT_TRUE(result.CheckError(CryptoErrc::kMissingArgument)) << result.Error().Message();
    }

    // TS5
    {
        const auto result = ctx.Value()->Verify({}, 0, {}, ReadOnlyMemRegion{kC12}.subspan(0, 8));
        ASSERT_FALSE(result);
        ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize)) << result.Error().Message();
    }

    // TS6
    {
        auto result = ctx.Value()->SetKey(**key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    // TS7
    {
        const auto result = ctx.Value()->Generate({}, 0, {}, core::nullopt);
        ASSERT_FALSE(result);
        ASSERT_TRUE(result.CheckError(CryptoErrc::kMissingArgument)) << result.Error().Message();
    }

    // TS8
    {
        const auto result = ctx.Value()->Generate({}, 0, {}, ReadOnlyMemRegion{kC12}.subspan(0, 8));
        ASSERT_FALSE(result);
        ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize)) << result.Error().Message();
    }
}

namespace
{

void MacVerify(core::StringView ctxAlgId,
               core::StringView keyDataFile,
               ReadOnlyMemRegion msg,
               size_t truncationLength,
               ReadOnlyMemRegion expectedMac,
               core::Optional<ReadOnlyMemRegion> iv,
               bool expectedResult)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS1
    const auto algId = provider->ConvertToAlgId(ctxAlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(ctx);

    {
        // TS2
        auto ksp = LoadKeyStorageProvider();
        ASSERT_TRUE(ksp);

        const auto key =
            util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, keyDataFile);
        ASSERT_TRUE(key) << key.Error().Message();

        // TS3
        auto result = ctx.Value()->SetKey(**key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    // TS4
    const auto result = ctx.Value()->Verify(msg, truncationLength, expectedMac, iv);
    ASSERT_TRUE(result) << result.Error().Message();
    ASSERT_EQ(*result, expectedResult);
}

void MacGenerate(core::StringView ctxAlgId,
                 core::StringView keyDataFile,
                 ReadOnlyMemRegion msg,
                 size_t truncationLength,
                 ReadOnlyMemRegion expectedMac,
                 core::Optional<ReadOnlyMemRegion> iv)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS1
    const auto algId = provider->ConvertToAlgId(ctxAlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(ctx);

    {
        // TS2
        auto ksp = LoadKeyStorageProvider();
        ASSERT_TRUE(ksp);

        const auto key =
            util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, keyDataFile);
        ASSERT_TRUE(key) << key.Error().Message();

        // TS3
        auto result = ctx.Value()->SetKey(**key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    // TS4
    core::Array<uint8_t, 1024> mac{};
    const auto result = ctx.Value()->Generate(msg, truncationLength, mac, iv);
    ASSERT_TRUE(result) << result.Error().Message();
    ASSERT_EQ(*result, expectedMac.size());

    if (*result != 0)
    {
        const auto have = ReadOnlyMemRegion{mac}.subspan(0, *result);
        ASSERT_TRUE(BitwiseCompare(have, expectedMac, truncationLength))
            << "want=" << bytes::toHex(expectedMac) << "\n"
            << "have=" << bytes::toHex(have);
    }
}

} // namespace

TEST(MessageAuthenticationCode, QT15_Verify_TruncationLengthIsZero)
{
    MacVerify(kC5, kC25, kC9, 0, kC10, core::nullopt, false);
}

TEST(MessageAuthenticationCode, QT16_Generate_TruncationLengthIsZero)
{
    MacGenerate(kC5, kC24, kC9, 0, {}, core::nullopt);
}

TEST(MessageAuthenticationCode, QT17_Verify_CMAC_Full)
{
    MacVerify(kC5, kC25, kC9, kC10.size() * 8, kC10, core::nullopt, true);
}

TEST(MessageAuthenticationCode, QT18_Generate_CMAC_Full)
{
    MacGenerate(kC5, kC24, kC9, kC10.size() * 8, kC10, core::nullopt);
}

TEST(MessageAuthenticationCode, QT19_Verify_CMAC_Truncated_FullBytes)
{
    MacVerify(kC5, kC25, kC9, 24, ReadOnlyMemRegion{kC10}.subspan(0, 3), core::nullopt, true);
}

TEST(MessageAuthenticationCode, QT20_Generate_CMAC_Truncated_FullBytes)
{
    MacGenerate(kC5, kC24, kC9, 24, ReadOnlyMemRegion{kC10}.subspan(0, 3), core::nullopt);
}

TEST(MessageAuthenticationCode, QT21_Verify_CMAC_Truncated_PartialLastByte)
{
    MacVerify(kC5, kC25, kC9, 28, ReadOnlyMemRegion{kC10}.subspan(0, 4), core::nullopt, true);
}

TEST(MessageAuthenticationCode, QT22_Generate_CMAC_Truncated_PartialLastByte)
{
    MacGenerate(kC5, kC24, kC9, 28, ReadOnlyMemRegion{kC10}.subspan(0, 4), core::nullopt);
}

TEST(MessageAuthenticationCode, QT23_Verify_HMAC_Full)
{
    MacVerify(kC18, kC17, kC19, kC20.size() * 8, kC20, core::nullopt, true);
}

TEST(MessageAuthenticationCode, QT24_Generate_HMAC_Full)
{
    MacGenerate(kC18, kC17, kC19, kC20.size() * 8, kC20, core::nullopt);
}

TEST(MessageAuthenticationCode, QT25_Verify_HMAC_Truncated_FullBytes)
{
    MacVerify(kC18, kC17, kC19, 24, ReadOnlyMemRegion{kC20}.subspan(0, 3), core::nullopt, true);
}

TEST(MessageAuthenticationCode, QT26_Generate_HMAC_Truncated_FullBytes)
{
    MacGenerate(kC18, kC17, kC19, 24, ReadOnlyMemRegion{kC20}.subspan(0, 3), core::nullopt);
}

TEST(MessageAuthenticationCode, QT27_Verify_HMAC_Truncated_PartialLastByte)
{
    MacVerify(kC18, kC17, kC19, 28, ReadOnlyMemRegion{kC20}.subspan(0, 4), core::nullopt, true);
}

TEST(MessageAuthenticationCode, QT28_Generate_HMAC_Truncated_PartialLastByte)
{
    MacGenerate(kC18, kC17, kC19, 28, ReadOnlyMemRegion{kC20}.subspan(0, 4), core::nullopt);
}

TEST(MessageAuthenticationCode, QT29_Verify_GMAC_Full)
{
    MacVerify(kC6, kC2, kC27, kC28.size() * 8, kC28, kC12, true);
}

TEST(MessageAuthenticationCode, QT30_Generate_GMAC_Full)
{
    MacGenerate(kC6, kC2, kC27, kC28.size() * 8, kC28, kC12);
}

TEST(MessageAuthenticationCode, QT31_Verify_GMAC_Truncated_FullBytes)
{
    MacVerify(kC6, kC2, kC27, 24, ReadOnlyMemRegion{kC28}.subspan(0, 3), kC12, true);
}

TEST(MessageAuthenticationCode, QT32_Generate_GMAC_Truncated_FullBytes)
{
    MacGenerate(kC6, kC2, kC27, 24, ReadOnlyMemRegion{kC28}.subspan(0, 3), kC12);
}

TEST(MessageAuthenticationCode, QT33_Verify_GMAC_Truncated_PartialLastByte)
{
    MacVerify(kC6, kC2, kC27, 28, ReadOnlyMemRegion{kC28}.subspan(0, 4), kC12, true);
}

TEST(MessageAuthenticationCode, QT34_Generate_GMAC_Truncated_PartialLastByte)
{
    MacGenerate(kC6, kC2, kC27, 28, ReadOnlyMemRegion{kC28}.subspan(0, 4), kC12);
}

TEST(MessageAuthenticationCode, QT_35) // Test Restart CMAC
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Step 1
    auto symmKeyCmac = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC1);
    ASSERT_TRUE(symmKeyCmac);
    ASSERT_TRUE(symmKeyCmac.HasValue());

    auto algId = provider->ConvertToAlgId(kC5);
    ASSERT_NE(algId, kAlgIdUndefined);

    // Step 2
    auto mac = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(mac.HasValue());
    const auto& macCtx = mac.Value();

    // Step 3
    auto setKeyResult = macCtx->SetKey(*symmKeyCmac.Value(), CryptoTransform::kMacGenerate);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 4
    auto startResult = macCtx->Start();
    ASSERT_TRUE(startResult.HasValue()) << "Error : " << startResult.Error().Message();

    auto updateResult = macCtx->Update(kC9);
    ASSERT_TRUE(updateResult.HasValue()) << "Error :" << updateResult.Error().Message();

    // Step 5 -- RESTART
    startResult = macCtx->Start();
    ASSERT_TRUE(startResult.HasValue()) << "Error : " << startResult.Error().Message();

    updateResult = macCtx->Update(kC9);
    ASSERT_TRUE(updateResult.HasValue()) << "Error :" << updateResult.Error().Message();

    auto finishResult = macCtx->Finish();
    ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();

    // Step 6
    auto verifyDigest = macCtx->GetDigestService()->Compare(kC10, kC21);
    ASSERT_TRUE(verifyDigest.HasValue()) << "Error : " << verifyDigest.Error().Message();
    ASSERT_TRUE(verifyDigest.Value());

    // Step 7 -- REEXECUTE again the tests
    startResult = macCtx->Start();
    ASSERT_TRUE(startResult.HasValue()) << "Error : " << startResult.Error().Message();

    updateResult = macCtx->Update(kC9);
    ASSERT_TRUE(updateResult.HasValue()) << "Error :" << updateResult.Error().Message();

    finishResult = macCtx->Finish();
    ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();

    // Step 8
    verifyDigest = macCtx->GetDigestService()->Compare(kC10, kC21);
    ASSERT_TRUE(verifyDigest.HasValue()) << "Error : " << verifyDigest.Error().Message();
    ASSERT_TRUE(verifyDigest.Value());
}

TEST(MessageAuthenticationCode, QT_36) // Test Restart HMAC
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC18);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Step 1
    auto symmKeyCmac = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC17);
    ASSERT_TRUE(symmKeyCmac);
    ASSERT_TRUE(symmKeyCmac.HasValue());

    // Step 2
    auto mac = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(mac.HasValue());
    const auto& macCtx = mac.Value();

    // Step 3
    auto setKeyResult = macCtx->SetKey(*symmKeyCmac.Value(), CryptoTransform::kMacGenerate);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 4
    auto startResult = macCtx->Start();
    ASSERT_TRUE(startResult.HasValue()) << "Error : " << startResult.Error().Message();

    auto updateResult = macCtx->Update(kC19);
    ASSERT_TRUE(updateResult.HasValue()) << "Error :" << updateResult.Error().Message();

    // Step 5 -- RESTART
    startResult = macCtx->Start();
    ASSERT_TRUE(startResult.HasValue()) << "Error : " << startResult.Error().Message();

    updateResult = macCtx->Update(kC19);
    ASSERT_TRUE(updateResult.HasValue()) << "Error :" << updateResult.Error().Message();

    auto finishResult = macCtx->Finish();
    ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();

    // Step 6
    auto digest = macCtx->GetDigest();
    ASSERT_TRUE(digest.HasValue()) << "Error : " << digest.Error().Message();

    auto verifyDigest = macCtx->GetDigestService()->Compare(kC20, kC21);

    ASSERT_TRUE(verifyDigest.HasValue()) << "Error : " << verifyDigest.Error().Message();
    ASSERT_TRUE(verifyDigest.Value()) << "expected = " << bytes::toHex(kC20) << "\n"
                                      << "have     = " << bytes::toHex(digest.Value());

    // Step 7 -- REEXECUTE the test
    startResult = macCtx->Start();
    ASSERT_TRUE(startResult.HasValue()) << "Error : " << startResult.Error().Message();

    updateResult = macCtx->Update(kC19);
    ASSERT_TRUE(updateResult.HasValue()) << "Error :" << updateResult.Error().Message();

    finishResult = macCtx->Finish();
    ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();

    // Step 8
    digest = macCtx->GetDigest();
    ASSERT_TRUE(digest.HasValue()) << "Error : " << digest.Error().Message();

    verifyDigest = macCtx->GetDigestService()->Compare(kC20, kC21);

    ASSERT_TRUE(verifyDigest.HasValue()) << "Error : " << verifyDigest.Error().Message();
    ASSERT_TRUE(verifyDigest.Value()) << "expected = " << bytes::toHex(kC20) << "\n"
                                      << "have     = " << bytes::toHex(digest.Value());
}

TEST(MessageAuthenticationCode, QT_37) // Test GMAC
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Step 1
    auto symmKeyGmac = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC2);
    ASSERT_TRUE(symmKeyGmac);
    ASSERT_TRUE(symmKeyGmac.HasValue());

    auto algIdGmac128 = provider->ConvertToAlgId(kC6);

    // Step 2
    auto mac = provider->CreateMessageAuthCodeCtx(algIdGmac128);
    ASSERT_TRUE(mac.HasValue()) << "Error : " << mac.Error().Message();
    const auto& macCtx = mac.Value();

    // Step 3
    auto setKeyResult = macCtx->SetKey(*symmKeyGmac.Value(), CryptoTransform::kMacGenerate);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 4
    auto isStartedIV = macCtx->Start(kC12);
    ASSERT_TRUE(isStartedIV.HasValue());

    auto updateResult = macCtx->Update(kC9);
    ASSERT_TRUE(updateResult.HasValue()) << "Error :" << updateResult.Error().Message();

    auto finishResult = macCtx->Finish();
    ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();

    // Step 5
    auto digest1 = macCtx->GetDigest();
    ASSERT_TRUE(digest1.HasValue()) << "Error : " << digest1.Error().Message();

    auto verifyDigest = macCtx->GetDigestService()->Compare(kC29, kC21);
    ASSERT_TRUE(verifyDigest.HasValue()) << "Error : " << verifyDigest.Error().Message();
    ASSERT_TRUE(verifyDigest.Value());

    ASSERT_TRUE(bytes::eq(*digest1, kC29)) << "expected = " << bytes::toHex(kC29) << "\n"
                                           << "have     = " << bytes::toHex(digest1.Value());

    // Step 6 -- Restart GMAC
    isStartedIV = macCtx->Start(kC12);
    ASSERT_TRUE(isStartedIV.HasValue());

    updateResult = macCtx->Update(kC30);
    ASSERT_TRUE(updateResult.HasValue()) << "Error :" << updateResult.Error().Message();

    updateResult = macCtx->Update(kC31);
    ASSERT_TRUE(updateResult.HasValue()) << "Error :" << updateResult.Error().Message();

    finishResult = macCtx->Finish();
    ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();

    // Step 7
    auto digest2 = macCtx->GetDigest();
    ASSERT_TRUE(digest2.HasValue()) << "Error : " << digest2.Error().Message();

    verifyDigest = macCtx->GetDigestService()->Compare(kC29, kC21);
    ASSERT_TRUE(verifyDigest.HasValue()) << "Error : " << verifyDigest.Error().Message();
    ASSERT_TRUE(bytes::eq(*digest1, *digest2))
        << "expected = " << bytes::toHex(digest1.Value()) << "\n"
        << "have     = " << bytes::toHex(digest2.Value());
}

} // namespace qt
} // namespace crypto
} // namespace ara
