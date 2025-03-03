/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_SERIALIZER_H
#define MOCK_SERIALIZER_H

#include "utils/serializer.h"

#include <gmock/gmock.h>

using ara::core::String;
using ara::core::Vector;

using utils::byte;
using utils::Serializer;

class MockSerializer
{
public:
    MOCK_METHOD(void, convertDataStringToByteArray, (const String&, Vector<std::uint8_t>&));
};

MockSerializer* mockSerializerPtr = nullptr;

namespace utils
{

void
Serializer::convertDataStringToByteArray(const String& dataStr, Vector<std::uint8_t>& byteArray)
{
    return mockSerializerPtr->convertDataStringToByteArray(dataStr, byteArray);
}

}  // namespace utils

#endif  // MOCK_SERIALIZER_H
