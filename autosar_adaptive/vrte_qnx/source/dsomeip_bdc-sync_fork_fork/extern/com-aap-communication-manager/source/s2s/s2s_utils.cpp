//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "s2s/s2s_utils.hpp"

namespace com
{
namespace s2s
{
#ifndef ENDIAN_OVERRIDE
bool isBig()
{
    int x{1}; // 0x00000001
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_reinterpret_cast_extended, "The following reinterpret-cast is well defined.", true) */
    // clang-format on
    if (reinterpret_cast<char*>(&x)[0] != 0)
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

PduPosition getNewPosition(const uint32_t startPosition,
                           const uint32_t length,
                           const COMCLIENTFlatBuffer::ByteOrderEnum order)
{
    PduPosition newPosition{getPosition(startPosition)};
    uint32_t threshold{0U};
    if (length == threshold)
    {
        utils::Logger::GetInstance().LogError() << "Variable will be overflow. [length:" << length << "]";
        return newPosition;
    }
    PduPosition lengthPos{getPosition(length - 1U)};
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This increment does not overflow because both values are divided in getPosition().
    newPosition.PduByte += lengthPos.PduByte;
    // clang-format on

    if (order == COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteFirst)
    {
        if (lengthPos.PduBit > newPosition.PduBit)
        {
            newPosition.PduByte++;
            newPosition.PduBit = static_cast<uint8_t>(8U - static_cast<uint8_t>(lengthPos.PduBit - newPosition.PduBit));
        }
        else
        {
            newPosition.PduBit = static_cast<uint8_t>(newPosition.PduBit - lengthPos.PduBit);
        }
    }
    else
    {
        // ByteOrderEnum::mostSignificantByteLast or ByteOrderEnum::opaque
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This increment does not overflow because both values are divided in getPosition().
        newPosition.PduBit = static_cast<uint8_t>(newPosition.PduBit + lengthPos.PduBit);
        // coverity[autosar_cpp14_a4_7_1_violation] This increment does not overflow because both values are divided in getPosition().
        newPosition.PduByte += (static_cast<uint32_t>(newPosition.PduBit) / 8U);
        // clang-format on
        newPosition.PduBit %= 8U;
    }

    return newPosition;
}

void printS2SBuffer(const uint8_t buffer[], size_t size, const char* desc)
{
    auto stream{utils::Logger::GetInstance().LogDebug()};
    stream << desc << "{";
    for (size_t i = 0U; i < size; i++)
    {
        stream << ara::log::HexFormat(buffer[i]) << " ";
    }
    stream << "}";
}

ara::log::LogStream& operator<<(ara::log::LogStream& stream, const ISignalConfig& cfg)
{
    stream << " Signal Name: " << cfg.iSignalName << " Start Pos: " << cfg.startPosition << " Length: " << cfg.length
           << " Byte Order: ";

    switch (cfg.packingByteOrder)
    {
    case COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteFirst:
        stream << "MSB";
        break;
    case COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast:
        stream << "LSB";
        break;
    case COMCLIENTFlatBuffer::ByteOrderEnum::Opaque:
        stream << "OPAQUE";
        break;
    default:
        stream << "N/A";
        break;
    }

    return stream;
}

ara::log::LogStream& operator<<(ara::log::LogStream& stream, PduPosition pos)
{
    stream << " PDU Byte: " << pos.PduByte << " PDU Bit: " << static_cast<uint32_t>(pos.PduBit);
    return stream;
}

} // namespace s2s
} // namespace com
