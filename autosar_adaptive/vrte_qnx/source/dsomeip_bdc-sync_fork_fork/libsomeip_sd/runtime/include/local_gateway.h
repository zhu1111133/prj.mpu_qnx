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

#ifndef SOMEIP_LOCAL_GATEWAY_H
#define SOMEIP_LOCAL_GATEWAY_H

#include "primitive_types.h"
#include "sd_handler_types.h"
#include "service_discovery_manager.h"
#include "someip_utility.h"

#include <ara/core/map.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <memory>
#include <thread>

#include <queue>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Gateway class
 */
class local_gateway : public std::enable_shared_from_this<local_gateway>
{
public:
    /**
     * \brief Constructor
     * \param[in] apl_name Application name
     */
    local_gateway(const ara::core::String& apl_name);
    /**
     * \brief Destructor
     */
    virtual ~local_gateway();
    // rule of five
    /**
     * \brief Deleted
     */
    local_gateway() = delete;
    /**
     * \brief Deleted
     */
    local_gateway(const local_gateway&) = delete;
    /**
     * \brief Deleted
     */
    local_gateway(local_gateway&&) = delete;
    /**
     * \brief Deleted
     */
    local_gateway& operator=(const local_gateway&) = delete;
    /**
     * \brief Deleted
     */
    local_gateway& operator=(local_gateway&&) = delete;

    /**
     * \brief Initializes service_discovery_manager and sets its callback functions
     * \return True if success, otherwise False
     */
    bool init();
    /**
     * \brief Starts service_discovery_manager
     */
    void start();
    /**
     * \brief Stops service_discovery_manager
     */
    void stop();
    /**
     * \brief Function used for sending find_service message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] minor_version Minor version of the service or service instance
     */
    void find_service(service_id_t service_id,
                      instance_id_t instance_id,
                      major_version_t major_version,
                      minor_version_t minor_version);
    /**
     * \brief Function used for sending stop_find_service message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] minor_version Minor version of the service or service instance
     */
    void stop_find_service(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major_version,
                           minor_version_t minor_version);
    /**
     * \brief Function used for sending find_service message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instancid Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] minor_version Minor version of the service or service instance
     */
    void offer_service(service_id_t service_id,
                       instance_id_t instance_id,
                       major_version_t major_version,
                       minor_version_t minor_version);
    /**
     * \brief Function used for sending stop_offer_service message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instancid Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] minor_version Minor version of the service or service instance
     */
    void stop_offer_service(service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            minor_version_t minor_version);
    /**
     * \brief Subscribes the specified endpoint to the specified eventgroup
     * \param[in] service_id Unique identifier of the service
     * \param[in] instance_id Unique identifier of the service instance
     * \param[in] major_version Major version of the service
     * \param[in] eventgroup_id Unique identifier of the Eventgroup
     * \param[in] endpoints Endpoints to subscribe
     */
    void subscribe(service_id_t service_id,
                   instance_id_t instance_id,
                   major_version_t major_version,
                   eventgroup_id_t eventgroup_id,
                   const ara::core::Map<protocol_type, endpoint_t>& endpoints);
    /**
     * \brief Unsubscribe the specified endpoint to the specified eventgroup
     * \param[in] service_id Unique identifier of the service
     * \param[in] instance_id Unique identifier of the service instance
     * \param[in] major_version Major version of the service
     * \param[in] eventgroup_id Unique identifier of the Eventgroup
     * \param[in] endpoints Endpoints to subscribe
     */
    void unsubscribe(service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major_version,
                     eventgroup_id_t eventgroup_id,
                     const ara::core::Map<protocol_type, endpoint_t>& endpoints);
    /**
     * \brief Registers the specified handler for availability state changes
     * \param[in] handler Handler to invoke when service state changes (available, unavailable, expired)
     */
    void register_availability_handler(const sd_availability_handler_t& handler);
    /**
     * \brief Registers the specified handler for client's subscription state changes
     * \param[in] handler Handler to invoke when subscription state changes (subscribed, unsubscribed, expired)
     */
    void register_subscription_handler(const sd_subscription_handler_t& handler);
    /**
     * \brief Registers the specified handler for server's subscriber state changes
     * \param[in] handler Handler to invoke when subscriber state changes (subscribed, unsubscribed, expired)
     */
    void register_subscriber_handler(const sd_subscriber_handler_t& handler);
    /**
     * \brief Registers the specified handler for checking TCP connection status
     * \param[in] handler Handler to invoke to check TCP connection status
     */
    void register_tcp_state_handler(const sd_tcp_state_handler_t& handler);

private:
    void on_ttl_expiry_find_service(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major_version,
                                    minor_version_t minor_version,
                                    const ara::core::String&) const;
    void on_ttl_expiry_offer_service(service_id_t service_id,
                                     instance_id_t instance_id,
                                     major_version_t major_version,
                                     minor_version_t minor_version) const;
    void on_change_availability_status(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major_version,
                                       minor_version_t minor_version,
                                       bool is_available,
                                       bool is_reboot_detected,
                                       option_arr_t& endpoint_options) const;
    void on_change_client_subscription_status(service_id_t service_id,
                                              instance_id_t instance_id,
                                              eventgroup_id_t eventgroup_id,
                                              major_version_t major,
                                              bool is_subscribed,
                                              bool has_expired,
                                              option_arr_t& endpoint_options,
                                              bool is_reboot_detected,
                                              bool is_sent) const;
    void on_change_server_subscriber_status(service_id_t service_id,
                                            instance_id_t instance_id,
                                            eventgroup_id_t eventgroup_id,
                                            major_version_t major,
                                            bool is_subscribed,
                                            bool has_expired,
                                            option_arr_t& endpoint_options,
                                            bool request_flag,
                                            bool is_sent) const;

    void request_tcp_state(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major,
                           eventgroup_id_t eventgroup_id,
                           option_arr_t& endpoint_options);

    ara::core::String m_apl_name;
    service_discovery_manager& m_sd_mgr;

    sd_availability_handler_t m_sd_availability_cbk{};
    sd_subscription_handler_t m_sd_subscription_cbk{};
    sd_subscriber_handler_t m_sd_subscriber_cbk{};
    sd_tcp_state_handler_t m_sd_tcp_state_cbk{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LOCAL_GATEWAY_H
