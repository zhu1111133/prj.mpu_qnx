#ifndef SOMEIP_CONFIGURATION_TYPES_H
#define SOMEIP_CONFIGURATION_TYPES_H

#include "primitive_types.h"

#include <ara/core/map.h>
#include <set>

namespace ara
{
namespace com
{
namespace someip
{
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

// STRUCT[SERVICES/REQUIRED SERVICES]
struct service_instance_config_s
{
    // Common configuration members (services/required_services)
    service_id_t service_id;
    instance_id_t instance_id;
    config_param_s<major_version_t> major_version;
    config_param_s<minor_version_t> minor_version;
    service_discovery_config_s sd_config;

    ara::core::Map<eventgroup_id_t, std::shared_ptr<eventgroup_config_s>> eventgroups;
};

using service_instance_map_t = ara::core::Map<service_instance_t, std::shared_ptr<service_instance_config_s>>;

} // namespace someip
} // namespace com
} // namespace ara

#endif
