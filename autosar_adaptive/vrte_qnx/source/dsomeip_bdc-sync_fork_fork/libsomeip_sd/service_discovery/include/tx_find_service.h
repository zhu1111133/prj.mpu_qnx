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

#ifndef SOMEIP_LIB_SD_TX_FIND_H
#define SOMEIP_LIB_SD_TX_FIND_H

#include "ara/core/string.h"
#include "defines.h"
#include "log_manager.h"
#include "primitive_types.h"
#include "sd_defines.h"
#include "someip_utility.h"
#include "thread_pool.h"

#include <ara/core/vector.h>
#include <condition_variable>
#include <map>
#include <math.h>
#include <memory>
#include <mutex>
#include <stdlib.h>

namespace ara
{
namespace com
{
namespace someip
{
using find_service_cbk_t = std::function<
    void(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver, minor_version_t minor_ver)>;

/**
 * \brief Class for sending Find Service
 */
class tx_find_service : public std::enable_shared_from_this<tx_find_service>
{
public:
    /**
     * \brief Constructor
     */
    tx_find_service();
    /**
     * \brief Constructor
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] minor_ver Minor version of the service or service instance
     */
    tx_find_service(service_id_t service_id,
                    instance_id_t instance_id,
                    major_version_t major_ver,
                    minor_version_t minor_ver);
    /**
     * \brief Destructor
     */
    ~tx_find_service();
    // rule of five
    /**
     * \brief Deleted
     */
    tx_find_service(const tx_find_service&) = delete;
    /**
     * \brief Deleted
     */
    tx_find_service(tx_find_service&&) = delete;
    /**
     * \brief Deleted
     */
    tx_find_service& operator=(const tx_find_service&) = delete;
    /**
     * \brief Deleted
     */
    tx_find_service& operator=(tx_find_service&&) = delete;

    /**
     * \brief Sets the Service ID
     * \param[in] service_id Service ID of the service or service instance
     */
    void set_service_id(service_id_t service_id);
    /**
     * \brief Sets the Instance ID
     * \param[in] instance_id Instance ID of the service or service instance
     */
    void set_instance_id(instance_id_t instance_id);
    /**
     * \brief Sets the Major Version
     * \param[in] major_ver Major version of the service or service instance
     */
    void set_major_ver(major_version_t major_ver);
    /**
     * \brief Sets the Minor version
     * \param[in] minor_ver Minor version of the service or service instance
     */
    void set_minor_ver(minor_version_t minor_ver);
    /**
     * \brief Set SD Endpoints from configuration as vector (m_src_dst_endpoint_list)
     * \param[in] sd_endpoint_cfg_list vector of SD Endpoints
     */
    void set_sd_endpoint_cfg_list(const ara::core::Vector<service_discovery_config_s>& sd_endpoint_cfg_list);
    /**
     * \brief Set State handling configuration (m_state_handling_cfg)
     * \param[in] state_handling_cfg Struct containing state handling config
     */
    void set_state_handling_cfg(const state_handling_cfg_s& state_handling_cfg);
    /**
     * \brief Set Find TTL from Configuration
     * \param[in] find_ttl Find TTL as config_param_s<ttl_t>
     */
    void set_find_ttl(config_param_s<ttl_t> find_ttl);
    /**
     * \brief add client application name into client list (m_client_name_list)
     * \param[in] client_name String application name of Client
     */
    void add_to_client_list(const ara::core::String& client_name);
    /**
     * \brief Sets Endpoint (source endpoint) from received offer
     * \param[in] server_endpoint Source endpoint from received offer
     */
    void set_server_endpoint(const ip_endpoint_t& server_endpoint);

    /**
     * \brief Gets Service ID
     * \return Service ID in service_id_t format
     */
    service_id_t get_service_id() const;
    /**
     * \brief Gets Instance ID
     * \return Instance ID in service_id_t format
     */
    instance_id_t get_instance_id() const;
    /**
     * \brief Gets Major version
     * \return Major version in major_version_t format
     */
    major_version_t get_major_ver() const;
    /**
     * \brief Gets Minor version
     * \return Minor version in minor_version_t format
     */
    minor_version_t get_minor_ver() const;
    /**
     * \brief Gets minimum initial wait phase delay
     * \return minimum delay as config_param_s<delay_t>
     */
    config_param_s<delay_t> get_init_delay_min() const;
    /**
     * \brief Gets maximum initial wait phase delay
     * \return maximum delay as config_param_s<delay_t>
     */
    config_param_s<delay_t> get_init_delay_max() const;
    /**
     * \brief Gets repetition base delay
     * \return repetition base delay as config_param_s<uint32_t>
     */
    config_param_s<uint32_t> get_rep_base_delay() const;
    /**
     * \brief Gets maximum repetition
     * \return maximum repetition as config_param_s<uint8_t>
     */
    config_param_s<uint8_t> get_rep_max() const;
    /**
     * \brief Gets Find Service TTL
     * \return Find Service TTL as config_param_s<ttl_t>
     */
    config_param_s<ttl_t> get_find_ttl() const;
    /**
     * \brief Gets vector of SD Endpoints from Configuration
     * \return vector of SD Endpoints (m_src_dst_endpoint_list)
     */
    ara::core::Vector<service_discovery_config_s> get_sd_endpoint_list() const;
    /**
     * \brief gets vector of Client Application names
     * \return vector of application name (m_client_name_list)
     */
    ara::core::Vector<ara::core::String> get_client_list() const;
    /**
     * \brief gets size of client applications list
     * \return size of m_client_name_list as size_t
     */
    size_t get_client_count() const;
    /**
     * \brief Gets Source Endpoint from received offer service entry
     * \return Source Endpoint from received offer service entry
     */
    ip_endpoint_t get_server_endpoint() const;

    /**
     * \brief Starts Find Service State Machine
     */
    void start_find_service();
    /**
     * \brief Stops Find Service
     */
    void stop_find_service();
    /**
     * \brief Resume Find service state machine
     */
    void resume_state_machine();
    /**
     * \brief Function Invoked when Offer Service is Received
     */
    void find_service_seen();
    /**
     * \brief Sets Callback to service_discovery_manager for sending find service
     * \param[in] callback find_service_cbk_t function
     */
    void set_send_find_service_cbk(const find_service_cbk_t& callback);
    /**
     * \brief Sets callback to service_discovery_manager for when Find TTL has expired
     * \param[in] callback find_service_cbk_t function
     */
    void set_find_ttl_expire_cbk(const find_service_cbk_t& callback);

    /**
     * \brief Deletes specific application name from m_client_name_list
     * \param[in] client_name String client application name
     * \return true if it could be removed, false otherwise
     */
    bool del_from_client_list(const ara::core::String& client_name);

private:
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_ver;
    minor_version_t m_minor_ver;
    state_handling_cfg_s m_state_handling_cfg{};
    config_param_s<ttl_t> m_find_ttl{};
    ara::core::Vector<service_discovery_config_s> m_src_dst_endpoint_list{};
    ara::core::Vector<ara::core::String> m_client_name_list{};
    ip_endpoint_t m_server_endpoint{};

    find_service_cbk_t m_send_find_service_cbk;
    find_service_cbk_t m_find_ttl_expire_cbk;

    std::mutex m_phase_mutex{};

    std::condition_variable m_phase_condition{};

    std::atomic<bool> m_stop_state_machine_flag{false};

    void initial_wait_phase();
    void repetition_phase();
    void main_phase();

    void state_machine();
    void stop_state_machine();
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_TX_FIND_H
