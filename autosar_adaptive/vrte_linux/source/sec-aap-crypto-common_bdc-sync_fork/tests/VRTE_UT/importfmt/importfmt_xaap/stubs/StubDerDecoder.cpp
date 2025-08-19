#include "MockDerDecoder.hpp"
#include "importfmt_xaap/der/Decoder.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace der
{
namespace test
{
MockDerDecoder* p_mockDerDecoder;
} // namespace test

Decoder::Decoder(const std::uint8_t* in, std::size_t inSize): m_inData(in), m_inDataSize(inSize)
{
    if (test::p_mockDerDecoder)
    {
        test::p_mockDerDecoder->ctor(in, inSize);
    }
}

bool Decoder::getUnsignedInteger(std::uint64_t& value)
{
    if (test::p_mockDerDecoder)
    {
        return test::p_mockDerDecoder->getUnsignedInteger(value);
    }

    return false;
}

bool Decoder::getBoolean(bool& value)
{
    if (test::p_mockDerDecoder)
    {
        return test::p_mockDerDecoder->getBoolean(value);
    }

    return false;
}

bool Decoder::getOctetString(const std::uint8_t*& addr, size_t& size)
{
    if (test::p_mockDerDecoder)
    {
        return test::p_mockDerDecoder->getOctetString(addr, size);
    }

    return false;
}

bool Decoder::skip(std::size_t bytesToSkip)
{
    if (test::p_mockDerDecoder)
    {
        return test::p_mockDerDecoder->skip(bytesToSkip);
    }

    return false;
}

bool Decoder::expectTag(Tag expectedTag)
{
    if (test::p_mockDerDecoder)
    {
        return test::p_mockDerDecoder->expectTag(expectedTag);
    }

    return false;
}

bool Decoder::getLength(std::size_t& outLength)
{
    if (test::p_mockDerDecoder)
    {
        return test::p_mockDerDecoder->getLength(outLength);
    }

    return false;
}

} // namespace der
} // namespace importfmt
} // namespace crypto
} // namespace svc
