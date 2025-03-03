#include "Decoder.hpp"

#include "CryptoLog.hpp"

#include <limits>

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace der
{
Decoder::Decoder(const std::uint8_t* in, std::size_t inSize): m_inData(in), m_inDataSize(inSize)
{
}

bool Decoder::checkValidReadOffset() const
{
    if (m_readOffset >= m_inDataSize)
    {
        LOG_ERROR << "readOffset =" << m_readOffset << ">= inDataSize =" << m_inDataSize;
        return false;
    }
    return true;
}

asn1::Tag Decoder::getTag()
{
    if (!checkValidReadOffset())
    {
        return 0U;
    }

    return m_inData[m_readOffset++];
}

bool Decoder::getLength(std::size_t& outLength)
{
    if (!checkValidReadOffset())
    {
        return false;
    }

    // only support for definite forms
    if (m_inData[m_readOffset] == 0x80U)
    {
        LOG_ERROR << "indefinite length encoding method not supported";
        return false;
    }

    // Short form
    if ((m_inData[m_readOffset] & 0x80U) == 0U)
    {
        outLength = m_inData[m_readOffset];
        m_readOffset += 1U;
        return true;
    }

    // Long form
    std::size_t numberOfBytes{static_cast<std::size_t>(m_inData[m_readOffset] & 0x7FU)};
    m_readOffset += 1U;

    if (numberOfBytes > sizeof(std::size_t))
    {
        LOG_ERROR << "encoded length doesn't fit in a size_t";
        return false;
    }

    if (!checkValidReadOffset())
    {
        return false;
    }

    std::size_t length{m_inData[m_readOffset]};
    m_readOffset += 1U;

    for (size_t i{1U}; i < numberOfBytes; ++i)
    {
        length = length << 8U;
        if (!checkValidReadOffset())
        {
            return false;
        }

        // coverity[autosar_cpp14_a4_7_1_violation] cannot wrap
        length += m_inData[m_readOffset];
        m_readOffset += 1U;
    }

    outLength = length;
    return true;
}

bool Decoder::getUnsignedInteger(std::uint64_t& value)
{
    size_t encodedLength{};
    if (!getLength(encodedLength))
    {
        return false;
    }

    if (!checkValidReadOffset())
    {
        return false;
    }

    if ((m_inData[m_readOffset] & 0x80U) != 0U)
    {
        LOG_ERROR << "negative numbers not allowed";
        return false;
    }
    if ((encodedLength > (sizeof(std::uint64_t) + 1U)) && (m_inData[m_readOffset] == 0U))
    {
        LOG_ERROR << "exceeds range of std::uint64_t";
        return false;
    }

    std::uint64_t integer = m_inData[m_readOffset];
    encodedLength -= 1U;

    while (encodedLength > 0U)
    {
        integer = integer << 8U;
        m_readOffset += 1U;
        if (!checkValidReadOffset())
        {
            return false;
        }
        // coverity[autosar_cpp14_a4_7_1_violation] cannot wrap
        integer += m_inData[m_readOffset];
        encodedLength -= 1U;
    }

    m_readOffset += 1U;

    value = integer;
    return true;
}

bool Decoder::getBoolean(bool& value)
{
    size_t encodedLength{};
    if (!getLength(encodedLength))
    {
        return false;
    }

    if (!checkValidReadOffset())
    {
        return false;
    }

    value = (m_inData[m_readOffset++] != 0U);

    return true;
}

bool Decoder::getOctetString(const std::uint8_t*& addr, size_t& size)
{
    size_t encodedLength{};
    if (!getLength(encodedLength))
    {
        return false;
    }

    size = encodedLength;
    if (!checkValidReadOffset())
    {
        return false;
    }

    addr = &m_inData[m_readOffset];

    return skip(size);
}

bool Decoder::skip(std::size_t bytesToSkip)
{
    // coverity[autosar_cpp14_a4_7_1_violation] cannot wrap
    m_readOffset += bytesToSkip;
    if (m_readOffset > m_inDataSize)
    {
        LOG_ERROR << "readOffset =" << m_readOffset << ">= inDataSize=" << m_inDataSize;
        return false;
    }
    return true;
}

bool Decoder::expectTag(asn1::Tag expectedTag)
{
    const auto currentTag = getTag();
    if (currentTag == expectedTag)
    {
        return true;
    }

    LOG_ERROR << "currentTag =" << currentTag << "!= expectedTag =" << expectedTag;

    if (m_readOffset > 0U)
    {
        m_readOffset -= 1U;
    }

    return false;
}

} // namespace der
} // namespace importfmt
} // namespace crypto
} // namespace svc
