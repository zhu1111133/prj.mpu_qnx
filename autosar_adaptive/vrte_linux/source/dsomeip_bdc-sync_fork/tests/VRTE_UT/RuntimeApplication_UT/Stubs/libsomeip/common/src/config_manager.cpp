#include "config_manager.h"

namespace ara
{
namespace com
{
namespace someip
{

config_manager::config_manager()
{
}

config_manager::~config_manager()
{
}

config_manager& config_manager::get_instance()
{
    static config_manager the_manager;

    return the_manager;
}

uint16_t config_manager::get_maximum_threads(e_config_app p_config_type)
{
    return 0;
}

uint16_t config_manager::get_maximum_timers(e_config_app p_config_type)
{
    return 0;
}

uint16_t config_manager::get_maximum_dispatch_threads()
{
    return 0;
}

} // namespace someip
} // namespace com
} // namespace ara
