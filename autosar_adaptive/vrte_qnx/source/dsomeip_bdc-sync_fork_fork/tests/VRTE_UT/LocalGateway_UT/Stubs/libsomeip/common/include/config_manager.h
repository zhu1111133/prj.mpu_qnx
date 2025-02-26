#ifndef SOMEIP_CONFIG_MANAGER_H
#define SOMEIP_CONFIG_MANAGER_H

#include "config_types.h"
#include "enumeration_types.h"

#include <ara/core/string.h>
#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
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

    application_map_t get_applications(e_config_app p_config_type) const
    {
        return ((e_config_app::SD == p_config_type) ? m_sd_config.m_applications : m_aa_config.m_applications);
    }

    static someip_config_s m_aa_config;
    static someip_config_s m_sd_config;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
