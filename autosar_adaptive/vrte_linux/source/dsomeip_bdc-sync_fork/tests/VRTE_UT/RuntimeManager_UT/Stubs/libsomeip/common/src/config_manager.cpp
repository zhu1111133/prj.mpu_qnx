#include "config_manager.h"

namespace ara
{
namespace com
{
namespace someip
{
someip_config_s config_manager::m_aa_config;
someip_config_s config_manager::m_sd_config;

bool config_manager::is_json_loaded;
bool config_manager::is_app_empty;

/**
 * \brief Constructor
 */
config_manager::config_manager()
{
}

/**
 * \brief Destructor
 */
config_manager::~config_manager()
{
}

/**
 * \brief Gets instance of config_manager class
 * \return instance of config_manager class
 */
config_manager& config_manager::get_instance()
{
    static config_manager the_manager;

    return the_manager;
}

bool config_manager::load_json_configuration(e_config_app p_config_type, const ara::core::String& p_file_path) const
{
    return is_json_loaded;
}

application_map_t config_manager::get_applications(e_config_app p_config_type) const
{
    application_map_t applications;

    if (!is_app_empty)
    {
        applications["app1"] = std::make_shared<application_s>();
        applications["app2"] = std::make_shared<application_s>();

        applications["app1"]->name = "app1";
        applications["app2"]->name = "app2";
    }

    return applications;
}

uint16_t config_manager::get_maximum_threads(e_config_app p_config_type)
{
    return 1;
}

uint16_t config_manager::get_maximum_timers(e_config_app p_config_type)
{
    return 1;
}

uint16_t config_manager::get_maximum_dispatch_threads()
{
    return 1;
}

} // namespace someip
} // namespace com
} // namespace ara
