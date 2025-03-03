#include <gtest/gtest.h>

#include <cstring>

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
    std::array<uint8_t, 64> buf;

    importfmt::der::Encoder e{buf.data(), buf.size()};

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

TEST(ImportfmtDerEncoder, UnsignedIntegerMSB1Fails)
{
    const std::uint64_t v = 128; // value with msb=1

    // buffer size 1
    {
        std::array<uint8_t, 1> buf;
        importfmt::der::Encoder e{buf.data(), buf.size()};

        ASSERT_FALSE(e.PutUnsignedInteger(0x01, v));
    }

    // buffer size 2
    {
        std::array<uint8_t, 2> buf;
        importfmt::der::Encoder e{buf.data(), buf.size()};

        ASSERT_FALSE(e.PutUnsignedInteger(0x01, v));
    }
}

TEST(ImportfmtDerEncoder, UnsignedIntegerPutFromValueFails)
{
    std::array<uint8_t, 2> buf;
    importfmt::der::Encoder e{buf.data(), buf.size()};

    ASSERT_FALSE(e.PutUnsignedInteger(0x01, 42));
}

TEST(ImportfmtDerEncoder, Boolean)
{
    std::array<uint8_t, 8> buf;

    importfmt::der::Encoder e{buf.data(), buf.size()};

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
    std::array<uint8_t, 8192> buf;

    importfmt::der::Encoder e{buf.data(), buf.size()};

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
        uint8_t v[in.Length];
        std::memset(v, 0, in.Length);

        auto status = e.PutOctetString(0x04, v, in.Length);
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
    std::array<uint8_t, 1024> buf;

    importfmt::der::Encoder e{buf.data(), buf.size()};

    ASSERT_FALSE(e.PutOctetString(0x01, nullptr, 0));

    const std::array<std::uint8_t, 42> bytes{0};
    ASSERT_FALSE(e.PutOctetString(0x01, bytes.data(), 0));
}

TEST(ImportfmtDerEncoder, OctetStringSpaceNotEnough)
{
    // buffer size is smaller than input size
    const size_t bufSize = 32;
    const size_t inputSize = 100;

    std::array<uint8_t, bufSize> buf;

    importfmt::der::Encoder e{buf.data(), buf.size()};

    const std::array<std::uint8_t, inputSize> bytes{0};
    ASSERT_FALSE(e.PutOctetString(0x01, bytes.data(), bytes.size()));
}

TEST(ImportfmtDerEncoder, OctetStringPutLongFormLengthFails)
{
    std::array<uint8_t, 1> buf;

    importfmt::der::Encoder e{buf.data(), buf.size()};

    const std::array<uint8_t, 128> bytes{0};
    ASSERT_FALSE(e.PutOctetString(0x01, bytes.data(), bytes.size()));
}

TEST(ImportfmtDerEncoder, Sequence)
{
    std::array<uint8_t, 1024> buf;

    importfmt::der::Encoder e{buf.data(), buf.size()};

    // short form length
    ASSERT_TRUE(e.SequenceBegin());
    ASSERT_TRUE(e.PutBoolean(0x01, true));
    ASSERT_TRUE(e.SequenceEnd());

    e.Reset();

    // long form length
    ASSERT_TRUE(e.SequenceBegin());
    const std::array<std::uint8_t, 128> bytes{0}; // size > 127
    ASSERT_TRUE(e.PutOctetString(0x01, bytes.data(), bytes.size()));
    ASSERT_TRUE(e.SequenceEnd());
}

TEST(ImportfmtDerEncoder, EmptyBuffer)
{
    importfmt::der::Encoder e{nullptr, 0};

    ASSERT_FALSE(e.SequenceBegin());

    ASSERT_FALSE(e.SequenceEnd());

    const importfmt::der::Tag tag = 0x01;

    ASSERT_FALSE(e.PutBoolean(tag, true));
    ASSERT_FALSE(e.PutUnsignedInteger(tag, 42));

    const std::array<std::uint8_t, 42> bytes{0};
    ASSERT_FALSE(e.PutOctetString(tag, bytes.data(), bytes.size()));
}

TEST(ImportfmtDerEncoder, Size1Buffer)
{
    std::array<uint8_t, 1> buf;
    importfmt::der::Encoder e{buf.data(), buf.size()};

    const importfmt::der::Tag tag = 0x01;

    ASSERT_FALSE(e.PutBoolean(tag, true));
    e.Reset();

    ASSERT_FALSE(e.PutUnsignedInteger(tag, 42));
    e.Reset();

    const std::array<std::uint8_t, 42> bytes{0};
    ASSERT_FALSE(e.PutOctetString(tag, bytes.data(), bytes.size()));
    e.Reset();
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
