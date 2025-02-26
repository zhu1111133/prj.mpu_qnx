#ifndef _IMPORTFMT_DER_ENCODER_H_
#define _IMPORTFMT_DER_ENCODER_H_

#include <cstddef>
#include <cstdint>

#include "Common.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace der
{

class Encoder
{
public:
    Encoder(std::uint8_t* outBuf, std::size_t outBufSize);

    // write sequence tag and reserve space for its length
    bool SequenceBegin();

    // write sequence length based on current offset
    bool SequenceEnd();

    // caller is responsible to provide a valid tag
    // length is determined based on the value
    bool PutUnsignedInteger(Tag tag, std::uint64_t value);
    bool PutBoolean(Tag tag, bool value);
    bool PutOctetString(Tag tag, const std::uint8_t* value, std::size_t size);

    // get current length of the encoding
    std::size_t Length() const;

    // discard everything and start buffer from 0
    void Reset();

private:
    // put byte v at position pos
    bool put(size_t& pos, uint8_t v) const;

    // write given length in short or long form based on its value
    bool putLength(std::size_t length);
    bool putLongLength(size_t& pos, size_t length) const;

    // write to given position n bytes from given value, starting with msb
    template<typename T>
    bool putFromValue(size_t& pos, uint8_t n, T value) const;

    // check if there is enough space in the buffer to write needed bytes
    bool checkSpace(size_t needed) const;

    // check if offset is within the bounds of the buffer
    bool checkOffset(size_t offset) const;

    std::uint8_t* mOutBuf{nullptr};
    const std::size_t mOutBufSize;
    std::size_t mOffset{0U};

    // used to store sequence start position
    std::size_t mSequenceStart{0U};
};

template<typename T>
bool Encoder::putFromValue(size_t& pos, uint8_t n, T value) const
{
    if (value == 0U)
    {
        return put(pos, 0U);
    }
    // start with most significant byte
    auto mask = static_cast<size_t>(0xff) << (8U * (n - 1U));
    for (size_t i = n; i > 0U; --i)
    {
        auto byte = static_cast<uint8_t>(((value & mask) >> 8U * (i - 1U)));
        if (!put(pos, byte))
        {
            return false;
        }
        mask >>= 8U;
    }
    return true;
}

} // namespace der
} // namespace importfmt
} // namespace crypto
} // namespace svc
#endif
