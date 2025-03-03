/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_DESERIALIZER_H
#define MOCK_DESERIALIZER_H

#include "utils/serializer.h"
#include "utils/pmr.h"

#include <gmock/gmock.h>

using ara::core::Vector;

class MockDeserializer
{
public:
    MOCK_METHOD(void, convertByteArrayToDataString, (Vector<std::uint8_t>&, utils::pmr::String&));
    MOCK_METHOD(Vector<utils::pmr::String>, splitString, (const utils::pmr::String&, char));
};

MockDeserializer* mockDeserializerPtr = nullptr;

namespace utils
{

void
Deserializer::convertByteArrayToDataString(Vector<std::uint8_t>& byteArray, utils::pmr::String& dataStr)
{
    return mockDeserializerPtr->convertByteArrayToDataString(byteArray, dataStr);
}

Vector<utils::pmr::String>
Deserializer::splitString(const utils::pmr::String& input, const char delimiter)
{
    return mockDeserializerPtr->splitString(input, delimiter);
}

}  // namespace utils

#endif  // MOCK_DESERIALIZER_H
