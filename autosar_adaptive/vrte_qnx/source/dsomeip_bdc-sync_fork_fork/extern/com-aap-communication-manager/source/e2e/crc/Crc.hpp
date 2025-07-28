#ifndef CRC_HPP
#define CRC_HPP

#include <cstddef>
#include <cstdint>

namespace com
{
namespace crc
{
/**
 * @brief Function to calculate CRC-32
 * @param dataPtr Input data used to calculate the CRC
 * @param length Size of the input data
 * @param startValue Start value of the CRC calculation
 * @param isFirstCall. If true then StartValue will have the value @ref CRC32_INIT_VALUE
 * @return CRC calculation result
 */
uint32_t crc32(const uint8_t* dataPtr, uint32_t length, uint32_t startValue, bool isFirstCall);

/**
 * @brief Function to calculate CRC-64. Polynomial for table generation is 0x42F0E1EBA9EA3693
 * @param dataPtr Input data used to calculate the CRC
 * @param length Size of the input data
 * @param startValue Start value of the CRC calculation
 * @param isFirstCall. If true then StartValue will have the value @ref CRC64_INIT_VALUE
 * @return CRC calculation result
 */
uint64_t crc64(const uint8_t* dataPtr, uint32_t length, uint64_t startValue, bool isFirstCall);

/**
 * @brief Function to calculate CRC-16
 * @param dataPtr Input data used to calculate the CRC
 * @param length Size of the input data
 * @param startValue Start value of the CRC calculation
 * @param isFirstCall. If true then startValue will have the value 0xFFFF
 * @return CRC calculation result
 */
uint16_t crc16(const uint8_t* dataPtr, std::size_t length, uint16_t startValue, bool isFirstCall);

/**
 * @brief Function that makes a CRC8 calculation on length
 *        data bytes, with SAE J1850 parameters.
 * @param dataPtr Input data used to calculate the CRC
 * @param length Size of the input data
 * @param startValue Start value of the CRC calculation
 * @param isFirstCall If true then startValue will have the value @ref CRC8_INIT_VALUE
 * @return CRC calculation result
 */
uint8_t crc8(const uint8_t* dataPtr, uint32_t length, uint8_t startValue, bool isFirstCall);

} // namespace crc
} // namespace com

#endif
