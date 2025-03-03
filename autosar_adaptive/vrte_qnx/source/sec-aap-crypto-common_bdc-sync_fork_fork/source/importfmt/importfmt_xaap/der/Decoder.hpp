#ifndef _IMPORTFMT_DER_DECODER_H_
#define _IMPORTFMT_DER_DECODER_H_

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
class Decoder
{
public:
    /// Constructor
    /// @param[in] in Pointer to the encoded data
    /// @param[in] inSize Size of the encoded data
    Decoder(const std::uint8_t* in, std::size_t inSize);

    /// Try to parse an unsigned int at the current offset
    /// @param[out] value the parsed uint
    /// @returns true if the parsing was succsessful, false otherwise
    bool getUnsignedInteger(std::uint64_t& value);

    /// Try to parse a boolean at the current offset
    /// @param[out] value the parsed boolean val
    /// @returns true if the parsing was succsessful, false otherwise
    bool getBoolean(bool& value);

    /// Try to parse an uint at the current offset
    /// @param[out] value the parsed uint
    /// @param[out] size the parsed uint
    /// @returns true if the parsing was succsessful, false otherwise
    bool getOctetString(const std::uint8_t*& addr, size_t& size);

    /// Check if the expected tag is found at the current offset
    /// @param[in] expectedTag the expected tag
    /// @returns true if expectedTag was found, false otherwise
    bool expectTag(asn1::Tag expectedTag);

    /// Try to parse length at the current offset
    /// @param[out] outLength The parsed length
    /// @returns true if parsing was succsessful, false otherwise
    bool getLength(std::size_t& outLength);

    /// Skip n bytes
    /// @param[in] bytesToSkip number of bytes to be skipped
    /// @returns false bytesToSkip is > buffer, true otherwise
    bool skip(std::size_t bytesToSkip);

private:
    /// Get the tag at the current offset
    /// @returns current Tag
    asn1::Tag getTag();

    /// Check the current offset is in the buffer range
    /// @returns true if offset is in the buffer range, false otherwise
    bool checkValidReadOffset() const;

    /// Buffer
    const std::uint8_t* m_inData;

    /// Buffer size
    const std::size_t m_inDataSize;
    /// ReadOffset
    std::size_t m_readOffset = 0U;
};

} // namespace der
} // namespace importfmt
} // namespace crypto
} // namespace svc
#endif
