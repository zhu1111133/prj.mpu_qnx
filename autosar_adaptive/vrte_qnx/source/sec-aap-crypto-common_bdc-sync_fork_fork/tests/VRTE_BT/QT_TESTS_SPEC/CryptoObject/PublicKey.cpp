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

const auto kC2 = bytes::fromHex(
    "3082014881010082017B83017B8401018501108601038701048801038901008A01008B82012630820122300D06092A"
    "864886F70D01010105000382010F00"
    "3082010A0282010100E0B14B99CD61CD3DB9C2076668841324FA3174F33CE66FFD514394D34178D29A49493276"
    "B6777233E7D46A3E68BC7CA7E899E901D54F6DEE0749C3E48DDF68685867EE2AE66DF88EB563F6DB137A9F6B17"
    "5A112E0EDA8368E88E45EFE1CE14BC6016D52639627066AF1872C72F60B9161C1D237EEB34B0F841B3F0896F9F"
    "E0E16B0F74352D101292CC464A7E7861BBEB86F6DF6151CB265417C66C565ED8974BD8FC984D5DDFD4EB91A3D5"
    "234CE1B5467F3ADE375F802EC07293F1236EFA3068BC91B158551C875C5DC0A9D6FA321BF9421F08DEAC910E35"
    "C1C28549EE8EED8330CF70595FF70B94B49907E27698A9D911F7AC0706AFCB1A4A39FEB38B0A80490203010001");

const auto kC3 = bytes::fromHex(
    "3082010A0282010100E0B14B99CD61CD3DB9C2076668841324FA3174F33CE66FFD514394D34178D29A49493276"
    "B6777233E7D46A3E68BC7CA7E899E901D54F6DEE0749C3E48DDF68685867EE2AE66DF88EB563F6DB137A9F6B17"
    "5A112E0EDA8368E88E45EFE1CE14BC6016D52639627066AF1872C72F60B9161C1D237EEB34B0F841B3F0896F9F"
    "E0E16B0F74352D101292CC464A7E7861BBEB86F6DF6151CB265417C66C565ED8974BD8FC984D5DDFD4EB91A3D5"
    "234CE1B5467F3ADE375F802EC07293F1236EFA3068BC91B158551C875C5DC0A9D6FA321BF9421F08DEAC910E35"
    "C1C28549EE8EED8330CF70595FF70B94B49907E27698A9D911F7AC0706AFCB1A4A39FEB38B0A80490203010001");

const auto kC4 = bytes::fromHex(
    "306081010082017B83017B8401018501108601038701088801018901008A01008B40"
    "1111111111111111111111111111111111111111111111111111111111111111"
    "1111111111111111111111111111111111111111111111111111111111111111");

const auto kC5 = bytes::fromHex(
    "03420004"
    "1111111111111111111111111111111111111111111111111111111111111111"
    "1111111111111111111111111111111111111111111111111111111111111111");

const auto kC6 = bytes::fromHex(
    "304081010082017B83017B8401018501108601038701078801018901008A01008B20"
    "1111111111111111111111111111111111111111111111111111111111111111");

const auto kC7 = bytes::fromHex(
    "032100"
    "1111111111111111111111111111111111111111111111111111111111111111");

const auto kC8 = bytes::fromHex(
    "304081010082017B83017B8401018501108601038701098801018901008A01008B20"
    "1111111111111111111111111111111111111111111111111111111111111111");

const auto kC9 = bytes::fromHex(
    "032100"
    "1111111111111111111111111111111111111111111111111111111111111111");

const auto kC10 = bytes::fromHex(
    "E0B14B99CD61CD3DB9C2076668841324FA3174F33CE66FFD514394D34178D29A49493276"
    "B6777233E7D46A3E68BC7CA7E899E901D54F6DEE0749C3E48DDF68685867EE2AE66DF88EB563F6DB137A9F6B17"
    "5A112E0EDA8368E88E45EFE1CE14BC6016D52639627066AF1872C72F60B9161C1D237EEB34B0F841B3F0896F9F"
    "E0E16B0F74352D101292CC464A7E7861BBEB86F6DF6151CB265417C66C565ED8974BD8FC984D5DDFD4EB91A3D5"
    "234CE1B5467F3ADE375F802EC07293F1236EFA3068BC91B158551C875C5DC0A9D6FA321BF9421F08DEAC910E35"
    "C1C28549EE8EED8330CF70595FF70B94B49907E27698A9D911F7AC0706AFCB1A4A39FEB38B0A8049010001");

const auto kC11 = bytes::fromHex(
    "1111111111111111111111111111111111111111111111111111111111111111"
    "1111111111111111111111111111111111111111111111111111111111111111");

const auto kC12 =
    bytes::fromHex("1111111111111111111111111111111111111111111111111111111111111111");

const auto kC13 =
    bytes::fromHex("1111111111111111111111111111111111111111111111111111111111111111");

const auto kC14 = bytes::fromHex(
    "04820103"
    "E0B14B99CD61CD3DB9C2076668841324FA3174F33CE66FFD514394D34178D29A49493276B6777233E7D46A3E68BC7C"
    "A7E899E901D54F6DEE0749C3E48DDF68685867EE2AE66DF88EB563F6DB137A9F6B175A112E0EDA8368E88E45EFE1CE"
    "14BC6016D52639627066AF1872C72F60B9161C1D237EEB34B0F841B3F0896F9FE0E16B0F74352D101292CC464A7E78"
    "61BBEB86F6DF6151CB265417C66C565ED8974BD8FC984D5DDFD4EB91A3D5234CE1B5467F3ADE375F802EC07293F123"
    "6EFA3068BC91B158551C875C5DC0A9D6FA321BF9421F08DEAC910E35C1C28549EE8EED8330CF70595FF70B94B49907"
    "E27698A9D911F7AC0706AFCB1A4A39FEB38B0A8049010001");

const auto kC15 = bytes::fromHex(
    "0440"
    "1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111"
    "1111111111111111111111111111111111");

const auto kC16 = bytes::fromHex(
    "0420"
    "1111111111111111111111111111111111111111111111111111111111111111");

} // namespace

class CryptoObjectPublicKey : public ::testing::Test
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

TEST_F(CryptoObjectPublicKey, QT_1)
{
    // TS1
    auto vtc = mProvider->AllocVolatileContainer();
    ASSERT_TRUE(vtc) << vtc.Error().Message();

    // TS2
    auto importResult = mProvider->ImportPublicObject(vtc.Value()->GetIOInterface(),
                                                      kC2,
                                                      CryptoObjectType::kPublicKey);
    ASSERT_TRUE(importResult) << importResult.Error().Message();

    // TS3
    auto key = mProvider->LoadPublicKey(vtc.Value()->GetIOInterface());
    ASSERT_TRUE(key) << key.Error().Message();

    // TS4
    auto result = key.Value()->ExportPublicly(Serializable::kFormatDerEncoded);
    ASSERT_TRUE(result) << result.Error().Message();

    // TS5
    ASSERT_TRUE(bytes::eq(*result, kC3)) << "want " << bytes::toHex(kC3) << "\n"
                                         << "have " << bytes::toHex(*result);
}

TEST_F(CryptoObjectPublicKey, QT_2)
{
    auto vtc = mProvider->AllocVolatileContainer();
    ASSERT_TRUE(vtc) << vtc.Error().Message();

    auto importResult = mProvider->ImportPublicObject(vtc.Value()->GetIOInterface(),
                                                      kC4,
                                                      CryptoObjectType::kPublicKey);
    ASSERT_TRUE(importResult) << importResult.Error().Message();

    auto key = mProvider->LoadPublicKey(vtc.Value()->GetIOInterface());
    ASSERT_TRUE(key) << key.Error().Message();

    auto result = key.Value()->ExportPublicly(Serializable::kFormatDerEncoded);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_TRUE(bytes::eq(*result, kC5)) << "want " << bytes::toHex(kC5) << "\n"
                                         << "have " << bytes::toHex(*result);
}

TEST_F(CryptoObjectPublicKey, QT_3)
{
    auto vtc = mProvider->AllocVolatileContainer();
    ASSERT_TRUE(vtc) << vtc.Error().Message();

    auto importResult = mProvider->ImportPublicObject(vtc.Value()->GetIOInterface(),
                                                      kC6,
                                                      CryptoObjectType::kPublicKey);
    ASSERT_TRUE(importResult) << importResult.Error().Message();

    auto key = mProvider->LoadPublicKey(vtc.Value()->GetIOInterface());
    ASSERT_TRUE(key) << key.Error().Message();

    auto result = key.Value()->ExportPublicly(Serializable::kFormatDerEncoded);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_TRUE(bytes::eq(*result, kC7)) << "want " << bytes::toHex(kC7) << "\n"
                                         << "have " << bytes::toHex(*result);
}

TEST_F(CryptoObjectPublicKey, QT_4)
{
    // CTS1
    auto provider = LoadCryptoProvider(kC1);
    ASSERT_TRUE(provider);

    auto vtc = mProvider->AllocVolatileContainer();
    ASSERT_TRUE(vtc) << vtc.Error().Message();

    auto importResult = mProvider->ImportPublicObject(vtc.Value()->GetIOInterface(),
                                                      kC8,
                                                      CryptoObjectType::kPublicKey);
    ASSERT_TRUE(importResult) << importResult.Error().Message();

    auto key = mProvider->LoadPublicKey(vtc.Value()->GetIOInterface());
    ASSERT_TRUE(key) << key.Error().Message();

    auto result = key.Value()->ExportPublicly(Serializable::kFormatDerEncoded);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_TRUE(bytes::eq(*result, kC9)) << "want " << bytes::toHex(kC9) << "\n"
                                         << "have " << bytes::toHex(*result);
}

TEST_F(CryptoObjectPublicKey, QT_5)
{
    // TS1
    auto vtc = mProvider->AllocVolatileContainer();
    ASSERT_TRUE(vtc) << vtc.Error().Message();

    // TS2
    auto importResult = mProvider->ImportPublicObject(vtc.Value()->GetIOInterface(),
                                                      kC2,
                                                      CryptoObjectType::kPublicKey);
    ASSERT_TRUE(importResult) << importResult.Error().Message();

    // TS3
    auto key = mProvider->LoadPublicKey(vtc.Value()->GetIOInterface());
    ASSERT_TRUE(key) << key.Error().Message();

    // TS4
    auto result = key.Value()->ExportPublicly(Serializable::kFormatRawValueOnly);
    ASSERT_TRUE(result) << result.Error().Message();

    // TS5
    ASSERT_TRUE(bytes::eq(*result, kC10)) << "want " << bytes::toHex(kC10) << "\n"
                                          << "have " << bytes::toHex(*result);
}

TEST_F(CryptoObjectPublicKey, QT_6)
{
    auto vtc = mProvider->AllocVolatileContainer();
    ASSERT_TRUE(vtc) << vtc.Error().Message();

    auto importResult = mProvider->ImportPublicObject(vtc.Value()->GetIOInterface(),
                                                      kC4,
                                                      CryptoObjectType::kPublicKey);
    ASSERT_TRUE(importResult) << importResult.Error().Message();

    auto key = mProvider->LoadPublicKey(vtc.Value()->GetIOInterface());
    ASSERT_TRUE(key) << key.Error().Message();

    auto result = key.Value()->ExportPublicly(Serializable::kFormatRawValueOnly);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_TRUE(bytes::eq(*result, kC11)) << "want " << bytes::toHex(kC11) << "\n"
                                          << "have " << bytes::toHex(*result);
}

TEST_F(CryptoObjectPublicKey, QT_7)
{
    auto vtc = mProvider->AllocVolatileContainer();
    ASSERT_TRUE(vtc) << vtc.Error().Message();

    auto importResult = mProvider->ImportPublicObject(vtc.Value()->GetIOInterface(),
                                                      kC6,
                                                      CryptoObjectType::kPublicKey);
    ASSERT_TRUE(importResult) << importResult.Error().Message();

    auto key = mProvider->LoadPublicKey(vtc.Value()->GetIOInterface());
    ASSERT_TRUE(key) << key.Error().Message();

    auto result = key.Value()->ExportPublicly(Serializable::kFormatRawValueOnly);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_TRUE(bytes::eq(*result, kC12)) << "want " << bytes::toHex(kC12) << "\n"
                                          << "have " << bytes::toHex(*result);
}

TEST_F(CryptoObjectPublicKey, QT_8)
{
    // CTS1
    auto provider = LoadCryptoProvider(kC1);
    ASSERT_TRUE(provider);

    auto vtc = mProvider->AllocVolatileContainer();
    ASSERT_TRUE(vtc) << vtc.Error().Message();

    auto importResult = mProvider->ImportPublicObject(vtc.Value()->GetIOInterface(),
                                                      kC8,
                                                      CryptoObjectType::kPublicKey);
    ASSERT_TRUE(importResult) << importResult.Error().Message();

    auto key = mProvider->LoadPublicKey(vtc.Value()->GetIOInterface());
    ASSERT_TRUE(key) << key.Error().Message();

    auto result = key.Value()->ExportPublicly(Serializable::kFormatRawValueOnly);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_TRUE(bytes::eq(*result, kC13)) << "want " << bytes::toHex(kC13) << "\n"
                                          << "have " << bytes::toHex(*result);
}

TEST_F(CryptoObjectPublicKey, QT_9)
{
    // TS1
    auto vtc = mProvider->AllocVolatileContainer();
    ASSERT_TRUE(vtc) << vtc.Error().Message();

    // TS2
    auto importResult = mProvider->ImportPublicObject(vtc.Value()->GetIOInterface(),
                                                      kC2,
                                                      CryptoObjectType::kPublicKey);
    ASSERT_TRUE(importResult) << importResult.Error().Message();

    // TS3
    auto key = mProvider->LoadPublicKey(vtc.Value()->GetIOInterface());
    ASSERT_TRUE(key) << key.Error().Message();

    // TS4
    auto result = key.Value()->ExportPublicly(Serializable::kFormatPemEncoded);
    ASSERT_TRUE(result) << result.Error().Message();

    // TS5
    ASSERT_TRUE(bytes::eq(*result, kC14)) << "want " << bytes::toHex(kC14) << "\n"
                                          << "have " << bytes::toHex(*result);
}

TEST_F(CryptoObjectPublicKey, QT_10)
{
    auto vtc = mProvider->AllocVolatileContainer();
    ASSERT_TRUE(vtc) << vtc.Error().Message();

    auto importResult = mProvider->ImportPublicObject(vtc.Value()->GetIOInterface(),
                                                      kC4,
                                                      CryptoObjectType::kPublicKey);
    ASSERT_TRUE(importResult) << importResult.Error().Message();

    auto key = mProvider->LoadPublicKey(vtc.Value()->GetIOInterface());
    ASSERT_TRUE(key) << key.Error().Message();

    auto result = key.Value()->ExportPublicly(Serializable::kFormatPemEncoded);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_TRUE(bytes::eq(*result, kC15)) << "want " << bytes::toHex(kC15) << "\n"
                                          << "have " << bytes::toHex(*result);
}

TEST_F(CryptoObjectPublicKey, QT_11)
{
    auto vtc = mProvider->AllocVolatileContainer();
    ASSERT_TRUE(vtc) << vtc.Error().Message();

    auto importResult = mProvider->ImportPublicObject(vtc.Value()->GetIOInterface(),
                                                      kC6,
                                                      CryptoObjectType::kPublicKey);
    ASSERT_TRUE(importResult) << importResult.Error().Message();

    auto key = mProvider->LoadPublicKey(vtc.Value()->GetIOInterface());
    ASSERT_TRUE(key) << key.Error().Message();

    auto result = key.Value()->ExportPublicly(Serializable::kFormatPemEncoded);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_TRUE(bytes::eq(*result, kC16)) << "want " << bytes::toHex(kC16) << "\n"
                                          << "have " << bytes::toHex(*result);
}

TEST_F(CryptoObjectPublicKey, QT_12)
{
    // CTS1
    auto provider = LoadCryptoProvider(kC1);
    ASSERT_TRUE(provider);

    auto vtc = mProvider->AllocVolatileContainer();
    ASSERT_TRUE(vtc) << vtc.Error().Message();

    auto importResult = mProvider->ImportPublicObject(vtc.Value()->GetIOInterface(),
                                                      kC8,
                                                      CryptoObjectType::kPublicKey);
    ASSERT_TRUE(importResult) << importResult.Error().Message();

    auto key = mProvider->LoadPublicKey(vtc.Value()->GetIOInterface());
    ASSERT_TRUE(key) << key.Error().Message();

    auto result = key.Value()->ExportPublicly(Serializable::kFormatPemEncoded);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_TRUE(bytes::eq(*result, kC16)) << "want " << bytes::toHex(kC16) << "\n"
                                          << "have " << bytes::toHex(*result);
}

} // namespace qt
} // namespace crypto
} // namespace ara
