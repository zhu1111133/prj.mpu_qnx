#ifndef SOMEIP_CONFIGURATION_TYPES_H
#define SOMEIP_CONFIGURATION_TYPES_H

#include "defines.h"
#include "enumeration_types.h"
#include "primitive_types.h"

#include <ara/core/map.h>
#include <ara/core/string.h>
#include <set>
#include <stdint.h>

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
    config_param_s<delay_t> minimum_delay;
    config_param_s<delay_t> maximum_delay;
    config_param_s<uint32_t> repetitions_base;
    config_param_s<uint8_t> repetitions_max;
};

// STRUCT[STATIC SD]
struct static_sd_config_s
{
    source_endpoint_s src_ip_addr;
    ip_endpoint_t src_multicast_ip_addr;
    ara::core::Vector<source_endpoint_s> dst_addresses;
};

// STRUCT[KEEP ALIVE]
struct keep_alive_s
{
    uint16_t interval   = 0U;
    uint16_t probes_max = 0U;
    bool enable         = false;
    uint16_t time       = 0U;
};


/* JSON PARAMETER LIST PARENT STRUCTURES */
// STRUCT[RECEIVED-TP]
struct received_tp_s
{
    uint32_t rx_max_buffer_size          = 0;
    bool cancel_overlapped_data_flag     = false;
    uint32_t segmented_data_wait_timeout = 0;
};

// STRUCT[APPLICATIONS]
using client_def_map_t
    = ara::core::Map<std::tuple<service_id_t, instance_id_t, major_version_t>, ara::core::Map<method_id_t, client_id_t>>;
struct application_s
{
    ara::core::String name = "";
    client_def_map_t client_ids;
};

// STRUCT[EVENTS]
struct event_config_s
{
    event_id_t event_id;
    bool is_field               = false;
    bool is_reliable            = false;
    uint32_t tp_burst_size      = 0;
    uint16_t tp_max_segment_len = 0;
    config_param_s<uint32_t> tp_separation_time;
    bool session_handling;
    uint8_t accumulation_trigger = 0;
    config_param_s<uint32_t> accumulation_timeout;
    e_serializer serializer;
};

// STRUCT[EVENTGROUPS]
struct eventgroup_config_s
{
    // Common configuration members (services/required_services)
    eventgroup_id_t eventgroup_id;

    // Unique configuration member (services)
    threshold_t multicast_threshold;
    std::pair<ara::core::String, port_t> multicast_endpoint;
    std::set<event_id_t> events;

    // Unique configuration member (required-services)
    response_delay_s request_delay;
    config_param_s<ttl_t> ttl;
    config_param_s<uint32_t> subscribe_retry_delay;
    config_param_s<uint8_t> subscribe_retry_max;
};

// STRUCT[METHODS]
struct method_config_s
{
    method_id_t method_id;
    bool is_field               = false;
    bool is_reliable            = false;
    uint16_t tp_max_segment_len = 0;
    config_param_s<uint32_t> tp_separation_time;
    uint8_t accumulation_trigger = 0; // 0 or False is "Always" | 1 or True is "Never"
    config_param_s<uint32_t> accumulation_timeout;
};

struct vlans_element_s
{
    ara::core::String src_address;
    config_param_s<uint8_t> src_ipv4_address_priority{};
    keep_alive_s keep_alive{};
    source_endpoint_s src_ports{};
    config_param_s<uint8_t> src_reliable_port_priority{};
    config_param_s<uint8_t> src_unreliable_port_priority{};
    uint16_t accumulation_buffer_size = 0U;
    config_param_s<uint8_t> sd_priority{};
    service_discovery_config_s sd_config{};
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
    ara::core::Vector<vlans_element_s> vlans{};
    bool static_sd_enabled;
    static_sd_config_s static_sd_config;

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

// STRUCT[THREAD CONFIG]
struct thread_config_s
{
    uint8_t max_threads           = 0;
    uint8_t max_timers            = 0;
    uint8_t max_dispatchers       = 0;
    uint32_t dispatch_queue_limit = 0;
};

// STRUCT[SOCKET CONFIG VALUE]
struct so_value_s
{
};

// STRUCT[SOCKET OPTIONS VALUE]
struct socket_options
{
};

// STRUCT[SOMEIP CONFIGURATION]
using application_map_t      = ara::core::Map<ara::core::String, std::shared_ptr<application_s>>;
using service_instance_map_t = ara::core::Map<service_instance_t, std::shared_ptr<service_instance_config_s>>;
struct someip_config_s
{
    application_map_t m_applications;
    service_instance_map_t m_services;
    service_instance_map_t m_required_services;
    uint32_t tx_max_buffer_size;
    config_param_s<uint32_t> m_sd_collection_timeout;

    received_tp_s m_udp_config;
    ara::core::Map<so_addr_info, so_value_s> m_so_config;
    thread_config_s m_thread_config;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
