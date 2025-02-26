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

#ifndef SOMEIP_LIB_SD_RX_SUBSCRIBE_H
#define SOMEIP_LIB_SD_RX_SUBSCRIBE_H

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
#include <set>
#include <stdlib.h>

namespace ara
{
namespace com
{
namespace someip
{
using option_ptr_t = std::shared_ptr<option_impl>;
using option_arr_t = ara::core::Vector<option_ptr_t>;

/**
 * \struct remote_subscriber_s
 * \brief Struct containing info about remote subscribers
 */
struct remote_subscriber_s
{
    /* RULECHECKER_comment(1, 11, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    uint32_t counter = 0U;
    e_subscriber_state state{};
    uint32_t server_ttl = 0U;
    event_endpoint_s event_endpoint{};
    ip_endpoint_t src_endpoint{};
    ip_endpoint_t dst_endpoint{};
    option_arr_t ipv4_options{};
    bool should_invoke_callback = false;
    bool init_requested_flag    = true;
    ara::core::String server_app_name{};
};

using rx_subscribe_cbk_t        = std::function<void(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major,
                                              eventgroup_id_t eventgroup_id,
                                              const event_endpoint_s& event_endpoint)>;
using remote_subscribers_list_t = ara::core::Vector<std::shared_ptr<remote_subscriber_s>>;

/**
 * \brief Class for receiving Subscribe
 */
class rx_subscribe : public std::enable_shared_from_this<rx_subscribe>
{
public:
    /**
     * \brief Constructor
     */
    rx_subscribe();
    /**
     * \brief Constructor
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     */
    rx_subscribe(service_id_t service_id,
                 instance_id_t instance_id,
                 eventgroup_id_t eventgroup_id,
                 major_version_t major_ver);
    /**
     * \brief Destructor
     */
    ~rx_subscribe();
    // rule of five
    /**
     * \brief Deleted
     */
    rx_subscribe(const rx_subscribe&) = delete;
    /**
     * \brief Deleted
     */
    rx_subscribe(rx_subscribe&&) = delete;
    /**
     * \brief Deleted
     */
    rx_subscribe& operator=(const rx_subscribe&) = delete;
    /**
     * \brief Deleted
     */
    rx_subscribe& operator=(rx_subscribe&&) = delete;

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
     * \brief Sets Callback to service_discovery_manager for change in subscription state
     * \param[in] cbk rx_subscribe_cbk_t function
     */
    void set_rx_subscribe_callback(const rx_subscribe_cbk_t& cbk);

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
     * \brief Gets vector of remote_subscribers (m_clients_list)
     * \return vector of remote_subscribers as remote_subscribers_list_t
     */
    remote_subscribers_list_t get_clients_list();
    /**
     * \brief Gets the count of remote_subscribers
     * \return number of remote_subscribers as size_t
     */
    size_t get_client_count();
    /**
     * \brief Adds remote_subscriber to m_client_list
     * \param[out] remote_subscriber Remote client subscriber
     * \return
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
    bool add_client_to_list(std::shared_ptr<remote_subscriber_s> remote_subscriber);
    /**
     * \brief Gets remote_subscriber_s from m_clients_list
     * \param[in] event_endpoint Source endpoint of remote subscriber
     * \return
     */
    std::shared_ptr<remote_subscriber_s> find_client_in_list(const event_endpoint_s& event_endpoint);
    /**
     * \brief Removes specific remote_subscriber based on Source Endpoint
     * \param[in] event_endpoint Source Endpoint of remote_subscriber
     * \return true if client is successfully removed from the list otherwise false
     */
    bool del_client_from_list(const event_endpoint_s& event_endpoint);
    /**
     * \brief Starts Subscribe TTL per remote client endpoint subscriber
     * \param[in] event_endpoint Source Endpoint of remote subscriber
     * \param[in] ttl Subscribe TTL from received Subscribe Eventgroup Entry
     */
    void start_server_subscribe_ttl_timer(const event_endpoint_s& event_endpoint, uint32_t ttl);
    /**
     * \brief Stops Subscribe TTL per remote client endpoint subscriber
     * \param[in] event_endpoint Source Endpoint of remote subscriber
     */
    void stop_server_subscribe_ttl_timer(const event_endpoint_s& event_endpoint);
    /**
     * \brief Function Invoked when Subscribe TTL timer has expired
     * \param[in] event_endpoint Source Endpoint of remote_subscriber
     */
    void on_expiry_server_subscribe_ttl_timer(const event_endpoint_s& event_endpoint);

private:
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_ver;
    eventgroup_id_t m_eventgroup_id;
    remote_subscribers_list_t m_clients_list{};
    ara::core::Map<event_endpoint_s, std::weak_ptr<timer_thread_impl>> m_timer_map{};

    std::mutex m_subscribers_mutex{};
    std::mutex m_timers_mutex{};
    rx_subscribe_cbk_t m_rx_subscribe_cbk{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_SUBSCRIBE_H
