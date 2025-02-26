//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#include "tx_subscribe.h"

#include "log_manager.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
tx_subscribe::tx_subscribe()
    : m_service_id(0), m_instance_id(0), m_eventgroup_id(0), m_major_ver(0), m_is_subscribe_retry_infinite(false)
{
}

/**
 * \brief Destructor
 */
tx_subscribe::~tx_subscribe()
{
    // Mutex is used to ensure that timers for each endpoint is release without concurrency issue
    std::lock_guard<std::mutex> lk(m_endpoint_map_mutex);
    for (auto& client : m_endpoint_client_map)
    {
        std::weak_ptr<timer_thread_impl> timer_ptr = client.second->timer_ptr;

        if (!timer_ptr.expired())
        {
            timer_ptr.lock()->stop_timer();
            m_tmr_thr_pool.release_timer_thread(timer_ptr);
        }
    }
    m_endpoint_client_map.clear();
}

/**
 * \brief Constructor
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_ver Major version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 */
tx_subscribe::tx_subscribe(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major_ver,
                           eventgroup_id_t eventgroup_id)
    : m_service_id(service_id),
      m_instance_id(instance_id),
      m_eventgroup_id(eventgroup_id),
      m_major_ver(major_ver),
      m_is_subscribe_retry_infinite(false)
{
}

/**
 * \brief Sets the Service ID
 * \param[in] service_id Service ID of the service or service instance
 */
void tx_subscribe::set_service_id(service_id_t service_id)
{
    m_service_id = service_id;
}

/**
 * \brief Sets the Instance ID
 * \param[in] instance_id Instance ID of the service or service instance
 */
void tx_subscribe::set_instance_id(instance_id_t instance_id)
{
    m_instance_id = instance_id;
}

/**
 * \brief Sets the Eventgroup ID
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 */
void tx_subscribe::set_eventgroup_id(eventgroup_id_t eventgroup_id)
{
    m_eventgroup_id = eventgroup_id;
}

/**
 * \brief Sets the Major Version
 * \param[in] major_ver Major version of the service or service instance
 */
void tx_subscribe::set_major_ver(major_version_t major_ver)
{
    m_major_ver = major_ver;
}

/**
 * \brief Sets Callback to service_discovery_manager for change in subscriptio state
 * \param[in] cbk tx_subscribe_cbk_t function
 */
void tx_subscribe::set_tx_subscribe_callback(const tx_subscribe_cbk_t& cbk)
{
    m_tx_subscribe_cbk = cbk;
}

/**
 * \brief Set minimum response delay
 * \param[in] delay minimum delay as config_param_s<delay_t>
 */
void tx_subscribe::set_req_min_delay(config_param_s<delay_t> delay)
{
    m_req_min_delay = delay;
}

/**
 * \brief set maximum response delay
 * \param[in] delay maximum delay as config_param_s<delay_t>
 */
void tx_subscribe::set_req_max_delay(config_param_s<delay_t> delay)
{
    m_req_max_delay = delay;
}

/**
 * \brief set subscribe ttl
 * \param[in] ttl subscriber ttl as config_param_s<delay_t>
 */
void tx_subscribe::set_subscribe_ttl(config_param_s<delay_t> ttl)
{
    m_client_ttl = ttl;
}

/**
 * \brief set multicast option from received subscribe ack message
 * \param[in] option multicast option as option_arr_t
 */
void tx_subscribe::set_multicast_option(const option_arr_t& option)
{
    m_multicast_option = option;
}

/**
 * \brief set subscribe retry delay
 * \param[in] delay subscribe retry delay as config_param_s<delay_t>
 */
void tx_subscribe::set_subscribe_retry_delay(config_param_s<delay_t> delay)
{
    m_subscribe_retry_delay = delay;
}

/**
 * \brief set subscribe retry max
 * \param[in] max subscribe retry max as config_param_s<uint8_t>
 */
void tx_subscribe::set_subscribe_retry_max(config_param_s<uint8_t> max)
{
    m_subscribe_retry_max = max;
}

/**
 * \brief set whether subscribe retry is infinite
 * \param[in] max subscribe retry max as config_param_s<uint8_t>
 */
void tx_subscribe::set_subscribe_retry_infinite(bool is_infinite)
{
    m_is_subscribe_retry_infinite = is_infinite;
}

/**
 * \brief Gets Service ID
 * \return Service ID in service_id_t format
 */
service_id_t tx_subscribe::get_service_id() const
{
    return m_service_id;
}

/**
 * \brief Gets Instance ID
 * \return Instance ID in service_id_t format
 */
instance_id_t tx_subscribe::get_instance_id() const
{
    return m_instance_id;
}

/**
 * \brief Gets Eventgroup ID
 * \return Eventgroup ID in eventgroup_id_t format
 */
eventgroup_id_t tx_subscribe::get_eventgroup_id() const
{
    return m_eventgroup_id;
}

/**
 * \brief Gets Major version
 * \return Major version in major_version_t format
 */
major_version_t tx_subscribe::get_major_ver() const
{
    return m_major_ver;
}

/**
 * \brief Gets minimum response delay
 * \return minimum delay as config_param_s<delay_t>
 */
config_param_s<delay_t> tx_subscribe::get_req_min_delay() const
{
    return m_req_min_delay;
}

/**
 * \brief Gets maximum response delay
 * \return maximum response delay as config_param_s<delay_t>
 */
config_param_s<delay_t> tx_subscribe::get_req_max_delay() const
{
    return m_req_max_delay;
}

/**
 * \brief Gets Subscribe TTL
 * \return Subscribe TTL as config_param_s<delay_t>
 */
config_param_s<delay_t> tx_subscribe::get_subscribe_ttl() const
{
    return m_client_ttl;
}

/**
 * \brief Gets multicast option
 * \return multicast option as option_arr_t
 */
option_arr_t tx_subscribe::get_multicast_option() const
{
    return m_multicast_option;
}

/**
 * \brief Gets subscribe retry delay
 * \return subscribe retry delay as config_param_s<delay_t>
 */
config_param_s<delay_t> tx_subscribe::get_subscribe_retry_delay() const
{
    return m_subscribe_retry_delay;
}

/**
 * \brief Gets subscribe retry maximum count
 * \return subscribe retry max as config_param_s<uint8_t>
 */
config_param_s<uint8_t> tx_subscribe::get_subscribe_retry_max() const
{
    return m_subscribe_retry_max;
}

/**
 * \brief Determines if subscribe retry is infinite
 * \return true if subscribe retry is infinite otherwise false
 */
bool tx_subscribe::is_subscribe_retry_infinite() const
{
    return m_is_subscribe_retry_infinite;
}

/**
 * \brief Adds local client endpoint of SOMEIP Application in m_endpoint_client_map
 * \param[in] src_endpoint Source Endpoint of Local SOMEIP Application
 * \param[in] local_subscriber local subscriber struct that contains client information
 */
/* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
void tx_subscribe::add_client_endpoint(const source_endpoint_s& src_endpoint,
                                       std::shared_ptr<local_subscriber_s> local_subscriber)
{
    std::lock_guard<std::mutex> lock(m_endpoint_map_mutex);
    static_cast<void>(m_endpoint_client_map.emplace(src_endpoint, local_subscriber));
    local_subscriber->counter = static_cast<uint8_t>(m_endpoint_client_map.size());
}

/**
 * \brief Adds application name of local SOMEIP Application in local_subscriber (client_name_list)
 * \param[out] local_subscriber local subscriber struct to be updated with application name list
 * \param[in] app_name application name of local client SOMEIP Application
 * \return true if application name is not inserted otherwise false
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
bool tx_subscribe::add_app_name_in_list(std::shared_ptr<local_subscriber_s> local_subscriber,
                                        const ara::core::String& app_name)
{
    bool app_name_exists = false;
    for (auto& get_app_name : local_subscriber->client_name_list)
    {
        if (app_name == get_app_name)
        {
            app_name_exists = true;
            break;
        }
    }

    if (!app_name_exists)
    {
        static_cast<void>(
            local_subscriber->client_name_list.emplace(local_subscriber->client_name_list.cend(), app_name));
    }

    return app_name_exists;
}

/**
 * \brief Get local_subscriber by Source Endpoint from m_endpoint_client_map
 * \param[in] src_endpoint Source Endpoint of local SOMEIP Application
 * \return local subscriber as local_subscriber_s
 */
std::shared_ptr<local_subscriber_s> tx_subscribe::get_client_endpoint(const source_endpoint_s& src_endpoint)
{
    std::lock_guard<std::mutex> lock(m_endpoint_map_mutex);
    std::shared_ptr<local_subscriber_s> get_local_subscribe = nullptr;
    auto it_local_subscribe                                 = m_endpoint_client_map.find(src_endpoint);
    if (it_local_subscribe != m_endpoint_client_map.end())
    {
        get_local_subscribe = it_local_subscribe->second;
    }
    return get_local_subscribe;
}

/**
 * \brief Get local_subscriber by counter from m_endpoint_client_map
 * \param[in] counter subscribe counter from received subscribe ack message
 * \return local subscriber as local_subscriber_s
 */
std::shared_ptr<local_subscriber_s> tx_subscribe::get_client_endpoint_by_counter(uint8_t counter)
{
    std::lock_guard<std::mutex> lock(m_endpoint_map_mutex);
    std::shared_ptr<local_subscriber_s> get_local_subscribe = nullptr;
    for (auto& get_subscriber : m_endpoint_client_map)
    {
        if (counter == get_subscriber.second->counter)
        {
            get_local_subscribe = get_subscriber.second;
            break;
        }
    }
    return get_local_subscribe;
}

/**
 * \brief Get list of client endpoints from m_endpoint_client_map
 * \return vector of local_subscriber_s
 */
ara::core::Vector<std::shared_ptr<local_subscriber_s>> tx_subscribe::get_client_endpoint_list()
{
    std::lock_guard<std::mutex> lock(m_endpoint_map_mutex);
    ara::core::Vector<std::shared_ptr<local_subscriber_s>> endpoint_list;
    for (auto& get_client_endpoint : m_endpoint_client_map)
    {
        static_cast<void>(endpoint_list.emplace(endpoint_list.cend(), get_client_endpoint.second));
    }
    return endpoint_list;
}

/**
 * \brief Checks if Application name exist in local subscriber struct (local_subscriber_s)
 * \param[in] local_subscriber local_subscriber_s contains client subscriber information
 * \param[in] app_name application name of local SOMEIP client to be checked
 * \return true if application name exists otherwise false
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
bool tx_subscribe::check_app_name_exists(std::shared_ptr<local_subscriber_s> local_subscriber,
                                         const ara::core::String& app_name)
{
    bool app_name_exists = false;
    for (auto& get_app_name : local_subscriber->client_name_list)
    {
        if (app_name == get_app_name)
        {
            app_name_exists = true;
            break;
        }
    }

    return app_name_exists;
}

/**
 * \brief Removes client endpoint from m_endpoint_client_map
 * \param[in] src_endpoint Source Endpoint to be removed from map
 * \returns true if successfully removed otherwise false
 */
bool tx_subscribe::del_client_endpoint(const source_endpoint_s& src_endpoint)
{
    std::lock_guard<std::mutex> lock(m_endpoint_map_mutex);
    bool is_removed         = false;
    auto it_local_subscribe = m_endpoint_client_map.find(src_endpoint);
    if (it_local_subscribe != m_endpoint_client_map.end())
    {
        static_cast<void>(m_endpoint_client_map.erase(it_local_subscribe));
        is_removed = true;
    }
    return is_removed;
}

/**
 * \brief Removes application name from local_subscriber_s
 * \param[out] local_subscriber local_subscriber_s containing subscriber information
 * \param[in] app_name application name of SOMEIP client to be removed
 * \returns true if successfully removed otherwise false
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
bool tx_subscribe::del_app_name_in_list(std::shared_ptr<local_subscriber_s> local_subscriber,
                                        const ara::core::String& app_name)
{
    bool is_removed = false;
    for (auto it = local_subscriber->client_name_list.cbegin(); it != local_subscriber->client_name_list.cend(); ++it)
    {
        if (*it == app_name)
        {
            static_cast<void>(local_subscriber->client_name_list.erase(it));
            local_subscriber->client_name_list.shrink_to_fit();
            is_removed = true;
            break;
        }
    }
    return is_removed;
}

/**
 * \brief Gets the number of client endpoints for a specific subscription
 * \return size of client endpoint map (m_endpoint_client_map) as size_t
 */
size_t tx_subscribe::get_client_endpoint_count()
{
    std::lock_guard<std::mutex> lock(m_endpoint_map_mutex);
    return m_endpoint_client_map.size();
}

/**
 * \brief Gets the number of applications from a local_subscriber_s
 * \param[out] local_subscriber local_subscriber_s containing subscriber information
 * \return number of applications found in local_subscriber as size_t
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
size_t tx_subscribe::get_app_name_count(std::shared_ptr<local_subscriber_s> local_subscriber)
{
    return local_subscriber->client_name_list.size();
}

/**
 * \brief Start subscribe TTL per Client Endpoint
 * \param[in] src_endpoint Source Endpoint of Client
 */
void tx_subscribe::start_subscribe_ttl(const source_endpoint_s& src_endpoint)
{
    LOG_TRACE("START")

    if (0xFFFFFFU > m_client_ttl.value)
    {
        std::weak_ptr<timer_thread_impl> timer_ptr;
        // Mutex is used to lock the map for a specific endpoint's timer
        {
            std::lock_guard<std::mutex> timer_lock(m_endpoint_map_mutex);
            auto it = m_endpoint_client_map.find(src_endpoint);

            if (it != m_endpoint_client_map.end())
            {
                // Get timer only if previous timer is not valid anymore
                if (it->second->timer_ptr.expired())
                {
                    it->second->timer_ptr = m_tmr_thr_pool.get_timer_thread();
                }

                timer_ptr = it->second->timer_ptr;
            }
        }
        // Start timer thread only if thread is valid
        if (!timer_ptr.expired())
        {
            if (timer_ptr.lock()->is_running())
            {
                LOG_DEBUG("restarting Subscribe TTL Timer"
                          << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                          << "major:" << HEX_FORMAT(m_major_ver) << "eventgroup:" << HEX_FORMAT(m_eventgroup_id)
                          << "ttl:" << m_client_ttl.value << "seconds"
                          << "tcp_addr:" << src_endpoint.ip_addr << "tcp_port:" << src_endpoint.tcp_port
                          << "udp_addr:" << src_endpoint.ip_addr << "udp_port:" << src_endpoint.udp_port << "}")
                timer_ptr.lock()->restart_timer();
            }
            else
            {
                LOG_DEBUG("starting Subscribe TTL Timer"
                          << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                          << "major:" << HEX_FORMAT(m_major_ver) << "eventgroup:" << HEX_FORMAT(m_eventgroup_id)
                          << "ttl:" << m_client_ttl.value << "seconds"
                          << "tcp_addr:" << src_endpoint.ip_addr << "tcp_port:" << src_endpoint.tcp_port
                          << "udp_addr:" << src_endpoint.ip_addr << "udp_port:" << src_endpoint.udp_port << "}")
                timer_ptr.lock()->set_timer(std::chrono::seconds(m_client_ttl.value), false);
                auto weak_ptr_self = std::weak_ptr<tx_subscribe>(shared_from_this());
                timer_ptr.lock()->start_timer([weak_ptr_self, src_endpoint]() {
                    auto weak_ptr_self_copy = weak_ptr_self.lock();
                    if (weak_ptr_self_copy)
                    {
                        weak_ptr_self_copy->on_expiry_subscribe_ttl(src_endpoint);
                    }
                    else
                    {
                        LOG_ERROR("could not proceed Subscribe TTL Timer: tx_subscribe object already expired")
                    }
                });
            }
        }
        else
        {
            LOG_ERROR("could not start Subscribe TTL Timer: no available timer"
                      << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                      << "major:" << HEX_FORMAT(m_major_ver) << "eventgroup:" << HEX_FORMAT(m_eventgroup_id)
                      << "ttl:" << m_client_ttl.value << "seconds"
                      << "tcp_addr:" << src_endpoint.ip_addr << "tcp_port:" << src_endpoint.tcp_port
                      << "udp_addr:" << src_endpoint.ip_addr << "udp_port:" << src_endpoint.udp_port << "}")
        }
    }
    else
    {
        LOG_DEBUG("Subscribe TTL timer is not started : TTL is equal to or greater than 0xFFFFFF"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "eventgroup:" << HEX_FORMAT(m_eventgroup_id)
                  << "ttl:" << m_client_ttl.value << "seconds"
                  << "tcp_addr:" << src_endpoint.ip_addr << "tcp_port:" << src_endpoint.tcp_port
                  << "udp_addr:" << src_endpoint.ip_addr << "udp_port:" << src_endpoint.udp_port << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Stop Subscribe TTL per client Endpoint
 * \param[in] src_endpoint Source Endpoint of client
 */
void tx_subscribe::stop_subscribe_ttl(const source_endpoint_s& src_endpoint)
{
    LOG_TRACE("START")
    {
        std::lock_guard<std::mutex> lk(m_endpoint_map_mutex);
        auto it = m_endpoint_client_map.find(src_endpoint);
        if (it != m_endpoint_client_map.end())
        {
            if (!it->second->timer_ptr.expired())
            {
                LOG_DEBUG("stopping Subscribe TTL Timer"
                          << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                          << "major:" << HEX_FORMAT(m_major_ver) << "eventgroup:" << HEX_FORMAT(m_eventgroup_id) << "}")
                it->second->timer_ptr.lock()->stop_timer();
                m_tmr_thr_pool.release_timer_thread(it->second->timer_ptr);
                it->second->timer_ptr = std::weak_ptr<timer_thread_impl>();
            }
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Function Invoked when Subscribe TTL has expired
 * \param[in] src_endpoint Source Endpoint of Client whose TTL has expired
 */
void tx_subscribe::on_expiry_subscribe_ttl(const source_endpoint_s& src_endpoint)
{
    LOG_TRACE("START")
    LOG_WARN("Subscribe TTL Timer has expired"
             << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
             << "major:" << HEX_FORMAT(m_major_ver) << "eventgroup:" << HEX_FORMAT(m_eventgroup_id) << "}")
    {
        std::lock_guard<std::mutex> lk(m_endpoint_map_mutex);
        auto it = m_endpoint_client_map.find(src_endpoint);
        if (it != m_endpoint_client_map.end())
        {
            it->second->state = e_subscriber_state::UNSUBSCRIBED;

            if (!it->second->timer_ptr.expired())
            {
                m_tmr_thr_pool.release_timer_thread(it->second->timer_ptr);
                it->second->timer_ptr = std::weak_ptr<timer_thread_impl>();
            }
        }
    }

    if (m_tx_subscribe_cbk)
    {
        // Notify SD that Subscribe TTL timer has already expired
        m_tx_subscribe_cbk(m_service_id, m_instance_id, m_major_ver, m_eventgroup_id, src_endpoint);
    }

    LOG_TRACE("END")
}

} // namespace someip
} // namespace com
} // namespace ara
