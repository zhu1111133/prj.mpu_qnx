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

#ifndef SOMEIP_LIB_SD_TX_OFFER_H
#define SOMEIP_LIB_SD_TX_OFFER_H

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
using send_offer_service_cbk_t = std::function<
    void(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver, minor_version_t minor_ver)>;

/**
 * \brief Class for sending Offer Service
 */
class tx_offer_service : public std::enable_shared_from_this<tx_offer_service>
{
public:
    /**
     * \brief Constructor
     */
    tx_offer_service();
    /**
     * \brief Constructor
     * \param[in] server_app_name Name of the server app
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] minor_ver Minor version of the service or service instance
     */
    tx_offer_service(const ara::core::String& server_app_name,
                     service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major_ver,
                     minor_version_t minor_ver);
    /**
     * \brief Destructor
     */
    ~tx_offer_service();
    // rule of five
    /**
     * \brief Deleted
     */
    tx_offer_service(const tx_offer_service&) = delete;
    /**
     * \brief Deleted
     */
    tx_offer_service(tx_offer_service&&) = delete;
    /**
     * \brief Deleted
     */
    tx_offer_service& operator=(const tx_offer_service&) = delete;
    /**
     * \brief Deleted
     */
    tx_offer_service& operator=(tx_offer_service&&) = delete;

    /**
     * \brief Sets Application name of local someip application server
     * \param[in] server_app_name String server application name
     */
    void set_server_app_name(const ara::core::String& server_app_name);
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
     * \brief Sets Offer Service Phase
     * \param[in] phase Phase of Offer Service (service_phase)
     */
    void set_service_phase(service_phase phase);
    /**
     * \brief Set State handling configuration (m_state_handling_cfg)
     * \param[in] state_handling_cfg Struct containing state handling config
     */
    void set_state_handling_cfg(const state_handling_cfg_s& state_handling_cfg);
    /**
     * \brief Set Offer Cyclic Delay
     * \param[in] delay Offer Cyclic Delay as config_param_s<uint32_t>
     */
    void set_cyclic_delay(config_param_s<uint32_t> delay);
    /**
     * \brief Set Minimum response delay
     * \param[in] delay_min Minimum delay as config_param_s<delay_t>
     */
    void set_resp_delay_min(config_param_s<delay_t> delay_min);
    /**
     * \brief Set Maximum response delay
     * \param[in] delay_max Maximum delay as config_param_s<delay_t>
     */
    void set_resp_delay_max(config_param_s<delay_t> delay_max);
    /**
     * \brief Set SD Endpoint from configuration
     * \param[in] sd_endpoint_cfg SD Endpoint configuration
     */
    void set_sd_endpoint_cfg(const service_discovery_config_s& sd_endpoint_cfg);
    /**
     * \brief Sets vector of eventgroup IDs (applicable eventgroups based on service-instance)
     * \param[in] eventgroup_list vector of eventgroup IDs (m_eventgroup_list)
     */
    void set_eventgroup_list(const ara::core::Vector<eventgroup_id_t>& eventgroup_list);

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
     * \brief Gets Offer Service Phase
     * \return Offer Service Phase as service_phase
     */
    service_phase get_service_phase();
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
     * \brief Gets Offer Cyclic Delay
     * \return offer cyclic delay as config_param_s<uint32_t>
     */
    config_param_s<uint32_t> get_cyclic_delay() const;
    /**
     * \brief Gets minimum response delay
     * \return minimum delay as config_param_s<delay_t>
     */
    config_param_s<delay_t> get_resp_delay_min() const;
    /**
     * \brief gets maximum response delay
     * \return maximum delay as config_param_s<delay_t>
     */
    config_param_s<delay_t> get_resp_delay_max() const;
    /**
     * \brief Gets SD Source IPv4 Address
     * \return IPv4 Address as String
     */
    ara::core::String get_sd_src_ipv4_addr() const;
    /**
     * \brief Gets SD Destination IPv4 Multicast Address
     * \return IPv4 Multicast Address as String
     */
    ara::core::String get_sd_dst_ipv4_multicast_addr() const;
    /**
     * \brief Gets SD Port
     * \return Port as uint16_t
     */
    uint16_t get_sd_port() const;
    /**
     * \brief Gets Eventgroup ID List
     * \return Vector of Eventgroup IDs
     */
    ara::core::Vector<eventgroup_id_t> get_eventgroup_list() const;
    /**
     * \brief Gets Server SOMEIP application name
     * \return application name as String
     */
    ara::core::String get_server_app_name() const;

    /**
     * \brief Starts Offer Service State Machine
     */
    void start_offer_service();
    /**
     * \brief Resume Find service state machine
     */
    void resume_state_machine();
    /**
     * \brief Stops Offer Service State Machine
     * Stops all active timers
     */
    void stop_offer_service();
    /**
     * \brief Sets Callback to service_discovery_manager to send Offer Service
     * \param[in] callback send_offer_service_cbk_t function
     */
    void set_send_offer_service_cbk(const send_offer_service_cbk_t& callback);

private:
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_ver;
    minor_version_t m_minor_ver;
    service_phase m_service_phase{};
    state_handling_cfg_s m_state_handling_cfg{};
    config_param_s<uint32_t> m_cyclic_delay{};
    config_param_s<delay_t> m_resp_delay_min{};
    config_param_s<delay_t> m_resp_delay_max{};
    service_discovery_config_s m_sd_endpoing_cfg{};
    ara::core::Vector<eventgroup_id_t> m_eventgroup_list{};
    ara::core::String m_server_app_name;

    send_offer_service_cbk_t m_send_offer_service_cbk{};

    std::mutex m_phase_mutex{};
    std::mutex m_service_phase_mutex{};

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

#endif // SOMEIP_LIB_SD_TX_OFFER_H
