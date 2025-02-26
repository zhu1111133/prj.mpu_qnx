/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "serializer.h"

#include "utils/chrono_measurement.h"

namespace utils
{

void
Serializer::convertDataStringToByteArray(const ara::core::String& dataStr, ara::core::Vector<uint8_t>& byteArray)
{
    CHRONO_MEASUREMENT;
    // used vec.insert - more efficent than std::copy with back_inserter for range based copying
    static_cast<void>(byteArray.insert(byteArray.end(), dataStr.begin(), dataStr.end()));
}

void
Deserializer::convertByteArrayToDataString(ara::core::Vector<uint8_t>& byteArray, ara::core::String& dataStr)
{
    CHRONO_MEASUREMENT;
    for (auto c : byteArray)
    {
        dataStr.push_back(static_cast<char>(c));
    }
}

//
ara::core::Vector<ara::core::String>
Deserializer::splitString(const ara::core::String& input, char delimiter)
{
    CHRONO_MEASUREMENT;
    ara::core::Vector<ara::core::String> output;
    std::istringstream iss(input.c_str());
    std::string token;
    while (std::getline(iss, token, delimiter))
    {
        output.push_back(ara::core::String(token.c_str()));
    }
    return output;
}

}  // namespace utils
