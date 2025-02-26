#ifndef SOMEIP_LIB_SD_TX_FIND_H
#define SOMEIP_LIB_SD_TX_FIND_H

#include "primitive_types.h"
#include "sd_defines.h"
#include <atomic>

namespace ara
{
namespace com
{
namespace someip
{
extern bool m_start_find_service_invoked;
extern bool m_stop_find_service_invoked;
using find_service_cbk_t = std::function<
    void(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver, minor_version_t minor_ver)>;

class tx_find_service : public std::enable_shared_from_this<tx_find_service>
{
public:
    tx_find_service()
    {
        m_is_state_machine_started = false;
    }
    tx_find_service(service_id_t service_id,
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
    ~tx_find_service()
    {
    }

    void set_sd_endpoint_cfg_list(const ara::core::Vector<service_discovery_config_s>& sd_endpoint_cfg_list)
    {
    }
    void set_state_handling_cfg(const state_handling_cfg_s& state_handling_cfg)
    {
    }
    void set_find_ttl(config_param_s<ttl_t> find_ttl)
    {
    }
    void add_to_client_list(const ara::core::String& client_name)
    {
        m_client_list.emplace_back(client_name);
    }
    void set_server_endpoint(const ip_endpoint_t& server_endpoint)
    {
        m_server_endpoint = server_endpoint;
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
    config_param_s<ttl_t> get_find_ttl()
    {
        config_param_s<ttl_t> value;
        return value;
    }
    ara::core::Vector<service_discovery_config_s> get_sd_endpoint_list()
    {
        return m_sd_endpoint_list;
    }
    ara::core::Vector<ara::core::String> get_client_list()
    {
        return m_client_list;
    }
    size_t get_client_count()
    {
        return m_client_list.size();
    }
    ip_endpoint_t get_server_endpoint()
    {
        return m_server_endpoint;
    }

    void start_find_service()
    {
        m_is_state_machine_started = true;
        m_start_find_service_invoked = true;
    }
    void stop_find_service()
    {
        m_is_state_machine_started  = false;
        m_stop_find_service_invoked = true;
    }
    void resume_state_machine()
    {
        m_is_state_machine_started = true;
    }
    void find_service_seen()
    {
        stop_find_service();
    }
    void set_send_find_service_cbk(const find_service_cbk_t& callback)
    {
    }
    void set_find_ttl_expire_cbk(const find_service_cbk_t& callback)
    {
    }

    bool del_from_client_list(const ara::core::String& client_name)
    {
        bool is_removed = false;
        for (auto it = m_client_list.begin(); it != m_client_list.end(); ++it)
        {
            if (*it == client_name)
            {
                m_client_list.erase(it);
                m_client_list.shrink_to_fit();
                is_removed = true;
                break;
            }
        }

        return is_removed;
    }

    bool is_state_machine_started()
    {
        return m_is_state_machine_started;
    }
private:
    std::atomic <bool> m_is_state_machine_started;
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_version;
    minor_version_t m_minor_version;

    ip_endpoint_t m_server_endpoint;
    ara::core::Vector<ara::core::String> m_client_list;
    ara::core::Vector<service_discovery_config_s> m_sd_endpoint_list;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_TX_FIND_H
