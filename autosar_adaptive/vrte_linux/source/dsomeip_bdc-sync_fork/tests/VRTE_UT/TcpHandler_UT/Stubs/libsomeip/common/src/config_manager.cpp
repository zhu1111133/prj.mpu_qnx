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

std::shared_ptr<service_instance_config_s> config_manager::get_service(e_config_app p_config_type,
                                                                       service_id_t service_id,
                                                                       instance_id_t instance_id,
                                                                       major_version_t major,
                                                                       bool is_req_svc)
{
    auto it_service = m_aa_config->m_services.find(service_instance_t{service_id, instance_id, major});
    if (it_service != m_aa_config->m_services.end())
    {
        return it_service->second;
    }
    else
    {
        return nullptr;
    }
}

} // namespace someip
} // namespace com
} // namespace ara
