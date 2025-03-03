/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_SERIALIZERUTILS_H
#define UTILS_SERIALIZERUTILS_H

#include "utils/logging.h"
#include "utils/pmr.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/array.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>

#include <algorithm>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace utils
{

using namespace std;

using ara::per::PerErrc;

using byte = uint8_t;  // use the uint8_t type from types.h

// coverity[autosar_cpp14_m3_4_1_violation] warning erroneously applied at class level instead of member level.
class Serializer
{
public:
    template <typename T, std::enable_if_t<std::is_trivially_copyable<T>::value, int> = 0>
    static void
    convertDataTypeToByteArray(const T& object, ara::core::Vector<uint8_t>& byteArray);

    static void
    convertDataStringToByteArray(const utils::pmr::String& dataStr, ara::core::Vector<uint8_t>& byteArray);

    static void
    convertDataStringToByteArray(const ara::core::String& dataStr, ara::core::Vector<uint8_t>& byteArray);
};

class Deserializer
{
public:
    template <typename T, std::enable_if_t<std::is_trivially_copyable<T>::value, int> = 0>
    static void
    convertByteArrayToVector(ara::core::Vector<uint8_t>& VecbyteArray, const uint32_t bLength, vector<T>& dataVector);

    static void
    convertByteArrayToDataString(ara::core::Vector<uint8_t>& byteArray, utils::pmr::String& dataStr);

    template <typename T, std::enable_if_t<std::is_trivially_copyable<T>::value, int> = 0>
    static T
    convertVectorByteDataType(ara::core::Vector<uint8_t>& byteArray);

    static ara::core::Vector<utils::pmr::String>
    splitString(const utils::pmr::String& input, const char delimiter);
};

template <typename T, std::enable_if_t<std::is_trivially_copyable<T>::value, int>>
void
Serializer::convertDataTypeToByteArray(const T& object, ara::core::Vector<uint8_t>& byteArray)
{
    // clean-up leftovers
    byteArray.clear();

    ara::core::Array<byte, sizeof(T)> l_byteArray;
    static_cast<void>(memcpy(l_byteArray.data(), &object, sizeof(object)));  // check for errors
    for (uint64_t i { 0U }; i < sizeof(object); i++)
    {
        byteArray.push_back(l_byteArray[i]);
    }
}

template <typename T, std::enable_if_t<std::is_trivially_copyable<T>::value, int>>
T
Deserializer::convertVectorByteDataType(ara::core::Vector<uint8_t>& byteArray)
{
    T d2 {};

    static_cast<void>(memcpy(&d2, byteArray.data(), sizeof(d2)));

    return d2;
}

/**
 * \brief convertByteArrayToVector  : convert byte array to a vector with the given template parameter
 * \param   [in] byteArray   : pointer to the byte array.
 * \param   [in] bLength      : length of the byte array.
 * \param   [out] dataVector : output vector with given data type.
 * \return  void
 */
template <typename T, std::enable_if_t<std::is_trivially_copyable<T>::value, int>>
void
Deserializer::convertByteArrayToVector(ara::core::Vector<uint8_t>& VecbyteArray,
                                       const uint32_t bLength,
                                       vector<T>& dataVector)
{
    T individualData { static_cast<T>(0) };
    uint32_t vectorIndex { 0U };

    // clean-up leftovers
    dataVector.clear();

    while (vectorIndex < bLength)
    {
        (void)memcpy(&individualData, &VecbyteArray[0U] + vectorIndex, sizeof(T));
        dataVector.push_back(individualData);
        vectorIndex += static_cast<uint32_t>(sizeof(T));  // fix vrteb [-Wconversion]
        // unsigned char separator = byteArray[vectorIndex++];
    }
}

}  // namespace utils

#endif  // UTILS_SERIALIZERUTILS_H
