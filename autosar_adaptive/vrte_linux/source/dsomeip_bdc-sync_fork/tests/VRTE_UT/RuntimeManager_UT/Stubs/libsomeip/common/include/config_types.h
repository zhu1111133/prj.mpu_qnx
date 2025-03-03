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
struct application_s
{
    ara::core::String name = "";
};

using application_map_t = ara::core::Map<ara::core::String, std::shared_ptr<application_s>>;

// STRUCT[THREAD CONFIG]
struct thread_config_s
{
    uint16_t max_threads          = 0;
    uint16_t max_timers           = 0;
    uint16_t max_dispatchers      = 0;
    uint32_t dispatch_queue_limit = 0;
};

// STRUCT[SOMEIP CONFIGURATION]
using application_map_t = ara::core::Map<ara::core::String, std::shared_ptr<application_s>>;
struct someip_config_s
{
    application_map_t m_applications;
    thread_config_s m_thread_config;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
