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
extern bool m_throw_exception;
class config_manager
{
public:
    config_manager()
    {
    }
    virtual ~config_manager()
    {
    }

    static config_manager& get_instance()
    {
        static config_manager the_manager;
        return the_manager;
    }

    service_instance_map_t get_services(e_config_app p_config_type) const
    {
        return services;
    }

    service_instance_map_t get_required_services(e_config_app p_config_type) const
    {
        if (m_throw_exception)
        {
            throw std::invalid_argument("Invalid Config");
        }
        return services;
    }

    service_instance_map_t services;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
