#include "CryptoLog.hpp"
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
MockDerDecoder* MockDerDecoder::p_mockDerDecoder = nullptr;
} // namespace test

Decoder::Decoder(const std::uint8_t* in, std::size_t inSize): m_inData(in), m_inDataSize(inSize)
{
    if (test::MockDerDecoder::p_mockDerDecoder)
    {
        test::MockDerDecoder::p_mockDerDecoder->ctor(in, inSize);
    }
}

bool Decoder::getUnsignedInteger(std::uint64_t& value)
{
    if (test::MockDerDecoder::p_mockDerDecoder)
    {
        bool tmp = test::MockDerDecoder::p_mockDerDecoder->getUnsignedInteger(value);
        LOG_INFO << "test::MockDerDecoder::p_mockDerDecoder->getUnsignedInteger(value) " << tmp;

        return tmp;
    }

    return false;
}

bool Decoder::getBoolean(bool& value)
{
    if (test::MockDerDecoder::p_mockDerDecoder)
    {
        return test::MockDerDecoder::p_mockDerDecoder->getBoolean(value);
    }

    return false;
}

bool Decoder::getOctetString(const std::uint8_t*& addr, size_t& size)
{
    if (test::MockDerDecoder::p_mockDerDecoder)
    {
        return test::MockDerDecoder::p_mockDerDecoder->getOctetString(addr, size);
    }

    return false;
}

bool Decoder::skip(std::size_t bytesToSkip)
{
    if (test::MockDerDecoder::p_mockDerDecoder)
    {
        return test::MockDerDecoder::p_mockDerDecoder->skip(bytesToSkip);
    }

    return false;
}

bool Decoder::expectTag(asn1::Tag expectedTag)
{
    if (test::MockDerDecoder::p_mockDerDecoder)
    {
        bool tmp = test::MockDerDecoder::p_mockDerDecoder->expectTag(expectedTag);
        LOG_INFO << "test::MockDerDecoder::p_mockDerDecoder->expectTag(expectedTag) " << tmp;
        return tmp;
    }

    return false;
}

bool Decoder::getLength(std::size_t& outLength)
{
    if (test::MockDerDecoder::p_mockDerDecoder)
    {
        bool tmp = test::MockDerDecoder::p_mockDerDecoder->getLength(outLength);

        return tmp;
    }

    LOG_ERROR << "getLength!!! false";
    return false;
}

} // namespace der
} // namespace importfmt
} // namespace crypto
} // namespace svc
