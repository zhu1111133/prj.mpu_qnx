//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SERIALIZER_SERIALIZERTYPES_HPP
#define COM_SERIALIZER_SERIALIZERTYPES_HPP

#include <cstdint>

namespace com
{
namespace serializer
{

/**
 * @brief Enum that defines byte orders.
 */
enum class ByteOrder : uint8_t
{
    kBigEndian,
    kLittleEndian,
    kOpaque
};

/**
 * @brief Structure that defines serialization settings.
 *
 * This structure will be created by the serializer ftls.
 */
struct alignas(8) SerializerSettings
{
    ByteOrder byteOrder{};
    uint8_t sizeStringLengthField{};
    uint8_t sizeArrayLengthField{};
    uint8_t sizeVectorLengthField{};
    uint8_t sizeMapLengthField{};
    uint8_t sizeStructLengthField{};
    uint8_t sizeUnionLengthField{};
    bool isDynamicLengthFieldSize{};
};

/**
 * @brief Enumeration to specify the wire type.
 *
 */
enum class EWireType : uint8_t
{
    E_WIRETYPE_0    = 0U, //!< wire type is equal to 0: 8 Bit Data Base data type
    E_WIRETYPE_1    = 1U, //!< wire type is equal to 1: 16 Bit Data Base data type
    E_WIRETYPE_2    = 2U, //!< wire type is equal to 2: 32 Bit Data Base data type
    E_WIRETYPE_3    = 3U, //!< wire type is equal to 3: 64 Bit Data Base data type
    E_WIRETYPE_4    = 4U, //!< wire type is equal to 4: Complex static Data Type
    E_WIRETYPE_5    = 5U, //!< wire type is equal to 5: Complex dynamic Data Type with length field size 1 byte
    E_WIRETYPE_6    = 6U, //!< wire type is equal to 6: Complex dynamic Data Type with length field size 2 byte
    E_WIRETYPE_7    = 7U, //!< wire type is equal to 7: Complex dynamic Data Type with length field size 4 byte
    E_WIRETYPE_NONE = 8U  //!< No valid wire type (reserved bit activated)
};

/**
 * @brief Represents an invalid TLV data ID.
 *
 * This constant is used to indicate that a TLV data ID is invalid or unspecified.
 * When a TLV data ID is set to this value, it typically means that an error has occurred
 * or the ID is not applicable.
 *
 */
constexpr static uint16_t DEFAULT_TLV_DATA_ID{0xFFFFU};

/**
 * @brief Represents an invalid length field size.
 *
 * This constant is used to indicate that a length field has an invalid or unspecified size.
 * When a length field is set to this value, it typically means that an error has occurred
 * or the length is not applicable.
 *
 */
constexpr static uint8_t INVALID_LENGTH_FIELD_SIZE{0xFFU};

} // namespace serializer
} // namespace com
#endif // COM_SERIALIZER_SERIALIZERUTILS_HPP
