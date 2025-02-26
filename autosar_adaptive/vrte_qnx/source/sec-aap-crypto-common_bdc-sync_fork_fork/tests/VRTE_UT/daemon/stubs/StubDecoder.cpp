#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "importfmt_xaap/Decoder.hpp"

#include "MockDecoder.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace test
{
MockDecoder* p_mockDecoder;
} // namespace test

der::Decoder::Decoder(const std::uint8_t* in, std::size_t inSize):
    m_inData(in),
    m_inDataSize(inSize)
{
}

Decoder::Decoder(const std::uint8_t* in, std::size_t inSize): m_derDecoder(in, inSize)
{
    if (test::p_mockDecoder)
    {
        test::p_mockDecoder->Decoder(in, inSize);
    }
}

bool Decoder::Decode(Format& fmt)
{
    if (test::p_mockDecoder)
    {
        return test::p_mockDecoder->Decode(fmt);
    }

    return false;
}

bool Decoder::parseUnsignedIntegerWithApplicationTag(std::uint64_t& value)
{
    return false;
}
bool Decoder::parseBooleanWithApplicationTag(bool& value)
{
    return false;
}
bool Decoder::parseOctetStringWithApplicationTag(const std::uint8_t*& payloadPointer,
                                                 std::size_t& payloadSize)
{
    return false;
}
bool Decoder::parseRootSequenceTag()
{
    return false;
}

} // namespace importfmt
} // namespace crypto
} // namespace svc
