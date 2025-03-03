#ifndef SOMEIP_IP_UTILITY_H
#define SOMEIP_IP_UTILITY_H

#include "ara/core/string.h"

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
        ip_addr_t value{0};
        return value;
    }

    static ara::core::String convert_ipv4_addr_to_string(ip_addr_t addr)
    {
        ara::core::String value;
        return value;
    }
    static uint32_t get_random_num(uint32_t min, uint32_t max)
    {
        uint32_t value{0};

        value = (min + max) / 2;

        return value;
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
