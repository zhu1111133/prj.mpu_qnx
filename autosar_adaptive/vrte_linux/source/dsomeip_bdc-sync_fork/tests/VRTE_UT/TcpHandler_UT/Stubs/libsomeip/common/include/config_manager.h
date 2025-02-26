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
    std::shared_ptr<ara::com::someip::someip_config_s> m_aa_config
        = std::make_shared<ara::com::someip::someip_config_s>();

    std::shared_ptr<service_instance_config_s> get_service(e_config_app p_config_type,
                                                           service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major,
                                                           bool is_req_svc = false);
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
