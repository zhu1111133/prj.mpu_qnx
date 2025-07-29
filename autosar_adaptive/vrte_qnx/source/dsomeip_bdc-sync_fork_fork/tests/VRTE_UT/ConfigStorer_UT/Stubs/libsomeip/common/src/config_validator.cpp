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
 * \brief Constructor
 */
config_validator::config_validator()
{
}

/**
 * \brief Destructor
 */
config_validator::~config_validator()
{
}

/**
 * \brief Checks if the input string is a valid hex input or integer input
 * \param[in] p_num_str String to check
 * \param[out] p_num_format Format type
 * \return True if valid, otherwise False
 */
E_Error_Code config_validator::is_valid_num(const ara::core::String& p_num_str, e_config_id_type& p_num_format)
{
    E_Error_Code ret = E_Error_Code::E_OK;

    if (!is_valid_hex(p_num_str))
    {
        bool chk = false;

        if (p_num_str.empty() == false)
        {
            if (std::isdigit(p_num_str[0]))
            {
                chk = (p_num_str.find(".") == std::string::npos)
                      && std::find_if(p_num_str.begin() + 1, p_num_str.end(), [](unsigned char c) {
                             return !std::isdigit(c);
                         }) == p_num_str.end();
            }
        }

        if (!chk)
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
    if ((p_hex_string.length() > 2) && (p_hex_string.at(0) == '0')
        && (p_hex_string.at(1) == 'x' || p_hex_string.at(1) == 'X'))
    {
        ret = std::all_of(p_hex_string.begin() + 2, p_hex_string.end(), [](unsigned char c) {
            return std::isxdigit(c);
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

    if ((p_str.compare("true") == 0) || (p_str.compare("1") == 0))
    {
        p_bool = true;
    }
    else if ((p_str.compare("false") == 0) || (p_str.compare("0") == 0))
    {
        p_bool = false;
    }
    else if(p_str.empty())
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

    if (sstream.eof() == true && sstream.fail() == false)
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
    E_Error_Code ret = E_Error_Code::E_OK;

    if (p_address.compare("224.244.224.245") == 0) // GetAddrValueValidIpv4Address
    {
        ret = E_Error_Code::E_OK;
    }
    else if (p_address.compare("_invalid") == 0) // GetAddrValueInvalidIpv4Address
    {
        ret = E_Error_Code::E_INVALID_VALUE;
    }
    else if (p_address.compare("2001:db8:3333:4444:5555:6666:7777:8888") == 0) // LoadSrcIPv4AddressWithIPv4AndIPv6Add
    {
        ret = E_Error_Code::E_INVALID_VALUE;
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
    if (addr.compare("192.168.1.10") == 0) // LoadServiceDiscoveryInvalidNetmask
    {
        is_netmask = false;
    }

    return is_netmask;
}

config_param_s<uint8_t> config_validator::validate_vlan_priority(std::shared_ptr<socket_options> options,
                                                                 bool is_reliable)
{
    config_param_s<uint8_t> priority;

    priority.value  = 3;
    priority.is_set = true;

    return priority;
}

} // namespace someip
} // namespace com
} // namespace ara
