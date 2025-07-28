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

#ifndef SOMEIP_LIB_SD_TX_SUBSCRIBE_H
#define SOMEIP_LIB_SD_TX_SUBSCRIBE_H

#include "ara/core/map.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "defines.h"
#include "option_impl.h"
#include "primitive_types.h"
#include "sd_defines.h"
#include "timer_thread_pool.h"

#include <memory>
#include <mutex>
#include <stdlib.h>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \struct local_subscriber_s
 * \brief Struct containing info for a local subscriber
 */
struct local_subscriber_s
{
    /* RULECHECKER_comment(1, 11, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    source_endpoint_s src_endpoint{};
    uint8_t counter = 0U;
    std::weak_ptr<timer_thread_impl> timer_ptr{};
    ara::core::Vector<ara::core::String> client_name_list{};
    e_subscriber_state state{};
    bool is_retry_subscribe_running = false;
    bool stop_flag                  = false;
    bool is_sent_by_retry_subscribe = false;
    std::mutex retry_subscribe_mutex{};
    std::condition_variable retry_subscribe_cv{};
    std::condition_variable thread_end_cv{};
};

using option_ptr_t          = std::shared_ptr<option_impl>;
using option_arr_t          = ara::core::Vector<option_ptr_t>;
using tx_subscribe_cbk_t    = std::function<void(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major,
                                              eventgroup_id_t eventgroup_id,
                                              const source_endpoint_s& src_endpoint)>;
using endpoint_client_map_t = ara::core::Map<source_endpoint_s, std::shared_ptr<local_subscriber_s>>;

/**
 * \brief Class for sending Subscribe
 */
class tx_subscribe : public std::enable_shared_from_this<tx_subscribe>
{
public:
    /**
     * \brief Constructor
     */
    tx_subscribe();
    /**
     * \brief Constructor
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     */
    tx_subscribe(service_id_t service_id,
                 instance_id_t instance_id,
                 major_version_t major_ver,
                 eventgroup_id_t eventgroup_id);
    /**
     * \brief Destructor
     */
    ~tx_subscribe();
    // rule of five
    /**
     * \brief Deleted
     */
    tx_subscribe(const tx_subscribe&) = delete;
    /**
     * \brief Deleted
     */
    tx_subscribe(tx_subscribe&&) = delete;
    /**
     * \brief Deleted
     */
    tx_subscribe& operator=(const tx_subscribe&) = delete;
    /**
     * \brief Deleted
     */
    tx_subscribe& operator=(tx_subscribe&&) = delete;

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
     * \brief Sets the Eventgroup ID
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     */
    void set_eventgroup_id(eventgroup_id_t eventgroup_id);
    /**
     * \brief Sets the Major Version
     * \param[in] major_ver Major version of the service or service instance
     */
    void set_major_ver(major_version_t major_ver);
    /**
     * \brief Set minimum response delay
     * \param[in] delay minimum delay as config_param_s<delay_t>
     */
    void set_req_min_delay(config_param_s<delay_t> delay);
    /**
     * \brief set maximum response delay
     * \param[in] delay maximum delay as config_param_s<delay_t>
     */
    void set_req_max_delay(config_param_s<delay_t> delay);
    /**
     * \brief set subscribe ttl
     * \param[in] ttl subscriber ttl as config_param_s<delay_t>
     */
    void set_subscribe_ttl(config_param_s<delay_t> ttl);
    /**
     * \brief set multicast option from received subscribe ack message
     * \param[in] option multicast option as option_arr_t
     */
    void set_multicast_option(const option_arr_t& option);
    /**
     * \brief Sets Callback to service_discovery_manager for change in subscriptio state
     * \param[in] cbk tx_subscribe_cbk_t function
     */
    void set_tx_subscribe_callback(const tx_subscribe_cbk_t& cbk);
    /**
     * \brief set subscribe retry delay
     * \param[in] delay subscribe retry delay as config_param_s<delay_t>
     */
    void set_subscribe_retry_delay(config_param_s<delay_t> delay);
    /**
     * \brief set subscribe retry max
     * \param[in] max subscribe retry max as config_param_s<uint8_t>
     */
    void set_subscribe_retry_max(config_param_s<uint8_t> max);
    /**
     * \brief set whether subscribe retry is infinite
     * \param[in] max subscribe retry max as config_param_s<uint8_t>
     */
    void set_subscribe_retry_infinite(bool is_infinite);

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
     * \brief Gets Eventgroup ID
     * \return Eventgroup ID in eventgroup_id_t format
     */
    eventgroup_id_t get_eventgroup_id() const;
    /**
     * \brief Gets Major version
     * \return Major version in major_version_t format
     */
    major_version_t get_major_ver() const;
    /**
     * \brief Gets Subscribe TTL
     * \return Subscribe TTL as config_param_s<delay_t>
     */
    config_param_s<delay_t> get_subscribe_ttl() const;
    /**
     * \brief Gets minimum response delay
     * \return minimum delay as config_param_s<delay_t>
     */
    config_param_s<delay_t> get_req_min_delay() const;
    /**
     * \brief Gets maximum response delay
     * \return maximum response delay as config_param_s<delay_t>
     */
    config_param_s<delay_t> get_req_max_delay() const;
    /**
     * \brief Gets multicast option
     * \return multicast option as option_arr_t
     */
    option_arr_t get_multicast_option() const;
    /**
     * \brief Gets subscribe retry delay
     * \return subscribe retry delay as config_param_s<delay_t>
     */
    config_param_s<delay_t> get_subscribe_retry_delay() const;
    /**
     * \brief Gets subscribe retry maximum count
     * \return subscribe retry max as config_param_s<uint8_t>
     */
    config_param_s<uint8_t> get_subscribe_retry_max() const;
    /**
     * \brief Determines if subscribe retry is infinite
     * \return true if subscribe retry is infinite otherwise false
     */
    bool is_subscribe_retry_infinite() const;

    /**
     * \brief Adds local client endpoint of SOMEIP Application in m_endpoint_client_map
     * \param[in] src_endpoint Source Endpoint of Local SOMEIP Application
     * \param[in] local_subscriber local subscriber struct that contains client information
     */
    /* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
    void add_client_endpoint(const source_endpoint_s& src_endpoint,
                             std::shared_ptr<local_subscriber_s> local_subscriber);
    /**
     * \brief Adds application name of local SOMEIP Application in local_subscriber (client_name_list)
     * \param[out] local_subscriber local subscriber struct to be updated with application name list
     * \param[in] app_name application name of local client SOMEIP Application
     * \return true if application name is not inserted otherwise false
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
    static bool add_app_name_in_list(std::shared_ptr<local_subscriber_s> local_subscriber,
                                     const ara::core::String& app_name);

    /**
     * \brief Checks if Application name exist in local subscriber struct (local_subscriber_s)
     * \param[in] local_subscriber local_subscriber_s contains client subscriber information
     * \param[in] app_name application name of local SOMEIP client to be checked
     * \return true if application name exists otherwise false
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
    static bool check_app_name_exists(std::shared_ptr<local_subscriber_s> local_subscriber,
                                      const ara::core::String& app_name);

    /**
     * \brief Removes client endpoint from m_endpoint_client_map
     * \param[in] src_endpoint Source Endpoint to be removed from map
     * \returns true if successfully removed otherwise false
     */
    bool del_client_endpoint(const source_endpoint_s& src_endpoint);

    /**
     * \brief Removes application name from local_subscriber_s
     * \param[out] local_subscriber local_subscriber_s containing subscriber information
     * \param[in] app_name application name of SOMEIP client to be removed
     * \returns true if successfully removed otherwise false
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
    static bool del_app_name_in_list(std::shared_ptr<local_subscriber_s> local_subscriber,
                                     const ara::core::String& app_name);

    /**
     * \brief Gets the number of client endpoints for a specific subscription
     * \return size of client endpoint map (m_endpoint_client_map) as size_t
     */
    size_t get_client_endpoint_count();
    /**
     * \brief Gets the number of applications from a local_subscriber_s
     * \param[out] local_subscriber local_subscriber_s containing subscriber information
     * \return number of applications found in local_subscriber as size_t
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
    static size_t get_app_name_count(std::shared_ptr<local_subscriber_s> local_subscriber);

    /**
     * \brief Get local_subscriber by Source Endpoint from m_endpoint_client_map
     * \param[in] src_endpoint Source Endpoint of local SOMEIP Application
     * \return local subscriber as local_subscriber_s
     */
    std::shared_ptr<local_subscriber_s> get_client_endpoint(const source_endpoint_s& src_endpoint);
    /**
     * \brief Get local_subscriber by counter from m_endpoint_client_map
     * \param[in] counter subscribe counter from received subscribe ack message
     * \return local subscriber as local_subscriber_s
     */
    std::shared_ptr<local_subscriber_s> get_client_endpoint_by_counter(uint8_t counter);
    /**
     * \brief Get list of client endpoints from m_endpoint_client_map
     * \return vector of local_subscriber_s
     */
    ara::core::Vector<std::shared_ptr<local_subscriber_s>> get_client_endpoint_list();

    /**
     * \brief Start subscribe TTL per Client Endpoint
     * \param[in] src_endpoint Source Endpoint of Client
     */
    void start_subscribe_ttl(const source_endpoint_s& src_endpoint);
    /**
     * \brief Stop Subscribe TTL per client Endpoint
     * \param[in] src_endpoint Source Endpoint of client
     */
    void stop_subscribe_ttl(const source_endpoint_s& src_endpoint);
    /**
     * \brief Function Invoked when Subscribe TTL has expired
     * \param[in] src_endpoint Source Endpoint of Client whose TTL has expired
     */
    void on_expiry_subscribe_ttl(const source_endpoint_s& src_endpoint);

private:
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    eventgroup_id_t m_eventgroup_id;
    major_version_t m_major_ver;
    config_param_s<ttl_t> m_client_ttl{};

    config_param_s<delay_t> m_req_min_delay{};
    config_param_s<delay_t> m_req_max_delay{};
    option_arr_t m_multicast_option{};
    config_param_s<delay_t> m_subscribe_retry_delay{};
    config_param_s<uint8_t> m_subscribe_retry_max{};
    bool m_is_subscribe_retry_infinite;

    tx_subscribe_cbk_t m_tx_subscribe_cbk{};
    endpoint_client_map_t m_endpoint_client_map{};

    std::mutex m_endpoint_map_mutex{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_TX_SUBSCRIBE_H
