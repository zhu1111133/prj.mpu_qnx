#include <gtest/gtest.h>

#include <cstring>

#include "importfmt_xaap/der/Common.hpp"
#include "importfmt_xaap/der/Encoder.hpp"
#include "util/BytesUtil.hpp"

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

TEST(ImportfmtDerEncoder, UnsignedInteger)
{
    std::array<uint8_t, 64> buf{};

    importfmt::der::Encoder e{buf};

    struct Input
    {
        std::uint64_t Value;
        std::vector<uint8_t> Encoding;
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

    for (auto in: inputs)
    {
        auto status = e.PutUnsignedInteger(0x02, in.Value);
        ASSERT_TRUE(status);

        ASSERT_EQ(e.Length(), in.Encoding.size()) << "wrong encoding length for " << in.Value;

        auto isEq = bytes::eq(buf.data(), e.Length(), in.Encoding.data(), in.Encoding.size());

        ASSERT_TRUE(isEq) << "value=" << in.Value
                          << ", encoding=" << bytes::toHex(buf.data(), e.Length())
                          << ", expected=" << bytes::toHex(in.Encoding);

        e.Reset();
    }
}

TEST(ImportfmtDerEncoder, BigIntegerAllZeros)
{
    std::array<uint8_t, 100> buf{};

    importfmt::der::Encoder e{buf};

    constexpr std::array<uint8_t, 32> value{};

    ASSERT_TRUE(e.PutBigInteger(importfmt::asn1::tag::kInteger, value));

    constexpr std::array<uint8_t, 3> expected{importfmt::asn1::tag::kInteger, 1, 0};

    const auto result = core::Span<const uint8_t>{buf.data(), e.Length()};

    ASSERT_EQ(e.Length(), expected.size());

    ASSERT_TRUE(bytes::eq(expected, result)) << "want " << bytes::toHex(expected) << "\n"
                                             << "have " << bytes::toHex(result);
}

TEST(ImportfmtDerEncoder, BigIntegerPutLengthFails)
{
    std::array<uint8_t, 1> buf{};

    importfmt::der::Encoder e{buf};

    constexpr std::array<uint8_t, 32> value{};

    ASSERT_FALSE(e.PutBigInteger(importfmt::asn1::tag::kInteger, value));
}

TEST(ImportfmtDerEncoder, BigIntegerPutFails)
{
    std::array<uint8_t, 0> buf{};

    importfmt::der::Encoder e{buf};

    constexpr std::array<uint8_t, 32> value{};

    ASSERT_FALSE(e.PutBigInteger(importfmt::asn1::tag::kInteger, value));
}

TEST(ImportfmtDerEncoder, BigIntegerLeadingBitSetPutLengthFails)
{
    std::array<uint8_t, 1> buf{};

    importfmt::der::Encoder e{buf};

    std::array<uint8_t, 32> value{};
    value[0] = 128;

    ASSERT_FALSE(e.PutBigInteger(importfmt::asn1::tag::kBoolean, value));
}

TEST(ImportfmtDerEncoder, BigIntegerEmptyValue)
{
    std::array<uint8_t, 100> buf{};

    importfmt::der::Encoder e{buf};

    ASSERT_FALSE(e.PutBigInteger(importfmt::asn1::tag::kInteger, {}));
}

TEST(ImportfmtDerEncoder, BigIntegerMSBIsSet)
{
    std::array<uint8_t, 100> buf{};

    importfmt::der::Encoder e{buf};

    constexpr std::array<uint8_t, 13> value{0, 0, 0, 128, 42, 42, 42, 42, 42, 42, 42, 42, 42};

    ASSERT_TRUE(e.PutBigInteger(importfmt::asn1::tag::kInteger, value));

    constexpr std::array<uint8_t, 13>
        expected{importfmt::asn1::tag::kInteger, 11, 0, 128, 42, 42, 42, 42, 42, 42, 42, 42, 42};

    const auto result = core::Span<const uint8_t>{buf.data(), e.Length()};

    ASSERT_EQ(e.Length(), expected.size());

    ASSERT_TRUE(bytes::eq(expected, result)) << "want " << bytes::toHex(expected) << "\n"
                                             << "have " << bytes::toHex(result);
}

TEST(ImportfmtDerEncoder, BigIntegerMSBNotSet)
{
    std::array<uint8_t, 100> buf{};

    importfmt::der::Encoder e{buf};

    constexpr std::array<uint8_t, 13> value{0, 0, 0, 42, 42, 42, 42, 42, 42, 42, 42, 42, 42};

    ASSERT_TRUE(e.PutBigInteger(importfmt::asn1::tag::kInteger, value));

    constexpr std::array<uint8_t, 12>
        expected{importfmt::asn1::tag::kInteger, 10, 42, 42, 42, 42, 42, 42, 42, 42, 42, 42};

    const auto result = core::Span<const uint8_t>{buf.data(), e.Length()};

    ASSERT_EQ(e.Length(), expected.size());

    ASSERT_TRUE(bytes::eq(expected, result)) << "want " << bytes::toHex(expected) << "\n"
                                             << "have " << bytes::toHex(result);
}

TEST(ImportfmtDerEncoder, BigIntegerLongFormLength)
{
    std::array<uint8_t, 2048> buf{};

    importfmt::der::Encoder e{buf};

    std::array<uint8_t, 1024> value{};
    value[0] = 42; // set 1st byte != 0 to avoid trim

    ASSERT_TRUE(e.PutBigInteger(importfmt::asn1::tag::kInteger, value));

    std::array<uint8_t, 1028> expected{};
    expected[0] = importfmt::asn1::tag::kInteger; // tag
    expected[1] = 0x80 | 2; // signal long form(0x80) + no. of bytes for length(2)
    expected[2] = 0x04;     // 1st byte of length
    expected[3] = 0x00;     // 2nd byte of length
    expected[4] = 42;       // 1st byte of value

    const auto result = core::Span<const uint8_t>{buf.data(), e.Length()};

    ASSERT_EQ(e.Length(), expected.size());

    ASSERT_TRUE(bytes::eq(expected, result)) << "want " << bytes::toHex(expected) << "\n"
                                             << "have " << bytes::toHex(result);
}

TEST(ImportfmtDerEncoder, UnsignedIntegerMSB1Fails)
{
    const std::uint64_t v = 128; // value with msb=1

    // buffer size 1
    {
        std::array<uint8_t, 1> buf{};
        importfmt::der::Encoder e{buf};

        ASSERT_FALSE(e.PutUnsignedInteger(0x01, v));
    }

    // buffer size 2
    {
        std::array<uint8_t, 2> buf{};
        importfmt::der::Encoder e{buf};

        ASSERT_FALSE(e.PutUnsignedInteger(0x01, v));
    }
}

TEST(ImportfmtDerEncoder, UnsignedIntegerPutFromValueFails)
{
    std::array<uint8_t, 2> buf{};
    importfmt::der::Encoder e{buf};

    ASSERT_FALSE(e.PutUnsignedInteger(0x01, 42));
}

TEST(ImportfmtDerEncoder, Boolean)
{
    std::array<uint8_t, 8> buf{};

    importfmt::der::Encoder e{buf};

    // true
    {
        const std::vector<uint8_t> expected{0x02, 0x01, 0x01};
        auto status = e.PutBoolean(0x02, true);
        ASSERT_TRUE(status);

        ASSERT_EQ(e.Length(), expected.size());

        auto isEq = bytes::eq(buf.data(), e.Length(), expected.data(), expected.size());

        ASSERT_TRUE(isEq) << "encoding=" << bytes::toHex(buf.data(), e.Length())
                          << ", expected=" << bytes::toHex(expected);

        e.Reset();
    }

    // false
    {
        const std::vector<uint8_t> expected{0x02, 0x01, 0x00};
        auto status = e.PutBoolean(0x02, false);
        ASSERT_TRUE(status);

        ASSERT_EQ(e.Length(), expected.size());

        auto isEq = bytes::eq(buf.data(), e.Length(), expected.data(), expected.size());

        ASSERT_TRUE(isEq) << "encoding=" << bytes::toHex(buf.data(), e.Length())
                          << ", expected=" << bytes::toHex(expected);

        e.Reset();
    }
}

TEST(ImportfmtDerEncoder, OctetString)
{
    std::array<uint8_t, 8192> buf{};

    importfmt::der::Encoder e{buf};

    // check if encoded output has correct value and that the encoded length is correct

    struct Input
    {
        size_t Length;
        std::vector<uint8_t> EncodedLength;
    };

    const std::vector<Input> inputs{
        {1, bytes::fromHex("01")},
        {16, bytes::fromHex("10")},
        {127, bytes::fromHex("7f")},
        {128, bytes::fromHex("8180")},
        {255, bytes::fromHex("81ff")},
        {400, bytes::fromHex("820190")},
        {1024, bytes::fromHex("820400")},
        {4444, bytes::fromHex("82115c")},
        {7374, bytes::fromHex("821cce")},
    };

    for (const auto& in: inputs)
    {
        std::vector<uint8_t> v{};
        v.resize(in.Length);

        std::memset(v.data(), 0, in.Length);

        auto status = e.PutOctetString(0x04, {v.data(), in.Length});
        ASSERT_TRUE(status);

        ASSERT_EQ(e.Length(), 1 + in.EncodedLength.size() + in.Length)
            << "wrong encoding length for " << in.Length;

        auto isEq = bytes::eq(buf.data() + 1,
                              in.EncodedLength.size(),
                              in.EncodedLength.data(),
                              in.EncodedLength.size());
        ASSERT_TRUE(isEq) << "value=" << in.Length
                          << ", encoding=" << bytes::toHex(buf.data() + 1, in.EncodedLength.size())
                          << ", expected=" << bytes::toHex(in.EncodedLength);

        e.Reset();
    }
}

TEST(ImportfmtDerEncoder, OctetStringInvalidInput)
{
    std::array<uint8_t, 1024> buf{};

    importfmt::der::Encoder e{buf};

    ASSERT_FALSE(e.PutOctetString(0x01, {}));

    ASSERT_FALSE(e.PutOctetString(0x01, {}));
}

TEST(ImportfmtDerEncoder, OctetStringSpaceNotEnough)
{
    // buffer size is smaller than input size
    const size_t bufSize = 32;
    const size_t inputSize = 100;

    std::array<uint8_t, bufSize> buf{};

    importfmt::der::Encoder e{buf};

    const std::array<std::uint8_t, inputSize> bytes{0};
    ASSERT_FALSE(e.PutOctetString(0x01, bytes));
}

TEST(ImportfmtDerEncoder, OctetStringPutLongFormLengthFails)
{
    std::array<uint8_t, 1> buf{};

    importfmt::der::Encoder e{buf};

    const std::array<uint8_t, 128> bytes{0};
    ASSERT_FALSE(e.PutOctetString(0x01, bytes));
}

TEST(ImportfmtDerEncoder, Sequence)
{
    std::array<uint8_t, 1024> buf{};

    importfmt::der::Encoder e{buf};

    // short form length
    ASSERT_TRUE(e.SequenceBegin());
    ASSERT_TRUE(e.PutBoolean(0x01, true));
    ASSERT_TRUE(e.SequenceEnd());

    e.Reset();

    // long form length
    ASSERT_TRUE(e.SequenceBegin());
    const std::array<std::uint8_t, 128> bytes{0}; // size > 127
    ASSERT_TRUE(e.PutOctetString(0x01, bytes));
    ASSERT_TRUE(e.SequenceEnd());
}

TEST(ImportfmtDerEncoder, SequenceEndWithoutStart)
{
    std::array<uint8_t, 1024> buf{};

    importfmt::der::Encoder e{buf};

    ASSERT_TRUE(e.PutBoolean(0x01, true));
    ASSERT_FALSE(e.SequenceEnd());
}

TEST(ImportfmtDerEncoder, SequenceEndAfterPutBoolean)
{
    std::array<uint8_t, 1024> buf{};

    importfmt::der::Encoder e{buf};

    ASSERT_TRUE(e.PutBoolean(0x01, true));
    ASSERT_FALSE(e.SequenceEnd());
}

TEST(ImportfmtDerEncoder, SequenceEndInvalidOffset)
{
    std::array<uint8_t, 1> buf{};

    importfmt::der::Encoder e{buf};

    ASSERT_TRUE(e.SequenceBegin());
    ASSERT_FALSE(e.SequenceEnd());
}

TEST(ImportfmtDerEncoder, SequenceEndSpaceNotEnough)
{
    std::array<uint8_t, 1024> buf{};

    importfmt::der::Encoder e{buf};

    ASSERT_TRUE(e.SequenceBegin());

    const std::array<uint8_t, 1018> octetStr{};
    ASSERT_TRUE(e.PutOctetString(0x01, octetStr));

    ASSERT_FALSE(e.SequenceEnd());
}

TEST(ImportfmtDerEncoder, EmptyBuffer)
{
    importfmt::der::Encoder e{{}};

    ASSERT_FALSE(e.SequenceBegin());

    const importfmt::asn1::Tag tag = 0x01;

    ASSERT_FALSE(e.PutBoolean(tag, true));
    ASSERT_FALSE(e.PutUnsignedInteger(tag, 42));

    const std::array<std::uint8_t, 42> bytes{0};
    ASSERT_FALSE(e.PutOctetString(tag, bytes));
}

TEST(ImportfmtDerEncoder, Size1Buffer)
{
    std::array<uint8_t, 1> buf{};
    importfmt::der::Encoder e{buf};

    const importfmt::asn1::Tag tag = 0x01;

    ASSERT_FALSE(e.PutBoolean(tag, true));
    e.Reset();

    ASSERT_FALSE(e.PutUnsignedInteger(tag, 42));
    e.Reset();

    const std::array<std::uint8_t, 42> bytes{0};
    ASSERT_FALSE(e.PutOctetString(tag, bytes));
    e.Reset();
}

TEST(ImportfmtDerEncoder, PutBitStringEmptyValue)
{
    std::array<uint8_t, 1> buf{};
    importfmt::der::Encoder e{buf};

    ASSERT_FALSE(e.PutBitString(importfmt::asn1::tag::kBitString, {}));
}

TEST(ImportfmtDerEncoder, PutBitStringNoSpaceForTag)
{
    importfmt::der::Encoder e{{}};

    const std::array<uint8_t, 2> value{};
    ASSERT_FALSE(e.PutBitString(importfmt::asn1::tag::kBitString, value));
}

TEST(ImportfmtDerEncoder, PutBitStringNoSpaceForLength)
{
    std::array<uint8_t, 1> buf{};
    importfmt::der::Encoder e{buf};

    const std::array<uint8_t, 2> value{};
    ASSERT_FALSE(e.PutBitString(importfmt::asn1::tag::kBitString, value));
}

TEST(ImportfmtDerEncoder, PutBitStringNoSpaceForUnusedBits)
{
    std::array<uint8_t, 2> buf{};
    importfmt::der::Encoder e{buf};

    const std::array<uint8_t, 2> value{};
    ASSERT_FALSE(e.PutBitString(importfmt::asn1::tag::kBitString, value));
}

TEST(ImportfmtDerEncoder, PutBitStringNoSpaceForValue)
{
    std::array<uint8_t, 3> buf{};
    importfmt::der::Encoder e{buf};

    const std::array<uint8_t, 2> value{};
    ASSERT_FALSE(e.PutBitString(importfmt::asn1::tag::kBitString, value));
}

TEST(ImportfmtDerEncoder, PutBitString)
{
    const std::array<uint8_t, 2> value{42, 23};

    // tag + length + unused bits + value size
    constexpr size_t expectedLength{1 + 1 + 1 + value.size()};

    constexpr std::array<uint8_t, expectedLength> expectedBuf{
        // tag
        importfmt::asn1::tag::kBitString,

        // length
        3,

        // unused bits
        0,

        // value
        42,
        23,
    };

    std::array<uint8_t, 100> buf{};
    importfmt::der::Encoder e{buf};

    ASSERT_TRUE(e.PutBitString(importfmt::asn1::tag::kBitString, value));

    ASSERT_EQ(e.Length(), expectedLength);
    ASSERT_EQ(buf[2], 0) << "byte with unused no. of bits has incorrect value";
    ASSERT_TRUE(bytes::eq({buf.data(), e.Length()}, expectedBuf));
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
