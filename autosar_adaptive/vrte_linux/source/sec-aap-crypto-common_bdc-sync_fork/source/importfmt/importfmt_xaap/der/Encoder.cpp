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
uint8_t MinBits(T v)
{
    uint8_t n = 0U;
    for (; v != 0U; v >>= 1U)
    {
        ++n;
    }
    return n;
}

// returns the minimum number of bytes required to represent given value
template<typename T>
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

} // namespace

Encoder::Encoder(std::uint8_t* outBuf, std::size_t outBufSize):
    mOutBuf{outBuf},
    mOutBufSize{outBufSize}
{
}

bool Encoder::SequenceBegin()
{
    mSequenceStart = mOffset;
    if (!put(mOffset, kSequenceTag))
    {
        return false;
    }
    // assume length will be in short form and reserve 1 byte for it
    // if it will be in long form, extra space will be created(by moving things)
    mOffset++;
    return true;
}

bool Encoder::SequenceEnd()
{
    if (mOffset > mOutBufSize)
    {
        return false;
    }

    const size_t sequenceStartPosition = mSequenceStart;

    mSequenceStart = 0U;

    size_t sequenceLengthPosition = sequenceStartPosition + 1U;
    const size_t nbytesUsedForSequence = 2U; // the two bytes used for sequence tag and length

    auto length = mOffset - nbytesUsedForSequence - sequenceStartPosition;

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

    auto* const sequenceContentsBegin = mOutBuf + sequenceStartPosition + nbytesUsedForSequence;

    static_cast<void>(
        std::memmove(sequenceContentsBegin + extraBytesNeeded, sequenceContentsBegin, length));

    return putLongLength(sequenceLengthPosition, length);
}

bool Encoder::PutUnsignedInteger(Tag tag, std::uint64_t value)
{
    if (!put(mOffset, tag))
    {
        return false;
    }

    auto count = MinBytes(value);

    const std::uint64_t kMsbMask = static_cast<std::uint64_t>(1ULL << (count * 8U - 1U));
    if ((value >= 128U) && ((value & kMsbMask) != 0U))
    {
        CLOG_INFO("msb of value is 1 => add leading zero byte");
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

bool Encoder::PutBoolean(Tag tag, bool value)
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

bool Encoder::PutOctetString(Tag tag, const std::uint8_t* value, std::size_t size)
{
    if ((value == nullptr) || (size == 0U))
    {
        return false;
    }

    if (!put(mOffset, tag))
    {
        return false;
    }
    if (!putLength(size))
    {
        return false;
    }

    if (!checkSpace(size))
    {
        return false;
    }

    static_cast<void>(std::memcpy(mOutBuf + mOffset, value, size));

    mOffset += size;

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
    if ((mOutBufSize - mOffset) < needed)
    {
        CLOG_ERROR("not enough space in the buffer: need %zu, left %zu",
                   needed,
                   mOutBufSize - mOffset);
        return false;
    }
    return true;
}

bool Encoder::checkOffset(size_t offset) const
{
    if (offset >= mOutBufSize)
    {
        CLOG_ERROR("offset out of bounds");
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

} // namespace der
} // namespace importfmt
} // namespace crypto
} // namespace svc
