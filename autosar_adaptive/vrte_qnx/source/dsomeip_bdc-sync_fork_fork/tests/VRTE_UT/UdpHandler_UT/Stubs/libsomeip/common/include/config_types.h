#ifndef SOMEIP_CONFIGURATION_TYPES_H
#define SOMEIP_CONFIGURATION_TYPES_H

#include "primitive_types.h"

#include <ara/core/map.h>
#include <ara/core/string.h>
#include <chrono>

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

using clock = std::chrono::steady_clock;
struct socket_op_poll_t {
    clock::time_point end;
    std::chrono::milliseconds poll_period{};
};
struct socket_op_timeout_s
{
    std::chrono::milliseconds timeout{};
    std::chrono::milliseconds poll_period{};
    operator socket_op_poll_t() {
        return {clock::now() + timeout, poll_period};
    }
};

struct someip_config_s
{
    ara::core::Map<so_addr_info, so_value_s> m_so_config;
    bool m_multicast_loop{};
    socket_op_timeout_s m_sock_polling_timeout{};
    uint32_t m_monitor_link_state_period{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
