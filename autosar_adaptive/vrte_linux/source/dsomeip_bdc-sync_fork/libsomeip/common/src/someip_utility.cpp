//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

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
    std::stringstream sstream;
    sstream << ((addr & 0xFF000000U) >> 24U) << "." << ((addr & 0x00FF0000U) >> 16U) << "."
            << ((addr & 0x0000FF00U) >> 8U) << "." << (addr & 0x000000FFU);
    return sstream.str();
}
/**
 * \brief Converts IPv4 address from string to unsigned int format
 * \param[in] _ip_address IPv4 address
 * \return Converted IPv4 address to uint32_t
 */
uint32_t someip_utility::convert_ipv4_address_from_string(const ara::core::String& _ip_address)
{
    E_Error_Code error_code = E_Error_Code::E_OK;
    uint32_t ip_addr        = someip_utility::convert_ipv4_address_from_string(_ip_address, error_code);
    return ip_addr;
}

/**
 * \brief Converts IPv4 address from string to unsigned int format
 * \param[in] _ip_address IPv4 address
 * \param[out] error_code error code
 * \return Converted IPv4 address to uint32_t
 */
uint32_t someip_utility::convert_ipv4_address_from_string(const ara::core::String& _ip_address, E_Error_Code& error_code)
{
    someip_utility su;
    uint32_t ip_addr(0U);
    error_code = E_Error_Code::E_INVALID_VALUE;
    if (_ip_address.length() <= 15U)
    {
        ara::core::Vector<ara::core::String>::iterator split_itr;
        ara::core::Vector<ara::core::String> split_ip_addr_fn_(split_string(_ip_address, '.'));
        if (split_ip_addr_fn_.size() == 4U)
        {
            for (split_itr = split_ip_addr_fn_.begin(); split_itr != split_ip_addr_fn_.end(); ++split_itr)
            {
                if (su.is_unsigned_integer(*split_itr) && (ara::core::stoi((*split_itr).data()) <= 0xFF))
                {
                    ip_addr |= static_cast<uint32_t>(ara::core::stoi((*split_itr).data()));
                    if (split_itr != split_ip_addr_fn_.end() - 1)
                    {
                        ip_addr    = ip_addr << 8U;
                        error_code = E_Error_Code::E_OK;
                    }
                }
                else
                {
                    ip_addr    = 0U;
                    error_code = E_Error_Code::E_INVALID_VALUE;
                    break;
                }
            }
        }
    }

    return ip_addr;
}

/**
 * \brief Retrieves random number
 * \param[in] min Minimum value range
 * \param[in] max Maximum value range
 * \return Random number
 */
uint32_t someip_utility::get_random_num(uint32_t min, uint32_t max)
{
    static std::mt19937 seed{static_cast<std::mt19937::result_type>(std::time(nullptr))};
    uint32_t distribute_seed(0U);

    if (min <= max)
    {
        std::uniform_int_distribution<uint32_t> distribute(min, max);
        distribute_seed = distribute(seed);
    }

    return distribute_seed;
}
/**
 * \brief Checks if string value is unsigned integer
 * \param[in] _string Value to check
 * \return True if integer, otherwise, false
 */
bool someip_utility::is_unsigned_integer(const ara::core::String& _string)
{
    bool ret = false;

    if (_string.empty() == false)
    {
        if (std::isdigit(static_cast<int>(_string[0U])))
        {
#ifdef VERSION_2
            ret = (_string.find(".") == std::string::npos) &&
#else
            ret = (_string.find('.') == std::string::npos) &&
#endif
                  (std::find_if(_string.begin() + 1,
                                _string.end(),
                                [](unsigned char c) { return !std::isdigit(static_cast<int>(c)); })
                   == _string.end());
        }
    }

    return ret;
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
    ara::core::String part_str;
    std::istringstream vector_stream(_string.data());

    while (ara::core::getline(vector_stream, part_str, _delimiter))
    {
        split_str.emplace_back(part_str);
    }

    return split_str;
}

/**
 * \brief Get uint 32 value from given vector of uint8_t (message)
 * \param[in] offset as uint32_t starting index for vector
 * \param[out] buffer as vector of uint8_t (message)
 */
uint32_t someip_utility::get_uint32_value(const ara::core::Vector<uint8_t>& buffer, uint32_t offset)
{
    uint32_t value = 0U;

    if (buffer.size() > (static_cast<size_t>(offset) + 3U))
    {
        value = (static_cast<uint32_t>(buffer[static_cast<size_t>(offset)]) << 24U)
                | (static_cast<uint32_t>(buffer[static_cast<size_t>(offset) + 1U]) << 16U)
                | (static_cast<uint32_t>(buffer[static_cast<size_t>(offset) + 2U]) << 8U)
                | static_cast<uint32_t>(buffer[static_cast<size_t>(offset) + 3U]);
    }

    return value;
}

} // namespace someip
} // namespace com
} // namespace ara
