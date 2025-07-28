#include "Encoder.hpp"

#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace der
{
namespace
{

// returns the minimum number of bits required to represent the given value;
template<typename T>
// coverity[autosar_cpp14_a2_10_4_violation] static function
uint8_t MinBits(T v)
{
    uint8_t n{0U};
    for (; v != 0U; v >>= 1U)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] cannot wrap
        ++n;
    }
    return n;
}

// returns the minimum number of bytes required to represent given value
template<typename T>
// coverity[autosar_cpp14_a2_10_4_violation] static function
uint8_t MinBytes(T v)
{
    if (v == 0U)
    {
        return 1U;
    }
    const auto bits = MinBits(v);
    if ((bits % 8U) == 0U)
    {
        return bits / 8U;
    }
    return static_cast<uint8_t>((bits + (8U - bits % 8U)) / 8U);
}

// check if length is in short form
constexpr bool IsShortFormLength(std::size_t length)
{
    return length < 128U;
}

ara::core::Span<const uint8_t> TrimLeadingZeros(ara::core::Span<const uint8_t> buf)
{
    if (buf.empty())
    {
        return {};
    }

    size_t count{0U};
    for (uint8_t v: buf)
    {
        if (v != 0U)
        {
            break;
        }
        // coverity[autosar_cpp14_a4_7_1_violation] cannot wrap
        ++count;
    }

    if (count >= buf.size())
    {
        // all zeros => return 1 zero
        return {buf.data(), 1};
    }

    return buf.subspan(count);
}

bool IsLeadingBitSet(ara::core::Span<const uint8_t> buf)
{
    // Buffer checked before calling this function
    uint8_t c = buf[0U];

    return (c & 0x80U) != 0U;
}

} // namespace

Encoder::Encoder(ara::core::Span<uint8_t> outBuf): mOutBuf{outBuf}
{
}

bool Encoder::SequenceBegin()
{
    mSequenceStart = mOffset;
    if (!put(mOffset, asn1::tag::kSequence))
    {
        return false;
    }
    // assume length will be in short form and reserve 1 byte for it
    // if it will be in long form, extra space will be created(by moving things)
    mOffset++;
    mSequenceStarted = true;
    return true;
}

bool Encoder::SequenceEnd()
{
    if (mOffset > mOutBuf.size())
    {
        LOG_ERROR << "invalid offset";
        return false;
    }

    if (!mSequenceStarted)
    {
        LOG_ERROR << "sequence not started";
        return false;
    }

    const size_t sequenceStartPosition{mSequenceStart};

    mSequenceStart = 0U;
    mSequenceStarted = false;

    size_t sequenceLengthPosition{(sequenceStartPosition + 1U)};
    const size_t nbytesUsedForSequence{2U}; // the two bytes used for sequence tag and length

    // coverity[autosar_cpp14_a4_7_1_violation] cannot wrap
    const size_t length{(mOffset - nbytesUsedForSequence - sequenceStartPosition)};

    if (IsShortFormLength(length))
    {
        return put(sequenceLengthPosition, static_cast<uint8_t>(length));
    }

    auto extraBytesNeeded = MinBytes(length);
    if (!checkSpace(static_cast<std::size_t>(extraBytesNeeded)))
    {
        return false;
    }

    mOffset += extraBytesNeeded;

    // coverity[autosar_cpp14_a4_7_1_violation] cannot wrap
    std::uint64_t pos{static_cast<std::uint64_t>(sequenceStartPosition) +
                      static_cast<std::uint64_t>(nbytesUsedForSequence)};

    auto* const sequenceContentsBegin{&mOutBuf[pos]};

    static_cast<void>(
        std::memmove(&sequenceContentsBegin[extraBytesNeeded], sequenceContentsBegin, length));

    return putLongLength(sequenceLengthPosition, length);
}

bool Encoder::PutUnsignedInteger(asn1::Tag tag, std::uint64_t value)
{
    if (!put(mOffset, tag))
    {
        return false;
    }

    auto count = MinBytes(value);

    // coverity[autosar_cpp14_a4_7_1_violation] cannot wrap
    const std::uint64_t kMsbMask{1ULL << (count * 8U - 1U)};
    if ((value >= 128U) && ((value & kMsbMask) != 0U))
    {
        LOG_INFO << "msb of value is 1 => add leading zero byte";

        // coverity[autosar_cpp14_a4_7_1_violation] cannot wrap
        if (!put(mOffset, static_cast<uint8_t>(count + 1U)))
        {
            return false;
        }
        if (!put(mOffset, 0U))
        {
            return false;
        }
    }
    else
    {
        if (!put(mOffset, count))
        {
            return false;
        }
    }

    return putFromValue(mOffset, count, value);
}

bool Encoder::PutBigInteger(asn1::Tag tag, ara::core::Span<const uint8_t> value)
{
    if (!put(mOffset, tag))
    {
        return false;
    }

    const auto trimedValue = TrimLeadingZeros(value);
    if (trimedValue.empty())
    {
        return false;
    }

    const auto length = trimedValue.size();

    if (IsLeadingBitSet(trimedValue))
    {
        if (!putLength(length + 1U))
        {
            return false;
        }
        // checkOffset was checked in previous function and no modifications further made to mOffset
        put(mOffset, 0U);
    }
    else
    {
        if (!putLength(length))
        {
            return false;
        }
    }

    return putBytes(trimedValue);
}

bool Encoder::PutBoolean(asn1::Tag tag, bool value)
{
    if (!put(mOffset, tag))
    {
        return false;
    }
    if (!put(mOffset, 1U))
    {
        return false;
    }
    return put(mOffset, static_cast<uint8_t>(value));
}

bool Encoder::PutOctetString(asn1::Tag tag, ara::core::Span<const uint8_t> value)
{
    if (value.empty())
    {
        return false;
    }

    if (!put(mOffset, tag))
    {
        return false;
    }
    if (!putLength(value.size()))
    {
        return false;
    }

    return putBytes(value);
}

bool Encoder::PutBitString(asn1::Tag tag, ara::core::Span<const uint8_t> value)
{
    if (value.empty())
    {
        return false;
    }

    if (!put(mOffset, tag))
    {
        return false;
    }

    if (!putLength(value.size() + 1U)) // +1 for unused bits
    {
        return false;
    }

    // unused bits
    if (!put(mOffset, 0U))
    {
        return false;
    }

    if (!checkSpace(value.size()))
    {
        return false;
    }

    static_cast<void>(std::memcpy(&mOutBuf[mOffset], value.data(), value.size()));

    mOffset += value.size();

    return true;
}

std::size_t Encoder::Length() const
{
    return mOffset;
}

void Encoder::Reset()
{
    mOffset = 0U;
}

bool Encoder::putLength(std::size_t length)
{
    if (IsShortFormLength(length))
    {
        return put(mOffset, static_cast<std::uint8_t>(length));
    }
    return putLongLength(mOffset, length);
}

bool Encoder::putLongLength(size_t& pos, size_t length) const
{
    auto count = MinBytes(length);

    // count is always < 128(sizeof(length) = sizeof(size_t) < 128)

    // set bit 8 to one to signal long form
    if (!put(pos, 0x80U | count))
    {
        return false;
    }

    return putFromValue(pos, count, length);
}

bool Encoder::checkSpace(size_t needed) const
{
    // coverity[autosar_cpp14_a4_7_1_violation] cannot wrap
    if ((mOutBuf.size() - mOffset) < needed)
    {
        LOG_ERROR << "not enough space in the buffer: need" << needed << ", left"
                  << mOutBuf.size() - mOffset;
        return false;
    }
    return true;
}

bool Encoder::checkOffset(size_t offset) const
{
    if (offset >= mOutBuf.size())
    {
        LOG_ERROR << "offset out of bounds";
        return false;
    }
    return true;
}

bool Encoder::put(size_t& pos, uint8_t v) const
{
    if (!checkOffset(pos))
    {
        return false;
    }
    mOutBuf[pos++] = v;
    return true;
}

bool Encoder::putBytes(ara::core::Span<const uint8_t> v)
{
    if (!checkSpace(v.size()))
    {
        return false;
    }

    static_cast<void>(std::memcpy(&mOutBuf[mOffset], v.data(), v.size()));

    mOffset += v.size();

    return true;
}

} // namespace der
} // namespace importfmt
} // namespace crypto
} // namespace svc
