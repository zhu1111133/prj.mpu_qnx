#ifndef SOMEIP_CONFIGURATION_TYPES_H
#define SOMEIP_CONFIGURATION_TYPES_H

#include "primitive_types.h"

#include <ara/core/map.h>
#include <ara/core/string.h>

namespace ara
{
namespace com
{
namespace someip
{
struct so_value_s
{
    uint32_t rcv_buffer = 0;
    config_param_s<uint8_t> ipv4_ttl;
    config_param_s<uint8_t> priority;
};

struct someip_config_s
{
    ara::core::Map<so_addr_info, so_value_s> m_so_config;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
