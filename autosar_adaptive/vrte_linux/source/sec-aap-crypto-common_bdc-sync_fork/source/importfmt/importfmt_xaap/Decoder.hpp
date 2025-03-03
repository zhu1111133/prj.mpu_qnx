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
    Decoder(const std::uint8_t* in, std::size_t inSize);

    bool Decode(Format& fmt);

private:
    bool parseUnsignedIntegerWithApplicationTag(std::uint64_t& value);
    bool parseBooleanWithApplicationTag(bool& value);
    bool parseOctetStringWithApplicationTag(const std::uint8_t*& payloadPointer,
                                            std::size_t& payloadSize);
    bool parseRootSequenceTag();

    der::Decoder m_derDecoder;
    der::Tag m_tagCounter = der::kContextSpecificTag + 1U;
};

} // namespace importfmt
} // namespace crypto
} // namespace svc
#endif
