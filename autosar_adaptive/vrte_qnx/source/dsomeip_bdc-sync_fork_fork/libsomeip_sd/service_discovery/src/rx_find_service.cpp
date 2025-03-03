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

#include "rx_find_service.h"

namespace ara
{
namespace com
{
namespace someip
{
rx_find_service::rx_find_service()
    : m_service_id(0), m_instance_id(0), m_major_ver(0), m_minor_ver(0), m_next_timer_id(0)
{
}

rx_find_service::~rx_find_service()
{
    std::lock_guard<std::mutex> lk(m_timer_ptr_map_mutex);
    for (auto timer : m_timer_ptr_map)
    {
        std::shared_ptr<timer_thread_impl> find_service_ptr{timer.second.lock()};
        if (find_service_ptr)
        {
            find_service_ptr->stop_timer();
            std::weak_ptr<timer_thread_impl> weak_find_service_ptr = find_service_ptr;
            m_tmr_thr_pool.release_timer_thread(weak_find_service_ptr);
        }
    }
    m_timer_ptr_map.clear();
}

rx_find_service::rx_find_service(service_id_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major_ver,
                                 minor_version_t minor_ver)
    : m_service_id(service_id),
      m_instance_id(instance_id),
      m_major_ver(major_ver),
      m_minor_ver(minor_ver),
      m_next_timer_id(0)
{
}

void rx_find_service::set_service_id(service_id_t service_id)
{
    m_service_id = service_id;
}

void rx_find_service::set_instance_id(instance_id_t instance_id)
{
    m_instance_id = instance_id;
}

void rx_find_service::set_major_ver(major_version_t major_ver)
{
    m_major_ver = major_ver;
}

void rx_find_service::set_minor_ver(minor_version_t minor_ver)
{
    m_minor_ver = minor_ver;
}

void rx_find_service::set_offer_service_list(const tx_offer_list_t& tx_offer_list)
{
    m_offer_service_list = tx_offer_list;
}

void rx_find_service::set_send_offer_service_cbk(const rx_find_cbk_t& callback)
{
    m_send_offer_service_cbk = callback;
}

service_id_t rx_find_service::get_service_id() const
{
    return m_service_id;
}

instance_id_t rx_find_service::get_instance_id() const
{
    return m_instance_id;
}

major_version_t rx_find_service::get_major_ver() const
{
    return m_major_ver;
}

minor_version_t rx_find_service::get_minor_ver() const
{
    return m_minor_ver;
}

tx_offer_list_t rx_find_service::get_offer_service_list() const
{
    return m_offer_service_list;
}

size_t rx_find_service::get_running_timers_count()
{
    std::lock_guard<std::mutex> lk(m_timer_ptr_map_mutex);
    return m_timer_ptr_map.size();
}

void rx_find_service::start_response_timer(delay_t response_delay, const ip_endpoint_t& src_endpoint)
{
    LOG_TRACE("START")

    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    std::shared_ptr<timer_thread_impl> response_timer_ptr{timer_ptr.lock()};
    if (response_timer_ptr)
    {
        uint8_t timer_id = 0U;
        {
            std::lock_guard<std::mutex> lk(m_timer_ptr_map_mutex);
            timer_id = get_next_timer_id();
            static_cast<void>(m_timer_ptr_map.emplace(timer_id, timer_ptr));
        }

        LOG_DEBUG("starting FindService request-response timer"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id) << "major:"
                  << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "addr:" << src_endpoint.first
                  << "port:" << src_endpoint.second << "delay:" << response_delay << "ms"
                  << "}")
        response_timer_ptr->set_timer(std::chrono::milliseconds(response_delay));
        auto weak_ptr_self = std::weak_ptr<rx_find_service>(shared_from_this());
        response_timer_ptr->start_timer([weak_ptr_self, src_endpoint, timer_id]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                weak_ptr_self_copy->on_expiry_response_timer(src_endpoint, timer_id);
            }
            else
            {
                LOG_ERROR(
                    "could not proceed FindService request-response timer : rx_find_service object already expired")
            }
        });
    }
    else
    {
        LOG_ERROR("could not start FindService request-response timer : no available timer"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                  << "addr:" << src_endpoint.first << "port:" << src_endpoint.second << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Deletes expired timer in map and calls the offer service callback
 * \param[in] src_endpoint Source endpoint of sender
 * \param[in] timer_id as identifier of the timer that expired
 */
void rx_find_service::on_expiry_response_timer(const ip_endpoint_t& src_endpoint, uint8_t timer_id)
{
    LOG_DEBUG("FindService request-response timer has expired"
              << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
              << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
              << "addr:" << src_endpoint.first << "port:" << src_endpoint.second << "}")
    {
        std::lock_guard<std::mutex> lk(m_timer_ptr_map_mutex);
        auto it = m_timer_ptr_map.find(timer_id);
        if (it != m_timer_ptr_map.end())
        {
            if (!it->second.expired())
            {
                m_tmr_thr_pool.release_timer_thread(it->second);
            }
            static_cast<void>(m_timer_ptr_map.erase(it));
        }
    }

    if (m_send_offer_service_cbk)
    {
        // Notify SD to send Unicast offer as response to Find
        m_send_offer_service_cbk(m_service_id, m_instance_id, m_major_ver, m_minor_ver, src_endpoint);
    }
}

/**
 * \brief Gets the next timer ID
 * \return timer ID to identify which timer has expired
 */
uint8_t rx_find_service::get_next_timer_id()
{
    m_next_timer_id = static_cast<uint8_t>((m_next_timer_id % std::numeric_limits<uint8_t>::max()) + 1U);
    return m_next_timer_id;
}

} // namespace someip
} // namespace com
} // namespace ara
