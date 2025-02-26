#include "config_manager.h"

namespace ara
{
namespace com
{
namespace someip
{
config_manager::config_manager()
    : m_aa_config(std::make_shared<someip_config_s>()), m_sd_config(std::make_shared<someip_config_s>())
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

bool config_manager::load_json_configuration(e_config_app /*p_config_type*/,
                                             const ara::core::String& /*p_file_path*/) const
{
    return m_initialized;
}

config_param_s<delay_t> config_manager::get_sd_required_init_min(service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major)
{
    config_param_s<delay_t> value;
    return value;
}

config_param_s<delay_t> config_manager::get_sd_required_init_max(service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major)
{
    config_param_s<delay_t> value;
    return value;
}

config_param_s<uint32_t> config_manager::get_sd_required_rep_base(service_id_t service_id,
                                                                  instance_id_t instance_id,
                                                                  major_version_t major)
{
    config_param_s<uint32_t> value;
    return value;
}

config_param_s<uint8_t> config_manager::get_sd_required_rep_max(service_id_t service_id,
                                                                instance_id_t instance_id,
                                                                major_version_t major)
{
    config_param_s<uint8_t> value;
    return value;
}

config_param_s<ttl_t> config_manager::get_sd_find_ttl(service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major)
{
    config_param_s<ttl_t> value;
    return value;
}

ara::core::Vector<service_discovery_config_s> config_manager::get_all_required_sd_cfg(service_id_t service_id,
                                                                                      major_version_t major) const
{
    ara::core::Vector<service_discovery_config_s> value;
    value.emplace_back(m_someip_sd_config);
    return value;
}

ara::core::Vector<std::pair<ip_endpoint_t, ara::core::String>> config_manager::get_all_sd_multicast_info() const
{
    ara::core::Vector<std::pair<ip_endpoint_t, ara::core::String>> mcast_list;

    for (const auto& svc : m_sd_config->m_services)
    {
        mcast_list.emplace_back(std::make_pair(svc.second->vlans[0].sd_config.dst_ipv4_multicast_address,
                                               svc.second->vlans[0].sd_config.port),
                                svc.second->vlans[0].sd_config.src_ipv4_address);
    }

    return mcast_list;
}

ara::core::Vector<eventgroup_id_t> config_manager::get_service_eventgroup_id(e_config_app p_config_type,
                                                                             service_id_t service_id,
                                                                             instance_id_t instance_id,
                                                                             major_version_t major)
{
    ara::core::Vector<eventgroup_id_t> value;
    return value;
}

ara::core::Vector<eventgroup_id_t> config_manager::get_required_eventgroup_id(e_config_app p_config_type,
                                                                              service_id_t service_id,
                                                                              instance_id_t instance_id,
                                                                              major_version_t major)
{
    ara::core::Vector<eventgroup_id_t> value;
    return value;
}

std::shared_ptr<service_instance_config_s> config_manager::get_service(e_config_app p_config_type,
                                                                       service_id_t service_id,
                                                                       instance_id_t instance_id,
                                                                       major_version_t major,
                                                                       bool is_req_svc)
{
    std::shared_ptr<service_instance_config_s> value;
    if (service_id == 0)
    {
        value = nullptr;
    }
    else
    {
        value = std::make_shared<service_instance_config_s>();
        value->vlans.push_back(vlan_element);
        value->vlans[0].src_address                = m_src_addr;
        value->vlans[0].src_ports.udp_port         = m_udp_port;
        value->vlans[0].src_ports.tcp_port         = m_tcp_port;
        value->vlans[0].sd_config.src_ipv4_address = m_ipv4_addr;
        value->vlans[0].sd_config.port             = m_port;
    }
    return value;
}

std::shared_ptr<service_instance_config_s> config_manager::get_required_service(e_config_app p_config_type,
                                                                                service_id_t service_id,
                                                                                instance_id_t instance_id,
                                                                                major_version_t major)
{
    std::shared_ptr<service_instance_config_s> value = nullptr;
    auto& cfg                                        = (e_config_app::SD == p_config_type ? m_sd_config : m_aa_config);
    const ara::core::String& config_type             = (e_config_app::SD == p_config_type ? "SD" : "AA");

    auto it_service = cfg->m_required_services.find(service_instance_t{service_id, instance_id, major});
    if (it_service != cfg->m_required_services.end())
    {
        value = std::make_shared<service_instance_config_s>();
        value->vlans.push_back(vlan_element);
        value->vlans[0].src_address                = m_src_addr;
        value->vlans[0].src_ports.udp_port         = m_udp_port;
        value->vlans[0].src_ports.tcp_port         = m_tcp_port;
        value->vlans[0].sd_config.src_ipv4_address = m_ipv4_addr;
        value->vlans[0].sd_config.port             = m_port;
    }

    return value;
}

std::shared_ptr<eventgroup_config_s> config_manager::get_services_eventgroup(e_config_app p_config_type,
                                                                             service_id_t service_id,
                                                                             instance_id_t instance_id,
                                                                             major_version_t major,
                                                                             eventgroup_id_t eventgroup_id) const
{
    return m_services_eventgroup;
}

std::shared_ptr<eventgroup_config_s> config_manager::get_required_eventgroup(e_config_app p_config_type,
                                                                             service_id_t service_id,
                                                                             instance_id_t instance_id,
                                                                             major_version_t major,
                                                                             eventgroup_id_t eventgroup_id) const
{
    return m_required_eventgroup;
}

uint8_t config_manager::get_maximum_threads(e_config_app p_config_type) const
{
    return m_sd_config->m_thread_config.max_threads;
}

uint8_t config_manager::get_maximum_timers(e_config_app p_config_type) const
{
    return m_sd_config->m_thread_config.max_timers;
}

} // namespace someip
} // namespace com
} // namespace ara
