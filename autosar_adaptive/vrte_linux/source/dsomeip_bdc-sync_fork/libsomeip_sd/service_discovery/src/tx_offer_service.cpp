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

#include "tx_offer_service.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
tx_offer_service::tx_offer_service()
    : m_service_id(0),
      m_instance_id(0),
      m_major_ver(0),
      m_minor_ver(0),
      m_server_app_name(""),
      m_stop_state_machine_flag(false)
{
}

/**
 * \brief Destructor
 */
tx_offer_service::~tx_offer_service()
{
    stop_state_machine();
}

/**
 * \brief Constructor
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_ver Major version of the service or service instance
 * \param[in] minor_ver Minor version of the service or service instance
 */
tx_offer_service::tx_offer_service(const ara::core::String& server_app_name,
                                   service_id_t service_id,
                                   instance_id_t instance_id,
                                   major_version_t major_ver,
                                   minor_version_t minor_ver)
    : m_service_id(service_id),
      m_instance_id(instance_id),
      m_major_ver(major_ver),
      m_minor_ver(minor_ver),
      m_service_phase(service_phase::INIT),
      m_server_app_name(server_app_name),
      m_stop_state_machine_flag(false)
{
}

/**
 * \brief Sets Application name of local someip application server
 * \param[in] server_app_name String server application name
 */
void tx_offer_service::set_server_app_name(const ara::core::String& server_app_name)
{
    m_server_app_name = server_app_name;
}

/**
 * \brief Sets the Service ID
 * \param[in] service_id Service ID of the service or service instance
 */
void tx_offer_service::set_service_id(service_id_t service_id)
{
    m_service_id = service_id;
}

/**
 * \brief Sets the Instance ID
 * \param[in] instance_id Instance ID of the service or service instance
 */
void tx_offer_service::set_instance_id(instance_id_t instance_id)
{
    m_instance_id = instance_id;
}

/**
 * \brief Sets the Major Version
 * \param[in] major_ver Major version of the service or service instance
 */
void tx_offer_service::set_major_ver(major_version_t major_ver)
{
    m_major_ver = major_ver;
}

/**
 * \brief Sets the Minor version
 * \param[in] minor_ver Minor version of the service or service instance
 */
void tx_offer_service::set_minor_ver(minor_version_t minor_ver)
{
    m_minor_ver = minor_ver;
}

/**
 * \brief Sets Offer Service Phase
 * \param[in] phase Phase of Offer Service (service_phase)
 */
void tx_offer_service::set_service_phase(service_phase phase)
{
    std::lock_guard<std::mutex> lock(m_service_phase_mutex);
    m_service_phase = phase;
}

/**
 * \brief Set State handling configuration (m_state_handling_cfg)
 * \param[in] state_handling_cfg Struct containing state handling config
 */
void tx_offer_service::set_state_handling_cfg(const state_handling_cfg_s& state_handling_cfg)
{
    m_state_handling_cfg = state_handling_cfg;
}

/**
 * \brief Set Offer Cyclic Delay
 * \param[in] delay Offer Cyclic Delay as config_param_s<uint32_t>
 */
void tx_offer_service::set_cyclic_delay(config_param_s<uint32_t> delay)
{
    m_cyclic_delay = delay;
}

/**
 * \brief Set Minimum response delay
 * \param[in] delay_min Minimum delay as config_param_s<delay_t>
 */
void tx_offer_service::set_resp_delay_min(config_param_s<delay_t> delay_min)
{
    m_resp_delay_min = delay_min;
}

/**
 * \brief Set Maximum response delay
 * \param[in] delay_max Maximum delay as config_param_s<delay_t>
 */
void tx_offer_service::set_resp_delay_max(config_param_s<delay_t> delay_max)
{
    m_resp_delay_max = delay_max;
}

/**
 * \brief Set SD Endpoint from configuration
 * \param[in] sd_endpoint_cfg SD Endpoint configuration
 */
void tx_offer_service::set_sd_endpoint_cfg(const service_discovery_config_s& sd_endpoint_cfg)
{
    m_sd_endpoing_cfg = sd_endpoint_cfg;
}

/**
 * \brief Sets vector of eventgroup IDs (applicable eventgroups based on service-instance)
 * \param[in] eventgroup_list vector of eventgroup IDs (m_eventgroup_list)
 */
void tx_offer_service::set_eventgroup_list(const ara::core::Vector<eventgroup_id_t>& eventgroup_list)
{
    m_eventgroup_list = eventgroup_list;
}

/**
 * \brief Gets Service ID
 * \return Service ID in service_id_t format
 */
service_id_t tx_offer_service::get_service_id() const
{
    return m_service_id;
}

/**
 * \brief Gets Instance ID
 * \return Instance ID in service_id_t format
 */
instance_id_t tx_offer_service::get_instance_id() const
{
    return m_instance_id;
}

/**
 * \brief Gets Major version
 * \return Major version in major_version_t format
 */
major_version_t tx_offer_service::get_major_ver() const
{
    return m_major_ver;
}

/**
 * \brief Gets Minor version
 * \return Minor version in minor_version_t format
 */
minor_version_t tx_offer_service::get_minor_ver() const
{
    return m_minor_ver;
}

/**
 * \brief Gets minimum initial wait phase delay
 * \return minimum delay as config_param_s<delay_t>
 */
config_param_s<delay_t> tx_offer_service::get_init_delay_min() const
{
    return m_state_handling_cfg.init_delay_min;
}

/**
 * \brief Gets maximum initial wait phase delay
 * \return maximum delay as config_param_s<delay_t>
 */
config_param_s<delay_t> tx_offer_service::get_init_delay_max() const
{
    return m_state_handling_cfg.init_delay_max;
}

/**
 * \brief Gets repetition base delay
 * \return repetition base delay as config_param_s<uint32_t>
 */
config_param_s<uint32_t> tx_offer_service::get_rep_base_delay() const
{
    return m_state_handling_cfg.rep_base_delay;
}

/**
 * \brief Gets maximum repetition
 * \return maximum repetition as config_param_s<uint8_t>
 */
config_param_s<uint8_t> tx_offer_service::get_rep_max() const
{
    return m_state_handling_cfg.rep_max;
}

/**
 * \brief Gets Offer Cyclic Delay
 * \return offer cyclic delay as config_param_s<uint32_t>
 */
config_param_s<uint32_t> tx_offer_service::get_cyclic_delay() const
{
    return m_cyclic_delay;
}

/**
 * \brief Gets minimum response delay
 * \return minimum delay as config_param_s<delay_t>
 */
config_param_s<delay_t> tx_offer_service::get_resp_delay_min() const
{
    return m_resp_delay_min;
}

/**
 * \brief gets maximum response delay
 * \return maximum delay as config_param_s<delay_t>
 */
config_param_s<delay_t> tx_offer_service::get_resp_delay_max() const
{
    return m_resp_delay_max;
}

/**
 * \brief Gets SD Source IPv4 Address
 * \return IPv4 Address as String
 */
ara::core::String tx_offer_service::get_sd_src_ipv4_addr() const
{
    return m_sd_endpoing_cfg.src_ipv4_address;
}

/**
 * \brief Gets SD Destination IPv4 Multicast Address
 * \return IPv4 Multicast Address as String
 */
ara::core::String tx_offer_service::get_sd_dst_ipv4_multicast_addr() const
{
    return m_sd_endpoing_cfg.dst_ipv4_multicast_address;
}

/**
 * \brief Gets SD Port
 * \return Pirt as uint16_t
 */
uint16_t tx_offer_service::get_sd_port() const
{
    return m_sd_endpoing_cfg.port;
}

/**
 * \brief Gets Eventgroup ID List
 * \return Vector of Eventgroup IDs
 */
ara::core::Vector<eventgroup_id_t> tx_offer_service::get_eventgroup_list() const
{
    return m_eventgroup_list;
}

/**
 * \brief Gets Server SOMEIP application name
 * \return application name as String
 */
ara::core::String tx_offer_service::get_server_app_name() const
{
    return m_server_app_name;
}

/**
 * \brief Gets Offer Service Phase
 * \return Offer Service Phase as service_phase
 */
service_phase tx_offer_service::get_service_phase()
{
    std::lock_guard<std::mutex> lock(m_service_phase_mutex);
    return m_service_phase;
}

/**
 * \brief Sets Callback to service_discovery_manager to send Offer Service
 * \param[in] callback send_offer_service_cbk_t function
 */
void tx_offer_service::set_send_offer_service_cbk(const send_offer_service_cbk_t& callback)
{
    m_send_offer_service_cbk = callback;
}

/**
 * \brief Starts Offer Service State Machine
 */
void tx_offer_service::start_offer_service()
{
    LOG_TRACE("START")
    m_stop_state_machine_flag = false;
    std::weak_ptr<thread_impl> thread_ptr{m_thr_pool.get_thread()};
    if (!thread_ptr.expired())
    {
        LOG_DEBUG("starting OfferService state machine"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "}")
        auto weak_ptr_self = std::weak_ptr<tx_offer_service>(shared_from_this());
        thread_ptr.lock()->run([weak_ptr_self]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                weak_ptr_self_copy->state_machine();
            }
            else
            {
                LOG_ERROR("could not proceed OfferService state machine : tx_offer_service object already expired")
            }
        });
    }
    else
    {
        LOG_ERROR("could not start OfferService state machine : no thread available { service:"
                  << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function for Offer Service State Machine
 */
void tx_offer_service::state_machine()
{
    if (!m_stop_state_machine_flag)
    {
        // INITIAL_DELAY_MIN AND INITIAL_DELAY_MAX are configured
        if (m_state_handling_cfg.init_delay_min.is_set && m_state_handling_cfg.init_delay_max.is_set)
        {
            set_service_phase(service_phase::INITIAL_WAIT);
            initial_wait_phase();
        }
    }

    if (!m_stop_state_machine_flag)
    {
        // REPETITIONS_MAX > 0 AND REPETITIONS_BASE_DELAY > 0
        if ((m_state_handling_cfg.rep_max.value > 0U) && (m_state_handling_cfg.rep_base_delay.value > 0U))
        {
            set_service_phase(service_phase::REPETITION);
            repetition_phase();
        }
    }

    if (!m_stop_state_machine_flag)
    {
        // CYCLIC_OFFER_DELAY is configured AND CYCLIC_OFFER_DELAY > 0
        if ((m_cyclic_delay.is_set) && (m_cyclic_delay.value > 0U))
        {
            set_service_phase(service_phase::MAIN);
            main_phase();
        }
    }
}

/**
 * \brief Stops Offer Service State Machine
 */
void tx_offer_service::stop_state_machine()
{
    {
        std::lock_guard<std::mutex> lock(m_phase_mutex);
        m_stop_state_machine_flag = true;
    }
    m_phase_condition.notify_all();
    set_service_phase(service_phase::INIT);
}

/**
 * \brief Function for Initial Wait Phase
 */
void tx_offer_service::initial_wait_phase()
{
    LOG_TRACE("START")

    const uint32_t init_delay_min = get_init_delay_min().value;
    const uint32_t init_delay_max = get_init_delay_max().value;

    LOG_DEBUG("entering OfferService initial wait phase"
              << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
              << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
              << "delay_min:" << init_delay_min << "ms"
              << "delay_max:" << init_delay_max << "ms"
              << "}")

    uint32_t init_wait_delay = 0U;
    if (init_delay_max > init_delay_min)
    {
        init_wait_delay = someip_utility::get_random_num(init_delay_min, init_delay_max);
    }
    else if (init_delay_max == init_delay_min)
    {
        init_wait_delay = init_delay_max;
    }

    if (init_wait_delay > 0U)
    {
        LOG_DEBUG("starting OfferService initial wait timer"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                  << "delay:" << init_wait_delay << "ms }")

        std::unique_lock<std::mutex> lock(m_phase_mutex);
        auto weak_ptr_self = std::weak_ptr<tx_offer_service>(shared_from_this());
        static_cast<void>(
            m_phase_condition.wait_for(lock, std::chrono::milliseconds(init_wait_delay), [weak_ptr_self]() {
                auto weak_ptr_self_copy = weak_ptr_self.lock();
                bool ret                = true;
                if (weak_ptr_self_copy)
                {
                    ret = (true == weak_ptr_self_copy->m_stop_state_machine_flag);
                }
                else
                {
                    LOG_DEBUG("could not proceed initial phase wait_for() : tx_offer_service object already expired")
                }
                return ret;
            }));

        lock.unlock();

        LOG_DEBUG("OfferService initial wait timer has expired {"
                  << "service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "}")
    }
    else
    {
        LOG_DEBUG("OfferService initial wait timer is not started : delay is set to 0 ms"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "}")
    }

    if ((!m_stop_state_machine_flag) && (m_send_offer_service_cbk))
    {
        m_send_offer_service_cbk(m_service_id, m_instance_id, m_major_ver, m_minor_ver);
    }

    LOG_TRACE("END")
}

/**
 * \brief Function for Repetition Phase
 */
void tx_offer_service::repetition_phase()
{
    LOG_TRACE("START")

    const uint32_t base_delay = m_state_handling_cfg.rep_base_delay.value;

    LOG_DEBUG("entering OfferService repetition phase"
              << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
              << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
              << "max_repetition_count:" << m_state_handling_cfg.rep_max.value << "base_delay:" << base_delay << "ms }")

    int repetition_count = 0;

    while ((!m_stop_state_machine_flag) && (static_cast<uint8_t>(repetition_count) < m_state_handling_cfg.rep_max.value))
    {
        uint32_t repetition_delay = static_cast<uint32_t>(pow(2, repetition_count) * base_delay);
        LOG_DEBUG("starting OfferService repetition timer"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                  << "repetition_count:" << repetition_count << "delay:" << repetition_delay << "ms }")

        std::unique_lock<std::mutex> lock(m_phase_mutex);
        auto weak_ptr_self = std::weak_ptr<tx_offer_service>(shared_from_this());
        static_cast<void>(
            m_phase_condition.wait_for(lock, std::chrono::milliseconds(repetition_delay), [weak_ptr_self]() {
                auto weak_ptr_self_copy = weak_ptr_self.lock();
                bool ret                = true;
                if (weak_ptr_self_copy)
                {
                    ret = (true == weak_ptr_self_copy->m_stop_state_machine_flag);
                }
                else
                {
                    LOG_DEBUG("could not proceed repetition phase wait_for() : tx_find_service object already expired")
                }
                return ret;
            }));
        lock.unlock();

        LOG_DEBUG("OfferService repetition timer has expired"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                  << "repetition_count:" << repetition_count << "}")

        if ((!m_stop_state_machine_flag) && (m_send_offer_service_cbk))
        {
            m_send_offer_service_cbk(m_service_id, m_instance_id, m_major_ver, m_minor_ver);
        }

        repetition_count += 1;
    }

    LOG_TRACE("END")
}

/**
 * \brief Function for Main Phase
 */
void tx_offer_service::main_phase()
{
    LOG_TRACE("START")

    const uint32_t cyclic_delay = m_cyclic_delay.value;

    LOG_DEBUG("entering OfferService main phase"
              << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id) << "major:"
              << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "delay:" << cyclic_delay << "ms }")

    while (!m_stop_state_machine_flag)
    {
        LOG_DEBUG("starting OfferService cyclic timer"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                  << "delay:" << cyclic_delay << "ms }")

        std::unique_lock<std::mutex> lock(m_phase_mutex);
        auto weak_ptr_self = std::weak_ptr<tx_offer_service>(shared_from_this());
        static_cast<void>(m_phase_condition.wait_for(lock, std::chrono::milliseconds(cyclic_delay), [weak_ptr_self]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            bool ret                = true;
            if (weak_ptr_self_copy)
            {
                ret = (true == weak_ptr_self_copy->m_stop_state_machine_flag);
            }
            else
            {
                LOG_DEBUG("could not proceed main phase wait_for() : tx_offer_service object already expired")
            }
            return ret;
        }));
        lock.unlock();

        LOG_DEBUG("OfferService cyclic timer has expired"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "}")

        if ((!m_stop_state_machine_flag) && (m_send_offer_service_cbk))
        {
            m_send_offer_service_cbk(m_service_id, m_instance_id, m_major_ver, m_minor_ver);
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Stops Offer Service State Machine
 * Stops all active timers
 */
void tx_offer_service::stop_offer_service()
{
    stop_state_machine();
}

} // namespace someip
} // namespace com
} // namespace ara
