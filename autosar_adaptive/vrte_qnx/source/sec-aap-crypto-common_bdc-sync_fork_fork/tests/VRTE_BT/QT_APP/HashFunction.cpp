/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "gtest/gtest.h"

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
namespace
{
void ShaDigest(const std::string& inAlgId,
               const std::vector<std::uint8_t>& hashMessage,
               const std::vector<std::uint8_t>& digestExpected)
{
    ReadOnlyMemRegion message{hashMessage.data(), hashMessage.size()};

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto algId = cryptoProvider->ConvertToAlgId(inAlgId.c_str());

    auto hashCtx = cryptoProvider->CreateHashFunctionCtx(algId);
    ASSERT_TRUE(hashCtx) << hashCtx.Error().Message();

    {
        auto res = hashCtx.Value()->Start();
        ASSERT_TRUE(res) << res.Error().Message();
    }
    {
        auto res = hashCtx.Value()->Update(message);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    auto digest = hashCtx.Value()->Finish();
    ASSERT_TRUE(digest) << digest.Error().Message();

    ASSERT_NE(digest->size(), 0);

    bool status = api::utils::bytes::eq(*digest, digestExpected);
    ASSERT_TRUE(status);
}

} // namespace

TEST(CrypHashFunction, Sha1)
{
    const std::vector<std::uint8_t> hashMessage{0x01, 0xce, 0x9e, 0xf4};
    const std::vector<std::uint8_t> digestExpected{
        0xc2, 0x4e, 0x14, 0x50, 0xa1, 0x55, 0xf8, 0x21, 0x4c, 0xb0,
        0x36, 0x10, 0x42, 0x23, 0xb1, 0x5f, 0x56, 0x34, 0x7e, 0xac,
    };

    ShaDigest("SHA-1", hashMessage, digestExpected);
}

TEST(CrypHashFunction, Sha224)
{
    const std::vector<std::uint8_t> hashMessage{0xbf, 0x44, 0x52, 0x06};
    const std::vector<std::uint8_t> digestExpected{
        0xae, 0x02, 0x22, 0x88, 0xb4, 0x30, 0x77, 0x13, 0x2d, 0xc7, 0x87, 0x9d, 0xc8, 0xcb,
        0x48, 0xf3, 0x5c, 0xc1, 0xac, 0xfc, 0x1d, 0x04, 0x7e, 0x9e, 0x33, 0xf0, 0xbf, 0xd8,
    };

    ShaDigest("SHA-224", hashMessage, digestExpected);
}

TEST(CrypHashFunction, Sha256)
{
    const std::vector<std::uint8_t> hashMessage{0x88, 0x94, 0x68, 0xb1};
    const std::vector<std::uint8_t> digestExpected{
        0x85, 0x5b, 0x22, 0x44, 0xb8, 0x75, 0xed, 0x9a, 0xe0, 0x89, 0xfb,
        0x10, 0xd8, 0x4c, 0x85, 0x25, 0x7f, 0x30, 0xc6, 0x5e, 0xa1, 0x32,
        0x5c, 0x2f, 0x76, 0x72, 0x7a, 0x58, 0x2b, 0xa4, 0xc8, 0x01,
    };

    ShaDigest("SHA-256", hashMessage, digestExpected);
}

TEST(CrypHashFunction, Sha384)
{
    const std::vector<std::uint8_t> hashMessage{0x50, 0xe3, 0x85, 0x3d};
    const std::vector<std::uint8_t> digestExpected{
        0x93, 0x6a, 0x3c, 0x39, 0x91, 0x71, 0x6b, 0xa4, 0xc4, 0x13, 0xbc, 0x03,
        0xde, 0x20, 0xf5, 0xce, 0x1c, 0x63, 0x70, 0x3b, 0x3a, 0x5b, 0xdb, 0x6a,
        0xb5, 0x58, 0xc9, 0xff, 0x70, 0xd5, 0x37, 0xe4, 0x6e, 0xb4, 0xa1, 0x5d,
        0x9f, 0x2c, 0x85, 0xe6, 0x8d, 0x86, 0x78, 0xde, 0x56, 0x82, 0x69, 0x5e,
    };

    ShaDigest("SHA-384", hashMessage, digestExpected);
}

TEST(CrypHashFunction, Sha512)
{
    const std::vector<std::uint8_t> hashMessage{0x01, 0x2c, 0x46, 0x1b};
    const std::vector<std::uint8_t> digestExpected{
        0x4a, 0x49, 0xe9, 0x00, 0xd6, 0x9c, 0x87, 0xa9, 0x5d, 0x1a, 0x3f, 0xef, 0xab,
        0xe9, 0xdc, 0x76, 0x7f, 0xd0, 0xd7, 0x0d, 0x86, 0x6f, 0x85, 0xef, 0x05, 0x45,
        0x37, 0xbb, 0x8f, 0x0a, 0x42, 0x24, 0x31, 0x35, 0x90, 0xfe, 0xe4, 0x9f, 0xd6,
        0x5b, 0x76, 0xf4, 0xea, 0x41, 0x4e, 0xd4, 0x57, 0xf0, 0xa1, 0x2a, 0x52, 0x45,
        0x55, 0x70, 0x71, 0x7c, 0xbb, 0x05, 0x1c, 0xa2, 0xaf, 0x23, 0xca, 0x20,
    };

    ShaDigest("SHA-512", hashMessage, digestExpected);
}

TEST(CrypHashFunction, UpdateWithoutStart)
{
    const std::vector<std::uint8_t> msg{0x00, 0x01, 0x02};

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto algId = cryptoProvider->ConvertToAlgId("SHA-256");

    auto hashCtx = cryptoProvider->CreateHashFunctionCtx(algId).Value();

    auto res = hashCtx->Update(msg);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kProcessingNotStarted));
}

TEST(CrypHashFunction, FinishWithoutStartAndUpdate)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto algId = cryptoProvider->ConvertToAlgId("SHA-256");

    auto hashCtx = cryptoProvider->CreateHashFunctionCtx(algId).Value();

    auto finishRes = hashCtx->Finish();
    ASSERT_TRUE(finishRes.CheckError(CryptoErrc::kProcessingNotStarted));

    auto startRes = hashCtx->Start();
    ASSERT_TRUE(startRes.HasValue());

    finishRes = hashCtx->Finish();
    ASSERT_TRUE(finishRes.CheckError(CryptoErrc::kInvalidUsageOrder));
}

TEST(CrypHashFunction, GetDigestWithoutFinish)
{
    const std::vector<std::uint8_t> msg{0x00, 0x01, 0x02};

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto algId = cryptoProvider->ConvertToAlgId("SHA-256");

    auto hashCtx = cryptoProvider->CreateHashFunctionCtx(algId).Value();

    auto startRes = hashCtx->Start();
    ASSERT_TRUE(startRes.HasValue());

    auto updateRes = hashCtx->Update(msg);
    ASSERT_TRUE(updateRes.HasValue());

    auto getRes = hashCtx->GetDigest();
    ASSERT_TRUE(getRes.CheckError(CryptoErrc::kProcessingNotFinished));
}

TEST(CrypHashFunction, GetDigest)
{
    const std::vector<std::uint8_t> msg{0x00, 0x01, 0x02};

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto algId = cryptoProvider->ConvertToAlgId("SHA-256");
    auto hashCtx = cryptoProvider->CreateHashFunctionCtx(algId).Value();

    auto startRes = hashCtx->Start();
    ASSERT_TRUE(startRes.HasValue());

    auto updateRes = hashCtx->Update(msg);
    ASSERT_TRUE(updateRes.HasValue());

    auto finishRes = hashCtx->Finish();
    ASSERT_TRUE(finishRes.HasValue());

    auto getRes = hashCtx->GetDigest();
    ASSERT_TRUE(getRes.HasValue());

    std::size_t offset = 2;
    auto offsetRes = hashCtx->GetDigest(offset);
    ASSERT_TRUE(offsetRes.HasValue());

    ASSERT_TRUE(
        api::utils::bytes::eq((reinterpret_cast<const std::uint8_t*>(getRes->data()) + offset),
                              (getRes.Value().size() - offset),
                              reinterpret_cast<const std::uint8_t*>(offsetRes.Value().data()),
                              offsetRes.Value().size()));
}

} // namespace qt
} // namespace crypto
} // namespace ara
