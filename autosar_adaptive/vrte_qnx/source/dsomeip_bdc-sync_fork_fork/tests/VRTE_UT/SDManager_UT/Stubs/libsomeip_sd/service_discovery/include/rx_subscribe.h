#ifndef SOMEIP_LIB_SD_RX_SUBSCRIBE_H
#define SOMEIP_LIB_SD_RX_SUBSCRIBE_H

#include "sd_defines.h"

#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
using option_ptr_t = std::shared_ptr<option_impl>;
using option_arr_t = ara::core::Vector<option_ptr_t>;

extern bool m_stop_server_subscribe_ttl_timer_invoked;

struct remote_subscriber_s
{
    uint32_t counter;
    e_subscriber_state state;
    uint32_t server_ttl;
    event_endpoint_s event_endpoint;
    ip_endpoint_t src_endpoint;
    ip_endpoint_t dst_endpoint;
    option_arr_t ipv4_options;
    bool should_invoke_callback = false;
    bool init_requested_flag = true;
    ara::core::String server_app_name;
};

using rx_subscribe_cbk_t        = std::function<void(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major,
                                              eventgroup_id_t eventgroup_id,
                                              event_endpoint_s event_endpoint)>;
using remote_subscribers_list_t = ara::core::Vector<std::shared_ptr<remote_subscriber_s>>;

class rx_subscribe : public std::enable_shared_from_this<rx_subscribe>
{
public:
    rx_subscribe()
    {
    }
    rx_subscribe(service_id_t service_id, instance_id_t instance_id, eventgroup_id_t eventgroup_id, major_version_t major_ver)
        : m_service_id(service_id),
          m_instance_id(instance_id),
          m_eventgroup_id(eventgroup_id),
          m_major_version(major_ver),
          m_server_subscribe_ttl_timer_started(false)
    {
    }
    ~rx_subscribe()
    {
    }

    void set_rx_subscribe_callback(const rx_subscribe_cbk_t& cbk)
    {
    }

    service_id_t get_service_id()
    {
        return m_service_id;
    }
    instance_id_t get_instance_id()
    {
        return m_instance_id;
    }
    eventgroup_id_t get_eventgroup_id()
    {
        return m_eventgroup_id;
    }
    major_version_t get_major_ver()
    {
        return m_major_version;
    }
    remote_subscribers_list_t get_clients_list()
    {
        return m_clients_list;
    }
    size_t get_client_count()
    {
        if (return_non_zero)
        {
            return 1;
        }
        return m_clients_list.size();
    }
    bool add_client_to_list(std::shared_ptr<remote_subscriber_s> remote_subscriber)
    {
        bool client_exists = false;
        bool client_added  = false;

        for (auto& client : m_clients_list)
        {
            if (client->event_endpoint == remote_subscriber->event_endpoint)
            {
                client_exists = true;
                break;
            }
        }
        if (!client_exists)
        {
            m_clients_list.emplace_back(remote_subscriber);
            client_added = true;
        }

        return client_added;
    }
    std::shared_ptr<remote_subscriber_s> find_client_in_list(const event_endpoint_s& event_endpoint)
    {
        for (auto& client : m_clients_list)
        {
            if (client->event_endpoint == event_endpoint)
            m_remote_subscriber = client;
        }
        return m_remote_subscriber;
    }
    bool del_client_from_list(const event_endpoint_s& event_endpoint)
    {
        bool is_removed = false;
        for (auto it = m_clients_list.begin(); it != m_clients_list.end(); ++it)
        {
            if ((*it)->event_endpoint == event_endpoint)
            {
                m_clients_list.erase(it);
                m_clients_list.shrink_to_fit();
                is_removed = true;
                break;
            }
        }
        return is_removed;
    }
    void start_server_subscribe_ttl_timer(const event_endpoint_s& event_endpoint, uint32_t ttl)
    {
        m_server_subscribe_ttl_timer_started = true;
    }
    void stop_server_subscribe_ttl_timer(const event_endpoint_s& event_endpoint)
    {
        m_stop_server_subscribe_ttl_timer_invoked = true;
    }

    service_id_t m_service_id;
    instance_id_t m_instance_id;
    eventgroup_id_t m_eventgroup_id;
    major_version_t m_major_version;
    remote_subscribers_list_t m_clients_list;

    std::shared_ptr<remote_subscriber_s> m_remote_subscriber;
    bool m_server_subscribe_ttl_timer_started;

    static bool return_non_zero;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_SUBSCRIBE_H
