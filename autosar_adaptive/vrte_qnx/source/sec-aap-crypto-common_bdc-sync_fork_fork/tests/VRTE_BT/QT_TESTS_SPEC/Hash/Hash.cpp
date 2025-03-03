/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "gtest/gtest.h"

#include "AlgId.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/hash_function_ctx.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"

namespace ara
{
namespace crypto
{
namespace qt
{
using namespace api::utils;

namespace
{
// C1
const char* kSHA256 = "SHA-256";

// C2
const auto kMessage{bytes::fromHex("00010203040506070809A0B0C0D0E0F0")};

// C3
const auto kSecondMessage{bytes::fromHex("00010203040506070809A0B0C0D0E0A1")};

// C4
const auto kExpectedHash{
    bytes::fromHex("6b29310f532b080d8bac63650a5d047e7390e7aeac2bd99b1f0ffd4af8421eff")};

// C5
const auto kExpectedHashWithOffset{
    bytes::fromHex("29310f532b080d8bac63650a5d047e7390e7aeac2bd99b1f0ffd4af8421eff")};

// C6
constexpr std::size_t kOffset = 1;

// C7
const ReadOnlyMemRegion kEmptyIv{};

// C8
constexpr std::array<uint8_t, 1> kIv{0x01};

// C9
const char* kAes128 = "AES-128";

// C10
constexpr AllowedUsageFlags kUsage = kAllowDataEncryption;

// C11
const auto k3rdMessage{bytes::fromHex("00010203040506")};

//  C12
const char* kRestrictedUseObj = "import_data/txt/RestrictedObj_UpdateHash.txt";

// C13
constexpr std::uint8_t kUnitUpdate = 0xf0;

// C14
const auto kExpectedHashWithTruncation{bytes::fromHex("6b29310f")};

} // namespace

TEST(Hashing, QT_1)
{
    auto cryptoProvider = LoadCryptoProvider(kWolfsslInstanceSpecifier);

    ASSERT_TRUE(cryptoProvider);

    const auto kAlgId = cryptoProvider->ConvertToAlgId(kSHA256);

    // Step 1
    auto hash = cryptoProvider->CreateHashFunctionCtx(kAlgId);
    ASSERT_TRUE(hash.HasValue()) << "Error : " << hash.Error().Message();
    const auto& hashCtx = hash.Value();

    // Step 2
    auto startWithoutIv = hashCtx->Start();
    ASSERT_TRUE(startWithoutIv) << "Error : " << startWithoutIv.Error().Message();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());

    // Step 3
    auto startWithIv = hashCtx->Start(kEmptyIv);
    ASSERT_TRUE(startWithIv) << "Error : " << startWithIv.Error().Message();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());

    // Step 4
    startWithIv = hashCtx->Start(kIv);
    ASSERT_TRUE(startWithIv.CheckError(CryptoErrc::kUnsupported))
        << "Error : " << startWithIv.Error().Message();

    // Step 5
    auto aesAlgId = cryptoProvider->ConvertToAlgId(kAes128);

    auto secredSeed = cryptoProvider->GenerateSeed(aesAlgId, kUsage);
    ASSERT_TRUE(secredSeed.HasValue()) << "Error : " << secredSeed.Error().Message();

    // Step 6
    auto startSeed = hashCtx->Start(*secredSeed.Value());
    ASSERT_TRUE(startSeed.CheckError(CryptoErrc::kUnsupported))
        << "Error : " << startSeed.Error().Message();
}

TEST(Hashing, QT_2)
{
    auto cryptoProvider = LoadCryptoProvider(kWolfsslInstanceSpecifier);

    ASSERT_TRUE(cryptoProvider);

    const auto kAlgId = cryptoProvider->ConvertToAlgId(kSHA256);
    ASSERT_NE(kAlgId, kAlgIdUndefined);

    auto validSeedGeneration =
        cryptoProvider->GenerateSeed(KeyAlgId::kAes128, kAllowDataEncryption);
    ASSERT_TRUE(validSeedGeneration.HasValue())
        << "Error : " << validSeedGeneration.Error().Message();

    const auto& kValidSeed = validSeedGeneration.Value();

    // Step 1
    auto hash = cryptoProvider->CreateHashFunctionCtx(kAlgId);
    ASSERT_TRUE(hash.HasValue()) << "Error : " << hash.Error().Message();
    const auto& hashCtx = hash.Value();

    // Step 2
    {
        auto updateResult = hashCtx->Update(kMessage);
        ASSERT_TRUE(updateResult.CheckError(CryptoErrc::kProcessingNotStarted));
    }

    // Step 3
    {
        auto updateResult = hashCtx->Update(kOffset);
        ASSERT_TRUE(updateResult.CheckError(CryptoErrc::kProcessingNotStarted));
    }

    // Step 4
    {
        auto updateResult = hashCtx->Update(*kValidSeed);
        ASSERT_TRUE(updateResult.CheckError(CryptoErrc::kProcessingNotStarted));
    }

    // Step 5
    auto startWithoutIv = hashCtx->Start();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());
    ASSERT_TRUE(startWithoutIv) << "Error : " << startWithoutIv.Error().Message();

    // Step 6
    {
        auto updateResult = hashCtx->Update(kMessage);
        ASSERT_TRUE(updateResult) << "Error : " << updateResult.Error().Message();
    }

    // Step 7
    {
        auto updateResult = hashCtx->Update(kSecondMessage);
        ASSERT_TRUE(updateResult) << "Error : " << updateResult.Error().Message();
    }
}

TEST(Hashing, QT_3)
{
    auto cryptoProvider = LoadCryptoProvider(kWolfsslInstanceSpecifier);

    ASSERT_TRUE(cryptoProvider);

    const auto kAlgId = cryptoProvider->ConvertToAlgId(kSHA256);

    ASSERT_NE(kAlgId, kAlgIdUndefined);

    // Step 1
    auto hash = cryptoProvider->CreateHashFunctionCtx(kAlgId);
    ASSERT_TRUE(hash.HasValue()) << "Error : " << hash.Error().Message();
    const auto& hashCtx = hash.Value();

    // Step 2
    {
        auto finishResult = hashCtx->Finish();
        ASSERT_TRUE(finishResult.CheckError(CryptoErrc::kProcessingNotStarted));
    }
    {
        auto finishResult = hashCtx->Finish(ReadWriteMemRegion{});
        ASSERT_TRUE(finishResult.CheckError(CryptoErrc::kProcessingNotStarted));
    }

    // Step 3
    auto startWithoutIv = hashCtx->Start();
    ASSERT_TRUE(startWithoutIv) << "Error : " << startWithoutIv.Error().Message();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());

    // Step 4
    {
        auto finishResult = hashCtx->Finish();
        ASSERT_TRUE(finishResult.CheckError(CryptoErrc::kInvalidUsageOrder));
    }
    {
        auto finishResult = hashCtx->Finish(ReadWriteMemRegion{});
        ASSERT_TRUE(finishResult.CheckError(CryptoErrc::kInvalidUsageOrder));
    }

    // Step 5
    auto updateResult = hashCtx->Update(kMessage);
    ASSERT_TRUE(updateResult.HasValue()) << "Error : " << updateResult.Error().Message();

    // Step 6
    {
        auto finishResult = hashCtx->Finish();
        ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();
        ASSERT_TRUE(hashCtx->GetDigestService()->IsFinished());

        ASSERT_TRUE(bytes::eq(finishResult.Value(), kExpectedHash));
    }
    {
        core::Vector<uint8_t> digest;
        digest.resize(hashCtx->GetDigestService()->GetDigestSize());

        auto finishResult = hashCtx->Finish(digest);
        ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();

        ASSERT_TRUE(hashCtx->GetDigestService()->IsFinished());

        ASSERT_EQ(*finishResult, hashCtx->GetDigestService()->GetDigestSize());
        ASSERT_TRUE(bytes::eq(digest, kExpectedHash));
    }
}

TEST(Hashing, QT_4)
{
    auto cryptoProvider = LoadCryptoProvider(kWolfsslInstanceSpecifier);

    ASSERT_TRUE(cryptoProvider);

    const auto kAlgId = cryptoProvider->ConvertToAlgId(kSHA256);

    ASSERT_NE(kAlgId, kAlgIdUndefined);

    // Step 1
    auto hash = cryptoProvider->CreateHashFunctionCtx(kAlgId);
    ASSERT_TRUE(hash.HasValue()) << "Error : " << hash.Error().Message();
    const auto& hashCtx = hash.Value();

    // Step 2
    auto startWithoutIv = hashCtx->Start();
    ASSERT_TRUE(startWithoutIv) << "Error : " << startWithoutIv.Error().Message();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());

    // Step 3
    auto updateResult = hashCtx->Update(kMessage);
    ASSERT_TRUE(updateResult.HasValue()) << "Error : " << updateResult.Error().Message();

    // Step 4
    {
        auto digest = hashCtx->GetDigest();
        ASSERT_TRUE(digest.CheckError(CryptoErrc::kProcessingNotFinished));
    }
    {
        auto digest = hashCtx->GetDigest(ReadWriteMemRegion{});
        ASSERT_TRUE(digest.CheckError(CryptoErrc::kProcessingNotFinished));
    }

    // Step 5
    auto finishResult = hashCtx->Finish();
    ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();

    // Step 6
    {
        auto digest = hashCtx->GetDigest();
        ASSERT_TRUE(digest.HasValue()) << "Error : " << digest.Error().Message();

        ASSERT_TRUE(bytes::eq(*digest, kExpectedHash)) << "digest: " << bytes::toHex(*digest);
    }
    {
        core::Vector<uint8_t> digest;
        digest.resize(hashCtx->GetDigestService()->GetDigestSize());

        auto getDigestResult = hashCtx->GetDigest(digest);
        ASSERT_TRUE(getDigestResult.HasValue()) << "Error : " << getDigestResult.Error().Message();

        ASSERT_EQ(*getDigestResult, digest.size());

        ASSERT_TRUE(bytes::eq(digest, kExpectedHash)) << "digest: " << bytes::toHex(digest);
    }

    // Step 7
    {
        auto digest = hashCtx->GetDigest(kOffset);
        ASSERT_TRUE(digest.HasValue()) << "Error : " << digest.Error().Message();

        ASSERT_TRUE(bytes::eq(*digest, kExpectedHashWithOffset))
            << "digest: " << bytes::toHex(*digest);
    }
    {
        core::Vector<uint8_t> digest;
        digest.resize(hashCtx->GetDigestService()->GetDigestSize() - kOffset);

        auto getDigestResult = hashCtx->GetDigest(digest, kOffset);
        ASSERT_TRUE(getDigestResult.HasValue()) << "Error : " << getDigestResult.Error().Message();

        ASSERT_EQ(*getDigestResult, digest.size());

        ASSERT_TRUE(bytes::eq(digest, kExpectedHashWithOffset))
            << "digest: " << bytes::toHex(digest);
    }

    // Step 8
    {
        const auto offset = hashCtx->GetDigestService()->GetDigestSize() + 1;
        {
            auto digest = hashCtx->GetDigest(offset);
            ASSERT_TRUE(digest) << "Error : " << digest.Error().Message();
            ASSERT_TRUE(digest->empty());
        }
        {
            core::Vector<uint8_t> digest;
            digest.resize(hashCtx->GetDigestService()->GetDigestSize());

            auto getDigestResult = hashCtx->GetDigest(digest, offset);
            ASSERT_TRUE(getDigestResult) << "Error : " << getDigestResult.Error().Message();
            ASSERT_EQ(*getDigestResult, 0);
        }
    }
}

TEST(Hashing, QT_5)
{
    auto cryptoProvider = LoadCryptoProvider(kWolfsslInstanceSpecifier);

    ASSERT_TRUE(cryptoProvider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    const auto kAlgId = cryptoProvider->ConvertToAlgId(kSHA256);

    ASSERT_NE(kAlgId, kAlgIdUndefined);

    // Step 1
    auto hash = cryptoProvider->CreateHashFunctionCtx(kAlgId);
    ASSERT_TRUE(hash.HasValue()) << "Error : " << hash.Error().Message();
    const auto& hashCtx = hash.Value();

    // Step 2
    auto startWithoutIv = hashCtx->Start();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());
    ASSERT_TRUE(startWithoutIv) << "Error : " << startWithoutIv.Error().Message();

    // Step 3
    auto updateResult = hashCtx->Update(k3rdMessage);
    ASSERT_TRUE(updateResult) << "Error : " << updateResult.Error().Message();

    // Step 4
    auto restrictedObj =
        util::ImportSecuredObjFromFile<cryp::SecretSeed>(*cryptoProvider, *ksp, kRestrictedUseObj);
    ASSERT_TRUE(restrictedObj);
    ASSERT_TRUE(restrictedObj.HasValue());

    // Step 5
    updateResult = hashCtx->Update(*restrictedObj.Value());
    ASSERT_TRUE(updateResult) << "Error : " << updateResult.Error().Message();

    // Step 6
    updateResult = hashCtx->Update(kUnitUpdate);
    ASSERT_TRUE(updateResult) << "Error : " << updateResult.Error().Message();

    // Step 7
    auto finishResult = hashCtx->Finish();
    ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsFinished());

    ASSERT_TRUE(bytes::eq(finishResult.Value(), kExpectedHash));

    // Step 8
    {
        auto startWithoutIv = hashCtx->Start();
        ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());
        ASSERT_TRUE(startWithoutIv) << "Error : " << startWithoutIv.Error().Message();
        ASSERT_FALSE(hashCtx->GetDigestService()->IsFinished());
    }
}

TEST(Hashing, QT_6)
{
    auto cryptoProvider = LoadCryptoProvider(kWolfsslInstanceSpecifier);

    ASSERT_TRUE(cryptoProvider);

    const auto kAlgId = cryptoProvider->ConvertToAlgId(kSHA256);

    ASSERT_NE(kAlgId, kAlgIdUndefined);

    // Step 1
    auto hash = cryptoProvider->CreateHashFunctionCtx(kAlgId);
    ASSERT_TRUE(hash.HasValue()) << "Error : " << hash.Error().Message();
    const auto& hashCtx = hash.Value();

    const auto digestSize = hashCtx->GetDigestService()->GetDigestSize();

    core::Vector<uint8_t> digest;
    digest.resize(digestSize);

    // Step 2
    {
        auto result = hashCtx->Hash(kMessage, digestSize * 8, digest, core::nullopt);

        ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
        ASSERT_EQ(*result, digest.size());
        ASSERT_TRUE(bytes::eq(kExpectedHash, digest)) << "digest: " << bytes::toHex(digest);
    }

    // Step 3
    {
        constexpr size_t truncation{4};

        digest.resize(truncation);

        auto result = hashCtx->Hash(kMessage, truncation * 8, digest, ara::core::nullopt);

        ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
        ASSERT_EQ(*result, digest.size());
        ASSERT_TRUE(bytes::eq(kExpectedHashWithTruncation, digest))
            << "digest: " << bytes::toHex(digest);
    }

    // Step 4
    {
        const auto offset = digestSize + 1;

        digest.resize(digestSize);

        auto result = hashCtx->Hash(kMessage, offset * 8, digest, ara::core::nullopt);
        ASSERT_FALSE(result);
        ASSERT_TRUE(result.CheckError(CryptoErrc::kInsufficientCapacity))
            << "Error : " << result.Error().Message();
    }

    // Step 5
    {
        auto result = hashCtx->Hash(kMessage, 0, digest, {kIv});
        ASSERT_TRUE(result.CheckError(CryptoErrc::kUnsupported))
            << "Error : " << result.Error().Message();
    }
}

} // namespace qt
} // namespace crypto
} // namespace ara
