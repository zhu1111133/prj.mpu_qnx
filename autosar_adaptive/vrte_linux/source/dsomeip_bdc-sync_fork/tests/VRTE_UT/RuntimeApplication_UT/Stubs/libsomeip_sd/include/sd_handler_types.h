#ifndef SOMEIP_SD_HANDLER_TYPES_H
#define SOMEIP_SD_HANDLER_TYPES_H

#include "primitive_types.h"
#include "enumeration_types.h"
#include "ara/core/map.h"

#include <functional>

namespace ara
{
namespace com
{
namespace someip
{
using sd_availability_handler_t = std::function<void(service_id_t,
                                                     instance_id_t,
                                                     major_version_t,
                                                     minor_version_t,
                                                     const ara::core::Map<protocol_type, endpoint_t>&,
                                                     bool,
                                                     bool,
                                                     bool,
                                                     e_availability_status)>;
using sd_subscription_handler_t = std::function<
    void(service_id_t, instance_id_t, major_version_t, eventgroup_id_t, const endpoint_t&, bool, bool, bool, bool)>;
using sd_subscriber_handler_t = std::function<void(service_id_t,
                                                   instance_id_t,
                                                   major_version_t,
                                                   eventgroup_id_t,
                                                   ara::core::Map<protocol_type, endpoint_t>,
                                                   uint8_t,
                                                   bool,
                                                   bool,
                                                   bool,
                                                   bool)>;
using sd_tcp_state_handler_t  = std::function<
    void(service_id_t, instance_id_t, major_version_t, eventgroup_id_t, ara::core::Map<protocol_type, endpoint_t>, bool&)>;

} // namespace someip
} // namespace com
} // namespace ara

#endif
