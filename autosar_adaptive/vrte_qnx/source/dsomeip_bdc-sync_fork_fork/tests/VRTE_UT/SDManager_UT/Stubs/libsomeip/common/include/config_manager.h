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
    config_manager();
    virtual ~config_manager();

    static config_manager& get_instance();

    bool load_json_configuration(e_config_app p_config_type, const ara::core::String& p_file_path) const;
    config_param_s<delay_t> get_sd_required_init_min(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major);
    config_param_s<delay_t> get_sd_required_init_max(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major);
    config_param_s<uint32_t> get_sd_required_rep_base(service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major);
    config_param_s<uint8_t> get_sd_required_rep_max(service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major);
    config_param_s<ttl_t> get_sd_find_ttl(service_id_t service_id, instance_id_t instance_id, major_version_t major);
    ara::core::Vector<service_discovery_config_s> get_all_required_sd_cfg(service_id_t service_id,
                                                                          major_version_t major) const;
    ara::core::Vector<std::pair<ip_endpoint_t, ara::core::String>> get_all_sd_multicast_info() const;
    ara::core::Vector<eventgroup_id_t> get_service_eventgroup_id(e_config_app p_config_type,
                                                                 service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major);
    ara::core::Vector<eventgroup_id_t> get_required_eventgroup_id(e_config_app p_config_type,
                                                                  service_id_t service_id,
                                                                  instance_id_t instance_id,
                                                                  major_version_t major);
    std::shared_ptr<service_instance_config_s> get_service(e_config_app p_config_type,
                                                           service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major,
                                                           bool is_req_svc = false);
    std::shared_ptr<service_instance_config_s> get_required_service(e_config_app p_config_type,
                                                                    service_id_t service_id,
                                                                    instance_id_t instance_id,
                                                                    major_version_t major);
    std::shared_ptr<eventgroup_config_s> get_services_eventgroup(e_config_app p_config_type,
                                                                 service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major,
                                                                 eventgroup_id_t eventgroup_id) const;
    std::shared_ptr<eventgroup_config_s> get_required_eventgroup(e_config_app p_config_type,
                                                                 service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major,
                                                                 eventgroup_id_t eventgroup_id) const;

    uint8_t get_maximum_threads(e_config_app p_config_type) const;
    uint8_t get_maximum_timers(e_config_app p_config_type) const;

    std::shared_ptr<ara::com::someip::someip_config_s> m_aa_config;
    std::shared_ptr<ara::com::someip::someip_config_s> m_sd_config;
    bool m_initialized;
    ara::core::String m_src_addr;
    port_t m_tcp_port;
    port_t m_udp_port;
    ara::core::String m_ipv4_addr;
    uint16_t m_port;
    service_discovery_config_s m_someip_sd_config;

    std::shared_ptr<eventgroup_config_s> m_services_eventgroup;
    std::shared_ptr<eventgroup_config_s> m_required_eventgroup;
    ara::com::someip::vlans_element_s vlan_element;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
