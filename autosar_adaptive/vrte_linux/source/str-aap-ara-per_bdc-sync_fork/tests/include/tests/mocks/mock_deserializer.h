/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_DESERIALIZER_H
#define MOCK_DESERIALIZER_H

#include "utils/serializer.h"

#include <gmock/gmock.h>

using ara::core::String;
using ara::core::Vector;

class MockDeserializer
{
public:
    MOCK_METHOD(void, convertByteArrayToDataString, (Vector<std::uint8_t>&, String&));
    MOCK_METHOD(Vector<String>, splitString, (const String&, char));
};

MockDeserializer* mockDeserializerPtr = nullptr;

namespace utils
{

void
Deserializer::convertByteArrayToDataString(Vector<std::uint8_t>& byteArray, String& dataStr)
{
    return mockDeserializerPtr->convertByteArrayToDataString(byteArray, dataStr);
}

Vector<String>
Deserializer::splitString(const String& input, const char delimiter)
{
    return mockDeserializerPtr->splitString(input, delimiter);
}

}  // namespace utils

#endif  // MOCK_DESERIALIZER_H
