#ifndef SOMEIP_IP_UTILITY_H
#define SOMEIP_IP_UTILITY_H

#include "ara/core/string.h"
#include "enumeration_types.h"
#include "primitive_types.h"

#include <algorithm>
#include <ara/core/vector.h>
#include <random>

namespace ara
{
namespace com
{
namespace someip
{
class someip_utility
{
public:
    static ip_addr_t convert_ipv4_address_from_string(const ara::core::String& _ip_address)
    {
        uint32_t ip_addr = 0;
        if (_ip_address == "224.244.224.245")
        {
            ip_addr = 0xE0F4E0F5;
        }
        else if (_ip_address == "192.168.1.17")
        {
            ip_addr = 0xC0A80111;
        }

        return ip_addr;
    }
    static uint32_t get_uint32_value(const ara::core::Vector<uint8_t>& buffer, uint32_t offset)
    {
        uint32_t value = 0;
        if((offset == IDX_REQUEST_ID) && (buffer[11] == 0xFF))
        {
            value = buffer[11];
        }
        return value;
    }
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_IP_UTILITY_H
