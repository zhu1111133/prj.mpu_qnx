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
    static ip_addr_t convert_ipv4_address_from_string(const ara::core::String&)
    {
        return 0;
    }

    static ip_addr_t convert_ipv4_address_from_string(const ara::core::String&, E_Error_Code&)
    {
        return 0;
    }

    static ara::core::String convert_ipv4_addr_to_string(ip_addr_t addr)
    {
        std::stringstream sstream;
        sstream << ((addr & 0xFF000000) >> 24) << "." << ((addr & 0x00FF0000) >> 16) << "."
                << ((addr & 0x0000FF00) >> 8) << "." << (addr & 0x000000FF);
        return sstream.str();
    }

    static uint32_t get_random_num(uint32_t, uint32_t)
    {
        return 0;
    }

    static bool is_unsigned_integer(const ara::core::String&)
    {
        return false;
    }

    static uint32_t get_uint32_value(const ara::core::Vector<uint8_t>&, uint32_t)
    {
        return 0;
    }
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_IP_UTILITY_H
