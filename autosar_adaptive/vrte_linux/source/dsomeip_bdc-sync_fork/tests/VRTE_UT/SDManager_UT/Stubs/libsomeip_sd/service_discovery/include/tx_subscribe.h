#ifndef SOMEIP_LIB_SD_TX_SUBSCRIBE_H
#define SOMEIP_LIB_SD_TX_SUBSCRIBE_H

#include "ara/core/string.h"
#include "sd_defines.h"
#include "timer_thread_pool.h"

#include <memory>
#include <mutex>

namespace ara
{
namespace com
{
namespace someip
{
extern bool m_stop_subscribe_ttl_invoked;

struct local_subscriber_s
{
    source_endpoint_s src_endpoint;
    uint8_t counter;
    std::weak_ptr<timer_thread_impl> timer_ptr;
    ara::core::Vector<ara::core::String> client_name_list;
    e_subscriber_state state;
    bool is_retry_subscribe_running = false;
    bool stop_flag                  = false;
    bool is_sent_by_retry_subscribe = false;
    std::mutex retry_subscribe_mutex;
    std::condition_variable retry_subscribe_cv;
    std::condition_variable thread_end_cv;
};

using endpoint_client_map_t = ara::core::Map<source_endpoint_s, std::shared_ptr<local_subscriber_s>>;
using tx_subscribe_cbk_t    = std::function<void(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major,
                                              eventgroup_id_t eventgroup_id,
                                              source_endpoint_s src_endpoint)>;

class tx_subscribe : public std::enable_shared_from_this<tx_subscribe>
{
public:
    tx_subscribe() : m_client_endpoint_count(0), m_subscribe_ttl_started(false)
    {
    }
    tx_subscribe(service_id_t service_id,
                 instance_id_t instance_id,
                 major_version_t major_ver,
                 eventgroup_id_t eventgroup_id)
        : m_service_id(service_id),
          m_instance_id(instance_id),
          m_major_version(major_ver),
          m_eventgroup_id(eventgroup_id),
          m_subscribe_ttl_started(false)
    {
    }
    ~tx_subscribe()
    {
    }

    void set_req_min_delay(config_param_s<delay_t> delay)
    {
    }
    void set_req_max_delay(config_param_s<delay_t> delay)
    {
    }
    void set_subscribe_ttl(config_param_s<delay_t> ttl)
    {
    }
    void set_multicast_option(const option_arr_t& option)
    {
    }
    void set_tx_subscribe_callback(const tx_subscribe_cbk_t& cbk)
    {
    }
    void set_subscribe_retry_delay(config_param_s<delay_t> delay)
    {
    }
    void set_subscribe_retry_max(config_param_s<uint8_t> max)
    {
    }
    void set_subscribe_retry_infinite(bool is_infinite)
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
    config_param_s<delay_t> get_subscribe_ttl()
    {
        config_param_s<delay_t> value;
        return value;
    }
    config_param_s<delay_t> get_req_min_delay()
    {
        return m_req_min_delay;
    }
    config_param_s<delay_t> get_req_max_delay()
    {
        return m_req_max_delay;
    }
    option_arr_t get_multicast_option()
    {
        option_arr_t value;
        return value;
    }
    config_param_s<delay_t> get_subscribe_retry_delay()
    {
        return m_subscribe_retry_delay;
    }
    config_param_s<uint8_t> get_subscribe_retry_max()
    {
        return m_subscribe_retry_max;
    }
    bool is_subscribe_retry_infinite()
    {
        return m_is_subscribe_retry_infinite;
    }

    void add_client_endpoint(const source_endpoint_s& src_endpoint, std::shared_ptr<local_subscriber_s> local_subscriber)
    {
        m_local_subscriber      = local_subscriber;
        m_client_endpoint_count = 0;
    }
    bool add_app_name_in_list(std::shared_ptr<local_subscriber_s> local_subscriber, const ara::core::String& app_name)
    {
        return m_app_name_in_list;
    }

    static bool check_app_name_exists(std::shared_ptr<local_subscriber_s> local_subscriber,
                                      const ara::core::String& app_name)
    {
        // Checks the last item
        return (local_subscriber->client_name_list.back() == app_name);
    }

    bool del_client_endpoint(const source_endpoint_s& src_endpoint)
    {
        auto del_count = m_endpoint_client_map.erase(src_endpoint);

        return del_count != 0;
    }
    static bool del_app_name_in_list(std::shared_ptr<local_subscriber_s> local_subscriber,
                                     const ara::core::String& app_name)
    {
        // Checks the last item and delete if same with app_name provided
        if (local_subscriber->client_name_list.back() == app_name)
        {
            local_subscriber->client_name_list.pop_back();
            return true;
        }
        return false;
    }

    size_t get_client_endpoint_count()
    {
        return m_client_endpoint_count;
    }
    static size_t get_app_name_count(std::shared_ptr<local_subscriber_s> local_subscriber)
    {
        return local_subscriber->client_name_list.size();
    }

    std::shared_ptr<local_subscriber_s> get_client_endpoint(const source_endpoint_s& src_endpoint)
    {
        return m_local_subscriber;
    }
    std::shared_ptr<local_subscriber_s> get_client_endpoint_by_counter(uint8_t counter)
    {
        return m_client_endpoint;
    }
    ara::core::Vector<std::shared_ptr<local_subscriber_s>> get_client_endpoint_list()
    {
        return m_client_endpoint_list;
    }

    void start_subscribe_ttl(const source_endpoint_s& src_endpoint)
    {
        m_subscribe_ttl_started = true;
    }
    void stop_subscribe_ttl(const source_endpoint_s& src_endpoint)
    {
        m_stop_subscribe_ttl_invoked = true;
    }

    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_version;
    eventgroup_id_t m_eventgroup_id;
    size_t m_client_endpoint_count;

    std::shared_ptr<local_subscriber_s> m_local_subscriber;
    std::shared_ptr<local_subscriber_s> m_client_endpoint;

    ara::core::Vector<std::shared_ptr<local_subscriber_s>> m_client_endpoint_list;
    endpoint_client_map_t m_endpoint_client_map;

    config_param_s<delay_t> m_req_min_delay, m_req_max_delay;
    config_param_s<delay_t> m_subscribe_retry_delay;
    config_param_s<uint8_t> m_subscribe_retry_max;

    bool m_subscribe_ttl_started;
    bool m_is_subscribe_retry_infinite;
    bool m_app_name_in_list;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_TX_SUBSCRIBE_H
