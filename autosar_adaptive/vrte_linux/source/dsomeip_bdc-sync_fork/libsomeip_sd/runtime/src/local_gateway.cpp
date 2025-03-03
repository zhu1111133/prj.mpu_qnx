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

#include "local_gateway.h"

#include "log_manager.h"

namespace ara
{
namespace com
{
namespace someip
{
using ip_option_ptr_t = std::shared_ptr<ip_option_impl>;

/**
 * \brief Constructor
 * \param[in] apl_name Application name
 */
local_gateway::local_gateway(const ara::core::String& apl_name)
    : m_apl_name(apl_name), m_sd_mgr(service_discovery_manager::get())
{
}

/**
 * \brief Destructor
 */
local_gateway::~local_gateway()
{
}

/**
 * \brief Initializes service_discovery_manager and sets its callback functions
 * \return True if success, otherwise False
 */
bool local_gateway::init()
{
    LOG_TRACE("START")
    bool initialized = true;

    if (!m_sd_mgr.init())
    {
        initialized = false;
        return initialized;
    }

    // If SD is not initialized, no need to continue processing
    auto weak_ptr_self = std::weak_ptr<local_gateway>(shared_from_this());

    // Set callback function: on FindService TTL expiration
    m_sd_mgr.set_find_ttl_expiry_cbk([weak_ptr_self](service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major,
                                                     minor_version_t minor,
                                                     const ara::core::String& apl_name) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            weak_ptr_self_copy->on_ttl_expiry_find_service(service_id, instance_id, major, minor, apl_name);
        }
        else
        {
            LOG_ERROR("could not proceed callback : local_gateway object already expired { function: "
                      "set_find_ttl_expiry_cbk() }")
        }
    });

    // Set callback function: on OfferService TTL expiration
    m_sd_mgr.set_offer_ttl_expiry_cbk([weak_ptr_self](service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major,
                                                      minor_version_t minor) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            weak_ptr_self_copy->on_ttl_expiry_offer_service(service_id, instance_id, major, minor);
        }
        else
        {
            LOG_ERROR("could not proceed callback : local_gateway object already expired { function: "
                      "on_ttl_expiry_offer_service() }")
        }
    });

    // Set callback function: on availability status change
    m_sd_mgr.set_availability_cbk([weak_ptr_self](service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major,
                                                  minor_version_t minor,
                                                  bool is_available,
                                                  bool is_reboot_detected,
                                                  option_arr_t& endpoint_options) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            weak_ptr_self_copy->on_change_availability_status(service_id,
                                                              instance_id,
                                                              major,
                                                              minor,
                                                              is_available,
                                                              is_reboot_detected,
                                                              endpoint_options);
        }
        else
        {
            LOG_ERROR("could not proceed callback : local_gateway object already expired { function: "
                      "on_change_availability_status() }")
        }
    });

    // Set callback function: on subscription status change
    m_sd_mgr.set_client_subscribe_cbk([weak_ptr_self](service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      eventgroup_id_t eventgroup_id,
                                                      major_version_t major,
                                                      bool is_subscribed,
                                                      bool has_expired,
                                                      option_arr_t& endpoint_options,
                                                      bool is_reboot_detected,
                                                      bool is_send_failed) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            weak_ptr_self_copy->on_change_client_subscription_status(service_id,
                                                                     instance_id,
                                                                     eventgroup_id,
                                                                     major,
                                                                     is_subscribed,
                                                                     has_expired,
                                                                     endpoint_options,
                                                                     is_reboot_detected,
                                                                     is_send_failed);
        }
        else
        {
            LOG_ERROR("could not proceed callback : local_gateway object already expired { function: "
                      "on_change_client_subscription_status() }")
        }
    });

    // Set callback function: on subscriber status change
    m_sd_mgr.set_server_subscribe_cbk([weak_ptr_self](service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      eventgroup_id_t eventgroup_id,
                                                      major_version_t major,
                                                      bool is_subscribed,
                                                      bool has_expired,
                                                      option_arr_t& endpoint_options,
                                                      bool request_flag,
                                                      bool is_sent) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            weak_ptr_self_copy->on_change_server_subscriber_status(service_id,
                                                                   instance_id,
                                                                   eventgroup_id,
                                                                   major,
                                                                   is_subscribed,
                                                                   has_expired,
                                                                   endpoint_options,
                                                                   request_flag,
                                                                   is_sent);
        }
        else
        {
            LOG_ERROR("could not proceed callback : local_gateway object already expired { function: "
                      "on_change_server_subscriber_status() }")
        }
    });

    m_sd_mgr.set_request_tcp_state_cbk([weak_ptr_self](service_id_t service_id,
                                                       instance_id_t instance_id,
                                                       major_version_t major,
                                                       eventgroup_id_t eventgroup_id,
                                                       option_arr_t& endpoints) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            weak_ptr_self_copy->request_tcp_state(service_id, instance_id, major, eventgroup_id, endpoints);
        }
        else
        {
            LOG_ERROR(
                "could not proceed callback : local_gateway object already expired { function: request_tcp_state() }")
        }
    });

    LOG_TRACE("END")
    return initialized;
}

/**
 * \brief Starts service_discovery_manager
 */
void local_gateway::start()
{
    m_sd_mgr.start();
}

/**
 * \brief Stops service_discovery_manager
 */
void local_gateway::stop()
{
    m_sd_mgr.stop();
}

/**
 * \brief Registers the specified handler for availability state changes
 * \param[in] handler Handler to invoke when service state changes (available, unavailable, expired)
 */
void local_gateway::register_availability_handler(const sd_availability_handler_t& handler)
{
    m_sd_availability_cbk = handler;
}

/**
 * \brief Registers the specified handler for client's subscription state changes
 * \param[in] handler Handler to invoke when subscription state changes (subscribed, unsubscribed, expired)
 */
void local_gateway::register_subscription_handler(const sd_subscription_handler_t& handler)
{
    m_sd_subscription_cbk = handler;
}

/**
 * \brief Registers the specified handler for server's subscriber state changes
 * \param[in] handler Handler to invoke when subscriber state changes (subscribed, unsubscribed, expired)
 */
void local_gateway::register_subscriber_handler(const sd_subscriber_handler_t& handler)
{
    m_sd_subscriber_cbk = handler;
}

/**
 * \brief Registers the specified handler for checking TCP connection status
 * \param[in] handler Handler to invoke to check TCP connection status
 */
void local_gateway::register_tcp_state_handler(const sd_tcp_state_handler_t& handler)
{
    m_sd_tcp_state_cbk = handler;
}

/**
 * \brief Function used for sending find_service message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 */
void local_gateway::find_service(service_id_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major_version,
                                 minor_version_t minor_version)
{
    LOG_TRACE("START")

    m_sd_mgr.local_find_service(m_apl_name, service_id, instance_id, major_version, minor_version);

    LOG_TRACE("END")
}

/**
 * \brief Function used for sending stop_find_service message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 */
void local_gateway::stop_find_service(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major_version,
                                      minor_version_t minor_version)
{
    LOG_TRACE("START")

    m_sd_mgr.local_stop_find_service(m_apl_name, service_id, instance_id, major_version, minor_version);

    LOG_TRACE("END")
}

/**
 * \brief Function used for sending find_service message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instancid Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 */
void local_gateway::offer_service(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major_version,
                                  minor_version_t minor_version)
{
    LOG_TRACE("START")

    m_sd_mgr.local_offer_service(m_apl_name, service_id, instance_id, major_version, minor_version);

    LOG_TRACE("END")
}

/**
 * \brief Function used for sending stop_offer_service message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instancid Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 */
void local_gateway::stop_offer_service(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major_version,
                                       minor_version_t minor_version)
{
    LOG_TRACE("START")

    m_sd_mgr.local_stop_offer_service(service_id, instance_id, major_version, minor_version);

    LOG_TRACE("END")
}

/**
 * \brief Subscribes the specified endpoint to the specified eventgroup
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] eventgroup_id Unique identifier of the Eventgroup
 * \param[in] endpoints Endpoints to subscribe
 */
void local_gateway::subscribe(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major_version,
                              eventgroup_id_t eventgroup_id,
                              const ara::core::Map<protocol_type, endpoint_t>& endpoints)
{
    LOG_TRACE("START")

    source_endpoint_s source_endpoint;
    for (const auto& endpoint : endpoints)
    {
        if (endpoint.first == protocol_type::TCP)
        {
            source_endpoint.ip_addr  = someip_utility::convert_ipv4_addr_to_string(endpoint.second.first);
            source_endpoint.tcp_port = endpoint.second.second;
        }
        else if (endpoint.first == protocol_type::UDP)
        {
            source_endpoint.ip_addr  = someip_utility::convert_ipv4_addr_to_string(endpoint.second.first);
            source_endpoint.udp_port = endpoint.second.second;
        }
        // else, invalid protocol
    }

    m_sd_mgr.local_subscribe(m_apl_name, service_id, instance_id, major_version, eventgroup_id, source_endpoint);

    LOG_TRACE("END")
}

/**
 * \brief Unsubscribe the specified endpoint to the specified eventgroup
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] eventgroup_id Unique identifier of the Eventgroup
 * \param[in] endpoints Endpoints to subscribe
 */
void local_gateway::unsubscribe(service_id_t service_id,
                                instance_id_t instance_id,
                                major_version_t major_version,
                                eventgroup_id_t eventgroup_id,
                                const ara::core::Map<protocol_type, endpoint_t>& endpoints)
{
    LOG_TRACE("START")

    source_endpoint_s source_endpoint;
    for (const auto& endpoint : endpoints)
    {
        if (endpoint.first == protocol_type::TCP)
        {
            source_endpoint.ip_addr  = someip_utility::convert_ipv4_addr_to_string(endpoint.second.first);
            source_endpoint.tcp_port = endpoint.second.second;
        }
        else if (endpoint.first == protocol_type::UDP)
        {
            source_endpoint.ip_addr  = someip_utility::convert_ipv4_addr_to_string(endpoint.second.first);
            source_endpoint.udp_port = endpoint.second.second;
        }
        // else, invalid protocol
    }

    m_sd_mgr.local_unsubscribe(m_apl_name, service_id, instance_id, major_version, eventgroup_id, source_endpoint);

    LOG_TRACE("END")
}

/**
 * \brief Invoked when find service TTL expires
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 * \param[in] apl_name Application name (currently unused)
 */
void local_gateway::on_ttl_expiry_find_service(service_id_t service_id,
                                               instance_id_t instance_id,
                                               major_version_t major_version,
                                               minor_version_t minor_version,
                                               const ara::core::String&) const
{
    LOG_TRACE("START")

    if (m_sd_availability_cbk)
    {
        LOG_DEBUG("notifying FindService TTL expiration to AA {"
                  << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_version) << "minor:" << HEX_FORMAT(minor_version) << "}")
        ara::core::Map<protocol_type, endpoint_t> endpoints;
        /* RULECHECKER_comment(9, 1, check_enum_usage_overloaded_operator, "Enum type used as function parameter can be ignored.", false) */
        m_sd_availability_cbk(service_id,
                              instance_id,
                              major_version,
                              minor_version,
                              endpoints,
                              false,
                              false,
                              true,
                              e_availability_status::E_FIND_TTL_EXPIRED);
    }

    LOG_TRACE("END")
}

/**
 * \brief Invoked when offer service TTL expires
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 */
void local_gateway::on_ttl_expiry_offer_service(service_id_t service_id,
                                                instance_id_t instance_id,
                                                major_version_t major_version,
                                                minor_version_t minor_version) const
{
    LOG_TRACE("START")

    if (m_sd_availability_cbk)
    {
        LOG_DEBUG("notifying FindService TTL expiration to AA {"
                  << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_version) << "minor:" << HEX_FORMAT(minor_version) << "}")
        ara::core::Map<protocol_type, endpoint_t> endpoints;
        /* RULECHECKER_comment(9, 1, check_enum_usage_overloaded_operator, "Enum type used as function parameter can be ignored.", false) */
        m_sd_availability_cbk(service_id,
                              instance_id,
                              major_version,
                              minor_version,
                              endpoints,
                              false,
                              false,
                              true,
                              e_availability_status::E_OFFER_TTL_EXPIRED);
    }

    LOG_TRACE("END")
}

/**
 * \brief
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 * \param[in] is_available True if service is available, otherwise False
 * \param[in] is_reboot_detected True if reboot is detected, otherwise False
 * \param[out] endpoint_options Endpoint options
 */
void local_gateway::on_change_availability_status(service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major_version,
                                                  minor_version_t minor_version,
                                                  bool is_available,
                                                  bool is_reboot_detected,
                                                  option_arr_t& endpoint_options) const
{
    LOG_TRACE("START")
    ara::core::Map<protocol_type, endpoint_t> endpoints;

    if (is_available)
    {
        for (auto& option : endpoint_options)
        {
            ip_option_ptr_t ip_option            = std::dynamic_pointer_cast<ip_option_impl>(option);
            endpoints[ip_option->get_protocol()] = std::make_pair(ip_option->get_IP_address_integer(),
                                                                  ip_option->get_port());
        }
    }
    if (m_sd_availability_cbk)
    {
        LOG_DEBUG("notifying availability status to AA {"
                  << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_version) << "minor:" << HEX_FORMAT(minor_version)
                  << "is_available:" << is_available << "reboot_detected:" << is_reboot_detected << "}")
        /* RULECHECKER_comment(9, 1, check_enum_usage_overloaded_operator, "Enum type used as function parameter can be ignored.", false) */
        m_sd_availability_cbk(service_id,
                              instance_id,
                              major_version,
                              minor_version,
                              endpoints,
                              is_reboot_detected,
                              is_available,
                              false,
                              e_availability_status::E_UPDATED);
    }

    LOG_TRACE("END")
}

/**
 * \brief
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] is_subscribed True if subscribed, otherwise False
 * \param[in] has_expired True if expired, otherwise False
 * \param[out] endpoint_options Endpoint options
 * \param[in] apl_name Application name
 * \param[in] is_reboot_detected True if reboot is detected, otherwise False
 * \param[in] is_sent True if sending subscribe message is successful, otherwise
 * False
 */
void local_gateway::on_change_client_subscription_status(service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         eventgroup_id_t eventgroup_id,
                                                         major_version_t major,
                                                         bool is_subscribed,
                                                         bool has_expired,
                                                         option_arr_t& endpoint_options,
                                                         bool is_reboot_detected,
                                                         bool is_sent) const
{
    if (m_sd_subscription_cbk)
    {
        LOG_DEBUG("notifying subscription status to AA {"
                  << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "major:" << HEX_FORMAT(major)
                  << "subscribed :" << is_subscribed << "has_expired:" << has_expired
                  << "reboot_detected:" << is_reboot_detected << "is_sent:" << is_sent << "}")

        endpoint_t mcast_endpoint;
        if (endpoint_options.size() != 0U)
        {
            ip_option_ptr_t ip_option = std::dynamic_pointer_cast<ip_option_impl>(endpoint_options.at(0U));
            mcast_endpoint            = std::make_pair(ip_option->get_IP_address_integer(), ip_option->get_port());
        }

        m_sd_subscription_cbk(service_id,
                              instance_id,
                              major,
                              eventgroup_id,
                              mcast_endpoint,
                              is_reboot_detected,
                              is_subscribed,
                              has_expired,
                              is_sent);
    }
}

/**
 * \brief
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] is_subscribed True if subscribed, otherwise False
 * \param[in] has_expired True if expired, otherwise False
 * \param[out] endpoint_options Endpoint options
 * \param[in] apl_name Application name
 * \param[in] request_flag True if request, otherwise False
 */
void local_gateway::on_change_server_subscriber_status(service_id_t service_id,
                                                       instance_id_t instance_id,
                                                       eventgroup_id_t eventgroup_id,
                                                       major_version_t major,
                                                       bool is_subscribed,
                                                       bool has_expired,
                                                       option_arr_t& endpoint_options,
                                                       bool request_flag,
                                                       bool is_sent) const
{
    LOG_DEBUG("notifying subscriber status to AA {"
              << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "eventgroup:"
              << HEX_FORMAT(eventgroup_id) << "major:" << HEX_FORMAT(major) << "request_flag:" << request_flag
              << "subscribed:" << is_subscribed << "has_expired:" << has_expired << "is_sent:" << is_sent << "}")

    ara::core::Map<protocol_type, endpoint_t> endpoints;

    for (auto& option : endpoint_options)
    {
        ip_option_ptr_t ip_option            = std::dynamic_pointer_cast<ip_option_impl>(option);
        endpoints[ip_option->get_protocol()] = std::make_pair(ip_option->get_IP_address_integer(),
                                                              ip_option->get_port());
    }

    if (m_sd_subscriber_cbk)
    {
        m_sd_subscriber_cbk(service_id,
                            instance_id,
                            major,
                            eventgroup_id,
                            endpoints,
                            request_flag,
                            is_subscribed,
                            has_expired,
                            is_sent);
    }
}

/**
 * \brief Sends a request to server application to check the connection status of the TCP endpoint
 * \param[in] service_id    Unique identifier of the service
 * \param[in] instance_id   Unique identifier of the service instance
 * \param[in] major         Major version of the service
 * \param[in] eventgroup_id Unique identifier of the eventgroup
 * \param[in] endpoint_options Eventgroup endpoint options
 */
void local_gateway::request_tcp_state(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major,
                                      eventgroup_id_t eventgroup_id,
                                      option_arr_t& endpoint_options)
{
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    event_endpoint_s event_endpoints;
    bool is_connected = false;

    for (auto& option : endpoint_options)
    {
        ip_option_ptr_t ip_option            = std::dynamic_pointer_cast<ip_option_impl>(option);
        endpoints[ip_option->get_protocol()] = std::make_pair(ip_option->get_IP_address_integer(),
                                                              ip_option->get_port());
    }

    if (m_sd_tcp_state_cbk)
    {
        m_sd_tcp_state_cbk(service_id, instance_id, major, endpoints, is_connected);

        for (auto& ep : endpoints)
        {
            if (ep.first == protocol_type::TCP)
            {
                event_endpoints.tcp.first  = someip_utility::convert_ipv4_addr_to_string(ep.second.first);
                event_endpoints.tcp.second = static_cast<port_t>(ep.second.second);
            }
            else if (ep.first == protocol_type::UDP)
            {
                event_endpoints.udp.first  = someip_utility::convert_ipv4_addr_to_string(ep.second.first);
                event_endpoints.udp.second = static_cast<port_t>(ep.second.second);
            }
        }

        m_sd_mgr.send_subscribe_response(service_id, instance_id, major, eventgroup_id, event_endpoints, is_connected);
    }
}

} // namespace someip
} // namespace com
} // namespace ara
