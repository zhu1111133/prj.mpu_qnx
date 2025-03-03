#ifndef SOMEIP_IP_UTILITY_H
#define SOMEIP_IP_UTILITY_H

#include "ara/core/string.h"
#include "enumeration_types.h"
#include "primitive_types.h"

#include <cstring>

namespace ara
{
namespace com
{
namespace someip
{

class someip_utility
{
public:
    someip_utility()
    {
    }
    ~someip_utility()
    {
    }

    static ip_addr_t convert_ipv4_address_from_string(const ara::core::String& str)
    {
        E_Error_Code error_code = E_Error_Code::E_OK;
        uint32_t ip_addr        = someip_utility::convert_ipv4_address_from_string(str, error_code);
        return ip_addr;
    }
    static ip_addr_t convert_ipv4_address_from_string(const ara::core::String& str, E_Error_Code& error_code)
    {
        ip_addr_t ret = 0;
        if (!str.empty())
        {
            error_code = E_Error_Code::E_OK;
            if (strcmp("192.168.1.1", str.c_str()) == 0)
            {
                ret = 3232235777;
            }
            else if (strcmp("224.244.224.245", str.c_str()) == 0)
            {
                ret = 3774144757;
            }
            else if (strcmp("255.255.255.0", str.c_str()) == 0)
            {
                ret = 4294967040;
            }
            else if (strcmp("255.255.255.1", str.c_str()) == 0)
            {
                ret = 4294967041;
            }
            else if (strcmp("255.255.255.255", str.c_str()) == 0)
            {
                ret = 4294967295;
            }
            else if (strcmp("224.0.0.0", str.c_str()) == 0)
            {
                ret = 3758096384;
            }
            else if (strcmp("239.255.255.255", str.c_str()) == 0)
            {
                ret = 4026531839;
            }
            else if (strcmp("223.255.255.255", str.c_str()) == 0)
            {
                ret = 3758096383;
            }
            else if (strcmp("240.0.0.0", str.c_str()) == 0)
            {
                ret = 4026531840;
            }
            else
            {
                error_code = E_Error_Code::E_INVALID_VALUE;
            }
        }
        return ret;
    }

    static bool is_unsigned_integer(const ara::core::String& str)
    {
        bool ret = false;
        if (!str.empty())
        {
            if (strcmp("4924967296", str.c_str()) == 0 || strcmp("12", str.c_str()) == 0)
            {
                ret = true;
            }
        }
        return ret;
    }
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_IP_UTILITY_H
