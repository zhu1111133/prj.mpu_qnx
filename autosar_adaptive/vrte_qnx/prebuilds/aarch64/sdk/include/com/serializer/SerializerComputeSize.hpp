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

#ifndef COM_SERIALIZER_SERIALIZERCOMPUTESIZE_HPP
#define COM_SERIALIZER_SERIALIZERCOMPUTESIZE_HPP

#include "SerializerUtils.hpp"

namespace com
{
namespace serializer
{
/**
 * @brief Function that will return the serialized size of primitive types.
 */
template<typename T, EnableIfBasic<T> = true>
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static constexpr uint32_t computeSerializedSize(T, SerializerSettings)
{
    return static_cast<uint32_t>(sizeof(T));
}

/**
 * @brief Function that will return the serialized size of string type.
 */
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline uint32_t computeSerializedSize(const ara::core::String& data, SerializerSettings settings)
{
    // +1U because of the null terminator
    // +3U because of the utf-8 BOM
    size_t dataSize{data.size()};
    // coverity[autosar_cpp14_a4_7_1_violation] Addition cannot overflow size_t.
    if ((std::numeric_limits<uint32_t>::max() < (dataSize + 1U + 3U + settings.sizeStringLengthField)))
    {
        return 0U;
    }
    // coverity[autosar_cpp14_a4_7_1_violation] dataSize does not overflow uint32 max because it is checked above.
    return static_cast<uint32_t>(dataSize) + 1U + 3U + settings.sizeStringLengthField;
}

/**
 * @brief Function that will return the serialized size of an array of primitive types.
 *
 * NOTE: This function(and many other calculations) can be constexpr if we pass the settings as template parameter.
 * But currently we cant because of how the Serialization_Deserialization_CT tests are done.
 */
template<typename T, size_t N, EnableIfBasic<T> = true>
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline uint32_t computeSerializedSize(const ara::core::Array<T, N>& arr, SerializerSettings settings)
{
    if (std::numeric_limits<uint32_t>::max() < (arr.size() * sizeof(T) + settings.sizeArrayLengthField))
    {
        return 0U;
    }
    return static_cast<uint32_t>(arr.size() * sizeof(T) + settings.sizeArrayLengthField);
}

/**
 * @brief Function that will return the serialized size of a vector of primitive types.
 */
template<typename T, EnableIfBasic<T> = true>
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used by auto-generated code.
static inline uint32_t computeSerializedSize(const ara::core::Vector<T>& data, SerializerSettings settings)
{
    if ((static_cast<size_t>(std::numeric_limits<uint32_t>::max()) - static_cast<size_t>(settings.sizeVectorLengthField))
            / sizeof(T)
        < data.size())
    {
        return 0U;
    }
    return static_cast<uint32_t>(data.size() * sizeof(T) + settings.sizeVectorLengthField);
}

/**
 * @brief Function that will return the serialized size of a map of primitive types.
 */
template<typename K, typename V, EnableIfBasic<K> = true, EnableIfBasic<V> = true>
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline uint32_t computeSerializedSize(const ara::core::Map<K, V>& data, SerializerSettings settings)
{
    if ((static_cast<size_t>(std::numeric_limits<uint32_t>::max()) - static_cast<size_t>(settings.sizeMapLengthField))
            / (sizeof(K) + sizeof(V))
        < data.size())
    {
        return 0U;
    }

    return static_cast<uint32_t>(data.size() * (sizeof(K) + sizeof(V)) + settings.sizeMapLengthField);
}

/**
 * NOTE:
 * The following functions were introduced to make supporting the TLV feature
 * easier and more convenient, while avoiding introducing too many changes to the original codebase.
 * These functions can replace the above ones in the future, if required.
 */

/**
 * @brief Computes the serialized size of an integral or a floating-point type.
 *
 * @tparam T The type for which the serialized size is computed.
 * @param lengthFieldSize The length field size, which for an integral or a floating-point type is always zero.
 * @return The computed serialized size of the value.
 */
template<typename T, EnableIfBasic<T> = true>
// RULECHECKER_comment(2, 4, check_max_parameters, "This function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static constexpr uint32_t computeSerializedSize(T,
                                                const SerializerSettings&,
                                                uint8_t& lengthFieldSize,
                                                const bool = false)
{
    lengthFieldSize = 0U;
    return static_cast<uint32_t>(sizeof(T));
}

/**
 * @brief Function that computes the serialized size of a string type.
 *
 * This function calculates the serialized size of a dynamic string type based on the size of the string data
 * and the serializer settings. It also determines the length field size based on the serialized size.
 *
 * @param data The string data to compute the serialized size for.
 * @param settings The serializer settings.
 * @param lengthFieldSize The length field size, which is set based on the serialized size.
 * @param hasTlvTag Flag indicating whether the serialized data should include a TLV tag.
 * @return The computed serialized size of the string.
 */
// RULECHECKER_comment(2, 4, check_max_parameters, "This function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline uint32_t computeSerializedSize(const ara::core::String& data,
                                             const SerializerSettings& settings,
                                             uint8_t& lengthFieldSize,
                                             const bool hasTlvTag = false)
{
    lengthFieldSize = 0U;
    // coverity[autosar_cpp14_a4_7_1_violation] There is no data loss since the data size does not exceed the maximum allowed for size_t.
    std::size_t dataSize{3U + data.size() + 1U}; // UTF-8 BOM, data size, null terminator

    if (settings.isDynamicLengthFieldSize && hasTlvTag)
    {
        if (dataSize <= 0xFFU)
        {
            lengthFieldSize = 1U;
        }
        else if (dataSize <= 0xFFFFU)
        {
            lengthFieldSize = 2U;
        }
        else
        {
            lengthFieldSize = 4U;
        }
    }
    else
    {
        lengthFieldSize = settings.sizeStringLengthField;
    }

    std::size_t serializedSize{dataSize + lengthFieldSize};

    // Return 0 if the serialized size exceeds the maximum size limit
    if (std::numeric_limits<uint32_t>::max() < serializedSize)
    {
        return 0U;
    }

    return static_cast<uint32_t>(serializedSize);
}

/**
 * @brief Function that computes the serialized size of an array of primitive types.
 *
 * This function calculates the serialized size of an array of primitive types based on the size of the array
 * and the size of each element. It takes the following parameters:
 *
 * @tparam T The type of the elements in the array.
 * @tparam N The size of the array.
 * @param data The array to compute the serialized size for.
 * @param settings The serializer settings.
 * @param lengthFieldSize The length field size, which is set based on the serialized size.
 * @param hasTlvTag Flag indicating whether the serialized data should include a TLV tag.
 * @return The computed serialized size of the array.
 */
template<typename T, size_t N, EnableIfBasic<T> = true>
// RULECHECKER_comment(2, 4, check_max_parameters, "This function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline uint32_t computeSerializedSize(const ara::core::Array<T, N>& arr,
                                             const SerializerSettings& settings,
                                             uint8_t& lengthFieldSize,
                                             const bool hasTlvTag = false)
{
    lengthFieldSize = 0U;
    // coverity[autosar_cpp14_a4_7_1_violation] There is no data loss since the data size does not exceed the maximum allowed for size_t.
    std::size_t dataSize{arr.size() * sizeof(T)};

    if (settings.isDynamicLengthFieldSize && hasTlvTag)
    {
        if (dataSize <= 0xFFU)
        {
            lengthFieldSize = 1U;
        }
        else if (dataSize <= 0xFFFFU)
        {
            lengthFieldSize = 2U;
        }
        else
        {
            lengthFieldSize = 4U;
        }
    }
    else
    {
        lengthFieldSize = settings.sizeArrayLengthField;
    }

    std::size_t serializedSize{dataSize + lengthFieldSize};

    // Check if the serialized size exceeds the maximum size limit
    if (std::numeric_limits<uint32_t>::max() < serializedSize)
    {
        return 0U;
    }

    return static_cast<uint32_t>(serializedSize);
}

/**
 * @brief Function that computes the serialized size of a vector of primitive types.
 *
 * This function calculates the serialized size of a vector of primitive types based on the size of the vector
 * and the size of each element. It takes the following parameters:
 *
 * @tparam T The type of the elements in the vector.
 * @param data The vector to compute the serialized size for.
 * @param settings The serializer settings.
 * @param hasTlvTag Flag indicating whether the serialized data should include a TLV tag.
 * @return The computed serialized size of the vector and the length field size.
 */
template<typename T, EnableIfBasic<T> = true>
// RULECHECKER_comment(3, 4, check_max_parameters, "This function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used by auto-generated code.
static inline uint32_t computeSerializedSize(const ara::core::Vector<T>& data,
                                             const SerializerSettings& settings,
                                             uint8_t& lengthFieldSize,
                                             const bool hasTlvTag = false)
{
    lengthFieldSize = 0U;
    // coverity[autosar_cpp14_a4_7_1_violation] There is no data loss since the data size does not exceed the maximum allowed for size_t.
    std::size_t dataSize{data.size() * sizeof(T)};

    if (settings.isDynamicLengthFieldSize && hasTlvTag)
    {
        if (dataSize <= 0xFFU)
        {
            lengthFieldSize = 1U;
        }
        else if (dataSize <= 0xFFFFU)
        {
            lengthFieldSize = 2U;
        }
        else
        {
            lengthFieldSize = 4U;
        }
    }
    else
    {
        lengthFieldSize = settings.sizeVectorLengthField;
    }

    std::size_t serializedSize{dataSize + lengthFieldSize};

    // Check if the serialized size exceeds the maximum size limit
    if (std::numeric_limits<uint32_t>::max() < serializedSize)
    {
        return 0U;
    }

    return static_cast<uint32_t>(serializedSize);
}

/**
 * @brief Function that computes the serialized size of a map of primitive types.
 *
 * This function calculates the serialized size of a map of primitive types based on the size of the map
 * and the size of each key-value pair. It takes the following parameters:
 *
 * @tparam K The type of the keys in the map.
 * @tparam V The type of the values in the map.
 * @param data The map to compute the serialized size for.
 * @param settings The serializer settings.
 * @param lengthFieldSize The length field size, which is set based on the serialized size.
 * @param hasTlvTag Flag indicating whether the serialized data should include a TLV tag.
 * @return The computed serialized size of the map.
 */
template<typename K, typename V, EnableIfBasic<K> = true, EnableIfBasic<V> = true>
// RULECHECKER_comment(2, 4, check_max_parameters, "This function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline uint32_t computeSerializedSize(const ara::core::Map<K, V>& data,
                                             const SerializerSettings& settings,
                                             uint8_t& lengthFieldSize,
                                             const bool hasTlvTag = false)
{
    lengthFieldSize = 0U;
    // coverity[autosar_cpp14_a4_7_1_violation] There is no data loss since the data size does not exceed the maximum allowed for size_t.
    std::size_t dataSize{data.size() * (sizeof(K) + sizeof(V))};

    if (settings.isDynamicLengthFieldSize && hasTlvTag)
    {
        if (dataSize <= 0xFFU)
        {
            lengthFieldSize = 1U;
        }
        else if (dataSize <= 0xFFFFU)
        {
            lengthFieldSize = 2U;
        }
        else
        {
            lengthFieldSize = 4U;
        }
    }
    else
    {
        lengthFieldSize = settings.sizeMapLengthField;
    }

    std::size_t serializedSize{dataSize + lengthFieldSize};

    // Check if the serialized size exceeds the maximum size limit
    if (serializedSize > std::numeric_limits<uint32_t>::max())
    {
        return 0U;
    }

    return static_cast<uint32_t>(serializedSize);
}

} // namespace serializer
} // namespace com

#endif
