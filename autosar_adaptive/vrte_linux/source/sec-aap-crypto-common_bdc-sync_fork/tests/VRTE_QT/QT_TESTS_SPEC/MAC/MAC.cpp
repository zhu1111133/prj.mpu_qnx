#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/message_authn_code_ctx.h"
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
|   C1) :ref:`KeyData-1`
|   C2) :ref:`KeyData-2`
|   C3) :ref:`KeyData-3`
|   C4) :ref:`KeyData-4`
|   C5) CryptoAlgId = "CMAC/AES-128"
|   C6) CryptoAlgId = "GMAC/AES-128"
|   C7) CryptoAlgId = "GMAC/AES-256"
|   C8) AllowedUsageFlags = kAllowDataEncryption
|   C9) (plain-text) ReadOnlyMemRegion =
"6bc1bee22e409f96e93d7e117393172aae2d8a571e03ac9c9eb76fac45af8e5130c81c46a35ce411e5fbc1191a0a52eff69f2445df4f9b17ad2b417be66c3710
|   C10) (expected MAC) byte-vector = 51f0bebf7e3b9d92fc49741779363cfe
|   C11) IN = 1
|   C12) IV = 0x CAFEBABEFACEDBADDECAF888
|   C13) AllowedUsageFlags = kAllowSignature
|   C14) ReadOnlyMemRegion invalidIV = {0x0000};
*/

// C1
const std::string KeyDataFile_1 = "import_data/txt/cmac_aes_128.txt";

// C2
const std::string KeyDataFile_2 = "import_data/txt/gmac_aes_128.txt";

// C3
const std::string KeyDataFile_3 = "import_data/txt/cmac_aes_256.txt";

// C4
const std::string KeyDataFile_4 = "import_data/txt/cmac_aes_128_2.txt";

// C5
#define C5ALGID "CMAC/AES-128"

// C6
#define C6ALGID "GMAC/AES-128"

// C7
#define C7ALGID "GMAC/AES-256"

// C8
static const AllowedUsageFlags kNotAllowed = kAllowDataEncryption;

// C9
const std::vector<std::uint8_t> kMessage{api::utils::bytes::fromHex(
    "6bc1bee22e409f96e93d7e117393172aae2d8a571e03ac9c9eb76fac45af8e5130c81c46a35ce411e5fbc1191a0a52"
    "eff69f2445df4f9b17ad2b417be66c3710")};

// C10
const std::vector<std::uint8_t> kExpectedMac{
    api::utils::bytes::fromHex("51f0bebf7e3b9d92fc49741779363cfe")};

// C11
const std::uint8_t in = 1;

// C12
const std::vector<std::uint8_t> kIv{api::utils::bytes::fromHex("cafebabefacedbaddecaf888")};

// C13
static const AllowedUsageFlags kAllowed = kAllowSignature;

// C14
static const std::vector<std::uint8_t> kIvInvalid = {0x0000};

// C15
#define C15ALGID "AES-256"

// C16
#define C16ALGID "AES-128"

TEST(MessageAuthenticationCode, QT_1)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Step 1
    auto symmKeyCmac =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, KeyDataFile_1);
    ASSERT_TRUE(symmKeyCmac);
    ASSERT_TRUE(symmKeyCmac.HasValue());

    auto algId = provider->ConvertToAlgId(C5ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);

    // Step 2
    auto mac = provider->CreateMessageAuthCodeCtx(algId);
    ASSERT_TRUE(mac.HasValue());
    auto& macCtx = mac.Value();

    // Step 3
    auto setKeyResult = macCtx->SetKey(*symmKeyCmac.Value());
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 4
    auto startResult = macCtx->Start();
    ASSERT_TRUE(startResult.HasValue()) << "Error : " << startResult.Error().Message();

    ReadOnlyMemRegion messageMemRegion(kMessage.data(), kMessage.size());

    auto updateResult = macCtx->Update(messageMemRegion);
    ASSERT_TRUE(updateResult.HasValue()) << "Error :" << updateResult.Error().Message();

    auto finishResult = macCtx->Finish();
    ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();

    // Step 5
    ReadOnlyMemRegion expectedMessage(kExpectedMac.data(), kExpectedMac.size());
    auto verifyDigest = macCtx->GetDigestService()->Compare(expectedMessage);
    ASSERT_TRUE(verifyDigest.HasValue()) << "Error : " << verifyDigest.Error().Message();
    ASSERT_TRUE(verifyDigest.Value());

    // Step 6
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

    auto algIdCmac128 = provider->ConvertToAlgId(C5ALGID);
    auto algIdGmac128 = provider->ConvertToAlgId(C6ALGID);
    auto algIdGmac256 = provider->ConvertToAlgId(C7ALGID);
    auto seedAlgId256 = provider->ConvertToAlgId(C15ALGID);
    auto seedAlgId128 = provider->ConvertToAlgId(C16ALGID);

    ASSERT_NE(algIdCmac128, kAlgIdUndefined);
    ASSERT_NE(algIdGmac128, kAlgIdUndefined);
    ASSERT_NE(algIdGmac256, kAlgIdUndefined);
    ASSERT_NE(seedAlgId256, kAlgIdUndefined);
    ASSERT_NE(seedAlgId128, kAlgIdUndefined);

    // Step 1

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKeyGmac =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, KeyDataFile_2);
    ASSERT_TRUE(symmKeyGmac);
    ASSERT_TRUE(symmKeyGmac.HasValue());

    // Step 2
    auto seedGmac256 = provider->GenerateSeed(seedAlgId256, kAllowed);
    ASSERT_TRUE(seedGmac256.HasValue()) << "Error : " << seedGmac256.Error().Message();
    auto& seedGmaC256 = seedGmac256.Value();

    // Step 3
    auto mac = provider->CreateMessageAuthCodeCtx(algIdGmac128);
    ASSERT_TRUE(mac.HasValue()) << "Error : " << mac.Error().Message();
    auto& macCtx = mac.Value();

    // Step 4
    ReadOnlyMemRegion ivMemRegion(kIv.data(), kIv.size());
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
    auto invalidIvStart = macCtx->Start(kIvInvalid);
    ASSERT_FALSE(invalidIvStart.HasValue());
    ASSERT_TRUE(invalidIvStart.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));

    // Step 8
    auto seedGmac128 = provider->GenerateSeed(seedAlgId128, kNotAllowed);
    ASSERT_TRUE(seedGmac128.HasValue()) << "Error : " << seedGmac128.Error().Message();
    auto& seedGmaC128 = seedGmac128.Value();

    // Step 9
    auto isStartedSeedGmaC128 = macCtx->Start(*seedGmaC128);
    ASSERT_FALSE(isStartedSeedGmaC128.HasValue());
    ASSERT_TRUE(isStartedSeedGmaC128.CheckError(CryptoErrorDomain::Errc::kUsageViolation));

    // Step 10
    auto macCmaC128 = provider->CreateMessageAuthCodeCtx(algIdCmac128);
    ASSERT_TRUE(macCmaC128.HasValue()) << "Error : " << macCmaC128.Error().Message();
    auto& macCtxCmac128 = macCmaC128.Value();

    // Step 11
    auto symmKeyCmac128 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, KeyDataFile_1);
    ASSERT_TRUE(symmKeyCmac128);
    ASSERT_TRUE(symmKeyCmac128.HasValue());

    // Step 12
    setKeyResult = macCtxCmac128->SetKey(*symmKeyCmac128.Value());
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

    auto algIdCmac128 = provider->ConvertToAlgId(C5ALGID);
    ASSERT_NE(algIdCmac128, kAlgIdUndefined);

    // Step 1
    auto mac = provider->CreateMessageAuthCodeCtx(algIdCmac128);
    ASSERT_TRUE(mac.HasValue()) << "Error : " << mac.Error().Message();
    auto& macCtx = mac.Value();

    // Step 2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Step 1
    auto symmKeyCmac =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, KeyDataFile_1);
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
        ReadOnlyMemRegion kText(kMessage.data(), kMessage.size());
        auto updateResult = macCtx->Update(kText);
        ASSERT_FALSE(updateResult.HasValue());
        ASSERT_TRUE(updateResult.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    }

    // Step 5
    // Test failing due to missing implementation
    {
        auto updateResult = macCtx->Update(in);
        ASSERT_FALSE(updateResult.HasValue());
        ASSERT_TRUE(updateResult.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    }
}

TEST(MessageAuthenticationCode, QT_4)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdCmac128 = provider->ConvertToAlgId(C5ALGID);
    ASSERT_NE(algIdCmac128, kAlgIdUndefined);

    // Step 1
    auto mac = provider->CreateMessageAuthCodeCtx(algIdCmac128);
    ASSERT_TRUE(mac.HasValue()) << "Error : " << mac.Error().Message();
    auto& macCtx = mac.Value();

    // Step 2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKeyCmac =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, KeyDataFile_1);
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

    auto algIdCmac128 = provider->ConvertToAlgId(C5ALGID);
    ASSERT_NE(algIdCmac128, kAlgIdUndefined);

    // Step 1
    auto mac = provider->CreateMessageAuthCodeCtx(algIdCmac128);
    ASSERT_TRUE(mac.HasValue()) << "Error : " << mac.Error().Message();
    auto& macCtx = mac.Value();

    // Step 2
    auto digest = macCtx->GetDigest(in);
    ASSERT_FALSE(digest.HasValue());
    ASSERT_TRUE(digest.CheckError(CryptoErrorDomain::Errc::kProcessingNotFinished));
}

TEST(MessageAuthenticationCode, QT_6)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdCmac128 = provider->ConvertToAlgId(C5ALGID);
    auto algIdGmac128 = provider->ConvertToAlgId(C6ALGID);

    ASSERT_NE(algIdCmac128, kAlgIdUndefined);
    ASSERT_NE(algIdGmac128, kAlgIdUndefined);

    // Step 1
    auto mac = provider->CreateMessageAuthCodeCtx(algIdCmac128);
    ASSERT_TRUE(mac.HasValue()) << "Error : " << mac.Error().Message();
    auto& macCtx = mac.Value();

    // Step 2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Step 1
    auto symmKeyGmac =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, KeyDataFile_3);
    ASSERT_TRUE(symmKeyGmac);
    ASSERT_TRUE(symmKeyGmac.HasValue());

    // Step 3
    auto setKeyResult = macCtx->SetKey(*symmKeyGmac.Value());
    ASSERT_FALSE(setKeyResult.HasValue());
    ASSERT_TRUE(setKeyResult.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));

    // Step 4
    auto symmKeyCmac =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, KeyDataFile_4);
    ASSERT_TRUE(symmKeyCmac);
    ASSERT_TRUE(symmKeyCmac.HasValue());

    // Step 5
    setKeyResult = macCtx->SetKey(*symmKeyCmac.Value());
    ASSERT_FALSE(setKeyResult.HasValue());
    ASSERT_TRUE(setKeyResult.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
}

} // namespace qt
} // namespace crypto
} // namespace ara
