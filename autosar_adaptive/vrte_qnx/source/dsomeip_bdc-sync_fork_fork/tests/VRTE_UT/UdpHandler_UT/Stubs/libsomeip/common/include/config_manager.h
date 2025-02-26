#ifndef SOMEIP_CONFIG_MANAGER_H
#define SOMEIP_CONFIG_MANAGER_H

#include "config_types.h"

namespace ara
{
namespace com
{
namespace someip
{
class config_manager
{

public:
    static config_manager& get_instance();
    bool get_multicast_loop(ara::com::someip::e_config_app config_type) const;
    socket_op_timeout_s get_sd_sock_polling_timeout() const;
    socket_op_timeout_s get_someip_sock_polling_timeout() const;
    uint32_t get_monitor_link_state_period() const;

    std::shared_ptr<ara::com::someip::someip_config_s> m_aa_config = std::make_shared<ara::com::someip::someip_config_s>();
    std::shared_ptr<ara::com::someip::someip_config_s> m_sd_config = std::make_shared<ara::com::someip::someip_config_s>();
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
