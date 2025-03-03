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
    std::shared_ptr<ara::com::someip::someip_config_s> m_aa_config = std::make_shared<ara::com::someip::someip_config_s>();
    std::shared_ptr<ara::com::someip::someip_config_s> m_sd_config = std::make_shared<ara::com::someip::someip_config_s>();

    std::shared_ptr<service_instance_config_s> get_service(e_config_app p_config_type,
                                                           service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major,
                                                           bool is_req_svc = false);

    socket_op_timeout_s get_sd_sock_polling_timeout() const;
    socket_op_timeout_s get_someip_sock_polling_timeout() const;
    uint32_t get_monitor_link_state_period() const;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
