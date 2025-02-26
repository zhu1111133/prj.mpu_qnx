#ifndef SOMEIP_CONFIGURATION_TYPES_H
#define SOMEIP_CONFIGURATION_TYPES_H

#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{

struct eventgroup_config_s
{
    eventgroup_id_t eventgroup_id;
};

struct service_instance_config_s
{
    service_id_t service_id;
    instance_id_t instance_id;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
