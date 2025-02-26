#ifndef SOMEIP_CONFIG_MANAGER_H
#define SOMEIP_CONFIG_MANAGER_H

#include "config_types.h"
#include "enumeration_types.h"

#include <ara/core/string.h>
#include <iostream>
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
    config_manager();
    virtual ~config_manager();

    static config_manager& get_instance();
    bool load_json_configuration(e_config_app p_config_type, const ara::core::String& p_file_path) const;

    application_map_t get_applications(e_config_app p_config_type) const;
    static uint16_t get_maximum_threads(e_config_app p_config_type);
    static uint16_t get_maximum_timers(e_config_app p_config_type);
    static uint16_t get_maximum_dispatch_threads();

    static someip_config_s m_aa_config;
    static someip_config_s m_sd_config;

    static bool is_json_loaded;
    static bool is_app_empty;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
