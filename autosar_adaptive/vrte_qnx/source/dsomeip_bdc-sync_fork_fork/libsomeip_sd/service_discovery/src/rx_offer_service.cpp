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

#include "rx_offer_service.h"

#include "log_manager.h"

#include <limits>

namespace ara
{
namespace com
{
namespace someip
{
rx_offer_service::rx_offer_service()
    : m_service_id(0),
      m_instance_id(0),
      m_major_ver(0),
      m_minor_ver(0),
      m_offer_ttl(0),
      m_offer_state(offer_service_state::NOT_READY),
      m_next_timer_id(0)
{
}

rx_offer_service::~rx_offer_service()
{
    {
        std::lock_guard<std::mutex> stop_lock(m_offer_timer_mutex);
        std::shared_ptr<timer_thread_impl> offer_timer_ptr{m_timer_ptr.lock()};
        if (offer_timer_ptr)
        {
            offer_timer_ptr->stop_timer();
            std::weak_ptr<timer_thread_impl> weak_offer_timer_ptr = offer_timer_ptr;
            m_tmr_thr_pool.release_timer_thread(weak_offer_timer_ptr);
            m_timer_ptr = std::weak_ptr<timer_thread_impl>();
        }
    }

    {
        std::lock_guard<std::mutex> lk(m_response_timers_mutex);
        for (auto timer : m_response_timers)
        {
            std::shared_ptr<timer_thread_impl> offer_timer_ptr{timer.second.lock()};
            if (offer_timer_ptr)
            {
                offer_timer_ptr->stop_timer();
                std::weak_ptr<timer_thread_impl> weak_offer_timer_ptr = offer_timer_ptr;
                m_tmr_thr_pool.release_timer_thread(weak_offer_timer_ptr);
            }
        }
        m_response_timers.clear();
    }
}

rx_offer_service::rx_offer_service(service_id_t service_id,
                                   instance_id_t instance_id,
                                   major_version_t major_ver,
                                   minor_version_t minor_ver)
    : m_service_id(service_id),
      m_instance_id(instance_id),
      m_major_ver(major_ver),
      m_minor_ver(minor_ver),
      m_offer_ttl(0),
      m_offer_state(offer_service_state::NOT_READY),
      m_next_timer_id(0)
{
}

void rx_offer_service::set_service_id(service_id_t service_id)
{
    m_service_id = service_id;
}

void rx_offer_service::set_instance_id(instance_id_t instance_id)
{
    m_instance_id = instance_id;
}

void rx_offer_service::set_major_ver(major_version_t major_ver)
{
    m_major_ver = major_ver;
}

void rx_offer_service::set_minor_ver(minor_version_t minor_ver)
{
    m_minor_ver = minor_ver;
}

void rx_offer_service::set_offer_ttl(uint32_t offer_ttl)
{
    m_offer_ttl = offer_ttl;
}

void rx_offer_service::set_eventgroup_list(const ara::core::Vector<eventgroup_id_t>& eventgroup_list)
{
    m_eventgroup_list = eventgroup_list;
}

void rx_offer_service::set_server_endpoint(const ip_endpoint_t& server_endpoint)
{
    m_server_endpoint = server_endpoint;
}

void rx_offer_service::set_offer_ttl_expire_callback(const offer_ttl_expire_cbk_t& callback)
{
    m_offer_ttl_expire_cbk = callback;
}

void rx_offer_service::set_offer_state(offer_service_state state)
{
    m_offer_state = state;
}

void rx_offer_service::set_ipv4_options(const option_arr_t& options)
{
    m_ipv4_options = options;
}

service_id_t rx_offer_service::get_service_id() const
{
    return m_service_id;
}

instance_id_t rx_offer_service::get_instance_id() const
{
    return m_instance_id;
}

major_version_t rx_offer_service::get_major_ver() const
{
    return m_major_ver;
}

minor_version_t rx_offer_service::get_minor_ver() const
{
    return m_minor_ver;
}

uint32_t rx_offer_service::get_offer_ttl() const
{
    return m_offer_ttl;
}

ara::core::Vector<eventgroup_id_t> rx_offer_service::get_eventgroup_list() const
{
    return m_eventgroup_list;
}

ip_endpoint_t rx_offer_service::get_server_endpoint() const
{
    return m_server_endpoint;
}

offer_service_state rx_offer_service::get_offer_state() const
{
    return m_offer_state;
}

option_arr_t rx_offer_service::get_ipv4_options() const
{
    return m_ipv4_options;
}

void rx_offer_service::stop_offer_ttl_timer()
{
    LOG_TRACE("START")
    std::lock_guard<std::mutex> lock(m_offer_timer_mutex);
    std::shared_ptr<timer_thread_impl> offer_ttl_timer_ptr{m_timer_ptr.lock()};
    if (offer_ttl_timer_ptr)
    {
        offer_ttl_timer_ptr->stop_timer();
        std::weak_ptr<timer_thread_impl> weak_offer_ttl_timer_ptr = offer_ttl_timer_ptr;
        m_tmr_thr_pool.release_timer_thread(weak_offer_ttl_timer_ptr);
        m_timer_ptr.reset();
    }
    LOG_TRACE("STOP")
}

void rx_offer_service::start_offer_ttl_timer()
{
    LOG_TRACE("START")

    if (0xFFFFFFU > m_offer_ttl)
    {
        std::lock_guard<std::mutex> stop_lock(m_offer_timer_mutex);
        if (m_timer_ptr.expired())
        {
            m_timer_ptr = m_tmr_thr_pool.get_timer_thread();
        }
        std::shared_ptr<timer_thread_impl> offer_ttl_timer_ptr{m_timer_ptr.lock()};
        if (offer_ttl_timer_ptr)
        { 
            if (offer_ttl_timer_ptr->is_running())
            {
                LOG_DEBUG("restarting OfferService TTL timer"
                          << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                          << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                          << "ttl:" << m_offer_ttl << "seconds }")
                offer_ttl_timer_ptr->restart_timer();
            }
            else
            {
                LOG_DEBUG("starting OfferService TTL timer"
                          << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                          << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                          << "ttl:" << m_offer_ttl << "seconds }")
                offer_ttl_timer_ptr->set_timer(std::chrono::seconds(m_offer_ttl));
                auto weak_ptr_self = std::weak_ptr<rx_offer_service>(shared_from_this());
                offer_ttl_timer_ptr->start_timer([weak_ptr_self]() {
                    auto weak_ptr_self_copy = weak_ptr_self.lock();
                    if (weak_ptr_self_copy)
                    {
                        weak_ptr_self_copy->on_expiry_offer_ttl_timer();
                    }
                    else
                    {
                        LOG_ERROR("could not proceed OfferService TTL timer : rx_offer_service object already expired")
                    }
                });
            }
        }
        else
        {
            LOG_ERROR("could not start OfferService TTL timer : no available timer"
                      << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                      << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                      << "ttl:" << HEX_FORMAT(m_offer_ttl) << "seconds }")
        }
    }
    else
    {
        LOG_DEBUG("OfferService TTL timer is not started : TTL is equal to or greater than 0xFFFFFF"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                  << "ttl:" << HEX_FORMAT(m_offer_ttl) << "seconds }")
    }

    LOG_TRACE("END")
}

void rx_offer_service::on_expiry_offer_ttl_timer()
{
    LOG_TRACE("START")
    LOG_WARN("OfferService TTL timer has expired"
             << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
             << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "}")

    // Mutex is used to release timer thread properly
    {
        std::lock_guard<std::mutex> stop_lock(m_offer_timer_mutex);
        if (!m_timer_ptr.expired())
        {
            m_tmr_thr_pool.release_timer_thread(m_timer_ptr);
            m_timer_ptr = std::weak_ptr<timer_thread_impl>();
        }
    }

    if (offer_service_state::READY == get_offer_state())
    {
        if (m_offer_ttl_expire_cbk)
        {
            m_offer_ttl_expire_cbk(m_service_id, m_instance_id, m_major_ver, m_minor_ver);
        }
    }

    LOG_TRACE("END")
}

void rx_offer_service::set_response_callback(const offer_response_cbk_t& callback)
{
    m_response_cbk = callback;
}

void rx_offer_service::start_response_timer(delay_t delay)
{
    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    std::shared_ptr<timer_thread_impl> response_timer_ptr{timer_ptr.lock()};
    if (response_timer_ptr)
    {
        uint8_t timer_id = 0U;
        {
            std::lock_guard<std::mutex> lk(m_response_timers_mutex);
            timer_id = get_next_timer_id();
            static_cast<void>(m_response_timers.emplace(timer_id, timer_ptr));
        }

        LOG_DEBUG("starting OfferService request-response timer"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id) << "major:"
                  << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "delay:" << delay << "ms"
                  << "}")
        response_timer_ptr->set_timer(std::chrono::milliseconds(delay));
        auto weak_ptr_self = std::weak_ptr<rx_offer_service>(shared_from_this());
        response_timer_ptr->start_timer([weak_ptr_self, timer_id]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                weak_ptr_self_copy->on_expiry_response_timer(timer_id);
            }
            else
            {
                LOG_ERROR(
                    "could not proceed OfferService request-response timer : rx_offer_service object already expired")
            }
        });
    }
    else
    {
        LOG_ERROR("could not start OfferService request-response timer : no available timer"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "}")
    }
}

void rx_offer_service::on_expiry_response_timer(uint8_t timer_id)
{
    LOG_DEBUG("OfferService request-response timer has expired"
              << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
              << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "}")
    {
        std::lock_guard<std::mutex> lk(m_response_timers_mutex);
        auto it = m_response_timers.find(timer_id);
        if (it != m_response_timers.end())
        {
            if (!it->second.expired())
            {
                m_tmr_thr_pool.release_timer_thread(it->second);
            }
            static_cast<void>(m_response_timers.erase(it));
        }
    }

    // Notify SD to send Subscribe as response to Offer
    if (m_response_cbk)
    {
        m_response_cbk(m_service_id, m_instance_id, m_major_ver);
    }
}

/**
 * \brief Gets the next timer ID
 * \return timer ID to identify which timer has expired
 */
uint8_t rx_offer_service::get_next_timer_id()
{
    m_next_timer_id = static_cast<uint8_t>((m_next_timer_id % std::numeric_limits<uint8_t>::max()) + 1U);
    return m_next_timer_id;
}

} // namespace someip
} // namespace com
} // namespace ara
