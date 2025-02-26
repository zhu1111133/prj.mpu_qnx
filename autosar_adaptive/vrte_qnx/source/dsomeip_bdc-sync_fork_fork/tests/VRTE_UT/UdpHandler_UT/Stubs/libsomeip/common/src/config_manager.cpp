#include "config_manager.h"

namespace ara
{
namespace com
{
namespace someip
{

config_manager& config_manager::get_instance()
{
    static config_manager the_manager;
    return the_manager;
}

bool config_manager::get_multicast_loop(ara::com::someip::e_config_app config_type) const
{
    if (config_type == e_config_app::AA)
    {
        return m_aa_config->m_multicast_loop;
    }
    else
    {
        return m_sd_config->m_multicast_loop;
    }
}

socket_op_timeout_s config_manager::get_sd_sock_polling_timeout() const
{
    return m_sd_config->m_sock_polling_timeout;
}

socket_op_timeout_s config_manager::get_someip_sock_polling_timeout() const
{
    return m_aa_config->m_sock_polling_timeout;
}

uint32_t config_manager::get_monitor_link_state_period() const
{
    return m_sd_config->m_monitor_link_state_period;
}

} // namespace someip
} // namespace com
} // namespace ara
