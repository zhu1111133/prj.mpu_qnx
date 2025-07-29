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

#include "config_validator.h"

#include "someip_utility.h"

#include <ara/core/string.h>
#include <ara/core/vector.h>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Checks if the input string is a valid hex input or integer input
 * \param[in] p_num_str String to check
 * \param[out] p_num_format Format type
 * \return True if valid, otherwise False
 */
E_Error_Code config_validator::is_valid_num(const ara::core::String& p_num_str, e_config_id_type& p_num_format)
{
    E_Error_Code ret = E_Error_Code::E_OK;
    someip_utility su;

    if (!is_valid_hex(p_num_str))
    {
        if (!su.is_unsigned_integer(p_num_str))
        {
            p_num_format = e_config_id_type::E_UNDEFINED;
            ret          = E_Error_Code::E_INVALID_VALUE;
        }
        else
        {
            p_num_format = e_config_id_type::E_INT;
        }
    }
    else
    {
        p_num_format = e_config_id_type::E_HEX;
    }
    return ret;
}

/**
 * \brief Checks if the hex input is a valid hex value
 * \param[in] p_hex_string Hex value to check
 * \return True if valid, otherwise False
 */
bool config_validator::is_valid_hex(const ara::core::String& p_hex_string)
{
    bool ret = false;
    if ((p_hex_string.length() > 2U) && (p_hex_string.at(0U) == '0')
        && ((p_hex_string.at(1U) == 'x') || (p_hex_string.at(1U) == 'X')))
    {
        ret = std::all_of(p_hex_string.begin() + 2, p_hex_string.end(), [](unsigned char c) {
            return std::isxdigit(static_cast<int>(c));
        });
    }
    return ret;
}

/**
 * \brief Checks if the input is a valid JSON boolean value
 * \param[in] p_str String to check
 * \param[out] p_bool Boolen value
 * \return Validator return value
 */
E_Error_Code config_validator::is_valid_bool(const ara::core::String& p_str, bool& p_bool)
{
    E_Error_Code ret = E_Error_Code::E_OK;

    if ((strcmp(p_str.c_str(), D_CONFIG_TRUE) == 0) || (strcmp(p_str.c_str(), "1") == 0))
    {
        p_bool = true;
    }
    else if ((strcmp(p_str.c_str(), D_CONFIG_FALSE) == 0) || (strcmp(p_str.c_str(), "0") == 0))
    {
        p_bool = false;
    }
    else if((strcmp(p_str.c_str(), "") == 0))
    {
        ret = E_Error_Code::E_NOT_SET;
    }
    else
    {
        ret = E_Error_Code::E_INVALID_VALUE;
    }
    return ret;
}

/**
 * \brief Checks if the string input is a valid float value
 * \param[in] p_str String to check
 * \return Validator return value
 */
bool config_validator::is_float(const ara::core::String& p_str)
{
    std::istringstream sstream(p_str.data());
    float f;
    // discard whitespaces
    sstream >> std::noskipws >> f;
    if ((sstream.eof() == true) && (sstream.fail() == false))
    {
        return true;
    }

    return false;
}

/**
 * \brief Checks if input is a valid ip_address
 * \param[in] p_address String to check
 * \return Validator return value
 */
E_Error_Code config_validator::is_valid_ipv4_address(const ara::core::String& p_address, e_config_ipv4 ipv4_type)
{
    E_Error_Code ret = E_Error_Code::E_INVALID_VALUE;
    someip_utility su;

    uint32_t ipv4_val = su.convert_ipv4_address_from_string(p_address, ret);
    if (ret == E_Error_Code::E_OK)
    {
        ret = E_Error_Code::E_OUT_OF_RANGE;
        switch (ipv4_type)
        {
        case e_config_ipv4::E_UNICAST:
        {
            if (ipv4_val <= D_UNICAST_MAX)
            {
                ret = E_Error_Code::E_OK;
            }
            break;
        }
        case e_config_ipv4::E_MULTICAST:
        {
            if ((ipv4_val >= D_MULTICAST_MIN) && (ipv4_val <= D_MULTICAST_MAX))
            {
                ret = E_Error_Code::E_OK;
            }
            break;
        }
        case e_config_ipv4::E_NETMASK:
        {
            if (ipv4_val <= D_NETMASK_MAX)
            {
                ret = E_Error_Code::E_OK;
            }
            break;
        }
        default:
            ret = E_Error_Code::E_INVALID_IPV4_TX;
            break;
        }
    }

    return ret;
}

/**
 * \brief Checks if the given configuration parameter is a valid protocol type
 * \param[in] p_str String to check
 * \param[out] p_type Protocol type to check
 * \return Validator return value
 */
E_Error_Code config_validator::is_valid_protocol(const ara::core::String& p_str, protocol_type& p_type)
{
    E_Error_Code ret = E_Error_Code::E_OK;
    if (strcmp(p_str.c_str(), D_CONFIG_PROTOCOL_TCP) == 0)
    {
        p_type = protocol_type::TCP;
    }
    else if (strcmp(p_str.c_str(), D_CONFIG_PROTOCOL_UDP) == 0)
    {
        p_type = protocol_type::UDP;
    }
    else
    {
        ret = E_Error_Code::E_INVALID_VALUE;
    }

    return ret;
}

/**
 * \brief Checks whether the specified address is a valid netmask
 *
 * \param addr address to check
 * \return true if valid, otherwise false
 */
bool config_validator::is_ipv4_netmask(const ara::core::String& addr)
{
    bool is_netmask{true};
    uint32_t addr_uint = someip_utility::convert_ipv4_address_from_string(addr);

    if (addr_uint == D_IPV4_ADDR_MIN)
    {
        // Netmask should be a valid IPv4 address but should not be 0.0.0.0
        is_netmask = false;
        LOG_DEBUG("invalid netmask : invalid format or value { netmask:" << addr << "}")
    }
    else if (addr_uint >= D_IPV4_ADDR_USABLE_HOSTS_MAX)
    {
        // Netmask must have usable hosts
        is_netmask = false;
        LOG_DEBUG("invalid netmask : 0 usable hosts { netmask:" << addr << "}")
    }
    else if (addr_uint & (~addr_uint >> D_ONE_BIT_POS))
    {
        // Netmask should start with consecutive 1s followed by 0s
        is_netmask = false;
        LOG_DEBUG("invalid netmask : should start with consecutive 1s followed by 0s { netmask:" << addr << "}")
    }

    return is_netmask;
}

/**
 * \brief Checks and validates which priority out of the priority options will be used
 *
 * \param[out] options struct containing priority options to validate
 * \param[in] is_reliable True if reliable, otherwise False
 * \return config_param_s<uint8_t> validated priority
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
config_param_s<uint8_t> config_validator::validate_vlan_priority(std::shared_ptr<socket_options> options,
                                                                 bool is_reliable)
{
    config_param_s<uint8_t> priority;
    if (options)
    {
        if (options->service_instance_priority.is_set)
        {
            priority = options->service_instance_priority;
        }
        else
        {
            auto vlan = options->service_instance_config->vlans.cbegin();
            if (is_reliable)
            {
                if (vlan->src_reliable_port_priority.is_set)
                {
                    priority = vlan->src_reliable_port_priority;
                }
            }
            else
            {
                if (vlan->src_unreliable_port_priority.is_set)
                {
                    priority = vlan->src_unreliable_port_priority;
                }
            }

            if (!priority.is_set)
            {
                if (vlan->src_ipv4_address_priority.is_set)
                {
                    priority = vlan->src_ipv4_address_priority;
                }
            }
        }
    }
    return priority;
}
} // namespace someip
} // namespace com
} // namespace ara
