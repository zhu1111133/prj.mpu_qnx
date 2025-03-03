#include "someip_utility.h"

#include "enumeration_types.h"

#include <ara/core/vector.h>
#include <ctime>
#include <sstream>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Converts IPv4 address to string format
 * \param[in] addr IPv4 address
 * \return Converted IPv4 address to string
 */
ara::core::String someip_utility::convert_ipv4_addr_to_string(ip_addr_t addr)
{
    ara::core::String str_addr = "";

    return str_addr;
}
/**
 * \brief Converts IPv4 address from string to unsigned int format
 * \param[in] _ip_address IPv4 address
 * \return Converted IPv4 address to uint32_t
 */
uint32_t someip_utility::convert_ipv4_address_from_string(const ara::core::String& _ip_address)
{
    uint32_t addr = 0;

    return addr;
}

/**
 * \brief Converts IPv4 address from string to unsigned int format
 * \param[in] _ip_address IPv4 address
 * \param[out] error_code error code
 * \return Converted IPv4 address to uint32_t
 */
uint32_t someip_utility::convert_ipv4_address_from_string(const ara::core::String& _ip_address, E_Error_Code& error_code)
{
    uint32_t addr = 0;

    return addr;
}

/**
 * \brief Retrieves random number
 * \param[in] min Minimum value range
 * \param[in] max Maximum value range
 * \return Random number
 */
uint32_t someip_utility::get_random_num(uint32_t min, uint32_t max)
{
    uint32_t random_num = 0;

    return random_num;
}
/**
 * \brief Checks if string value is unsigned integer
 * \param[in] _string Value to check
 * \return True if integer, otherwise, false
 */
bool someip_utility::is_unsigned_integer(const ara::core::String& _string)
{
    return true;
}
/**
 * \brief Splits string into a vector based on the given delimiter
 * \param[out] _string String value to split
 * \param[in] _delimeter Character to delimit the string value
 * \return Vector of split string
 */
ara::core::Vector<ara::core::String> someip_utility::split_string(const ara::core::String& _string, char _delimiter)
{
    ara::core::Vector<ara::core::String> split_str;
    split_str.emplace_back("");

    return split_str;
}

/**
 * \brief Get uint 32 value from given vector of uint8_t (message)
 * \param[in] offset as uint32_t starting index for vector
 * \param[out] buffer as vector of uint8_t (message)
 */
uint32_t someip_utility::get_uint32_value(const ara::core::Vector<uint8_t>& buffer, uint32_t offset)
{
    uint32_t limit = offset + 3;
    uint32_t value = 0;

    if (buffer.size() > limit)
    {
        value = buffer[offset] << 24 | buffer[offset + 1] << 16 | buffer[offset + 2] << 8 | buffer[offset + 3];
    }

    return value;
}

} // namespace someip
} // namespace com
} // namespace ara
