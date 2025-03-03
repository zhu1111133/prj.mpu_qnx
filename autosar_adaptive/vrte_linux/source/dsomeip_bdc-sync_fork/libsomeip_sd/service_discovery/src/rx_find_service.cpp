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
/**
 * \brief Constructor
 */
rx_find_service::rx_find_service()
    : m_service_id(0), m_instance_id(0), m_major_ver(0), m_minor_ver(0), m_next_timer_id(0)
{
}

/**
 * \brief Destructor
 */
rx_find_service::~rx_find_service()
{
    std::lock_guard<std::mutex> lk(m_timer_ptr_map_mutex);
    for (auto timer : m_timer_ptr_map)
    {
        if (!timer.second.expired())
        {
            timer.second.lock()->stop_timer();
            m_tmr_thr_pool.release_timer_thread(timer.second);
        }
    }
    m_timer_ptr_map.clear();
}

/**
 * \brief Constructor
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_ver Major version of the service or service instance
 * \param[in] minor_ver Minor version of the service or service instance
 */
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

/**
 * \brief Sets the Service ID
 * \param[in] service_id Service ID of the service or service instance
 */
void rx_find_service::set_service_id(service_id_t service_id)
{
    m_service_id = service_id;
}

/**
 * \brief Sets the Instance ID
 * \param[in] instance_id Instance ID of the service or service instance
 */
void rx_find_service::set_instance_id(instance_id_t instance_id)
{
    m_instance_id = instance_id;
}

/**
 * \brief Sets the Major Version
 * \param[in] major_ver Major version of the service or service instance
 */
void rx_find_service::set_major_ver(major_version_t major_ver)
{
    m_major_ver = major_ver;
}

/**
 * \brief Sets the Minor version
 * \param[in] minor_ver Minor version of the service or service instance
 */
void rx_find_service::set_minor_ver(minor_version_t minor_ver)
{
    m_minor_ver = minor_ver;
}

/**
 * \brief Sets vector of offer services (for unicast offer)
 * \param[in] tx_offer_list active offer services (main/repetition phase)
 */
void rx_find_service::set_offer_service_list(const tx_offer_list_t& tx_offer_list)
{
    m_offer_service_list = tx_offer_list;
}

/**
 * \brief Sets Callback to service_discovery_manager for sending unicast offer service
 * \param[in] callback rx_find_cbk_t function
 */
void rx_find_service::set_send_offer_service_cbk(const rx_find_cbk_t& callback)
{
    m_send_offer_service_cbk = callback;
}

/**
 * \brief Gets Service ID
 * \return Service ID in service_id_t format
 */
service_id_t rx_find_service::get_service_id() const
{
    return m_service_id;
}

/**
 * \brief Gets Instance ID
 * \return Instance ID in instance_id_t format
 */
instance_id_t rx_find_service::get_instance_id() const
{
    return m_instance_id;
}

/**
 * \brief Gets Major version
 * \return Major version in major_version_t format
 */
major_version_t rx_find_service::get_major_ver() const
{
    return m_major_ver;
}

/**
 * \brief Gets Minor version
 * \return Minor version in minor_version_t format
 */
minor_version_t rx_find_service::get_minor_ver() const
{
    return m_minor_ver;
}

/**
 * \brief Gets vector of offer services (for unicast offer)
 * \return vector of active offer services (main/repetition phase) as tx_offer_list_t
 */
tx_offer_list_t rx_find_service::get_offer_service_list() const
{
    return m_offer_service_list;
}

/**
 * \brief Gets number of timers that are currently running
 * \return number of timers running in size_t format
 */
size_t rx_find_service::get_running_timers_count()
{
    std::lock_guard<std::mutex> lk(m_timer_ptr_map_mutex);
    return m_timer_ptr_map.size();
}

/**
 * \brief Function to trigger start of response delay for unicast offer
 * \param[in] src_endpoint Source endpoint of sender
 */
void rx_find_service::start_response_timer(delay_t response_delay, const ip_endpoint_t& src_endpoint)
{
    LOG_TRACE("START")

    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    if (!timer_ptr.expired())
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
        timer_ptr.lock()->set_timer(std::chrono::milliseconds(response_delay));
        auto weak_ptr_self = std::weak_ptr<rx_find_service>(shared_from_this());
        timer_ptr.lock()->start_timer([weak_ptr_self, src_endpoint, timer_id]() {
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
