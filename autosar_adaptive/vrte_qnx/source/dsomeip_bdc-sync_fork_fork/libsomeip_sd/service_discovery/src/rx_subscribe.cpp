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

#include "rx_subscribe.h"

#include "log_manager.h"

namespace ara
{
namespace com
{
namespace someip
{
rx_subscribe::rx_subscribe() : m_service_id(0), m_instance_id(0), m_major_ver(0), m_eventgroup_id(0)
{
}

rx_subscribe::~rx_subscribe()
{
    std::lock_guard<std::mutex> lock(m_timers_mutex);
    for (auto& timer : m_timer_map)
    {
        std::shared_ptr<timer_thread_impl> subscribe_timer_ptr{timer.second.lock()};
        if (subscribe_timer_ptr)
        {
            subscribe_timer_ptr->stop_timer();
            std::weak_ptr<timer_thread_impl> weak_subscribe_timer_ptr = subscribe_timer_ptr;
            m_tmr_thr_pool.release_timer_thread(weak_subscribe_timer_ptr);
        }
    }
    m_timer_map.clear();
}

rx_subscribe::rx_subscribe(service_id_t service_id,
                           instance_id_t instance_id,
                           eventgroup_id_t eventgroup_id,
                           major_version_t major_ver)
    : m_service_id(service_id), m_instance_id(instance_id), m_major_ver(major_ver), m_eventgroup_id(eventgroup_id)
{
}

void rx_subscribe::set_service_id(service_id_t service_id)
{
    m_service_id = service_id;
}

void rx_subscribe::set_instance_id(instance_id_t instance_id)
{
    m_instance_id = instance_id;
}

void rx_subscribe::set_eventgroup_id(eventgroup_id_t eventgroup_id)
{
    m_eventgroup_id = eventgroup_id;
}

void rx_subscribe::set_major_ver(major_version_t major_ver)
{
    m_major_ver = major_ver;
}

void rx_subscribe::set_rx_subscribe_callback(const rx_subscribe_cbk_t& cbk)
{
    m_rx_subscribe_cbk = cbk;
}

service_id_t rx_subscribe::get_service_id() const
{
    return m_service_id;
}

instance_id_t rx_subscribe::get_instance_id() const
{
    return m_instance_id;
}

eventgroup_id_t rx_subscribe::get_eventgroup_id() const
{
    return m_eventgroup_id;
}

major_version_t rx_subscribe::get_major_ver() const
{
    return m_major_ver;
}

remote_subscribers_list_t rx_subscribe::get_clients_list()
{
    std::lock_guard<std::mutex> lock(m_subscribers_mutex);
    return m_clients_list;
}

size_t rx_subscribe::get_client_count()
{
    std::lock_guard<std::mutex> lock(m_subscribers_mutex);
    return m_clients_list.size();
}

std::shared_ptr<remote_subscriber_s> rx_subscribe::find_client_in_list(const event_endpoint_s& event_endpoint)
{
    std::shared_ptr<remote_subscriber_s> subscriber = nullptr;
    {
        std::lock_guard<std::mutex> lock(m_subscribers_mutex);
        for (auto& client : m_clients_list)
        {
            if (client->event_endpoint == event_endpoint)
            {
                subscriber = client;
                break;
            }
        }
    }
    return subscriber;
}

/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
bool rx_subscribe::add_client_to_list(std::shared_ptr<remote_subscriber_s> remote_subscriber)
{
    bool client_exists = false;
    bool client_added  = false;
    {
        std::lock_guard<std::mutex> lock(m_subscribers_mutex);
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
    }
    return client_added;
}

bool rx_subscribe::del_client_from_list(const event_endpoint_s& event_endpoint)
{
    bool is_removed = false;
    {
        std::lock_guard<std::mutex> lock(m_subscribers_mutex);
        for (auto it = m_clients_list.cbegin(); it != m_clients_list.cend(); ++it)
        {
            if ((*it)->event_endpoint == event_endpoint)
            {
                static_cast<void>(m_clients_list.erase(it));
                is_removed = true;
                break;
            }
        }
    }
    return is_removed;
}

void rx_subscribe::start_server_subscribe_ttl_timer(const event_endpoint_s& event_endpoint, uint32_t ttl)
{
    LOG_TRACE("START")

    if (0xFFFFFFU > ttl)
    {
        std::weak_ptr<timer_thread_impl> timer_ptr;
        {
            // Mutex is used to ensure that timer map is accessed one thread at a time
            std::lock_guard<std::mutex> timer_lock(m_timers_mutex);
            auto it = m_timer_map.find(event_endpoint);
            if (it == m_timer_map.end())
            {
                m_timer_map[event_endpoint] = m_tmr_thr_pool.get_timer_thread();
                timer_ptr                   = m_timer_map[event_endpoint];
            }
            else
            {
                // Get timer only if previous timer is not valid anymore
                if (it->second.expired())
                {
                    it->second = m_tmr_thr_pool.get_timer_thread();
                }
                timer_ptr = it->second;
            }
        }

        // Start timer if TTL is less than max and timer is available
        std::shared_ptr<timer_thread_impl> subscribe_ttl_timer_ptr{timer_ptr.lock()};
        if (subscribe_ttl_timer_ptr)
        {
            if (subscribe_ttl_timer_ptr->is_running())
            {
                LOG_DEBUG("restarting Subscribe TTL timer"
                          << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                          << "major:" << HEX_FORMAT(m_major_ver) << "eventgroup:" << HEX_FORMAT(m_eventgroup_id)
                          << "ttl:" << ttl << "seconds"
                          << "tcp_addr:" << event_endpoint.tcp.first << "tcp_port:" << event_endpoint.tcp.second
                          << "udp_addr:" << event_endpoint.udp.first << "udp_port:" << event_endpoint.udp.second << "}")
                subscribe_ttl_timer_ptr->restart_timer();
            }
            else
            {
                LOG_DEBUG("starting Subscribe TTL timer"
                          << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                          << "major:" << HEX_FORMAT(m_major_ver) << "eventgroup:" << HEX_FORMAT(m_eventgroup_id)
                          << "ttl:" << ttl << "seconds"
                          << "tcp_addr:" << event_endpoint.tcp.first << "tcp_port:" << event_endpoint.tcp.second
                          << "udp_addr:" << event_endpoint.udp.first << "udp_port:" << event_endpoint.udp.second << "}")
                subscribe_ttl_timer_ptr->set_timer(std::chrono::seconds(ttl), false);
                auto weak_ptr_self = std::weak_ptr<rx_subscribe>(shared_from_this());
                subscribe_ttl_timer_ptr->start_timer([weak_ptr_self, event_endpoint]() {
                    auto weak_ptr_self_copy = weak_ptr_self.lock();
                    if (weak_ptr_self_copy)
                    {
                        weak_ptr_self_copy->on_expiry_server_subscribe_ttl_timer(event_endpoint);
                    }
                    else
                    {
                        LOG_ERROR("could not proceed Subscribe TTL timer : rx_subscribe object already expired")
                    }
                });
            }
        }
        else
        {
            LOG_ERROR("could not start Subscribe TTL timer : no available timer"
                      << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                      << "major:" << HEX_FORMAT(m_major_ver) << "eventgroup:" << HEX_FORMAT(m_eventgroup_id)
                      << "ttl:" << ttl << "seconds"
                      << "tcp_addr:" << event_endpoint.tcp.first << "tcp_port:" << event_endpoint.tcp.second
                      << "udp_addr:" << event_endpoint.udp.first << "udp_port:" << event_endpoint.udp.second << "}")
        }
    }
    else
    {
        LOG_DEBUG("Subscribe TTL timer is not started : TTL is equal to or greater than 0xFFFFFF"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "eventgroup:" << HEX_FORMAT(m_eventgroup_id)
                  << "ttl:" << ttl << "seconds"
                  << "tcp_addr:" << event_endpoint.tcp.first << "tcp_port:" << event_endpoint.tcp.second
                  << "udp_addr:" << event_endpoint.udp.first << "udp_port:" << event_endpoint.udp.second << "}")
    }

    LOG_TRACE("END")
}

void rx_subscribe::stop_server_subscribe_ttl_timer(const event_endpoint_s& event_endpoint)
{
    LOG_TRACE("START")
    {
        std::lock_guard<std::mutex> lk(m_timers_mutex);
        auto it = m_timer_map.find(event_endpoint);
        if (it != m_timer_map.end())
        {
            if (!it->second.expired())
            {
                LOG_DEBUG("stopping Subscribe TTL timer"
                          << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                          << "major:" << HEX_FORMAT(m_major_ver) << "eventgroup:" << HEX_FORMAT(m_eventgroup_id)
                          << "tcp_addr:" << event_endpoint.tcp.first << "tcp_port:" << event_endpoint.tcp.second
                          << "udp_addr:" << event_endpoint.udp.first << "udp_port:" << event_endpoint.udp.second << "}")
                it->second.lock()->stop_timer();
                m_tmr_thr_pool.release_timer_thread(it->second);
                it->second = std::weak_ptr<timer_thread_impl>();
            }

            static_cast<void>(m_timer_map.erase(it));
        }
    }
    LOG_TRACE("END")
}

void rx_subscribe::on_expiry_server_subscribe_ttl_timer(const event_endpoint_s& event_endpoint)
{
    LOG_TRACE("START")
    LOG_WARN("Subscribe TTL timer has expired"
             << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
             << "major:" << HEX_FORMAT(m_major_ver) << "eventgroup:" << HEX_FORMAT(m_eventgroup_id)
             << "tcp_addr:" << event_endpoint.tcp.first << "tcp_port:" << event_endpoint.tcp.second
             << "udp_addr:" << event_endpoint.udp.first << "udp_port:" << event_endpoint.udp.second << "}")
    {
        std::lock_guard<std::mutex> lk(m_timers_mutex);
        auto it = m_timer_map.find(event_endpoint);
        if (it != m_timer_map.end())
        {
            if (!it->second.expired())
            {
                m_tmr_thr_pool.release_timer_thread(it->second);
                it->second = std::weak_ptr<timer_thread_impl>();
            }
            static_cast<void>(m_timer_map.erase(it));
        }
    }

    if (m_rx_subscribe_cbk)
    {
        // Notify SD that Subscribe TTL timer has already expired
        m_rx_subscribe_cbk(m_service_id, m_instance_id, m_major_ver, m_eventgroup_id, event_endpoint);
    }

    LOG_TRACE("END")
}

} // namespace someip
} // namespace com
} // namespace ara
