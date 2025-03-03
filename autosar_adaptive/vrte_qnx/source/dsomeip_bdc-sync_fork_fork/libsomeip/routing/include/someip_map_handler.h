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

#ifndef SOMEIP_MAP_HANDLER_H
#define SOMEIP_MAP_HANDLER_H

#include "enumeration_types.h"
#include "handler_types.h"
#include "primitive_types.h"
#include "someip_constants.h"
#include "someip_map_types.h"
#include "someip_types.h"

#include <algorithm>
#include <ara/core/map.h>
#include <mutex>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \enum e_map_entry_state
 * \brief Enum class used for determining if an entry has been added or not in the map
 */
enum class e_map_entry_state
{
    E_ADDED,
    E_DELETED
};

/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
using tx_request_route_handler_t = std::function<void(tx_route_key_s, tx_request_route_ptr_t, e_map_entry_state)>;
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
using rx_request_route_handler_t = std::function<void(const rx_route_key_s&, rx_request_route_ptr_t, e_map_entry_state)>;

using eventgroup_event_pair_t      = std::pair<eventgroup_id_t, ara::core::Vector<event_id_t>>;
using eventgroup_event_list_pair_t = ara::core::Vector<eventgroup_event_pair_t>;
/**
 * \brief Class used for handling someip map, such as handlers for subscription, availability and the like
 */
class someip_map_handler
{
public:
    /**
     * \brief Adds the availability handler in the map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     * \param[in] any_flag Flag indicated whether minor version of FindService is minor version or ANY
     * \param[in] handler function to be called when service is available
     */
    void add_availability_handler(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major,
                                  minor_version_t minor,
                                  bool any_flag,
                                  const availability_handler_t& handler);
    /**
     * \brief Deletes the availability handler in the map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     * \param[in] any_flag Flag indicated whether minor version of FindService is minor version or ANY
     */
    void del_availability_handler(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major,
                                  minor_version_t minor,
                                  bool any_flag);
    /**
     * \brief Gets the availability handler in the map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     * \return availability handler
     */
    ara::core::Vector<availability_handler_t> get_availability_handler(service_id_t service_id,
                                                                       instance_id_t instance_id,
                                                                       major_version_t major,
                                                                       minor_version_t minor);
    /**
     * \brief Adds the subscriptionstate handler in the map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event Event ID  of the service or service instance
     * \param[in] handler function to be called when subscriptionstate is available
     */
    void add_subscriptionstate_handler(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       event_id_t event,
                                       const sub_state_handler_t& handler);
    /**
     * \brief Deletes the subscription state handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event Event ID  of the service or service instance
     */
    void del_subscriptionstate_handler(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       event_id_t event);
    /**
     * \brief Gets the subscription state handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event Event ID  of the service or service instance
     * \return subscription state handler
     */
    sub_state_handler_t get_subscriptionstate_handler(service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major,
                                                      event_id_t event);

    /**
     * \brief Adds the message handler in the map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] method_id Method ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] handler function to be called when message with the same method ID is received
     */
    void add_message_handler(service_id_t service_id,
                             instance_id_t instance_id,
                             method_id_t method_id,
                             major_version_t major,
                             const message_handler_t& handler);
    /**
     * \brief Deletes the message handler in the map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] method_id Method ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     */
    void del_message_handler(service_id_t service_id,
                             instance_id_t instance_id,
                             method_id_t method_id,
                             major_version_t major);
    /**
     * \brief Gets the message handler in the map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] method_id Method ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] serializer Serializer to be used (e.g. SOME/IP or signal-based)
     * \return message handler
     */
    std::pair<message_handler_t, bool> get_message_handler(service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           method_id_t method_id,
                                                           major_version_t major,
                                                           e_serializer serializer);
    /**
     * \brief Sets the availability of the message handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] method_id Method ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] serializer Serializer to be used (e.g. SOME/IP or signal-based)
     * \param[in] is_available Determines if handler is available or not
     */
    void set_available_handler(service_id_t service_id,
                               instance_id_t instance_id,
                               method_id_t method_id,
                               major_version_t major,
                               e_serializer serializer,
                               bool is_available);

    /**
     * \brief Adds (Tx) Offer in map (m_tx_offer_map)
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     */
    void add_tx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);
    /**
     * \brief Removes (Tx) Offer from map (m_tx_offer_map)
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     */
    void del_tx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);
    /**
     * \brief Gets (Tx) Offer availability status from map m_tx_offer_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \return bool true if status is available otherwise false
     */
    bool get_tx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major);

    /**
     * \brief Adds (Rx) Offer in map (m_rx_offer_map)
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     */
    void add_rx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);
    /**
     * \brief Removes (Rx) Offer Entry from map (m_rx_offer_map)
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     */
    void del_rx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);
    /**
     * \brief Gets (Rx) Offer Entry from map (m_rx_offer_map)
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     * \return rx_offer_map entry from m_rx_offer_map
     */
    rx_offer_map_t get_rx_offer_map(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major,
                                    minor_version_t minor);

    /**
     * \brief Checks if service-instance-major-minor is available
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     * \return True if the service is available, otherwise false
     */
    bool is_available(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);
    /**
     * \brief Gets received available service-instance from map (m_rx_offer_map)
     * \param[out] instances
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void get_available_instances(std::shared_ptr<available_instance_map_t> instances);

    /**
     * \brief Adds subscribe info in the map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] endpoints Rx endpoints
     * \param[in] request_flag True if request, otherwise False
     */
    void add_rx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          eventgroup_id_t eventgroup_id,
                          major_version_t major,
                          const event_endpoint_s& endpoints,
                          bool request_flag);
    /**
     * \brief Gets the subscribe endpoints from the map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \return List of endpoints
     */
    rx_eventgroup_endpoints_t get_rx_subscribe_endpoints(service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major,
                                                         eventgroup_id_t eventgroup_id);
    /**
     * \brief Deletes subscribe info in the map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] endpoints Event endpoints
     */
    void del_rx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          eventgroup_id_t eventgroup_id,
                          major_version_t major,
                          const event_endpoint_s& endpoints);
    /**
     * \brief Deletes subscribe info in the map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     */
    void del_rx_subscribers(service_id_t service_id, instance_id_t instance_id, major_version_t major);

    /**
     * \brief Adds subscribe info in the map (Tx)
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event Event ID of the service or service instance
     * \param[in] info Subscribe info
     * \return Subscriber state
     */
    /* RULECHECKER_comment(6, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    e_subscriber_state add_tx_subscribe(service_id_t service_id,
                                        instance_id_t instance_id,
                                        eventgroup_id_t eventgroup_id,
                                        major_version_t major,
                                        event_id_t event,
                                        std::shared_ptr<tx_subscribe_info> info);
    /**
     * \brief Gets subscribe info (tx_subscribe_info) from subscribe map (m_tx_subscribe_someip_map)
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \return Subscribe info as tx_subscribe_info
     */
    std::shared_ptr<tx_subscribe_info> get_tx_subscribe(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        eventgroup_id_t eventgroup_id,
                                                        major_version_t major);
    /**
     * \brief Gets the list of pair of eventgroup and event
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \return List of pair of eventgroup ID and event
     */
    eventgroup_event_list_pair_t get_tx_eventgroup_event_list_pair(service_id_t service_id,
                                                                   instance_id_t instance_id,
                                                                   major_version_t major);
    /**
     * \brief Gets get_tx_subscribe_map
     * \return tx_subscribe_map_t
     */
    tx_subscribe_map_t get_tx_subscribe_map();

    /**
     * \brief Gets the instance id from subscribe map (m_tx_subscribe_someip_map)
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] event_id Event ID of the service or service instance
     * \param[in] multicast Multicast source endpoint
     * \param[out] instance ID of the service or service instance
     * \param[out] major Major version of the service or service instance
     * \return return code
     */
    e_return_code get_multicast_instance(service_id_t service_id,
                                         event_id_t event_id,
                                         const ip_endpoint_t& multicast,
                                         instance_id_t& instance,
                                         major_version_t& major);
    /**
     * \brief Removes specified event from subscribe map (m_tx_subscribe_someip_map)
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event  Event ID of the service or service instance
     * \return size of list of events from map (m_tx_subscribe_someip_map) in int format
     */
    int del_event_in_tx_subscribe(service_id_t service_id,
                                  instance_id_t instance_id,
                                  eventgroup_id_t eventgroup_id,
                                  major_version_t major,
                                  event_id_t event);
    /**
     * \brief Remove specified subscribe entry from map
     * \note based on service-instance-eventgroup-major combination
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     */
    void del_tx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          eventgroup_id_t eventgroup_id,
                          major_version_t major);
    /**
     * \brief Sets subscriber status in the map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] state subscriber state
     */
    void set_tx_subscribers_status(service_id_t service_id,
                                   instance_id_t instance_id,
                                   major_version_t major,
                                   e_subscriber_state state);
    /**
     * \brief Checks if the specified service-instance-major has subscribers
     * \return True if the status of the subscribers is e_subscriber_state::SUBSCRIBED, otherwise false
     */
    bool has_subscribers(service_id_t service_id, instance_id_t instance_id, major_version_t major);
    /**
     * \brief clear tx_subscribe_map
     */
    void clear_tx_subscribe_map();

    /**
     * \brief Adds (Tx) request routing information in map m_tx_request_route
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] route_info Routing information in tx_request_route_ptr_t format
     */
    /* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_tx_request_route(service_id_t service,
                              instance_id_t instance,
                              major_version_t major,
                              tx_request_route_ptr_t route_info);
    /**
     * \brief Removes (Tx) request routing information
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     */
    void del_tx_request_route(service_id_t service, instance_id_t instance, major_version_t major);
    /**
     * \brief Gets get_tx_request_route_map
     * \return tx_request_route_map_t
     */
    tx_request_route_map_t get_tx_request_route_map();
    /**
     * \brief Gets (Tx) Request Routing information
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \return Routing information as tx_request_route_ptr_t
     */
    tx_request_route_ptr_t get_tx_request_route(service_id_t service, instance_id_t instance, major_version_t major);

    /**
     * \brief Adds (Rx) Request routing information in map m_rx_request_route
     * \param[in] src Source Endpoint of received message
     * \param[in] is_reliable True if reliable, otherwise False
     * \param[in] service Service ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] route_info routing information as rx_request_route_ptr_t
     */
    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_rx_request_route(const ip_endpoint_sock_s& src,
                              bool is_reliable,
                              service_id_t service,
                              major_version_t major,
                              rx_request_route_ptr_t route_info);
    /**
     * \brief Removes (Rx) request routing information from map (m_rx_request_route)
     * \param[in] src Source Endpoint of received message
     * \param[in] is_reliable True if reliable, otherwise False
     * \param[in] service Service ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     */
    void del_rx_request_route(const ip_endpoint_sock_s& src,
                              bool is_reliable,
                              service_id_t service,
                              major_version_t major);
    /**
     * \brief Gets (Rx) Routing information from map (m_rx_request_route)
     * \param[in] src Source Endpoint of the received message
     * \param[in] is_reliable True if reliable, otherwise False
     * \param[in] service Service ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \return Routing information as rx_request_route_ptr_t
     */
    rx_request_route_ptr_t get_rx_request_route(const ip_endpoint_sock_s& src,
                                                bool is_reliable,
                                                service_id_t service,
                                                major_version_t major);

    /**
     * \brief Adds (Tx) Event routing information in map (m_tx_route_event_map)
     * \param[in] service Service ID of the service or service instance
     * \param[in] instance Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event_id Event ID of the service or service instance
     * \param[in] route_info routing information as tx_route_event_ptr_t
     */
    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_tx_route_event(service_id_t service,
                            instance_id_t instance,
                            major_version_t major,
                            event_id_t event_id,
                            tx_route_event_ptr_t route_info);

    /**
     * \brief Gets (Tx) Event Routing information
     * \param[in] service Service ID of the service or service instance
     * \param[in] instance Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event_id Event ID of the service or service instance
     * \return Routing Information as tx_route_event_ptr_t
     */
    tx_route_event_ptr_t get_tx_route_event(service_id_t service,
                                            instance_id_t instance,
                                            major_version_t major,
                                            event_id_t event_id);

    /**
     * \brief Adds (Rx) Request Information into map (m_rx_request)
     * \param[in] request_key The key for rx_request_map_t
     * \param[in] request_info Request Information as rx_request_info_ptr_t
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_rx_request(rx_request_key_s request_key, rx_request_info_ptr_t request_info);
    /**
     * \brief Removes (Rx) Request Information from map (m_rx_request) based on rx_request_key_s
     * \param[in] request_key The key for rx_request_map_t
     */
    void del_rx_request(rx_request_key_s request_key);
    /**
     * \brief Gets (Rx) Request Information based on rx_request_key_s
     * \param[in] request_key The key for rx_request_map_t
     * \return Request Information as rx_request_info_ptr_t
     */
    rx_request_info_ptr_t get_rx_request(rx_request_key_s request_key);

    // APIs for map with sent requests
    /**
     * \brief Adds Request ID (Tx) and information into map (m_tx_request)
     * \param[in] request_id Request ID in request_id_t format
     * \param[in] request_info Request information in tx_request_info_ptr_t format
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_tx_request(request_id_t request_id, tx_request_info_ptr_t request_info);
    /**
     * \brief Removes (Tx) Request information from map (m_tx_request) based on Request ID
     * \param[in] request_id Request ID in request_id_t format
     */
    void del_tx_request(request_id_t request_id);
    /**
     * \brief Gets (Tx) Request Information based on Request ID
     * \param[in] request_id Request ID in request_id_t format
     * \return Request Information as tx_request_info_ptr_t
     */
    tx_request_info_ptr_t get_tx_request(request_id_t request_id);
    /**
     * \brief Gets the tx request map
     * \return All request information as tx_request_map_t
     */
    tx_request_map_t get_tx_request_map() const;

    /**
     * \brief Sets (Tx) Callback to application_gateway when map (m_tx_request_route) is updated
     * \param[in] handler Callback Function as tx_request_route_handler_t
     */
    void set_tx_method_route_handler(const tx_request_route_handler_t& handler);
    /**
     * \brief Sets (Rx) Callback to application_gateway when map (m_rx_request_route) is updated
     * \param[in] handler Callback Function as rx_request_route_handler_t
     */
    void set_rx_method_route_handler(const rx_request_route_handler_t& handler);

    /**
     * \brief Adds (Tx) Session ID in vector (m_tx_session)
     * \param[in] session Session ID as session_id_t to be inserted
     */
    void add_tx_session(session_id_t session);
    /**
     * \brief Removes (Tx) Session ID from vector (m_tx_session)
     * \param[in] session Session ID as session_id_t to be removed
     */
    void del_tx_session(session_id_t session = 0U);
    /**
     * \brief Gets (Tx) Session ID from vector (m_tx_session)
     * \param[in] session Session ID as session_id_t to be searched
     * \return Session ID State in e_session_flag format
     */
    e_session_flag get_tx_session(session_id_t session);

    /**
     * \brief Adds initial event received in map
     * \param[in] service Service ID of the service or service instance
     * \param[in] instance Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] eventgroup Eventgroup ID of the service or service instance
     * \param[in] event Event ID of the received message
     * \param[in] src_endpoint Source endpoints
     * \param[in] dst_endpoint Destination endpoints
     * \param[in] msg Message received
     * \param[in] is_reliable True if reliable, otherwise False
     */
    void add_initial_event(service_id_t service,
                           instance_id_t instance,
                           major_version_t major,
                           eventgroup_id_t eventgroup,
                           event_id_t event,
                           const ip_endpoint_t& src_endpoint,
                           const ip_endpoint_t& dst_endpoint,
                           const ara::core::Vector<uint8_t>& msg,
                           bool is_reliable);

    /**
     * \brief Retrieves corresponding event/eventgroup info from map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] dst Destination Endpoint of the Received Message
     * \param[in] event Event ID of the service or service instance
     * \return tx_subscribe_info ptr type where event id is found
     */
    std::shared_ptr<tx_subscribe_info> get_event_info(service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major,
                                                      const ip_endpoint_t& dst,
                                                      event_id_t event);

    /**
     * \brief Clear all someip maps
     */
    void clear_all_someip_maps();

private:
    void add_method_handler(method_handler_key_t method_key, const message_handler_t& handler);
    void del_method_handler(method_handler_key_t method_key);
    std::pair<message_handler_t, bool> get_method_handler(method_handler_key_t method_key);
    void set_available_method_handler(method_handler_key_t method_key, bool is_available);

    void add_event_handler(event_handler_key_t event_key, const message_handler_t& handler);
    void del_event_handler(event_handler_key_t event_key);
    std::pair<message_handler_t, bool> get_event_handler(event_handler_key_t event_key, e_serializer serializer);
    void set_available_event_handler(event_handler_key_t event_key, e_serializer serializer, bool is_available);
    std::pair<method_handler_key_t, bool> has_any_method_handler(method_handler_key_t method_key);
    std::pair<event_handler_key_t, bool> has_any_event_handler(event_handler_key_t event_key, e_serializer serializer);

    template<typename service_map_key_t>
    static bool compare_service_key(service_map_key_t key,
                                    service_id_t service,
                                    instance_id_t instance,
                                    major_version_t major,
                                    minor_version_t minor);
    static bool compare_eventgroup_key(eventgroup_key_t key,
                                       service_id_t service,
                                       instance_id_t instance,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup);

    availability_handler_map_t m_availability_handlers{};
    subscription_handler_map_t m_subscription_handlers{};
    method_handler_map_t m_method_handlers{};
    event_handler_map_t m_event_handlers{};
    ara::core::Vector<method_handler_key_t> m_any_method_unavailable_list{};
    ara::core::Vector<event_handler_key_t> m_any_event_unavailable_list{};

    tx_request_route_map_t m_tx_request_route{};
    rx_request_route_map_t m_rx_request_route{};
    tx_session_t m_tx_session{};

    tx_request_map_t m_tx_request{};
    rx_request_map_t m_rx_request{};

    tx_request_route_handler_t m_tx_request_route_handler{};
    rx_request_route_handler_t m_rx_request_route_handler{};

    tx_offer_map_t m_tx_offer_map{};
    rx_offer_map_t m_rx_offer_map{};
    tx_subscribe_map_t m_tx_subscribe_someip_map{};
    rx_subscribe_map_t m_rx_subscribe_someip_map{};
    tx_route_event_map_t m_tx_route_event_map{};

    std::mutex m_availability_mutex{};
    std::mutex m_subscription_mutex{};
    std::mutex m_method_mutex{};
    std::mutex m_event_mutex{};

    std::mutex m_tx_request_route_mutex{};
    std::mutex m_rx_request_route_mutex{};
    std::mutex m_tx_request_mutex{};
    std::mutex m_rx_request_mutex{};
    std::mutex m_tx_route_event_mutex{};
    std::mutex m_tx_session_mutex{};

    std::mutex m_tx_offer_map_mutex{};
    std::mutex m_rx_offer_map_mutex{};
    std::mutex m_tx_subscribe_someip_map_mutex{};
    std::mutex m_rx_subscribe_someip_map_mutex{};
};

extern someip_map_handler m_someip_map_handler;

} // namespace someip
} // namespace com
} // namespace ara

#endif
