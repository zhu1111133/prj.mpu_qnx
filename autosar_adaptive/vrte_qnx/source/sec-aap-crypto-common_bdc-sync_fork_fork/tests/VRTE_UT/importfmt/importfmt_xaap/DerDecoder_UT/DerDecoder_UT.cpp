#include <gtest/gtest.h>

#include "importfmt_xaap/der/Decoder.hpp"
#include "importfmt_xaap/der/Encoder.hpp"
#include "util/BytesUtil.hpp"
#include <cstring>
#include <limits>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace api::utils;
using namespace svc::crypto;

TEST(ImportfmtDerDecoder, getUnsignedInteger)
{
    struct Input
    {
        std::uint64_t Result;
        std::vector<uint8_t> Buffer;
    };

    const std::vector<Input> inputs{
        {0, bytes::fromHex("020100")},
        {127, bytes::fromHex("02017F")},
        {128, bytes::fromHex("02020080")},
        {256, bytes::fromHex("02020100")},
        {1024, bytes::fromHex("02020400")},
        {8192, bytes::fromHex("02022000")},
        {4294967296, bytes::fromHex("02050100000000")},
    };

    for (const auto& in: inputs)
    {
        importfmt::der::Decoder dec{in.Buffer.data(), in.Buffer.size()};
        ASSERT_TRUE(dec.expectTag(0x02));
        std::uint64_t v{};

        auto status = dec.getUnsignedInteger(v);
        ASSERT_TRUE(status);
        ASSERT_EQ(v, in.Result);
    }
}

TEST(ImportfmtDerEncoder, getLength_2ndCheckValid)
{
    std::array<uint8_t, 1> buf{129};

    importfmt::der::Decoder e{buf.data(), buf.size()};
    std::size_t length = 0U;
    ASSERT_FALSE(e.getLength(length));
}

TEST(ImportfmtDerEncoder, getLength_3rdCheckValid)
{
    std::array<uint8_t, 2> buf{130, 9};

    importfmt::der::Decoder e{buf.data(), buf.size()};
    std::size_t length = 0U;
    ASSERT_FALSE(e.getLength(length));
}

TEST(ImportfmtDerDecoder, getUnsignedInteger_getLengthFails)
{
    std::array<uint8_t, 0> buf{};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    std::uint64_t value{};

    auto status = dec.getUnsignedInteger(value);

    ASSERT_FALSE(status);
}

TEST(ImportfmtDerDecoder, getUnsignedInteger_CheckValidOffset)
{
    std::array<uint8_t, 1> buf{9};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    std::uint64_t value{};

    auto status = dec.getUnsignedInteger(value);

    ASSERT_FALSE(status);
}

TEST(ImportfmtDerDecoder, getUnsignedIntegerFail_checkValidReadOffset)
{
    std::array<uint8_t, 2> buf{5, 127};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    std::uint64_t value{};

    auto status = dec.getUnsignedInteger(value);

    ASSERT_FALSE(status);
}

TEST(ImportfmtDerDecoder, getUnsignedInteger_negativeNumbers)
{
    const std::array<uint8_t, 2> buf{5, 129};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    std::uint64_t value{};

    auto status = dec.getUnsignedInteger(value);

    ASSERT_FALSE(status);
}

TEST(ImportfmtDerDecoder, getUnsignedIntegerFail_exceedsRange)
{
    std::array<uint8_t, 12> buf{129, 130, 0};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    std::uint64_t value{};

    auto status = dec.getUnsignedInteger(value);

    ASSERT_FALSE(status);
}

TEST(ImportfmtDerDecoder, getBoolean)
{
    const bool expectedValue{true};

    std::array<uint8_t, 8192> buf{1, (uint8_t)expectedValue};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    bool value{};

    auto status = dec.getBoolean(value);
    ASSERT_TRUE(status);
    ASSERT_EQ(value, expectedValue);
}

TEST(ImportfmtDerDecoder, getBoolean_getLengthFail)
{
    std::array<uint8_t, 0> buf{};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    bool value{};

    auto status = dec.getBoolean(value);
    ASSERT_FALSE(status);
}

TEST(ImportfmtDerDecoder, getBoolean_checkValidReadOffset)
{
    std::array<uint8_t, 1> buf{5};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    bool value{};

    auto status = dec.getBoolean(value);
    ASSERT_FALSE(status);
}

TEST(ImportfmtDerDecoder, getOctetString)
{
    const uint8_t expectedLength{5};

    std::array<uint8_t, 8> buf{expectedLength, 0, 3, 4, 6, 9};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    size_t length = 0;
    const std::uint8_t* value = nullptr;

    auto status = dec.getOctetString(value, length);
    ASSERT_TRUE(status);

    ASSERT_EQ(length, expectedLength);
    ASSERT_TRUE(bytes::eq(value, length, buf.data() + 1, expectedLength))
        << bytes::toHex(value, length);
}

TEST(ImportfmtDerDecoder, getOctetString_getLengthFail)
{
    std::array<uint8_t, 0> buf{};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    size_t length = 0;
    const std::uint8_t* value = nullptr;

    auto status = dec.getOctetString(value, length);
    ASSERT_FALSE(status);
}

TEST(ImportfmtDerDecoder, getOctetStringFail_checkValidReadOffset)
{
    std::array<uint8_t, 1> buf{5};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    size_t length{};
    const std::uint8_t* value = nullptr;

    auto status = dec.getOctetString(value, length);
    ASSERT_FALSE(status);
}

TEST(ImportfmtDerDecoder, expectTag)
{
    const uint8_t expectedTag{0x02};
    std::array<uint8_t, 1> buf{expectedTag};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    importfmt::asn1::Tag tag = 0x02;

    auto status = dec.expectTag(tag);

    ASSERT_TRUE(status);
    ASSERT_EQ(expectedTag, tag);
}

TEST(ImportfmtDerDecoder, expectTagFail)
{
    const uint8_t expectedTag{0x02};
    std::array<uint8_t, 8> buf{expectedTag};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    importfmt::asn1::Tag tag = 0x01;

    auto status = dec.expectTag(tag);

    ASSERT_FALSE(status);
    ASSERT_NE(expectedTag, tag);
}

TEST(ImportfmtDerDecoder, expectTag_checkValidReadOffset)
{
    std::array<uint8_t, 0> buf{};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    importfmt::asn1::Tag expectedTag = 0x01;

    auto status = dec.expectTag(expectedTag);

    ASSERT_FALSE(status);
}

TEST(ImportfmtDerDecoder, getLength)
{
    const uint8_t expectedLength{1};

    std::array<uint8_t, 1> buf{expectedLength};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    size_t outLength{};

    auto status = dec.getLength(outLength);

    ASSERT_TRUE(status);

    ASSERT_EQ(outLength, expectedLength);
}

TEST(ImportfmtDerDecoder, getLength_checkValidReadOffset)
{
    std::array<uint8_t, 0> buf{};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    size_t outLength{};

    auto status = dec.getLength(outLength);

    ASSERT_FALSE(status);
}

TEST(ImportfmtDerDecoder, getLength_IndefiniteLength)
{
    const std::array<uint8_t, 1> buf{0x80};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    size_t outLength{};

    auto status = dec.getLength(outLength);

    ASSERT_FALSE(status);
}

TEST(ImportfmtDerDecoder, getLength_sizeTooBig)
{
    const std::array<uint8_t, 1> buf{0xff};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    size_t outLength{};

    auto status = dec.getLength(outLength);

    ASSERT_FALSE(status);
}

TEST(ImportfmtDerDecoder, getLength_multiByteLen)
{
    const size_t expectedLength = (0x01 << 8) | 0x01;

    const std::array<uint8_t, 3> buf{0x02 | 0x80, 0x01, 0x01};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    size_t outLength = 0;
    ASSERT_TRUE(dec.getLength(outLength));

    ASSERT_EQ(expectedLength, outLength);
}

TEST(ImportfmtDerDecoder, skip)
{
    std::array<uint8_t, 8192> buf{};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    size_t bytesToSkip = 3;

    auto status = dec.skip(bytesToSkip);

    ASSERT_TRUE(status);
}

TEST(ImportfmtDerDecoder, skipFail)
{
    std::array<uint8_t, 64> buf{};

    importfmt::der::Decoder dec{buf.data(), buf.size()};

    size_t bytesToSkip = 128;

    auto status = dec.skip(bytesToSkip);

    ASSERT_FALSE(status);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
