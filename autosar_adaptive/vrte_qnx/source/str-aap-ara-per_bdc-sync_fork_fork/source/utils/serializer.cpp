/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "serializer.h"

#include "utils/chrono_measurement.h"

namespace utils
{

void
Serializer::convertDataStringToByteArray(const utils::pmr::String& dataStr, ara::core::Vector<uint8_t>& byteArray)
{
    CHRONO_MEASUREMENT;
    // used vec.insert - more efficient than std::copy with back_inserter for range based copying
    static_cast<void>(byteArray.insert(byteArray.cend(), dataStr.cbegin(), dataStr.cend()));
}

void
Serializer::convertDataStringToByteArray(const ara::core::String& dataStr, ara::core::Vector<uint8_t>& byteArray)
{
    CHRONO_MEASUREMENT;
    // used vec.insert - more efficient than std::copy with back_inserter for range based copying
    static_cast<void>(byteArray.insert(byteArray.cend(), dataStr.cbegin(), dataStr.cend()));
}

void
Deserializer::convertByteArrayToDataString(ara::core::Vector<uint8_t>& byteArray, utils::pmr::String& dataStr)
{
    CHRONO_MEASUREMENT;
    for (auto c : byteArray)
    {
        dataStr.push_back(static_cast<char>(c));
    }
}

//
ara::core::Vector<utils::pmr::String>
Deserializer::splitString(const utils::pmr::String& input, char delimiter)
{
    CHRONO_MEASUREMENT;
    ara::core::Vector<utils::pmr::String> output {};
    std::istringstream iss { input.c_str() };
    std::string token {};
    while (std::getline(iss, token, delimiter))
    {
        output.push_back(utils::pmr::String(token.c_str()));
    }
    return output;
}

}  // namespace utils
