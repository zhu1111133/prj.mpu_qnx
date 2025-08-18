// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 by ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

#ifndef COM_SERIALIZER_SERIALIZEBASICTYPES_HPP
#define COM_SERIALIZER_SERIALIZEBASICTYPES_HPP

#include "SerializerComputeSize.hpp"
#include "SerializerUtils.hpp"

namespace com
{
namespace serializer
{
/**
 * @brief Function that serializes a primitive type.
 *
 * This function serializes a primitive type value and stores it in the provided buffer.
 *
 * @tparam T The type of the value to be serialized.
 * @param val The value to be serialized.
 * @param buffer Pointer to the buffer where the serialized data will be stored.
 * @param bufferSize The size of the buffer.
 * @param settings The serializer settings.
 * @return True if the serialization is successful, false otherwise.
 */
template<typename T, EnableIfBasic<T> = true>
// RULECHECKER_comment(2, 5, check_max_parameters, "This function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline bool serialize(T val,
                             uint8_t* buffer,
                             const uint32_t bufferSize,
                             SerializerSettings settings,
                             const bool = false)
{
    constexpr uint32_t typeSize{static_cast<uint32_t>(sizeof(T))};

    if ((typeSize > bufferSize) || (buffer == nullptr))
    {
        return false;
    }

    if (typeSize == 1U)
    {
        *buffer = static_cast<uint8_t>(val);
    }
    else if (checkIfValueMustSwap(settings.byteOrder))
    {
        T swapedValue{swap(val)};
        static_cast<void>(memcpy(buffer, &swapedValue, typeSize));
    }
    else
    {
        static_cast<void>(memcpy(buffer, &val, typeSize));
    }
    return true;
}

/**
 * @brief Function that serializes a string type.
 *
 * This function serializes a string value and stores it in the provided buffer.
 *
 * @param data The string value to be serialized.
 * @param buffer Pointer to the buffer where the serialized data will be stored.
 * @param bufferSize The size of the buffer.
 * @param settings The serializer settings.
 * @param hasTlvTag Flag indicating whether the serialized data should include a TLV tag.
 * @return True if the serialization is successful, false otherwise.
 */
// RULECHECKER_comment(3, 5, check_max_parameters, "This function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used by auto-generated code.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline bool serialize(const ara::core::String& data,
                             uint8_t buffer[],
                             const uint32_t bufferSize,
                             SerializerSettings settings,
                             const bool hasTlvTag = false)
{
    // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
    uint8_t lengthFieldSize{0U};
    // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
    uint32_t serializedSize{0U};
    // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
    uint32_t sizeWithoutLengthField{0U};

    if (buffer == nullptr)
    {
        return false;
    }

    if (settings.isDynamicLengthFieldSize && hasTlvTag)
    {
        serializedSize = computeSerializedSize(data, settings, lengthFieldSize, hasTlvTag);
    }
    else
    {
        serializedSize  = computeSerializedSize(data, settings);
        lengthFieldSize = settings.sizeStringLengthField;
    }

    if (bufferSize < serializedSize)
    {
        return false;
    }
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
    // coverity[overflow_const:FALSE] serializedSize is always greater than or equal to lengthFieldSize due to the logic in computeSerializedSize and the checks above, ensuring no underflow occurs.
    sizeWithoutLengthField = serializedSize - lengthFieldSize;

    if (!writeLengthField(lengthFieldSize, sizeWithoutLengthField, &buffer, settings.byteOrder))
    {
        return false;
    }

    // utf-8 BOM
    buffer[0U] = 239U;
    buffer[1U] = 187U;
    buffer[2U] = 191U;
    buffer     = &buffer[3U];

    static_cast<void>(memcpy(buffer, data.data(), data.size()));

    // Null terminator
    buffer[data.size()] = 0U;

    return true;
}

/**
 * @brief Function that serializes an array of primitive types.
 *
 * This function serializes an array of primitive types and stores it in the provided buffer.
 *
 * @tparam T The type of the elements in the array.
 * @tparam N The size of the array.
 * @param data The array to be serialized.
 * @param buffer Pointer to the buffer where the serialized data will be stored.
 * @param bufferSize The size of the buffer.
 * @param settings The serializer settings.
 * @param hasTlvTag Flag indicating whether the serialized data should include a TLV tag.
 * @return True if the serialization is successful, false otherwise.
 */
template<typename T, size_t N, EnableIfBasic<T> = true>
/* RULECHECKER_comment(2, 5, check_max_parameters, "This function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true) */
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline bool serialize(const ara::core::Array<T, N>& data,
                             uint8_t buffer[],
                             const uint32_t bufferSize,
                             SerializerSettings settings,
                             const bool hasTlvTag = false)
{
    uint8_t lengthFieldSize{0U};
    // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
    uint32_t serializedSize{0U};
    // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
    uint32_t sizeWithoutLengthField{0U};
    constexpr uint32_t typeSize = static_cast<uint32_t>(sizeof(T));

    if (buffer == nullptr)
    {
        return false;
    }

    if (settings.isDynamicLengthFieldSize && hasTlvTag)
    {
        serializedSize = computeSerializedSize(data, settings, lengthFieldSize, hasTlvTag);
    }
    else
    {
        serializedSize  = computeSerializedSize(data, settings);
        lengthFieldSize = settings.sizeArrayLengthField;
    }

    if (bufferSize < serializedSize)
    {
        return false;
    }

    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
    // coverity[overflow_const:FALSE] serializedSize is always greater than or equal to lengthFieldSize due to the logic in computeSerializedSize and the checks above, ensuring no underflow occurs.
    sizeWithoutLengthField = serializedSize - lengthFieldSize;
    if (lengthFieldSize != 0U)
    {
        if (!writeLengthField(lengthFieldSize, sizeWithoutLengthField, &buffer, settings.byteOrder))
        {
            return false;
        }
    }

    if (typeSize == 1U)
    {
        static_cast<void>(memcpy(buffer, data.data(), N));
    }
    else
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used inside the loop. Moving it inside the loop affects the desired behavior.
        uint32_t bufferPos{0U};
        for (const auto& value : data)
        {
            static_cast<void>(serialize(value, &buffer[bufferPos], typeSize, settings));
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
            bufferPos += typeSize;
        }
    }
    return true;
}

/**
 * @brief Function that serializes a vector of primitive types with the exception of bool.
 *
 * This function serializes a vector of primitive types and stores it in the provided buffer.
 *
 * @tparam T The type of the elements in the vector.
 * @param data The vector to be serialized.
 * @param buffer Pointer to the buffer where the serialized data will be stored.
 * @param bufferSize The size of the buffer.
 * @param settings The serializer settings.
 * @param hasTlvTag Flag indicating whether the serialized data should include a TLV tag.
 * @return The number of bytes written to the buffer if the serialization is successful, 0 otherwise.
 */
template<typename T, EnableIfBasicAndNotBool<T> = true>
/* RULECHECKER_comment(3, 5, check_max_parameters, "This function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true) */
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline bool serialize(const ara::core::Vector<T>& data,
                             uint8_t buffer[],
                             const uint32_t bufferSize,
                             SerializerSettings settings,
                             const bool hasTlvTag = false)
{
    uint8_t lengthFieldSize{0U};
    // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
    uint32_t serializedSize{0U};
    // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
    uint32_t sizeWithoutLengthField{0U};
    constexpr uint32_t typeSize = static_cast<uint32_t>(sizeof(T));

    if (buffer == nullptr)
    {
        return false;
    }

    if (settings.isDynamicLengthFieldSize && hasTlvTag)
    {
        serializedSize = computeSerializedSize(data, settings, lengthFieldSize, hasTlvTag);
    }
    else
    {
        serializedSize  = computeSerializedSize(data, settings);
        lengthFieldSize = settings.sizeVectorLengthField;
    }

    if (bufferSize < serializedSize)
    {
        return false;
    }

    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
    // coverity[overflow_const:FALSE] serializedSize is always greater than or equal to lengthFieldSize due to the logic in computeSerializedSize and the checks above, ensuring no underflow occurs.
    sizeWithoutLengthField = serializedSize - lengthFieldSize;
    if (lengthFieldSize != 0U)
    {
        if (!writeLengthField(lengthFieldSize, sizeWithoutLengthField, &buffer, settings.byteOrder))
        {
            return false;
        }
    }

    if (typeSize == 1U)
    {
        static_cast<void>(memcpy(buffer, data.data(), data.size()));
    }
    else
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used inside the loop. Moving it inside the loop affects the desired behavior.
        uint32_t bufferPos{0U};
        for (const auto& value : data)
        {
            static_cast<void>(serialize(value, &buffer[bufferPos], typeSize, settings));
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
            bufferPos += typeSize;
        }
    }
    return true;
}

/**
 * @brief Function that serializes a vector of bool type.
 */
// RULECHECKER_comment(3, 5, check_max_parameters, "This function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used by auto-generated code.
static inline bool serialize(const ara::core::Vector<bool>& data,
                             uint8_t buffer[],
                             const uint32_t bufferSize,
                             SerializerSettings settings,
                             const bool hasTlvTag = false)
{
    uint8_t lengthFieldSize{0U};
    // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
    uint32_t serializedSize{0U};
    // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
    uint32_t sizeWithoutLengthField{0U};

    if (buffer == nullptr)
    {
        return false;
    }

    if (settings.isDynamicLengthFieldSize && hasTlvTag)
    {
        serializedSize = computeSerializedSize(data, settings, lengthFieldSize, hasTlvTag);
    }
    else
    {
        serializedSize  = computeSerializedSize(data, settings);
        lengthFieldSize = settings.sizeVectorLengthField;
    }

    if (bufferSize < serializedSize)
    {
        return false;
    }

    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
    // coverity[overflow_const:FALSE] serializedSize is always greater than or equal to lengthFieldSize due to the logic in computeSerializedSize and the checks above, ensuring no underflow occurs.
    sizeWithoutLengthField = serializedSize - lengthFieldSize;
    if (lengthFieldSize != 0U)
    {
        if (!writeLengthField(lengthFieldSize, sizeWithoutLengthField, &buffer, settings.byteOrder))
        {
            return false;
        }
    }

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used inside the loop. Moving it inside the loop affects the desired behavior.
    uint32_t bufferPos{0U};
    for (const auto& value : data)
    {
        buffer[bufferPos] = static_cast<uint8_t>(value);
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
        bufferPos += 1U;
    }
    return true;
}

/**
 * @brief Function that will serialize a map of primitive types.
 *
 * This function serializes a map of primitive types and stores it in the provided buffer.
 *
 * @tparam K The type of the keys in the map.
 * @tparam V The type of the values in the map.
 * @param data The map to be serialized.
 * @param buffer Pointer to the buffer where the serialized data will be stored.
 * @param bufferSize The size of the buffer.
 * @param settings The serializer settings.
 * @param hasTlvTag Flag indicating whether the serialized data should include a TLV tag.
 * @return The number of bytes written to the buffer if the serialization is successful, 0 otherwise.
 */
template<typename K, typename V, EnableIfBasic<K> = true, EnableIfBasic<V> = true>
/* RULECHECKER_comment(4, 5, check_max_parameters, "This function is defined following the AUTOSAR standard, which
   allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be
   suppressed for this specific function.", true) */
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline uint32_t serialize(const ara::core::Map<K, V>& data,
                                 uint8_t buffer[],
                                 const uint32_t bufferSize,
                                 SerializerSettings settings,
                                 const bool hasTlvTag = false)
{
    uint8_t lengthFieldSize{0U};
    // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
    uint32_t serializedSize{0U};
    // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
    uint32_t sizeWithoutLengthField{0U};
    constexpr uint32_t keyTypeSize   = static_cast<uint32_t>(sizeof(K));
    constexpr uint32_t valueTypeSize = static_cast<uint32_t>(sizeof(V));

    if (buffer == nullptr)
    {
        return false;
    }

    if (settings.isDynamicLengthFieldSize && hasTlvTag)
    {
        serializedSize = computeSerializedSize(data, settings, lengthFieldSize, hasTlvTag);
    }
    else
    {
        serializedSize  = computeSerializedSize(data, settings);
        lengthFieldSize = settings.sizeMapLengthField;
    }

    if (bufferSize < serializedSize)
    {
        return false;
    }

    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
    // coverity[overflow_const:FALSE] serializedSize is always greater than or equal to lengthFieldSize due to the logic in computeSerializedSize and the checks above, ensuring no underflow occurs.
    sizeWithoutLengthField = serializedSize - lengthFieldSize;
    if (!writeLengthField(lengthFieldSize, sizeWithoutLengthField, &buffer, settings.byteOrder))
    {
        return false;
    }

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used inside the loop. Moving it inside the loop affects the desired behavior.
    uint32_t bufferPos{0U};
    for (const auto& pair : data)
    {
        static_cast<void>(serialize(pair.first, &buffer[bufferPos], keyTypeSize, settings));
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
        bufferPos += keyTypeSize;
        static_cast<void>(serialize(pair.second, &buffer[bufferPos], valueTypeSize, settings));
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
        bufferPos += valueTypeSize;
    }
    return true;
}

} // namespace serializer
} // namespace com

#endif
