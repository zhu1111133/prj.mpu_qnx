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

#ifndef SOMEIP_IP_UTILITY_H
#define SOMEIP_IP_UTILITY_H

#include "ara/core/string.h"
#include "enumeration_types.h"
#include "primitive_types.h"
#include "config_types.h"

#include <algorithm>
#include <thread>
#include <ara/core/vector.h>
#include <chrono>
#include <random>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Message class used for methods needed for someip
 */
class someip_utility
{
public:
    /**
     * \brief Converts IPv4 address from string to unsigned int format
     * \param[in] _ip_address IPv4 address
     * \return Converted IPv4 address to uint32_t
     */
    static ip_addr_t convert_ipv4_address_from_string(const ara::core::String& _ip_address);
    /**
     * \brief Converts IPv4 address from string to unsigned int format
     * \param[in] _ip_address IPv4 address
     * \param[out] error_code error code
     * \return Converted IPv4 address to uint32_t
     */
    static ip_addr_t convert_ipv4_address_from_string(const ara::core::String& _ip_address, E_Error_Code& error_code);
    /**
     * \brief Converts IPv4 address to string format
     * \param[in] addr IPv4 address
     * \return Converted IPv4 address to string
     */
    static ara::core::String convert_ipv4_addr_to_string(ip_addr_t addr);
    /**
     * \brief Retrieves random number
     * \param[in] min Minimum value range
     * \param[in] max Maximum value range
     * \return Random number
     */
    static uint32_t get_random_num(uint32_t min, uint32_t max);
    /**
     * \brief Checks if string value is unsigned integer
     * \param[in] _string Value to check
     * \return True if integer, otherwise, false
     */
    static bool is_unsigned_integer(const ara::core::String& _string);

    /**
     * \brief Get uint 32 value from given vector of uint8_t (message)
     * \param[out] buffer as vector of uint8_t (message)
     * \param[in] offset as uint32_t starting index for vector
     */
    static uint32_t get_uint32_value(const ara::core::Vector<uint8_t>& buffer, uint32_t offset);

private:
    static ara::core::Vector<ara::core::String> split_string(const ara::core::String& _string, char _delimiter);
};

template<typename Func>
int retry_sock_fn(Func func, clock::time_point time_point, clock::duration interval)
{
    int ret{-1};
    do
    {
        ret = func();
        if (ret == 0)
        {
            break;
        }
        if (clock::now() > time_point)
        {
            break;
        }
        std::this_thread::sleep_for(interval);
    } while (true);
    return ret;
}

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_IP_UTILITY_H
