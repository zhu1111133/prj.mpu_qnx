#include "s2s/s2s_utils.hpp"

#include <sstream>

namespace com
{
namespace s2s
{
#ifndef ENDIAN_OVERRIDE
bool isBig()
{
    int x = 1; // 0x00000001
    if (*reinterpret_cast<char*>(&x))
    {
        return false;
        /* little endian. memory image 01 00 00 00 */
    }
    else
    {
        return true;
        /* big endian. memory image 00 00 00 01 */
    }
}
#endif

PduPosition getPosition(const uint32_t position)
{
    PduPosition pduPos;
    pduPos.PduByte = position / 8U;
    pduPos.PduBit  = static_cast<uint8_t>(position % 8U);
    return pduPos;
}

PduPosition getNewPosition(const uint32_t startPosition, const uint32_t length, const ByteOrderEnum order)
{
    PduPosition newPosition = getPosition(startPosition);
    PduPosition lengthPos   = getPosition(length - 1U);
    newPosition.PduByte += lengthPos.PduByte;

    if (order == ByteOrderEnum::mostSignificantByteFirst)
    {
        if (lengthPos.PduBit > newPosition.PduBit)
        {
            newPosition.PduByte++;
            newPosition.PduBit = static_cast<uint8_t>(8U - (lengthPos.PduBit - newPosition.PduBit));
        }
        else
        {
            newPosition.PduBit = static_cast<uint8_t>(newPosition.PduBit - lengthPos.PduBit);
        }
    }
    else
    {
        // ByteOrderEnum::mostSignificantByteLast or ByteOrderEnum::opaque
        newPosition.PduBit = static_cast<uint8_t>(newPosition.PduBit + lengthPos.PduBit);
        newPosition.PduByte += (newPosition.PduBit / 8U);
        newPosition.PduBit %= 8U;
    }

    return newPosition;
}

void printS2SBuffer(const uint8_t* buffer, size_t size, const std::string& desc)
{
    std::string bufferAsString = "{";
    std::stringstream stream;
    for (size_t i = 0U; i < size; i++)
    {
        stream << std::hex << static_cast<uint32_t>(buffer[i]) << " ";
    }
    bufferAsString += stream.str() + "}";
    Logger::GetInstance().LogDebug() << desc << bufferAsString;
}

ara::log::LogStream& operator<<(ara::log::LogStream& stream, const ISignalConfig& cfg)
{
    std::string byteOrder;
    switch (cfg.packingByteOrder)
    {
    case mostSignificantByteFirst:
        byteOrder = "MSB";
        break;
    case mostSignificantByteLast:
        byteOrder = "LSB";
        break;
    case opaque:
        byteOrder = "OPAQUE";
        break;
    default:
        byteOrder = "N/A";
    }

    stream << " Signal Name: " << cfg.iSignalName << " Start Pos: " << cfg.startPosition << " Length: " << cfg.length
           << " Byte Order: " << byteOrder;
    return stream;
}

ara::log::LogStream& operator<<(ara::log::LogStream& stream, const PduPosition& pos)
{
    stream << " PDU Byte: " << pos.PduByte << " PDU Bit: " << static_cast<uint32_t>(pos.PduBit);
    return stream;
}

} // namespace s2s
} // namespace com
