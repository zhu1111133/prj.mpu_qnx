#ifndef SOMEIP_IP_UTILITY_H
#define SOMEIP_IP_UTILITY_H

#include "ara/core/string.h"
#include "enumeration_types.h"
#include "primitive_types.h"
#include <algorithm>
#include <ara/core/vector.h>
#include <random>
#include <sstream>

namespace ara
{
namespace com
{
namespace someip
{
class someip_utility
{
public:
    static ara::core::String convert_ipv4_addr_to_string(ip_addr_t addr)
    {
        std::stringstream sstream;
        sstream << "";
        return sstream.str();
    }
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_IP_UTILITY_H
