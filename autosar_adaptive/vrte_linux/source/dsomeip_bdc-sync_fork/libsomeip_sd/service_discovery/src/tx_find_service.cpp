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

#include "tx_find_service.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Destructor
 */
tx_find_service::~tx_find_service()
{
    stop_state_machine();
}

/**
 * \brief Constructor
 */
tx_find_service::tx_find_service()
    : m_service_id(0),
      m_instance_id(0),
      m_major_ver(0),
      m_minor_ver(0),
      m_send_find_service_cbk(nullptr),
      m_find_ttl_expire_cbk(nullptr),
      m_stop_state_machine_flag(false)
{
}

/**
 * \brief Constructor
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_ver Major version of the service or service instance
 * \param[in] minor_ver Minor version of the service or service instance
 */
tx_find_service::tx_find_service(service_id_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major_ver,
                                 minor_version_t minor_ver)
    : m_service_id(service_id),
      m_instance_id(instance_id),
      m_major_ver(major_ver),
      m_minor_ver(minor_ver),
      m_send_find_service_cbk(nullptr),
      m_find_ttl_expire_cbk(nullptr),
      m_stop_state_machine_flag(false)
{
}

/**
 * \brief Sets the Service ID
 * \param[in] service_id Service ID of the service or service instance
 */
void tx_find_service::set_service_id(service_id_t service_id)
{
    m_service_id = service_id;
}

/**
 * \brief Sets the Instance ID
 * \param[in] instance_id Instance ID of the service or service instance
 */
void tx_find_service::set_instance_id(instance_id_t instance_id)
{
    m_instance_id = instance_id;
}

/**
 * \brief Sets the Major Version
 * \param[in] major_ver Major version of the service or service instance
 */
void tx_find_service::set_major_ver(major_version_t major_ver)
{
    m_major_ver = major_ver;
}

/**
 * \brief Sets the Minor version
 * \param[in] minor_ver Minor version of the service or service instance
 */
void tx_find_service::set_minor_ver(minor_version_t minor_ver)
{
    m_minor_ver = minor_ver;
}

/**
 * \brief Set SD Endpoints from configuration as vector (m_src_dst_endpoint_list)
 * \param[in] sd_endpoint_cfg_list vector of SD Endpoints
 */
void tx_find_service::set_sd_endpoint_cfg_list(const ara::core::Vector<service_discovery_config_s>& sd_endpoint_cfg_list)
{
    m_src_dst_endpoint_list = sd_endpoint_cfg_list;
}

/**
 * \brief Set State handling configuration (m_state_handling_cfg)
 * \param[in] state_handling_cfg Struct containing state handling config
 */
void tx_find_service::set_state_handling_cfg(const state_handling_cfg_s& state_handling_cfg)
{
    m_state_handling_cfg = state_handling_cfg;
}

/**
 * \brief Set Find TTL from Configuration
 * \param[in] find_ttl Find TTL as config_param_s<ttl_t>
 */
void tx_find_service::set_find_ttl(config_param_s<ttl_t> find_ttl)
{
    m_find_ttl = find_ttl;
}

/**
 * \brief add client application name into client list (m_client_name_list)
 * \param[in] client_name String application name of Client
 */
void tx_find_service::add_to_client_list(const ara::core::String& client_name)
{
    bool client_exists = false;
    for (auto& client : m_client_name_list)
    {
        if (client == client_name)
        {
            client_exists = true;
            break;
        }
    }

    if (!client_exists)
    {
        static_cast<void>(m_client_name_list.emplace(m_client_name_list.cend(), client_name));
    }
}

/**
 * \brief Sets Endpoint (source endpoint) from received offer
 * \param[in] server_endpoint Source endpoint from received offer
 */
void tx_find_service::set_server_endpoint(const ip_endpoint_t& server_endpoint)
{
    m_server_endpoint = server_endpoint;
}

/**
 * \brief Gets Service ID
 * \return Service ID in service_id_t format
 */
service_id_t tx_find_service::get_service_id() const
{
    return m_service_id;
}

/**
 * \brief Gets Instance ID
 * \return Instance ID in service_id_t format
 */
instance_id_t tx_find_service::get_instance_id() const
{
    return m_instance_id;
}

/**
 * \brief Gets Major version
 * \return Major version in major_version_t format
 */
major_version_t tx_find_service::get_major_ver() const
{
    return m_major_ver;
}

/**
 * \brief Gets Minor version
 * \return Minor version in minor_version_t format
 */
minor_version_t tx_find_service::get_minor_ver() const
{
    return m_minor_ver;
}

/**
 * \brief Gets minimum initial wait phase delay
 * \return minimum delay as config_param_s<delay_t>
 */
config_param_s<delay_t> tx_find_service::get_init_delay_min() const
{
    return m_state_handling_cfg.init_delay_min;
}

/**
 * \brief Gets maximum initial wait phase delay
 * \return maximum delay as config_param_s<delay_t>
 */
config_param_s<delay_t> tx_find_service::get_init_delay_max() const
{
    return m_state_handling_cfg.init_delay_max;
}

/**
 * \brief Gets repetition base delay
 * \return repetition base delay as config_param_s<uint32_t>
 */
config_param_s<uint32_t> tx_find_service::get_rep_base_delay() const
{
    return m_state_handling_cfg.rep_base_delay;
}

/**
 * \brief Gets maximum repetition
 * \return maximum repetition as config_param_s<uint8_t>
 */
config_param_s<uint8_t> tx_find_service::get_rep_max() const
{
    return m_state_handling_cfg.rep_max;
}

/**
 * \brief Gets Find Service TTL
 * \return Find Service TTL as config_param_s<ttl_t>
 */
config_param_s<ttl_t> tx_find_service::get_find_ttl() const
{
    return m_find_ttl;
}

/**
 * \brief Gets vector of SD Endpoints from Configuration
 * \return vector of SD Endpoints (m_src_dst_endpoint_list)
 */
ara::core::Vector<service_discovery_config_s> tx_find_service::get_sd_endpoint_list() const
{
    return m_src_dst_endpoint_list;
}

/**
 * \brief gets vector of Client Application names
 * \return vector of application name (m_client_name_list)
 */
ara::core::Vector<ara::core::String> tx_find_service::get_client_list() const
{
    return m_client_name_list;
}

/**
 * \brief gets size of client applications list
 * \return size of m_client_name_list as size_t
 */
size_t tx_find_service::get_client_count() const
{
    return m_client_name_list.size();
}

/**
 * \brief Gets Source Endpoint from received offer service entry
 * \return Source Endpoint from received offer service entry
 */
ip_endpoint_t tx_find_service::get_server_endpoint() const
{
    return m_server_endpoint;
}

/**
 * \brief Deletes specific application name from m_client_name_list
 * \param[in] client_name String client application name
 * \return size of m_client_name_list as int
 */
bool tx_find_service::del_from_client_list(const ara::core::String& client_name)
{
    bool is_removed = false;
    for (auto it = m_client_name_list.cbegin(); it != m_client_name_list.cend(); ++it)
    {
        if (*it == client_name)
        {
            static_cast<void>(m_client_name_list.erase(it));
            m_client_name_list.shrink_to_fit();
            is_removed = true;
            break;
        }
    }

    return is_removed;
}

/**
 * \brief Sets Callback to service_discovery_manager for sending find service
 * \param[in] callback find_service_cbk_t function
 */
void tx_find_service::set_send_find_service_cbk(const find_service_cbk_t& callback)
{
    m_send_find_service_cbk = callback;
}

/**
 * \brief Sets callback to service_discovery_manager for when Find TTL has expired
 * \param[in] callback find_service_cbk_t function
 */
void tx_find_service::set_find_ttl_expire_cbk(const find_service_cbk_t& callback)
{
    m_find_ttl_expire_cbk = callback;
}

/**
 * \brief Starts Find Service State Machine
 */
void tx_find_service::start_find_service()
{
    LOG_TRACE("START")
    m_stop_state_machine_flag = false;
    std::weak_ptr<thread_impl> thread_ptr{m_thr_pool.get_thread()};
    if (!thread_ptr.expired())
    {
        LOG_DEBUG("starting FindService state machine"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "}")
        auto weak_ptr_self = std::weak_ptr<tx_find_service>(shared_from_this());
        thread_ptr.lock()->run([weak_ptr_self]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                weak_ptr_self_copy->state_machine();
            }
            else
            {
                LOG_ERROR("could not proceed FindService state machine : tx_find_service object already expired")
            }
        });
    }
    else
    {
        LOG_ERROR("could not start FindService state machine : no available thread"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Stops Find Service
 */
void tx_find_service::stop_find_service()
{
    stop_state_machine();
}

/**
 * \brief Function Invoked when Offer Service is Received
 */
void tx_find_service::find_service_seen()
{
    stop_state_machine();
}

/**
 * \brief Function for Find service state machine
 */
void tx_find_service::state_machine()
{
    if (!m_stop_state_machine_flag)
    {
        // INITIAL_DELAY_MIN AND INITIAL_DELAY_MAX are configured
        if (m_state_handling_cfg.init_delay_min.is_set && m_state_handling_cfg.init_delay_max.is_set)
        {
            initial_wait_phase();
        }
    }

    if (!m_stop_state_machine_flag)
    {
        // REPETITIONS_MAX > 0 AND REPETITIONS_BASE_DELAY > 0
        if ((m_state_handling_cfg.rep_max.value > 0U) && (m_state_handling_cfg.rep_base_delay.value > 0U))
        {
            repetition_phase();
        }
    }

    if (!m_stop_state_machine_flag)
    {
        if ((m_find_ttl.is_set) && (m_find_ttl.value > 0U))
        {
            main_phase();
        }
    }
}

/**
 * \brief Stops Find service state machine
 */
void tx_find_service::stop_state_machine()
{
    {
        std::lock_guard<std::mutex> lock(m_phase_mutex);
        m_stop_state_machine_flag = true;
    }
    m_phase_condition.notify_all();
}

/**
 * \brief Function for Initial Wait Phase
 */
void tx_find_service::initial_wait_phase()
{
    LOG_TRACE("START")

    const uint32_t init_delay_min = get_init_delay_min().value;
    const uint32_t init_delay_max = get_init_delay_max().value;

    LOG_DEBUG("entering FindService initial wait phase"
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
        LOG_DEBUG("starting FindService initial wait timer"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                  << "delay:" << init_wait_delay << "ms }")
        std::unique_lock<std::mutex> lock(m_phase_mutex);
        auto weak_ptr_self = std::weak_ptr<tx_find_service>(shared_from_this());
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
                    LOG_ERROR("could not proceed initial phase wait_for() : tx_find_service already expired")
                }
                return ret;
            }));
        lock.unlock();

        LOG_DEBUG("FindService initial wait timer has expired"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "}")
    }
    else
    {
        LOG_DEBUG("FindService initial wait timer is not started : delay is set to 0 ms"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver) << "}")
    }

    if ((!m_stop_state_machine_flag) && (m_send_find_service_cbk))
    {
        m_send_find_service_cbk(m_service_id, m_instance_id, m_major_ver, m_minor_ver);
    }

    LOG_TRACE("END")
}

/**
 * \brief Function for Repetition Phase
 */
void tx_find_service::repetition_phase()
{
    LOG_TRACE("START")

    const uint32_t base_delay = m_state_handling_cfg.rep_base_delay.value;

    LOG_DEBUG("entering FindService repetition phase"
              << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
              << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
              << "max_repetition_count:" << m_state_handling_cfg.rep_max.value << "base_delay:" << base_delay << "ms }")

    int repetition_count = 0;

    while ((!m_stop_state_machine_flag) && (static_cast<uint8_t>(repetition_count) < m_state_handling_cfg.rep_max.value))
    {
        uint32_t repetition_delay = static_cast<uint32_t>(pow(2, repetition_count) * base_delay);
        LOG_DEBUG("starting FindService repetition timer"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                  << "repetition_count:" << repetition_count << "delay:" << repetition_delay << "ms }")

        std::unique_lock<std::mutex> lock(m_phase_mutex);
        auto weak_ptr_self = std::weak_ptr<tx_find_service>(shared_from_this());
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

        LOG_DEBUG("FindService repetition timer has expired"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                  << "repetition_count:" << repetition_count << "}")

        if ((!m_stop_state_machine_flag) && (m_send_find_service_cbk))
        {
            m_send_find_service_cbk(m_service_id, m_instance_id, m_major_ver, m_minor_ver);
        }

        repetition_count += 1;
    }

    LOG_TRACE("END")
}

/**
 * \brief Function for Main Phase
 */
void tx_find_service::main_phase()
{
    LOG_TRACE("START")

    LOG_DEBUG("entering FindService main phase"
              << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
              << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
              << "ttl:" << HEX_FORMAT(m_find_ttl.value) << "seconds }")

    if (0xFFFFFFU > m_find_ttl.value)
    {
        LOG_DEBUG("starting FindService TTL timer"
                  << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                  << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                  << "ttl:" << HEX_FORMAT(m_find_ttl.value) << "seconds }")

        std::unique_lock<std::mutex> lock(m_phase_mutex);
        auto weak_ptr_self = std::weak_ptr<tx_find_service>(shared_from_this());
        static_cast<void>(m_phase_condition.wait_for(lock, std::chrono::seconds(m_find_ttl.value), [weak_ptr_self]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            bool ret                = true;
            if (weak_ptr_self_copy)
            {
                ret = (true == weak_ptr_self_copy->m_stop_state_machine_flag);
            }
            else
            {
                LOG_DEBUG("could not proceed main phase wait_for() : tx_find_service object already expired")
            }
            return ret;
        }));
        lock.unlock();

        LOG_WARN("FindService TTL timer has expired"
                 << "{ service:" << HEX_FORMAT(m_service_id) << "instance:" << HEX_FORMAT(m_instance_id)
                 << "major:" << HEX_FORMAT(m_major_ver) << "minor:" << HEX_FORMAT(m_minor_ver)
                 << "ttl:" << HEX_FORMAT(m_find_ttl.value) << "seconds }")

        if ((!m_stop_state_machine_flag) && (m_find_ttl_expire_cbk))
        {
            m_find_ttl_expire_cbk(m_service_id, m_instance_id, m_major_ver, m_minor_ver);
        }
    }

    LOG_TRACE("END")
}

} // namespace someip
} // namespace com
} // namespace ara
