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

#ifndef SOMEIP_MAP_HANDLER_TYPES_H
#define SOMEIP_MAP_HANDLER_TYPES_H

#include "handler_types.h"
#include "primitive_types.h"
#include "someip_constants.h"
#include "timer_thread_impl.h"

#include <ara/core/map.h>
#include <ara/core/string.h>
#include <condition_variable>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \struct service_key_s
 * \brief Service key struct comprised of service id, instance id, major, minor
 */
struct service_key_s
{
    service_id_t service   = 0U;
    instance_id_t instance = 0U;
    major_version_t major  = 0U;
    minor_version_t minor  = 0U;

    inline bool operator==(const service_key_s value) const
    {
        return ((service == value.service) && (instance == value.instance) && (major == value.major)
                && (minor == value.minor));
    }

    inline bool operator<(const service_key_s value) const
    {
        return (std::tie(service, instance, major, minor)
                < std::tie(value.service, value.instance, value.major, value.minor));
    }
};

/**
 * \struct route_key_s
 * \brief Routing key struct comprised of service id, instance id, major
 */
struct route_key_s
{
    service_id_t service   = 0U;
    instance_id_t instance = 0U;
    major_version_t major  = 0U;

    inline bool operator==(const route_key_s value) const
    {
        return ((service == value.service) && (instance == value.instance) && (major == value.major));
    }

    inline bool operator<(const route_key_s value) const
    {
        return (std::tie(service, instance, major) < std::tie(value.service, value.instance, value.major));
    }
};

/**
 * \struct offer_value_s
 * \brief Offer Value struct
 */
struct offer_value_s
{
    minor_version_t minor = 0U;
    bool is_available     = false;

    inline bool operator==(const offer_value_s value) const
    {
        return ((minor == value.minor) && (is_available == value.is_available));
    }

    inline bool operator<(const offer_value_s value) const
    {
        return (std::tie(minor, is_available) < std::tie(value.minor, value.is_available));
    }
};

/**
 * \struct eventgroup_key_s
 * \brief Eventgroup key struct
 */
struct eventgroup_key_s
{
    service_id_t service       = 0U;
    instance_id_t instance     = 0U;
    major_version_t major      = 0U;
    eventgroup_id_t eventgroup = 0U;
    event_id_t event           = 0U;

    inline bool operator==(const eventgroup_key_s value) const
    {
        return ((service == value.service) && (instance == value.instance) && (major == value.major)
                && (eventgroup == value.eventgroup) && (event == value.event));
    }

    inline bool operator<(const eventgroup_key_s value) const
    {
        return (std::tie(service, instance, major, eventgroup, event)
                < std::tie(value.service, value.instance, value.major, value.eventgroup, value.event));
    }
};

/**
 * \struct method_key_s
 * \brief Method key struct
 */
struct method_key_s
{
    service_id_t service   = 0U;
    instance_id_t instance = 0U;
    method_id_t method     = 0U;
    major_version_t major  = 0U;

    inline bool operator==(const method_key_s value) const
    {
        return ((service == value.service) && (instance == value.instance) && (method == value.method)
                && (major == value.major));
    }

    inline bool operator<(const method_key_s value) const
    {
        return (std::tie(service, instance, method, major)
                < std::tie(value.service, value.instance, value.method, value.major));
    }
};

/**
 * \struct event_key_s
 * \brief Event key struct comprised of service id, instance id, event id, major
 */
struct event_key_s
{
    service_id_t service   = 0U;
    instance_id_t instance = 0U;
    event_id_t event       = 0U;
    major_version_t major  = 0U;

    inline bool operator==(const event_key_s value) const
    {
        return ((service == value.service) && (instance == value.instance) && (event == value.event)
                && (major == value.major));
    }

    inline bool operator<(const event_key_s value) const
    {
        return (std::tie(service, instance, event, major)
                < std::tie(value.service, value.instance, value.event, value.major));
    }
};

/**
 * \struct availability_handler_key_s
 * \brief Availability handler key struct based on major version
 */
struct availability_handler_key_s
{
    service_id_t service   = 0U;
    instance_id_t instance = 0U;
    major_version_t major  = 0U;

    inline bool operator==(const availability_handler_key_s value) const
    {
        return ((service == value.service) && (instance == value.instance) && (major == value.major));
    }

    inline bool operator<(const availability_handler_key_s value) const
    {
        return (std::tie(service, instance, major) < std::tie(value.service, value.instance, value.major));
    }
};

/**
 * \struct availability_handler_minor_key_s
 * \brief Availability handler key based on minor version
 */
struct availability_handler_minor_key_s
{
    minor_version_t minor = 0U;
    bool any_flag         = false;

    inline bool operator==(const availability_handler_minor_key_s value) const
    {
        return ((minor == value.minor) && (any_flag == value.any_flag));
    }

    inline bool operator<(const availability_handler_minor_key_s value) const
    {
        return (std::tie(minor, any_flag) < std::tie(value.minor, value.any_flag));
    }
};

using service_key_t    = struct service_key_s;
using event_key_t      = struct event_key_s;
using eventgroup_key_t = struct eventgroup_key_s;

using availability_handler_key_t       = availability_handler_key_s;
using availability_handler_minor_key_t = availability_handler_minor_key_s;
using availability_handler_value_t     = ara::core::Map<availability_handler_minor_key_t, availability_handler_t>;
using availability_handler_map_t       = ara::core::Map<availability_handler_key_t, availability_handler_value_t>;

using subscription_handler_key_t = event_key_t;
using subscription_handler_map_t = std::map<subscription_handler_key_t, sub_state_handler_t>;

using method_handler_key_t = struct method_key_s;
using method_handler_map_t = std::map<method_handler_key_t, std::pair<message_handler_t, bool>>;

using event_handler_key_t = struct event_key_s;
using event_handler_map_t = std::map<event_handler_key_t, std::pair<message_handler_t, bool>>;

/**
 * \struct msg_info_s
 * \brief Message info struct, contains basic info of the message such as port, address, for both source and destination
 */
struct msg_info_s
{
    /* RULECHECKER_comment(1, 7, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    bool static_sd   = false;
    int tcp_src_port = 0;
    int udp_src_port = 0;
    int tcp_dst_port = 0;
    int udp_dst_port = 0;
    ara::core::String src_addr{};
    ara::core::String dst_addr{};
};

/**
 * \struct ip_endpoint_sock_s
 * \brief IP endpoint sock stuct, contains address and port
 */
struct ip_endpoint_sock_s
{
    /* RULECHECKER_comment(1, 2, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ara::core::String addr = "";
    port_t port            = 0;

    inline bool operator==(const ip_endpoint_sock_s& value) const
    {
        return ((0 == addr.compare(value.addr)) && (port == value.port));
    }

    inline bool operator!=(const ip_endpoint_sock_s& value) const
    {
        return ((0 != addr.compare(value.addr)) && (port != value.port));
    }
};
using ip_endpoint_sock_ptr_t = std::shared_ptr<ip_endpoint_sock_s>;

/**
 * \struct route_s
 * \brief Route struct, contains source and destination ip addresses, also a bool to check if the app is server or not
 */
struct route_s
{
    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    bool is_server = false;
    ip_endpoint_sock_s src{};
    ip_endpoint_sock_s dst{};
};

using rx_offer_key_t   = route_key_s;
using rx_offer_value_t = offer_value_s;
using rx_offer_map_t   = ara::core::Map<rx_offer_key_t, rx_offer_value_t>;

/**
 * \struct tx_route_key_s
 * \brief Tx Route key struct
 */
struct tx_route_key_s
{
    service_id_t service   = 0U;
    instance_id_t instance = 0U;
    major_version_t major  = 0U;

    inline bool operator==(const tx_route_key_s value) const
    {
        return ((service == value.service) && (instance == value.instance) && (major == value.major));
    }

    inline bool operator<(const tx_route_key_s value) const
    {
        return (std::tie(service, instance, major) < std::tie(value.service, value.instance, value.major));
    }
};

/**
 * \struct method_info_s
 * \brief Method information struct comprised of is_reliable and client_id
 */
struct method_info_s
{
    bool is_reliable      = false;
    client_id_t client_id = 0;
};
using method_info_ptr_t = std::shared_ptr<method_info_s>;

/**
 * \struct tx_request_route_s
 * \brief Tx Request Route struct
 */
struct tx_request_route_s
{
    /* RULECHECKER_comment(1, 4, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    minor_version_t minor = 0;
    route_s udp{};
    route_s tcp{};
    ara::core::Map<method_id_t, method_info_ptr_t> methods{};
};

/**
 * \struct tx_event_key_s
 * \brief Tx Event key struct
 */
struct tx_event_key_s
{
    service_id_t service   = 0U;
    instance_id_t instance = 0U;
    major_version_t major  = 0U;
    event_id_t event_id    = 0U;

    inline bool operator==(const tx_event_key_s value) const
    {
        return ((service == value.service) && (instance == value.instance) && (major == value.major)
                && (event_id == value.event_id));
    }

    inline bool operator<(const tx_event_key_s value) const
    {
        return (std::tie(service, instance, major, event_id)
                < std::tie(value.service, value.instance, value.major, value.event_id));
    }
};

/**
 * \struct tx_route_event_s
 * \brief Tx Route Event struct
 */
struct tx_route_event_s
{
    /* RULECHECKER_comment(1, 9, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    event_id_t event_id = 0U;
    ara::core::Vector<eventgroup_id_t> eventgroup_list{};
    ara::core::Vector<uint8_t> message{};
    bool is_field              = false;
    bool is_reliable           = false;
    interface_ver_t if_version = 0U;
    client_id_t client_id      = 0U;
    session_id_t session_id    = 0U;
    e_serializer serializer{};
};

using tx_request_route_ptr_t = std::shared_ptr<tx_request_route_s>;
using tx_request_route_map_t = ara::core::Map<tx_route_key_s, tx_request_route_ptr_t>;

using tx_route_event_ptr_t = std::shared_ptr<tx_route_event_s>;
using tx_route_event_map_t = ara::core::Map<tx_event_key_s, tx_route_event_ptr_t>;

using tx_offer_key_t   = route_key_s;
using tx_offer_value_t = ara::core::Map<minor_version_t, bool>;
using tx_offer_map_t   = ara::core::Map<tx_offer_key_t, tx_offer_value_t>;

/**
 * \struct rx_route_key_s
 * \brief Rx Route key struct
 */
struct rx_route_key_s
{
    /* RULECHECKER_comment(1, 5, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ara::core::String addr{};
    int port              = 0;
    bool is_reliable      = false;
    service_id_t service  = 0U;
    major_version_t major = 0U;

    inline bool operator==(const rx_route_key_s& value) const
    {
        return ((0 == addr.compare(value.addr)) && (port == value.port) && (service == value.service)
                && (major == value.major) && (is_reliable == value.is_reliable));
    }

    inline bool operator<(const rx_route_key_s& value) const
    {
        return (std::tie(addr, port, service, major, is_reliable)
                < std::tie(value.addr, value.port, value.service, value.major, value.is_reliable));
    }
};

/**
 * \struct rx_request_route_s
 * \brief Rx Request Route struct
 */
struct rx_request_route_s
{
    /* RULECHECKER_comment(1, 6, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    instance_id_t instance = 0;
    major_version_t major  = 0;
    minor_version_t minor  = 0;
    bool is_server         = false;
    ara::core::Vector<method_id_t> methods{};
    ara::core::Vector<source_endpoint_s> dst_endpoints{};
};
using rx_request_route_ptr_t = std::shared_ptr<rx_request_route_s>;
using rx_request_route_map_t = ara::core::Map<rx_route_key_s, rx_request_route_ptr_t>;

/**
 * \struct rx_request_info_s
 * \brief Rx Request information struct
 */
struct rx_request_info_s
{
    /* RULECHECKER_comment(1, 4, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    bool is_reliable = false;
    ip_endpoint_sock_s src{};
    ip_endpoint_sock_s dst{};
    interface_ver_t interface = 0;
};

struct rx_request_key_s
{
    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    request_id_t request_id = 0;
    message_id_t message_id   = 0;
    instance_id_t instance_id = 0;

    inline bool operator==(const rx_request_key_s value) const
    {
        return ((request_id == value.request_id) && (message_id == value.message_id) 
                && (instance_id == value.instance_id));
    }

    inline bool operator<(const rx_request_key_s value) const
    {
        return (std::tie(request_id, message_id, instance_id)
                < std::tie(value.request_id, value.message_id, value.instance_id));
    }
};

using rx_request_info_ptr_t = std::shared_ptr<rx_request_info_s>;
using rx_request_map_t      = ara::core::Map<rx_request_key_s, rx_request_info_ptr_t>;
using tx_session_t          = ara::core::Vector<session_id_t>;

/**
 * \struct tx_request_info_s
 * \brief Tx Request information struct
 */
struct tx_request_info_s
{
    /* RULECHECKER_comment(1, 7, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    bool is_reliable = false;
    ip_endpoint_sock_s src{};
    ip_endpoint_sock_s dst{};
    message_id_t message_id   = 0;
    interface_ver_t interface = 0;
    instance_id_t instance_id = 0;
    std::weak_ptr<timer_thread_impl> timer_thread{};
};
using tx_request_info_ptr_t = std::shared_ptr<tx_request_info_s>;
using tx_request_map_t      = ara::core::Map<request_id_t, tx_request_info_ptr_t>;

/**
 * \struct rx_eventgroup_key_s
 * \brief Rx Eventgroup key struct
 */
struct rx_eventgroup_key_s
{
    /* RULECHECKER_comment(1, 5, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    service_id_t service       = 0U;
    instance_id_t instance     = 0U;
    major_version_t major      = 0U;
    eventgroup_id_t eventgroup = 0U;
    event_endpoint_s endpoints{};

    inline bool operator==(const rx_eventgroup_key_s& value) const
    {
        return ((service == value.service) && (instance == value.instance) && (major == value.major)
                && (eventgroup == value.eventgroup) && (endpoints == value.endpoints));
    }

    inline bool operator<(const rx_eventgroup_key_s& value) const
    {
        return (std::tie(service, instance, major, eventgroup, endpoints)
                < std::tie(value.service, value.instance, value.major, value.eventgroup, value.endpoints));
    }
};

/**
 * \struct rx_init_event_info_s
 * \brief Rx Initial Event Information struct
 */
struct rx_init_event_info_s
{
    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ip_endpoint_t dst_endpoint{};
    ara::core::Vector<uint8_t> msg{};
    bool is_reliable = false;
};

using rx_init_event_info_ptr_t = std::shared_ptr<rx_init_event_info_s>;
using rx_event_map_t           = ara::core::Map<event_id_t, rx_init_event_info_ptr_t>;

/**
 * \struct tx_subscribe_info
 * \brief Tx Subscribe Information struct
 */
struct tx_subscribe_info
{
    /* RULECHECKER_comment(1, 12, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    service_id_t service_id    = 0U;
    instance_id_t instance_id  = 0U;
    major_version_t major      = 0U;
    eventgroup_id_t eventgroup = 0U;
    e_subscriber_state state{};
    event_endpoint_s endpoints{};
    ip_endpoint_t src_endpoint{};
    rx_event_map_t rx_event_list{};
    bool retry_connect = false;
    std::mutex m_retry_connect_mutex{};
    std::mutex m_subscription_initial_events{};
    std::condition_variable retry_connect_cv{};
    bool stopped = false;
};

/**
 * \struct tx_subscribe_map_key_s
 * \brief Tx Subscribe Map Key struct
 */
struct tx_subscribe_map_key_s
{
    service_id_t service       = 0U;
    instance_id_t instance     = 0U;
    major_version_t major      = 0U;
    eventgroup_id_t eventgroup = 0U;

    inline bool operator==(const tx_subscribe_map_key_s value) const
    {
        return ((service == value.service) && (instance == value.instance) && (major == value.major)
                && (eventgroup == value.eventgroup));
    }

    inline bool operator<(const tx_subscribe_map_key_s value) const
    {
        return (std::tie(service, instance, major, eventgroup)
                < std::tie(value.service, value.instance, value.major, value.eventgroup));
    }
};

using tx_eventgroup_entry_key_t = eventgroup_key_t;
using tx_subscribe_info_ptr_t   = std::shared_ptr<tx_subscribe_info>;
using tx_subscribe_map_t        = ara::core::Map<tx_subscribe_map_key_s, std::shared_ptr<tx_subscribe_info>>;

using rx_eventgroup_entry_key_t = struct rx_eventgroup_key_s;
using rx_eventgroup_endpoints_t = ara::core::Vector<event_endpoint_s>;
using rx_subscribe_map_t        = ara::core::Map<rx_eventgroup_entry_key_t, bool>;

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_MAP_HANDLER_TYPES_H
