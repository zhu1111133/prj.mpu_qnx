/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include "BytesUtil.hpp"
#include "CryptoLog.hpp"
#include "ara/crypto/common/entry_point.h"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{

using namespace api::utils;

TEST(SeccfgConfigurationCryptoProvider, BT3_DefaultCryptoProvider_HashFunctionCtx)
{
    const auto c1 = core::InstanceSpecifier{"default"};
    const auto* c2 = "SHA-256";
    const auto c3 = bytes::fromHex("00010203040506070809A0B0C0D0E0F0");
    const auto c4 =
        bytes::fromHex("6b29310f532b080d8bac63650a5d047e7390e7aeac2bd99b1f0ffd4af8421eff");

    // TS1
    auto provider = LoadCryptoProvider(c1);
    ASSERT_TRUE(provider);

    // TS2
    auto ctx = provider->CreateHashFunctionCtx(provider->ConvertToAlgId(c2));
    ASSERT_TRUE(ctx) << ctx.Error().Message();

    // TS3
    {
        auto res = ctx.Value()->Start();
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // TS4
    {
        auto res = ctx.Value()->Update(c3);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // TS5
    const auto digest = ctx.Value()->Finish();
    ASSERT_TRUE(digest) << digest.Error().Message();

    // TS6
    ASSERT_TRUE(bytes::eq(*digest, c4)) << "want=" << bytes::toHex(c4) << "\n"
                                        << "have=" << bytes::toHex(*digest);
}

TEST(SeccfgConfigurationCryptoProvider, BT4_DefaultCryptoProvider_RandomGeneratorCtx)
{
    const auto c1 = core::InstanceSpecifier{"default"};
    const auto* c2 = "RNG/LOCAL";
    constexpr uint32_t c3 = 16;

    // TS1
    auto provider = LoadCryptoProvider(c1);
    ASSERT_TRUE(provider);

    // TS2
    auto ctx = provider->CreateRandomGeneratorCtx(provider->ConvertToAlgId(c2));
    ASSERT_TRUE(ctx) << ctx.Error().Message();

    // TS3
    auto randomBytes = ctx.Value()->Generate(c3);
    ASSERT_TRUE(randomBytes) << randomBytes.Error().Message();
    ASSERT_EQ(randomBytes->size(), c3);

    LOG_INFO << "randomBytes:" << bytes::toHex(*randomBytes);
}

} // namespace qt
} // namespace crypto
} // namespace ara
