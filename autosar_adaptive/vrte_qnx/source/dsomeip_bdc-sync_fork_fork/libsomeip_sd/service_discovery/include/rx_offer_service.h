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

#ifndef SOMEIP_LIB_SD_RX_OFFER_H
#define SOMEIP_LIB_SD_RX_OFFER_H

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

namespace ara
{
namespace com
{
namespace someip
{
using offer_ttl_expire_cbk_t = std::function<
    void(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver, minor_version_t minor_ver)>;
using offer_response_cbk_t
    = std::function<void(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver)>;
using option_ptr_t = std::shared_ptr<option_impl>;
using option_arr_t = ara::core::Vector<option_ptr_t>;

/**
 * \brief Class for receiving Offer Service
 */
class rx_offer_service : public std::enable_shared_from_this<rx_offer_service>
{
public:
    /**
     * \brief Constructor
     */
    rx_offer_service();
    /**
     * \brief Constructor
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] minor_ver Minor version of the service or service instance
     */
    rx_offer_service(service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major_ver,
                     minor_version_t minor_ver);
    /**
     * \brief Destructor
     */
    ~rx_offer_service();
    // rule of five
    /**
     * \brief Deleted
     */
    rx_offer_service(const rx_offer_service&) = delete;
    /**
     * \brief Deleted
     */
    rx_offer_service(rx_offer_service&&) = delete;
    /**
     * \brief Deleted
     */
    rx_offer_service& operator=(const rx_offer_service&) = delete;
    /**
     * \brief Deleted
     */
    rx_offer_service& operator=(rx_offer_service&&) = delete;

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
     * \brief Sets Offer TTL from offer service entry
     * \param[in] offer_ttl Offer TTL of service entry
     */
    void set_offer_ttl(uint32_t offer_ttl);
    /**
     * \brief Sets offer service state
     * \param[in] state Offer Service State in offer_service_state format
     */
    void set_offer_state(offer_service_state state);
    /**
     * \brief Sets vector of eventgroup IDs (applicable eventgroups based on service-instance)
     * \param[in] eventgroup_list vector of eventgroup IDs (m_eventgroup_list)
     */
    void set_eventgroup_list(const ara::core::Vector<eventgroup_id_t>& eventgroup_list);
    /**
     * \brief Sets Endpoint (source endpoint) from received offer
     * \param[in] server_endpoint Source endpoint from received offer
     */
    void set_server_endpoint(const ip_endpoint_t& server_endpoint);
    /**
     * \brief Sets IPv4 Options from received Offer Entry Options
     * \param[in] options IPv4 Options in option_arr_t format
     */
    void set_ipv4_options(const option_arr_t& options);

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
     * \brief Gets Offer TTL
     * \return Offer TTL in uint32_t format
     */
    uint32_t get_offer_ttl() const;
    /**
     * \brief Gets Offer Service State
     * \return Offer service state in offer_service_state format
     */
    offer_service_state get_offer_state() const;
    /**
     * \brief Gets vector of eventgroup IDs
     * \return vector of eventgroup IDs
     */
    ara::core::Vector<eventgroup_id_t> get_eventgroup_list() const;
    /**
     * \brief Gets Source Endpoint from received offer service entry
     * \return Source Endpoint from received offer service entry
     */
    ip_endpoint_t get_server_endpoint() const;
    /**
     * \brief Gets IPv4 Options from received offer service entry
     * \return IPv4 Options from received offer service entry
     */
    option_arr_t get_ipv4_options() const;

    // Offer TTL Timer
    /**
     * \brief Sets Callback to service_discovery_manager for Offer TTL Expired
     * \param[in] callback offer_ttl_expire_cbk_t function
     */
    void set_offer_ttl_expire_callback(const offer_ttl_expire_cbk_t& callback);
    /**
     * \brief Starts Offer TTL Timer
     */
    void start_offer_ttl_timer();
    /**
     * \brief Stops Offer TTL timer
     */
    void stop_offer_ttl_timer();
    /**
     * \brief Function Invoked when Offer TTL timer has expired
     */
    void on_expiry_offer_ttl_timer();

    // Request-Response Timer
    /**
     * \brief Sets the function to invoke for sending response to offer
     * \param callback  Function to invoke for sending response to offer
     */
    void set_response_callback(const offer_response_cbk_t& callback);
    /**
     * \brief Starts the response timer with the specified delay
     * \param[in] delay Delay before sending response to offer
     */
    void start_response_timer(delay_t delay);
    /**
     * \brief Handles the processing when the Request-Response Timer has expired
     * \param[in] timer_id Identifier of the timer that expired
     */
    void on_expiry_response_timer(uint8_t timer_id);

private:
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_ver;
    minor_version_t m_minor_ver;
    uint32_t m_offer_ttl;
    offer_service_state m_offer_state;
    ara::core::Vector<eventgroup_id_t> m_eventgroup_list{};
    ip_endpoint_t m_server_endpoint{};

    offer_ttl_expire_cbk_t m_offer_ttl_expire_cbk{};
    option_arr_t m_ipv4_options{};

    std::weak_ptr<timer_thread_impl> m_timer_ptr{};

    offer_response_cbk_t m_response_cbk{};
    std::mutex m_response_timers_mutex{};
    std::mutex m_offer_timer_mutex{};
    ara::core::Map<uint8_t, std::weak_ptr<timer_thread_impl>> m_response_timers{};
    uint8_t m_next_timer_id;

    uint8_t get_next_timer_id();
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_OFFER_H
