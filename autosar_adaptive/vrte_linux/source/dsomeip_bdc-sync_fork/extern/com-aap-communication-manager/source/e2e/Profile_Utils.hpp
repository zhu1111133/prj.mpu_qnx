#ifndef PROFILE_UTILS_HPP
#define PROFILE_UTILS_HPP

#include <cstdint>

namespace com
{
namespace e2e
{
enum class ByteOrder : uint8_t
{
    E2E_BIG_ENDIAN,
    E2E_LITTLE_ENDIAN,
};

/**
 * @brief Returns a specific byte from the value.
 * Example :
 *   - getByteValue(0x1A1B1C1D, 0, ByteOrder::E2E_BIG_ENDIAN) --> will return 0x1A
 *   - getByteValue(0x1A1B1C1D, 1, ByteOrder::E2E_BIG_ENDIAN) --> will return 0x1B
 *   - getByteValue(0x1A1B1C1D, 0, ByteOrder::E2E_LITTLE_ENDIAN) --> will return 0x1D
 * @param value Input value
 * @param byteIndex Index of the desired byte from @ref value
 * @param order Used to interpret the @ref value
 * @return Byte value from @ref byteIndex
 */
template<typename T>
uint8_t getByteValue(const T& value, const uint8_t byteIndex, const ByteOrder order)
{
    uint8_t retValue = 0U;
    if (order == ByteOrder::E2E_BIG_ENDIAN)
    {
        uint8_t TypeSize = static_cast<uint8_t>(sizeof(T));
        retValue         = (value >> ((TypeSize - 1U - byteIndex) * 8U)) & 0xFFU;
    }
    else
    {
        retValue = (value >> (byteIndex * 8U)) & 0xFFU;
    }
    return retValue;
}

/**
 * @brief Returns a type value from the input buffer. The Caller must ensure that the buffer
 * is large enough to extract the type value
 * Example:
 * uint8_t buffer[8] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 };
 *   - getTypeValue<uint32_t>(&buffer[0], ByteOrder::E2E_BIG_ENDIAN) --> will return 0x01020304
 *   - getTypeValue<uint64_t>(&buffer[0], ByteOrder::E2E_BIG_ENDIAN) --> will return 0x0102030405060708
 *   - getTypeValue<uint32_t>(&buffer[0], ByteOrder::E2E_LITTLE_ENDIAN) --> will return 0x04030201
 * @param buffer Source from where the type value should be extracted
 * @param order Used to interpret the @ref buffer
 * @return Type value
 */
template<typename T>
T getTypeValue(const uint8_t* buffer, const ByteOrder order)
{
    T retValue       = 0U;
    uint8_t TypeSize = static_cast<uint8_t>(sizeof(T));

    if (order == ByteOrder::E2E_BIG_ENDIAN)
    {
        for (uint8_t i = 0U; i < TypeSize; i++)
        {
            retValue = static_cast<T>((retValue << 8U) | buffer[i]);
        }
    }
    else
    {
        for (uint8_t i = 0U; i < TypeSize; i++)
        {
            retValue = static_cast<T>((retValue << 8U) | buffer[TypeSize - 1U - i]);
        }
    }

    return retValue;
}

/**
 * @brief Function to copy a type value in the input buffer. The Caller must ensure that the buffer
 * is large enough to copy the type value
 * Example:
 * uint8_t buffer[8] = {0};
 *   - putTypeValue<uint32_t>(&buffer[0], 0x01020304, ByteOrder::E2E_BIG_ENDIAN)
 *                 --> buffer from index 0 will contain = { 0x01, 0x02, 0x03, 0x04 }
 *   - putTypeValue<uint64_t>(&buffer[0], 0x0102030405060708, ByteOrder::E2E_BIG_ENDIAN)
 *                 --> buffer from index 0 will contain = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 }
 *   - putTypeValue<uint32_t>(&buffer[0], 0x01020304, ByteOrder::E2E_LITTLE_ENDIAN)
 *                 --> buffer from index 0 will contain = { 0x04, 0x03, 0x02, 0x01 }
 * @param buffer Destination of the type value
 * @param value Value to be copied inside @ref buffer
 * @param order Used to interpret the @ref value
 */
template<typename T>
void putTypeValue(uint8_t* buffer, const T& value, const ByteOrder order)
{
    uint8_t TypeSize = static_cast<uint8_t>(sizeof(T));
    if (order == ByteOrder::E2E_BIG_ENDIAN)
    {
        for (uint8_t i = 0U; i < TypeSize; i++)
        {
            buffer[i] = static_cast<uint8_t>(value >> ((TypeSize - 1U - i) * 8U)) & 0xFFu;
        }
    }
    else
    {
        for (uint8_t i = 0U; i < TypeSize; i++)
        {
            buffer[i] = static_cast<uint8_t>(value >> (i * 8U)) & 0xFFu;
        }
    }
}

} // namespace e2e
} // namespace com

#endif
