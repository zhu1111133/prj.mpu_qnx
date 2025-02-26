/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef _IMPORTFMT_DECODER_H_
#define _IMPORTFMT_DECODER_H_

#include <cstdint>

#include "Common.hpp"
#include "der/Decoder.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
class Decoder
{
public:
    /// @brief Constructor
    /// @param[in] in Pointer to the encoded data
    /// @param[in] inSize Size of the encoded data
    Decoder(const std::uint8_t* in, std::size_t inSize);

    ///	@brief Decode a Format
    ///	@param[in] fmt
    ///	@returns true if Decode was succsessful
    bool Decode(Format& fmt);

private:
    /// Parse meta data version
    /// @returns true if operation was succsessful, false otherwise
    bool parseMetaDataVersion();

    /// Parse objectUid
    /// @param[in,out] Format Format
    /// @returns true if operation was succsessful, false otherwise
    bool parseObjectUid(Format& fmt);

    /// Parse Object size
    /// @param[in,out] Format Format
    /// @returns true if operation was succsessful, false otherwise
    bool parseObjectSize(Format& fmt);

    /// Parse Object type
    /// @param[in,out] Format Format
    /// @returns true if operation was succsessful, false otherwise
    bool parseObjectType(Format& fmt);

    /// Parse AlgId
    /// @param[in,out] Format Format
    /// @returns true if operation was succsessful, false otherwise
    bool parseAlgId(Format& fmt);

    /// Parse AllowedUsage
    /// @param[in,out] Format Format
    /// @returns true if operation was succsessful, false otherwise
    bool parseAllowedUsage(Format& fmt);

    /// Parse encoding
    /// @param[in,out] Format Format
    /// @returns true if operation was succsessful, false otherwise
    bool parseEncoding(Format& fmt);

    /// Parse session flag
    /// @param[in,out] Format Format
    /// @returns true if operation was succsessful, false otherwise
    bool parseSessionFlag(Format& fmt);

    /// Parse payload
    /// @param[in,out] Format Format
    /// @returns true if operation was succsessful, false otherwise
    bool parsePayload(Format& fmt);

    /// Parse unsigned integer with ApplicationTag
    /// @param[in,out] Format Format
    /// @returns true if operation was succsessful, false otherwise
    bool parseUnsignedIntegerWithApplicationTag(std::uint64_t& value);

    /// Parse boolean with ApplicationTag
    /// @param[in,out] Format Format
    /// @returns true if operation was succsessful, false otherwise
    bool parseBooleanWithApplicationTag(bool& value);

    /// Parse string with ApplicationTag
    /// @param[in,out] payloadPointer pointer to the payload
    /// @param[in] payloadSize payload size
    /// @returns true if operation was succsessful, false otherwise
    bool parseOctetStringWithApplicationTag(const std::uint8_t*& payloadPointer,
                                            std::size_t& payloadSize);
    /// Parse root SequenceTag
    /// @returns true if operation was succsessful, false otherwise
    bool parseRootSequenceTag();

    der::Decoder m_derDecoder;
    asn1::Tag m_tagCounter = asn1::tag::kClassContextSpecific + 1U;
};

} // namespace importfmt
} // namespace crypto
} // namespace svc
#endif
