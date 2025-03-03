#ifndef SOMEIP_LIB_SD_TX_OFFER_H
#define SOMEIP_LIB_SD_TX_OFFER_H

#include "ara/core/string.h"
#include "primitive_types.h"
#include "sd_defines.h"
#include <atomic>

namespace ara
{
namespace com
{
namespace someip
{
extern bool m_stop_offer_service_invoked;
extern bool m_start_offer_service_invoked;

using send_offer_service_cbk_t = std::function<
    void(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver, minor_version_t minor_ver)>;

class tx_offer_service : public std::enable_shared_from_this<tx_offer_service>
{
public:
    tx_offer_service()
    {
        m_is_state_machine_started = false;
    }
    tx_offer_service(const ara::core::String& server_app_name,
                     service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major_ver,
                     minor_version_t minor_ver)
        : m_service_id(service_id),
          m_instance_id(instance_id),
          m_major_version(major_ver),
          m_minor_version(minor_ver)
    {
        m_is_state_machine_started = false;
    }
    ~tx_offer_service()
    {
    }
    void set_state_handling_cfg(const state_handling_cfg_s& state_handling_cfg)
    {
    }
    void set_cyclic_delay(config_param_s<uint32_t> delay)
    {
    }
    void set_resp_delay_min(config_param_s<delay_t> delay_min)
    {
        m_resp_delay_min = delay_min;
    }
    void set_resp_delay_max(config_param_s<delay_t> delay_max)
    {
        m_resp_delay_max = delay_max;
    }
    void set_sd_endpoint_cfg(const service_discovery_config_s& sd_endpoint_cfg)
    {
    }
    void set_eventgroup_list(const ara::core::Vector<eventgroup_id_t>& eventgroup_list)
    {
        m_eventgroup_list = eventgroup_list;
    }

    service_id_t get_service_id()
    {
        return m_service_id;
    }
    instance_id_t get_instance_id()
    {
        return m_instance_id;
    }
    major_version_t get_major_ver()
    {
        return m_major_version;
    }
    minor_version_t get_minor_ver()
    {
        return m_minor_version;
    }
    config_param_s<delay_t> get_resp_delay_min()
    {
        return m_resp_delay_min;
    }
    config_param_s<delay_t> get_resp_delay_max()
    {
        return m_resp_delay_max;
    }
    ara::core::String get_sd_src_ipv4_addr()
    {
        ara::core::String value;
        return value;
    }
    ara::core::String get_sd_dst_ipv4_multicast_addr()
    {
        ara::core::String value;
        return value;
    }
    uint16_t get_sd_port()
    {
        uint16_t value{0};
        return value;
    }
    ara::core::Vector<eventgroup_id_t> get_eventgroup_list()
    {
        return m_eventgroup_list;
    }
    ara::core::String get_server_app_name()
    {
        ara::core::String value;
        return value;
    }

    void start_offer_service()
    {
        m_is_state_machine_started = true;
        m_start_offer_service_invoked = true;
    }
    void stop_offer_service()
    {
        m_is_state_machine_started   = false;
        m_stop_offer_service_invoked = true;
    }
    void set_send_offer_service_cbk(const send_offer_service_cbk_t& callback)
    {
    }

    void resume_state_machine()
    {
        m_is_state_machine_started = true;
    }

    bool is_state_machine_started()
    {
        return m_is_state_machine_started;
    }
    
    std::atomic <bool> m_is_state_machine_started;
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_version;
    minor_version_t m_minor_version;

    ara::core::Vector<eventgroup_id_t> m_eventgroup_list;

    config_param_s<delay_t> m_resp_delay_min, m_resp_delay_max;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_TX_OFFER_H
