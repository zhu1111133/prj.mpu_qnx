#ifndef SOMEIP_IP_UTILITY_H
#define SOMEIP_IP_UTILITY_H

#include "ara/core/string.h"
#include "primitive_types.h"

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
        uint32_t ip_addr(0);

        ara::core::String ip_address1{"192.168.1.10"};
        ara::core::String ip_address2{"224.244.224.245"};
        if (_ip_address == ip_address1)
        {
            ip_addr = 0xC0A8010A;
        }
        else if (_ip_address == ip_address2)
        {
            ip_addr = 0xE0F4E0F5;
        }

        return ip_addr;
    }

    static ara::core::String convert_ipv4_addr_to_string(ip_addr_t addr)
    {
        ara::core::String str;
        return str;
    }

    static uint32_t get_uint32_value(const ara::core::Vector<uint8_t>& buffer, uint32_t offset)
    {
        uint32_t value = 0;

        if (buffer.size() > (((size_t)offset) + 3))
        {
            value = buffer[offset] << 24 | buffer[offset + 1] << 16 | buffer[offset + 2] << 8 | buffer[offset + 3];
        }

        return value;
    }
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_IP_UTILITY_H
