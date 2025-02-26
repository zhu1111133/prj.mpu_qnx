#ifndef _IMPORTFMT_DER_ENCODER_H_
#define _IMPORTFMT_DER_ENCODER_H_

#include <cstddef>
#include <cstdint>

#include "Common.hpp"
#include "ara/core/span.h"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace der
{

class Encoder final
{
public:
    Encoder(ara::core::Span<uint8_t> outBuf);

    /// Write sequence tag and reserve space for its length
    /// @returns true if successful
    bool SequenceBegin();

    // Write sequence length based on current offset
    /// @returns true if successful
    bool SequenceEnd();

    /// @brief Write into the buffer an unsigned int with the given tag and value.
    /// @details Caller is responsible to provide a valid tag. Length is determined based on the
    /// value.
    /// @param[in] tag  Tag
    /// @param[in] value  Value
    /// @returns true if successful
    bool PutUnsignedInteger(asn1::Tag tag, std::uint64_t value);

    /// @brief Write into the buffer an big integer provided as bytes(big-endian).
    /// @details Caller is responsible to provide a valid tag.
    /// Length is determined based on the value.
    /// @param[in] tag  Tag
    /// @param[in] value  Value
    /// @returns true if successful
    bool PutBigInteger(asn1::Tag tag, ara::core::Span<const uint8_t> value);

    /// @brief Write into the buffer a boolean with the given tag and value.
    /// @details Caller is responsible to provide a valid tag. Length is determined based on the
    /// value.
    /// @param[in] tag  Tag
    /// @param[in] value  Value
    /// @returns true if successful
    bool PutBoolean(asn1::Tag tag, bool value);

    /// @brief Write into the buffer an octet string with the given tag and value.
    /// @details Caller is responsible to provide a valid tag. Length is determined based on the
    /// value.
    /// @param[in] tag  Tag
    /// @param[in] value  Value
    /// @returns true if successful
    bool PutOctetString(asn1::Tag tag, ara::core::Span<const uint8_t> value);

    /// @brief Write into the buffer a bit string with the given tag and value.
    /// @details Caller is responsible to provide a valid tag. Length is determined based on the
    /// value.
    /// @param[in] tag  Tag
    /// @param[in] value  Value
    /// @returns true if successful
    bool PutBitString(asn1::Tag tag, ara::core::Span<const uint8_t> value);

    /// Get current length of the encoding
    /// @returns length of the encoding data
    std::size_t Length() const;

    /// Discard everything and start buffer from 0
    void Reset();

private:
    /// put byte v at position pos
    /// @param[int,out] pos position
    /// @param[in] v  value
    /// @returns true if successful
    bool put(size_t& pos, uint8_t v) const;

    /// put bytes v at current position
    /// @param[int,out] pos position
    /// @param[in] v  value
    /// @returns true if successful
    bool putBytes(ara::core::Span<const uint8_t> v);

    /// Write given length in short or long form based on its value
    /// @param[in,out] length length
    /// @returns true if successful, false otherwise
    bool putLength(std::size_t length);

    /// Write given length in long form based on its value
    /// @param[in, out] pos position
    /// @param[in] length length
    /// @returns true i
    bool putLongLength(size_t& pos, size_t length) const;

    /// write to given position n bytes from given value, starting with msb
    /// @param[in,out] pos  position
    /// @param[in] n number of bytes
    /// @param[in] value value
    /// @returns true i
    template<typename T>
    bool putFromValue(size_t& pos, uint8_t n, T value) const;

    /// check if there is enough space in the buffer to write needed bytes
    /// @param[in] needed number of bytes
    /// @returns true if there is enough space, false otherwise
    bool checkSpace(size_t needed) const;

    /// check if offset is within the bounds of the buffer
    /// @param[in] offset offset
    /// @returns true if offset is within the bounds, false otherwise
    bool checkOffset(size_t offset) const;

    /// Output buffer
    ara::core::Span<uint8_t> mOutBuf{};
    /// Offset
    std::size_t mOffset{0U};

    // indicates that a sequence was started
    bool mSequenceStarted{false};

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

    // coverity[autosar_cpp14_a4_7_1_violation] cannot wrap
    size_t mask{static_cast<size_t>(0xff) << (8U * (n - 1U))};
    for (uint8_t i{n}; i > 0U; --i)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] cannot wrap
        uint8_t byte{static_cast<uint8_t>(((value & mask) >> 8U * (i - 1U)))};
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
