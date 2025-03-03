#ifndef SOMEIP_CONFIGURATION_TYPES_H
#define SOMEIP_CONFIGURATION_TYPES_H

#include "primitive_types.h"

#include <ara/core/map.h>
#include <ara/core/string.h>
#include <set>

namespace ara
{
namespace com
{
namespace someip
{
/* HELPER STRUCTURES */
// STRUCT[INITIAL FIND/OFFER SETTINGS]
struct initial_delay_s
{
    config_param_s<delay_t> minimum_delay{};
    config_param_s<delay_t> maximum_delay{};
    config_param_s<uint32_t> repetitions_base{};
    config_param_s<uint8_t> repetitions_max{};
};

// STRUCT[STATIC SD]
struct static_sd_config_s
{
    source_endpoint_s src_ip_addr{};
    ip_endpoint_t src_multicast_ip_addr{};
    ara::core::Vector<source_endpoint_s> dst_addresses{};
};

// STRUCT[KEEP ALIVE]
struct keep_alive_s
{
    bool enable = false;
};

// STRUCT[EVENTS]
struct event_config_s
{
    event_id_t event_id         = 0U;
    bool is_field               = false;
    bool is_reliable            = false;
    uint32_t tp_burst_size      = 0;
    uint16_t tp_max_segment_len = 0;
    config_param_s<uint32_t> tp_separation_time{};
    bool session_handling        = false;
    uint8_t accumulation_trigger = 0;
    config_param_s<uint32_t> accumulation_timeout{};
    e_serializer serializer{};
};

// STRUCT[EVENTGROUPS]
struct eventgroup_config_s
{
    // Common configuration members (services/required_services)
    /* RULECHECKER_comment(1, 12, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    eventgroup_id_t eventgroup_id{};

    // Unique configuration member (services)
    threshold_t multicast_threshold = 0U;
    std::pair<ara::core::String, port_t> multicast_endpoint{};
    std::set<event_id_t> events{};

    // Unique configuration member (required-services)
    response_delay_s request_delay{};
    config_param_s<ttl_t> ttl{};
    config_param_s<uint32_t> subscribe_retry_delay{};
    config_param_s<uint8_t> subscribe_retry_max{};
};

// STRUCT[METHODS]
struct method_config_s
{
    method_id_t method_id       = 0U;
    bool is_field               = false;
    bool is_reliable            = false;
    uint32_t tp_burst_size      = 0;
    uint16_t tp_max_segment_len = 0;
    config_param_s<uint32_t> tp_separation_time{};
    uint8_t accumulation_trigger = 0; // 0 or False is "Always" | 1 or True is "Never"
    config_param_s<uint32_t> accumulation_timeout{};
};

// STRUCT[SERVICES/REQUIRED SERVICES]
struct service_instance_config_s
{
    // Common configuration members (services/required_services)
    service_id_t service_id;
    instance_id_t instance_id;
    config_param_s<major_version_t> major_version;
    config_param_s<minor_version_t> minor_version;
    initial_delay_s initial_delay;
    config_param_s<ttl_t> ttl;
    source_endpoint_s src_ports;
    keep_alive_s keep_alive{};
    ara::core::Vector<ara::core::String> src_addresses;
    uint16_t accumulation_buffer_size;
    bool static_sd_enabled;
    static_sd_config_s static_sd_config;
    service_discovery_config_s sd_config;

    // temporary container
    std::set<event_id_t> evt_id_container;
    std::set<event_id_t> evt_id_exist_container;

    ara::core::Map<method_id_t, std::shared_ptr<method_config_s>> methods;
    ara::core::Map<eventgroup_id_t, std::shared_ptr<eventgroup_config_s>> eventgroups;

    // Unique configuration member (services)
    config_param_s<uint32_t> cyclic_offer_delay;
    response_delay_s response_delay;

    std::map<event_id_t, std::shared_ptr<event_config_s>> events;
};

struct so_value_s
{
    uint32_t rcv_buffer = 0;
    config_param_s<uint8_t> ipv4_ttl;
    config_param_s<uint8_t> priority;
};

// STRUCT[SOMEIP CONFIGURATION]
using service_instance_map_t = ara::core::Map<service_instance_t, std::shared_ptr<service_instance_config_s>>;
struct someip_config_s
{
    service_instance_map_t m_services{};
    ara::core::Map<so_addr_info, so_value_s> m_so_config;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
