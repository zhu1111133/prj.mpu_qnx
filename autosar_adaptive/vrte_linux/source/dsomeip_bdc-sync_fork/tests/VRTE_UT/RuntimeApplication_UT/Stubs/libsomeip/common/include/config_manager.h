#ifndef SOMEIP_CONFIG_MANAGER_H
#define SOMEIP_CONFIG_MANAGER_H

#include "config_types.h"
#include "enumeration_types.h"

namespace ara
{
namespace com
{
namespace someip
{
class config_manager
{
public:
    config_manager();
    virtual ~config_manager();

    static config_manager& get_instance();

    static uint16_t get_maximum_threads(e_config_app p_config_type);
    static uint16_t get_maximum_timers(e_config_app p_config_type);
    static uint16_t get_maximum_dispatch_threads();
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
