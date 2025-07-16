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

#ifndef COM_SERIALIZER_DESERIALIZEBASICTYPES_HPP
#define COM_SERIALIZER_DESERIALIZEBASICTYPES_HPP

#include "SerializerComputeSize.hpp"
#include "SerializerUtils.hpp"

namespace com
{
namespace serializer
{
/**
 * @brief Function that will deserialize a primitive type.
 *
 * @tparam T The type of the value to be deserialized.
 * @param val The value to be deserialized.
 * @param buffer Pointer to the buffer where the serialized data is stored.
 * @param bufferSize Number of bytes to deserialize.
 * @param settings The deserializer settings.
 * @param readbytes The number of bytes read from the buffer if the deserialization is successful.
 * @param lengthFieldSize The size of the length field in bytes. For a primitive type, this is always 0.
 * @return True if the deserialization is successful, false otherwise.
 */
template<typename T, EnableIfBasic<T> = true>
// RULECHECKER_comment(2, 5, check_max_parameters,"Function deserialize exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline bool deserialize(T& val,
                               const uint8_t buffer[],
                               const uint32_t bufferSize,
                               const SerializerSettings settings,
                               uint32_t& readbytes,
                               uint8_t = 0U)
{
    constexpr uint32_t typeSize = static_cast<uint32_t>(sizeof(T));

    if ((bufferSize < typeSize) || (buffer == nullptr))
    {
        return false;
    }

    if (typeSize == 1U)
    {
        val = static_cast<T>(*buffer);
    }
    else
    {
        static_cast<void>(memcpy(&val, buffer, typeSize));
        if (checkIfValueMustSwap(settings.byteOrder))
        {
            val = swap(val);
        }
    }
    readbytes = typeSize;
    return true;
}

/**
 * @brief Function that will deserialize a string type.
 *
 * @param data The string that will store the data.
 * @param buffer Pointer to the buffer where the serialized data is stored.
 * @param bufferSize Number of bytes to deserialize.
 * @param settings The deserializer settings.
 * @param readbytes The number of bytes read from the buffer if the deserialization is successful.
 * @param lengthFieldSize The size of the length field in bytes. If no value is passed, the static configured length
 * field size for strings is used.
 * @return True if the deserialization is successful, false otherwise.
 */
// RULECHECKER_comment(3, 6, check_max_parameters,"Function deserialize() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// coverity[autosar_cpp14_a0_1_3_violation] This function is used by auto-generated code.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline bool deserialize(ara::core::String& data,
                               const uint8_t buffer[],
                               const uint32_t bufferSize,
                               SerializerSettings settings,
                               uint32_t& readbytes,
                               uint8_t lengthFieldSize = 0U)
{
    if (buffer == nullptr)
    {
        return false;
    }

    if (0U == lengthFieldSize)
    {
        lengthFieldSize = settings.sizeStringLengthField;
    }

    // BOM 3 + Null terminator 1
    if ((4U < lengthFieldSize) || bufferSize < (lengthFieldSize + 3U + 1U))
    {
        return false;
    }

    uint32_t stringLength{0U};
    readLengthField(lengthFieldSize, stringLength, &buffer, settings.byteOrder);
    // Check if string length is longer than the length of BOM and Termination
    if (stringLength < 3U + 1U)
    {
        return false;
    }

    if ((buffer[0U] != 239U) || (buffer[1U] != 187U) || (buffer[2U] != 191U))
    {
        return false;
    }
    buffer = &buffer[3U];

    // Check if the buffer is large enough
    if (((std::numeric_limits<uint32_t>::max() - stringLength) < lengthFieldSize)
        || (bufferSize < (lengthFieldSize + stringLength)))
    {
        return false;
    }

    // check null-termination utf-8 (encoding-specific, one or two null-characters needed)
    if (buffer[stringLength - 3U - 1U] != 0U)
    {
        return false;
    }

    /* RULECHECKER_comment(1, 2, check_reinterpret_cast_extended, "A 'uint8_t*' type is also only an 'unsigned char*' type under the hood. The following reinterpret-cast is well defined.", true) */
    static_cast<void>(
        data.assign(reinterpret_cast<const char*>(buffer), static_cast<std::size_t>(stringLength) - 3U - 1U));
    readbytes = stringLength + lengthFieldSize;

    return true;
}

/**
 * @brief Function that will deserialize an array of primitive types.
 *
 * @tparam T The type of the elements in the array.
 * @tparam N The size of the array.
 * @param data The array that will store the data.
 * @param buffer Pointer to the buffer where the serialized data is stored.
 * @param bufferSize Number of bytes to deserialize.
 * @param settings The deserializer settings.
 * @param readbytes The number of bytes read from the buffer if the deserialization is successful.
 * @param lengthFieldSize The size of the length field in bytes. If no value is passed, the static configured length
 * field size for array is used.
 * @return True if the deserialization is successful, false otherwise.
 */
template<typename T, size_t N, EnableIfBasic<T> = true>
// RULECHECKER_comment(2, 6, check_max_parameters, "Function deserialize() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline bool deserialize(ara::core::Array<T, N>& data,
                               const uint8_t buffer[],
                               const uint32_t bufferSize,
                               SerializerSettings settings,
                               uint32_t& readbytes,
                               uint8_t lengthFieldSize = 0U)
{
    uint32_t serializedSize{0U};

    if (0U != lengthFieldSize)
    {
        // use dynamic length field size
        serializedSize = computeSerializedSize(data, settings, lengthFieldSize, true);
    }
    else
    {
        // use the statically configured length field size
        lengthFieldSize = settings.sizeArrayLengthField;
        serializedSize  = computeSerializedSize(data, settings);
    }

    constexpr uint32_t typeSize = static_cast<uint32_t>(sizeof(T));
    if ((bufferSize < serializedSize) || (buffer == nullptr))
    {
        return false;
    }

    if (lengthFieldSize != 0U)
    {
        uint32_t arrayLength{0U};
        readLengthField(lengthFieldSize, arrayLength, &buffer, settings.byteOrder);
        if (arrayLength != N * typeSize)
        {
            return false;
        }
    }

    if (1U == typeSize)
    {
        static_cast<void>(memcpy(data.data(), buffer, N));
    }
    else
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used inside the loop. Moving it inside the loop affects the desired behavior.
        uint32_t bufferPos{0U};
        for (uint32_t i = 0U; i < N; i++)
        {
            uint32_t bytesRead{0U};
            static_cast<void>(deserialize(data[i], &buffer[bufferPos], typeSize, settings, bytesRead));
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
            bufferPos += typeSize;
        }
    }

    readbytes = serializedSize;
    return true;
}

/**
 * @brief Function that will deserialize a vector of primitive types with the exception of bool.
 *
 * @tparam T The type of the elements in the vector.
 * @param data The vector that will store the data.
 * @param buffer Pointer to the buffer where the serialized data is stored.
 * @param bufferSize Number of bytes to deserialize.
 * @param settings The deserializer settings.
 * @param readbytes The number of bytes read from the buffer if the deserialization is successful.
 * @param lengthFieldSize The size of the length field in bytes. If no value is passed, the static configured length
 * field size for vector is used.
 * @return True if the deserialization is successful, false otherwise.
 */
template<typename T, EnableIfBasicAndNotBool<T> = true>
// RULECHECKER_comment(3, 6, check_max_parameters,"Function deserialize exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline bool deserialize(ara::core::Vector<T>& data,
                               const uint8_t buffer[],
                               const uint32_t bufferSize,
                               SerializerSettings settings,
                               uint32_t& readbytes,
                               uint8_t lengthFieldSize = 0U)
{
    constexpr uint32_t typeSize{static_cast<uint32_t>(sizeof(T))};
    uint32_t length{0U};

    if (0U == lengthFieldSize)
    {
        lengthFieldSize = settings.sizeVectorLengthField;
    }

    if ((bufferSize < lengthFieldSize) || (buffer == nullptr))
    {
        return false;
    }

    readLengthField(lengthFieldSize, length, &buffer, settings.byteOrder);
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
    if (bufferSize < lengthFieldSize + length)
    {
        return false;
    }

    if (typeSize == 1U)
    {
        data.resize(length);
        static_cast<void>(memcpy(data.data(), buffer, data.size()));
    }
    else
    {
        if (length % typeSize != 0U)
        {
            return false;
        }

        data.resize(static_cast<typename ara::core::Vector<T>::size_type>(length) / typeSize);

        auto it{data.begin()};

        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used inside the loop. Moving it inside the loop affects the desired behavior.
        uint32_t bufferPos{0U};

        while (it != data.end())
        {
            uint32_t bytesRead{0U};
            static_cast<uint32_t>(deserialize(*it, &buffer[bufferPos], typeSize, settings, bytesRead));
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
            bufferPos += typeSize;

            it++;
        }
    }

    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
    readbytes = lengthFieldSize + length;
    return true;
}

/**
 * @brief Function that will deserialize a vector of bool type.
 */
// RULECHECKER_comment(3, 6, check_max_parameters,"Function deserialize() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used by auto-generated code.
static inline bool deserialize(ara::core::Vector<bool>& data,
                               const uint8_t buffer[],
                               const uint32_t bufferSize,
                               SerializerSettings settings,
                               uint32_t& readbytes,
                               uint8_t lengthFieldSize = 0U)
{
    uint32_t length{0U};

    if (0U == lengthFieldSize)
    {
        lengthFieldSize = settings.sizeVectorLengthField;
    }

    if ((bufferSize < lengthFieldSize) || (buffer == nullptr))
    {
        return false;
    }

    readLengthField(lengthFieldSize, length, &buffer, settings.byteOrder);
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
    if (bufferSize < lengthFieldSize + length)
    {
        return false;
    }

    data.resize(length);

    auto it{data.begin()};

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used inside the loop. Moving it inside the loop affects the desired behavior.
    uint32_t bufferPos{0U};

    while (it != data.end())
    {
        *it = static_cast<bool>(buffer[bufferPos]);
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
        bufferPos += 1U;
        it++;
    }

    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
    readbytes = lengthFieldSize + length;
    return true;
}

/**
 * @brief Function that will deserialize a map of primitive types.
 *
 * @tparam K The type of the keys in the map.
 * @tparam V The type of the values in the map.
 * @param data The map that will store the data.
 * @param buffer Pointer to the buffer where the serialized data is stored.
 * @param bufferSize Number of bytes to deserialize.
 * @param settings The deserializer settings.
 * @param readbytes The number of bytes read from the buffer if the deserialization is successful.
 * @param lengthFieldSize The size of the length field in bytes. If no value is passed, the static configured length
 * field size for map is used.
 * @return True if the deserialization is successful, false otherwise.
 */
template<typename K, typename V, EnableIfBasic<K> = true, EnableIfBasic<V> = true>
// RULECHECKER_comment(2, 6, check_max_parameters,"Function deserialize exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline bool deserialize(ara::core::Map<K, V>& data,
                               const uint8_t buffer[],
                               const uint32_t bufferSize,
                               SerializerSettings settings,
                               uint32_t& readbytes,
                               uint8_t lengthFieldSize = 0U)
{
    constexpr uint32_t keyTypeSize{static_cast<uint32_t>(sizeof(K))};
    constexpr uint32_t valueTypeSize{static_cast<uint32_t>(sizeof(V))};
    uint32_t length{0U};

    if (0U == lengthFieldSize)
    {
        lengthFieldSize = settings.sizeMapLengthField;
    }

    if ((bufferSize < lengthFieldSize) || (buffer == nullptr))
    {
        return false;
    }

    readLengthField(lengthFieldSize, length, &buffer, settings.byteOrder);
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
    if (bufferSize < lengthFieldSize + length)
    {
        return false;
    }

    if (length % (keyTypeSize + valueTypeSize) != 0U)
    {
        return false;
    }

    uint32_t numPairs{length / (keyTypeSize + valueTypeSize)};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used inside the loop. Moving it inside the loop affects the desired behavior.
    uint32_t bufferPos{0U};
    while (numPairs > 0U)
    {
        uint32_t bytesRead{0U};
        K key{};
        V value{};
        static_cast<uint32_t>(deserialize(key, &buffer[bufferPos], keyTypeSize, settings, bytesRead));
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
        bufferPos += keyTypeSize;
        static_cast<uint32_t>(deserialize(value, &buffer[bufferPos], valueTypeSize, settings, bytesRead));
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
        bufferPos += valueTypeSize;
        data[key] = value;
        numPairs--;
    }
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
    readbytes = lengthFieldSize + length;
    return true;
}

} // namespace serializer
} // namespace com

#endif
