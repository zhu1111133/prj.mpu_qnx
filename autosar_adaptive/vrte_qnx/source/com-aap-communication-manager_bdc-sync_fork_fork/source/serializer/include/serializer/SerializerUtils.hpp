// =======================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant of a patent, utility model or design.
// =======================================================================================================

#ifndef COM_SERIALIZER_SERIALIZERUTILS_HPP
#define COM_SERIALIZER_SERIALIZERUTILS_HPP

#include "ara/core/array.h"
#include "ara/core/map.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"

#include <cstring>

namespace ara
{
namespace core
{
// Define a trait to check if a type is ara::core::Array
template<typename T>
struct is_ara_core_array : std::false_type
{
};

// Specialization for ara::core::Array
template<typename T, std::size_t N>
struct is_ara_core_array<ara::core::Array<T, N>> : std::true_type
{
};
} // namespace core
} // namespace ara

namespace com
{
namespace serializer
{
/**
 * @brief Enum that defines byte orders.
 */
enum class ByteOrder : int8_t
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
struct SerializerSettings
{
    ByteOrder byteOrder{};
    uint32_t sizeStringLengthField{};
    uint32_t sizeArrayLengthField{};
    uint32_t sizeVectorLengthField{};
    uint32_t sizeMapLengthField{};
    uint32_t sizeStructLengthField{};
    uint32_t sizeUnionLengthField{};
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
 * @brief Represents an invalid length field size.
 *
 * This constant is used to indicate that a length field has an invalid or unspecified size.
 * When a length field is set to this value, it typically means that an error has occurred
 * or the length is not applicable.
 *
 */
constexpr uint8_t invalidLengthfielSize{0xFFU};

/**
 * @brief Expression that check if a type is either primitive or enum.
 */
template<typename T>
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused.
static constexpr bool isBasicType()
{
    return std::is_arithmetic<T>::value || std::is_enum<T>::value;
}

/**
 * @brief Expression that will enable a function if the type is basic.
 */
template<typename T>
using EnableIfBasic = std::enable_if_t<isBasicType<T>(), bool>;

/**
 * @brief Function that checks if a primitive type must be swapped because of different byteOrder.
 */
static bool checkIfValueMustSwap(ByteOrder configByteOrder)
{
    uint8_t isConfigLittle;

    if (configByteOrder == ByteOrder::kOpaque)
    {
        return false;
    }
    else if (configByteOrder == ByteOrder::kLittleEndian)
    {
        isConfigLittle = 1U;
    }
    else
    {
        isConfigLittle = 0U;
    }
    static const uint32_t x{1U};
    /* RULECHECKER_comment(1, 1, check_reinterpret_cast, "This just checks the byteorder", true) */
    return (*reinterpret_cast<const uint8_t*>(&x) != isConfigLittle);
}

/**
 * @brief Set the data of src to the data of dst, in reverse order.
 */
static inline void setDataReverseOrder(uint8_t src[], uint8_t dst[], size_t length)
{
    for (size_t i = 0U; i < length; i++)
    {
        dst[i] = src[length - 1U - i];
    }
}

/**
 * @brief Swaps the bytes in a basic types. Basic types are: signed/unsigned ints, float, double and enums.
 */
template<typename T, EnableIfBasic<T> = true>
inline T swap(T val)
{
    constexpr size_t typeSize{sizeof(T)};
    uint8_t tmp[typeSize]{0U};
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The 'T' pointer is converted into an array of bytes so that byte swap can be performed.", true) */
    // clang-format on
    setDataReverseOrder(reinterpret_cast<uint8_t*>(&val), tmp, typeSize);

    // clang-format off
    /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Reinterpret back the array of bytes to its original type.", true) */
    // clang-format on
    return *reinterpret_cast<T*>(tmp);
}

/**
 * @brief Function that will write the length value into the buffer.
 *
 * The buffer will be auto-incremented past the sizeLengthField if the function returns True. This function will return
 * False if the length field value does not fit in the sizeLengthField.
 */
// clang-format off
// RULECHECKER_comment(1, 4, check_max_parameters,"Function writeLengthField() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
static inline bool writeLengthField(uint32_t sizeLengthField,
                                    uint32_t length,
                                    uint8_t* buffer[],
                                    ByteOrder configByteOrder)
// clang-format on
{
    if ((4U < sizeLengthField) || (length > (0xFFFFFFFFUL >> (32U - (sizeLengthField * 8U)))) || (buffer == nullptr))
    {
        return false;
    }

    if (sizeLengthField == 1U)
    {
        **buffer = static_cast<uint8_t>(length & 0xFFU);
    }
    else if (sizeLengthField == 2U)
    {
        uint16_t lengthAsUInt16{static_cast<uint16_t>(length & 0xFFFFU)};
        if (checkIfValueMustSwap(configByteOrder))
        {
            lengthAsUInt16 = swap(lengthAsUInt16);
        }
        static_cast<void>(memcpy(*buffer, &lengthAsUInt16, sizeof(uint16_t)));
    }
    else
    {
        if (checkIfValueMustSwap(configByteOrder))
        {
            length = swap(length);
        }
        static_cast<void>(memcpy(*buffer, &length, sizeof(uint32_t)));
    }

    *buffer = &(*buffer)[sizeLengthField];
    return true;
}

/**
 * @brief Function that will read the length value from the buffer.
 *
 * The buffer will be auto-incremented past the sizeLengthField.
 */
// clang-format off
// RULECHECKER_comment(1, 4, check_max_parameters,"Function readLengthField() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
static inline void readLengthField(uint32_t sizeLengthField,
                                   uint32_t& length,
                                   const uint8_t* buffer[],
                                   ByteOrder configByteOrder)
// clang-format on
{
    if (buffer == nullptr)
    {
        return;
    }

    if (sizeLengthField == 1U)
    {
        length = **buffer;
    }
    else if (sizeLengthField == 2U)
    {
        uint16_t lengthAsUInt16{0U};
        static_cast<void>(memcpy(&lengthAsUInt16, *buffer, sizeof(uint16_t)));
        if (checkIfValueMustSwap(configByteOrder))
        {
            lengthAsUInt16 = swap(lengthAsUInt16);
        }
        length = lengthAsUInt16;
    }
    else
    {
        static_cast<void>(memcpy(&length, *buffer, sizeof(uint32_t)));
        if (checkIfValueMustSwap(configByteOrder))
        {
            length = swap(length);
        }
    }
    *buffer = &(*buffer)[sizeLengthField];
}

/**
 * @brief Function that writes the TLV tag.
 *
 * This function writes the TLV (Type-Length-Value) tag into the buffer.
 *
 * @param buffer Pointer to the buffer where the tag will be written.
 * @param wireType The wire type of the tag.
 * @param dataId The data ID of the tag.
 * @return Returns true if the tag was successfully written, false otherwise.
 */
static inline bool writeTag(uint8_t* buffer, const uint8_t wireType, const uint16_t dataId)
{
    if (buffer == nullptr)
    {
        return false;
    }

    // Rationale for the Coverity comments (m5-0-15) below:
    // The use of STL iterators and operations would eliminate the warning;
    // however, they result in suboptimal performance for the current use case.

    // Tag structure:
    // - Reserved: bit 7 of the first byte
    // - Wire type: bit 6-4 of the first byte
    // - Data ID: bit 3-0 of the first byte and bit 7-0 of the second byte
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation]  No data loss occurs as the tag structure complies with the specific AUTOSAR requirements for TLV.
    // coverity[autosar_cpp14_m5_0_15_violation] Pointer arithmetic is used for performance reasons. Refer to the rationale above.
    *(buffer++) = static_cast<uint8_t>((0x00U) | (wireType << 4) | (dataId >> 8));
    // clang-format on
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] No data loss occurs as the tag structure complies with the specific AUTOSAR requirements for TLV.
    // coverity[autosar_cpp14_m5_0_15_violation] Pointer arithmetic is used for performance reasons. Refer to the rationale above.
    *(buffer++) = static_cast<uint8_t>(dataId);
    // clang-format on
    return true;
}

/**
 * @brief Function that reads the tag value from the buffer.
 *
 * @param buffer Pointer to the buffer where the tag will be read.
 * @param wireType The wire type of the tag.
 * @param dataId The data ID of the tag.
 * @param bufferSize Number of bytes allowed to read.
 * @param readBytes Number of read bytes.
 * @return Read tag status.
 *         - false: Tag reading failed.
 *         - true: Tag reading was successful.
 */
/* RULECHECKER_comment(3, 4, check_max_parameters, "This function is defined following the AUTOSAR standard, which
   allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be
   suppressed for this specific function.", true) */
static inline bool readTag(const uint8_t* buffer,
                           uint8_t& wireType,
                           uint16_t& dataId,
                           const uint32_t bufferSize,
                           uint32_t& readBytes)
{
    if ((bufferSize < 2U) || (buffer == nullptr))
    {
        return false;
    }

    uint16_t tlvTag{0U};

    // Read the tag value from the buffer
    // clang-format off
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] Pointer arithmetic is used with the indexing operator in this case, which is compliant according to the coverity standard.
    tlvTag = static_cast<uint16_t>((static_cast<uint16_t>(buffer[0]) << 8) | (buffer[1] & 0x00FFU));
    // clang-format on

    wireType = static_cast<uint8_t>(tlvTag >> 12);
    dataId   = static_cast<uint16_t>(tlvTag & 0X0FFFU);

    readBytes = 2U;

    return true;
}

/**
 * @brief Function that computes the size of the length field.
 *
 * This function computes the size of the length field based on the length of the data.
 *
 * @param length The length of the data.
 * @return The size of the length field.
 */
// clang-format off
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static constexpr uint8_t computeSizeOfLengthField(const uint32_t length)
// clang-format on
{
    if (length == 0U)
    {
        return 0U;
    }
    else if (length <= std::numeric_limits<uint8_t>::max())
    {
        return 1U;
    }
    else if (length <= std::numeric_limits<uint16_t>::max())
    {
        return 2U;
    }
    else if (length <= std::numeric_limits<uint32_t>::max())
    {
        return 4U;
    }
}

/**
 * @brief Function that computes the wire type for integral and floating-point types.
 *
 * @tparam T The data type.
 * @param lengthFieldSize The size length field.
 * @return The wire type.
 */
template<typename T, typename = std::enable_if_t<!ara::core::is_ara_core_array<T>::value>>
// clang-format off
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline uint8_t computeBasicWireType()
// clang-format on
{
    // Ensure T is of a size that is explicitly handled by the switch statement.
    static_assert(sizeof(T) == 1U || sizeof(T) == 2U || sizeof(T) == 4U || sizeof(T) == 8U,
                  "computeBasicWireType<T> called with T of unsupported size. T must be 1, 2, 4, or 8 bytes.");

    if (sizeof(T) == 1U)
    {
        return 0U;
    }
    else if (sizeof(T) == 2U)
    {
        return 1U;
    }
    else if (sizeof(T) == 4U)
    {
        return 2U;
    }
    else // sizeof(T) == 8U
    {
        return 3U;
    }
}

/**
 * @brief Function that computes the wire type for complex data types and a size length field.
 *
 * @tparam T The data type.
 * @param lengthFieldSize The size length field.
 * @return The wire type.
 */
template<typename T>
// clang-format off
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule
static inline uint8_t computeComplexWireType(const SerializerSettings& settings, const uint32_t lengthFieldSize)
// clang-format on
{
    if (settings.isDynamicLengthFieldSize)
    {
        switch (lengthFieldSize)
        {
        case 1U:
            return 5U;
        case 2U:
            return 6U;
        default:
            return 7U;
        }
    }
    else
    {
        return 4U;
    }
}

/**
 * @brief Function that computes the wire type based on the data types and a size length field.
 *
 * This function determines the wire type based on the C++ type and the size length field.
 * The wire type is used in serialization to indicate the type of data being serialized.
 *
 * The logic for determining the wire type for basic and complex types is extracted into separate functions to
 * reduce the control nesting depth. This function uses SFINAE to enable or disable certain overloads based on
 * the type characteristics of T.
 *
 * Specialized handling is provided for different categories of types:
 * - ara::core::Array types are handled by calling computeComplexWireType.
 * - Arithmetic and enum types are handled by calling computeBasicWireType.
 * - Other complex types (arrays, classes, and ara::core::String) are handled by calling computeComplexWireType.
 * - For unsupported types, an invalid wire type is returned.
 *
 * @tparam T The data type.
 * @param settings The serializer settings.
 * @param lengthFieldSize The size length field.
 * @return The wire type.
 */
// Case for ara::core::Array
template<typename T>
typename std::enable_if<ara::core::is_ara_core_array<T>::value, uint8_t>::type computeWireType(
    const SerializerSettings& settings,
    const uint32_t lengthFieldSize)
{
    return computeComplexWireType<T>(settings, lengthFieldSize);
}

// Case for arithmetic types or enums
template<typename T>
typename std::enable_if<!ara::core::is_ara_core_array<T>::value
                            && (std::is_arithmetic<T>::value || std::is_enum<T>::value),
                        uint8_t>::type
    computeWireType(const SerializerSettings&, const uint32_t)
{
    return computeBasicWireType<T>();
}

// Case for invalid types
template<typename T>
typename std::enable_if<
    !ara::core::is_ara_core_array<T>::value && !(std::is_arithmetic<T>::value || std::is_enum<T>::value)
        && !(std::is_array<T>::value || std::is_class<T>::value || std::is_same<T, ara::core::String>::value),
    uint8_t>::type
    computeWireType(const SerializerSettings&, const uint32_t)
{
    // Invalid wire type
    return 8U;
}

// Case for other complex types (arrays, classes, ara::core::String)
template<typename T>
typename std::enable_if<
    !ara::core::is_ara_core_array<T>::value && !(std::is_arithmetic<T>::value || std::is_enum<T>::value)
        && (std::is_array<T>::value || std::is_class<T>::value || std::is_same<T, ara::core::String>::value),
    uint8_t>::type
    computeWireType(const SerializerSettings& settings, const uint32_t lengthFieldSize)
{
    return computeComplexWireType<T>(settings, lengthFieldSize);
}

/**
 * @brief Function that compute the length field size based of the wire type.
 *
 * @param wireType The wire Type.
 * @return The length field size.
 *         - 1U: length field size 1 byte.
 *         - 2U: length field size 2 byte.
 *         - 4U: length field size 4 byte.
 *         - 0U: length field size 0 byte. For complexe data type, uses the statically
 *               configured length field size. Ignores this value for primitive type.
 *         - 0xFFFFU: invalid value. Wire type 8 (invalide wire type) received.
 *
 */
static inline uint8_t computeSizeOfLengthFieldBasedOnWireType(const uint8_t wireType)
{
    switch (static_cast<EWireType>(wireType))
    {
    case EWireType::E_WIRETYPE_0:
    case EWireType::E_WIRETYPE_1:
    case EWireType::E_WIRETYPE_2:
    case EWireType::E_WIRETYPE_3:
    case EWireType::E_WIRETYPE_4:
        return 0U;
    case EWireType::E_WIRETYPE_5:
        return 1U;
    case EWireType::E_WIRETYPE_6:
        return 2U;
    case EWireType::E_WIRETYPE_7:
        return 4U;
    case EWireType::E_WIRETYPE_NONE:
    default:
        return invalidLengthfielSize;
    }
}

/**
 * @brief Skips the bytes of an unknown member in a TLV deserialization context
 *
 * @param buffer Pointer to the buffer from which data is to be skipped.
 * @param bufferSize Number of bytes allowed to skip.
 * @param wireType The wire type that determines the skip logic.
 * @param lengthFieldSize The size of the length field in the TLV structure.
 *                        For static complexe data type, uses the statically
 *                        configured length field size. For primitive type is lengthFieldSize not needed.
 * @param settings The deserializer settings, including byte order and array length field size.
 * @param skipBytes Output parameter that will be set to the total number of bytes skipped.
 * @return True if bytes were successfully skipped, false otherwise.
 *
 */
/* RULECHECKER_comment(4, 6, check_max_parameters, "This function is defined following the AUTOSAR standard, which
   allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be
   suppressed for this specific function.", true) */
// RULECHECKER_comment(1, 1, check_max_control_nesting_depth, "Nested conditionals required by architecture.", true)
static inline bool skipUnknownMember(const uint8_t* buffer,
                                     const uint32_t bufferSize,
                                     const uint8_t wireType,
                                     const uint32_t lengthFieldSize,
                                     const SerializerSettings& settings,
                                     uint32_t& skipBytes)
{
    if ((bufferSize < lengthFieldSize) || (buffer == nullptr))
    {
        return false;
    }

    uint32_t lengthFieldOfUnknowDataId{0U};
    skipBytes = 0U;

    if (static_cast<EWireType>(wireType) == EWireType::E_WIRETYPE_0)
    {
        skipBytes = 1U;
    }
    else if (static_cast<EWireType>(wireType) == EWireType::E_WIRETYPE_1)
    {
        skipBytes = 2U;
    }
    else if (static_cast<EWireType>(wireType) == EWireType::E_WIRETYPE_2)
    {
        skipBytes = 4U;
    }
    else if (static_cast<EWireType>(wireType) == EWireType::E_WIRETYPE_3)
    {
        skipBytes = 8U;
    }
    else if (static_cast<EWireType>(wireType) == EWireType::E_WIRETYPE_4)
    {
        // In the TLV context, Array, Structure, Variant, Map, and String must have the same Length field size
        // configured. The buffer will be auto-incremented past the settings.sizeArrayLengthField.
        readLengthField(settings.sizeArrayLengthField, lengthFieldOfUnknowDataId, &buffer, settings.byteOrder);
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
        skipBytes = settings.sizeArrayLengthField + lengthFieldOfUnknowDataId;
        // clang-format on
    }
    else if (static_cast<EWireType>(wireType) == EWireType::E_WIRETYPE_5)
    {
        if (1U != lengthFieldSize)
        {
            return false;
        }
        // The buffer will be auto-incremented past the lengthFieldSize.
        readLengthField(lengthFieldSize, lengthFieldOfUnknowDataId, &buffer, settings.byteOrder);
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
        skipBytes = lengthFieldSize + lengthFieldOfUnknowDataId;
        // clang-format on
    }
    else if (static_cast<EWireType>(wireType) == EWireType::E_WIRETYPE_6)
    {
        if (2U != lengthFieldSize)
        {
            return false;
        }
        // The buffer will be auto-incremented past the lengthFieldSize.
        readLengthField(lengthFieldSize, lengthFieldOfUnknowDataId, &buffer, settings.byteOrder);
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
        skipBytes = lengthFieldSize + lengthFieldOfUnknowDataId;
        // clang-format on
    }
    else if (static_cast<EWireType>(wireType) == EWireType::E_WIRETYPE_7)
    {
        if (4U != lengthFieldSize)
        {
            return false;
        }
        // The buffer will be auto-incremented past the lengthFieldSize.
        readLengthField(lengthFieldSize, lengthFieldOfUnknowDataId, &buffer, settings.byteOrder);
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
        skipBytes = lengthFieldSize + lengthFieldOfUnknowDataId;
        // clang-format on
    }
    else // E_WIRETYPE_NONE
    {
        return false;
    }

    return true;
}

} // namespace serializer
} // namespace com
#endif // COM_SERIALIZER_SERIALIZERUTILS_HPP
