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

#ifndef SOMEIP_LIB_SD_MAP_H
#define SOMEIP_LIB_SD_MAP_H

#include "constants.h"
#include "rx_find_service.h"
#include "rx_offer_service.h"
#include "rx_subscribe.h"
#include "timer_thread_pool.h"
#include "tx_find_service.h"
#include "tx_offer_service.h"
#include "tx_subscribe.h"

#include <ara/core/map.h>
#include <set>
#include <mutex>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Struct used for keeping information of key consisting of Service ID, Instance ID and Major version for Offer
 * Service
 */
struct offer_service_keys_s
{
    service_id_t service_id{};
    instance_id_t instance_id{};
    major_version_t major_ver = 0U;

    inline bool operator==(const offer_service_keys_s value) const
    {
        return ((service_id == value.service_id) && (instance_id == value.instance_id)
                && (major_ver == value.major_ver));
    }

    inline bool operator<(const offer_service_keys_s value) const
    {
        return (std::tie(service_id, instance_id, major_ver)
                < std::tie(value.service_id, value.instance_id, value.major_ver));
    }
};
/**
 * \brief Struct used for keeping information of key consisting of Service ID, Instance ID, Major and Minor version for
 * Find Service
 */
struct find_service_keys_s
{
    service_id_t service_id   = 0U;
    instance_id_t instance_id = 0U;
    major_version_t major_ver = 0U;
    minor_version_t minor_ver = 0U;

    inline bool operator==(const find_service_keys_s value) const
    {
        return ((service_id == value.service_id) && (instance_id == value.instance_id) && (major_ver == value.major_ver)
                && (minor_ver == value.minor_ver));
    }

    inline bool operator<(const find_service_keys_s value) const
    {
        return (std::tie(service_id, instance_id, major_ver, minor_ver)
                < std::tie(value.service_id, value.instance_id, value.major_ver, value.minor_ver));
    }
};
/**
 * \brief Struct used for keeping information of key consisting of Service ID, Instance ID, Major version and eventgroup
 * ID for Find Service
 */
struct eventgroup_entry_key_s
{
    service_id_t service_id       = 0U;
    instance_id_t instance_id     = 0U;
    major_version_t major_ver     = 0U;
    eventgroup_id_t eventgroup_id = 0U;

    inline bool operator==(const eventgroup_entry_key_s value) const
    {
        return ((service_id == value.service_id) && (instance_id == value.instance_id) && (major_ver == value.major_ver)
                && (eventgroup_id == value.eventgroup_id));
    }

    inline bool operator<(const eventgroup_entry_key_s value) const
    {
        return (std::tie(service_id, instance_id, major_ver, eventgroup_id)
                < std::tie(value.service_id, value.instance_id, value.major_ver, value.eventgroup_id));
    }
};
 /**
  * \brief Struct used for keeping information of key consisting of Service ID, Instance ID, Major version, eventgroup and source endpoint
  * This is used as a key for the Subscribe counters
  * The endpoint is needed because the counters should only differentiate events on the same endpoint, but on different applications
  */
struct eventgroup_entry_counter_key_s
{
    service_id_t service_id       = 0U;
    instance_id_t instance_id     = 0U;
    major_version_t major_ver     = 0U;
    eventgroup_id_t eventgroup_id = 0U;
    ip_endpoint_t src_endpoint    = ip_endpoint_t("", 0);

    inline bool operator==(const eventgroup_entry_counter_key_s value) const
    {
     return ((service_id == value.service_id) && (instance_id == value.instance_id) && (major_ver == value.major_ver)
             && (eventgroup_id == value.eventgroup_id) && (src_endpoint == value.src_endpoint));
    }

    inline bool operator<(const eventgroup_entry_counter_key_s value) const
    {
     return (std::tie(service_id, instance_id, major_ver, eventgroup_id, src_endpoint)
             < std::tie(value.service_id, value.instance_id, value.major_ver, value.eventgroup_id, value.src_endpoint));
    }
};
/**
 * \brief Struct used for keeping information of reboot information
 */
struct reboot_session_s
{
    session_id_t session_id = 0;
    bool reboot_flag        = false;
};
/**
 * \brief Struct used for keeping information of sd message collection
 */
struct sd_msg_collection_s
{
    /* RULECHECKER_comment(1, 4, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    std::weak_ptr<timer_thread_impl> timer_ptr{};
    std::shared_ptr<message_sd_impl> wrapped_sd_msg = nullptr;
    ara::core::Map<uint8_t, event_endpoint_s> event_endpoint_map{};
    ara::core::Map<uint8_t, source_endpoint_s> src_endpoint_map{};
};

using tx_offer_minor_map_t       = ara::core::Map<minor_version_t, std::shared_ptr<tx_offer_service>>;
using tx_offer_map_t             = ara::core::Map<offer_service_keys_s, tx_offer_minor_map_t>;
using rx_offer_map_t             = ara::core::Map<offer_service_keys_s, std::shared_ptr<rx_offer_service>>;
using tx_find_map_t              = ara::core::Map<find_service_keys_s, std::shared_ptr<tx_find_service>>;
using rx_find_map_t              = ara::core::Map<find_service_keys_s, std::shared_ptr<rx_find_service>>;
using tx_subscribe_map_t         = std::map<eventgroup_entry_key_s, std::shared_ptr<tx_subscribe>>;
using rx_subscribe_map_t         = std::map<eventgroup_entry_key_s, std::shared_ptr<rx_subscribe>>;
using rx_subscribe_counter_map_t = ara::core::Map<eventgroup_entry_counter_key_s, std::set<counter_t>>;

using session_map_t = ara::core::Map<ip_endpoint_t, std::shared_ptr<reboot_session_s>>;
using reboot_map_t  = ara::core::Map<src_dst_endpoint_s, std::shared_ptr<reboot_session_s>>;

using sd_message_map_t = ara::core::Map<src_dst_endpoint_s, std::shared_ptr<sd_msg_collection_s>>;
/**
 * \brief Message class used for methods used for sd map handler
 */
class sd_map_handler
{
public:
    /**
     * \brief Gets instance of sd_map_handler
     * \return sd_map_handler instance
     */
    static sd_map_handler& get();
    /**
     * \brief Adds (Tx) tx_offer_service instance in m_tx_offer_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] minor_ver Minor version of the service or service instance
     * \param[in] insert_offer tx_offer_service instance to be inserted in map
     */
    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_tx_offer_service(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major_ver,
                              minor_version_t minor_ver,
                              std::shared_ptr<tx_offer_service> insert_offer);
    /**
     * \brief Gets tx_offer_service instance from m_tx_offer_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \return tx_offer_service instance
     */
    std::shared_ptr<tx_offer_service> get_tx_offer_service(service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major_ver);
    /**
     * \brief Gets minor version from m_tx_offer_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \return minor version
     */
    minor_version_t get_tx_offer_minor(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver);
    /**
     * \brief Gets tx_offer_service instance list that are in main/repetition phase
     * ANY instance, major and minor is supported
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] minor_ver Minor version of the service or service instance
     * \return vector of tx_offer_servie instances as tx_offer_list_t
     */
    tx_offer_list_t get_active_tx_offer_service_list(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major_ver,
                                                     minor_version_t minor_ver);
    /**
     * \brief Gets m_tx_offer_map
     * \return m_tx_offer_map
     */
    tx_offer_map_t get_tx_offer_map();
    /**
     * \brief Removes specific entry from m_tx_offer_map based on service-instance-major combination
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     */
    void del_tx_offer_service(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver);
    /**
     * \brief Clears m_tx_offer_map
     */
    void clear_tx_offer_map();
    /**
     * \brief Adds (Rx) rx_offer_service instance in m_rx_offer_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance (currently unused)
     * \param[in] insert_offer rx_offer_service instance to be inserted in map
     */
    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_rx_offer_service(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major_ver,
                              minor_version_t,
                              std::shared_ptr<rx_offer_service> insert_offer);
    /**
     * \brief Gets rx_offer_service instance from m_rx_offer_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \return rx_offer_service instance
     */
    std::shared_ptr<rx_offer_service> get_rx_offer_service(service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major_ver);
    /**
     * \brief Gets m_rx_offer_map
     * \return m_rx_offer_map
     */
    rx_offer_map_t get_rx_offer_map();
    /**
     * \brief Removes specific entry from m_rx_offer_map based on service-instance-major combination
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     */
    void del_rx_offer_service(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver);
    /**
     * \brief clears m_rx_offer_map of all entries
     */
    void clear_rx_offer_map();
    /**
     * \brief Adds (Tx) tx_find_service instance in m_tx_find_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] minor_ver Minor version of the service or service instance
     * \param[in] insert_find tx_find_service instance to be inserted in map
     */
    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_tx_find_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_ver,
                             minor_version_t minor_ver,
                             std::shared_ptr<tx_find_service> insert_find);
    /**
     * \brief Gets tx_find_service instance from m_tx_find_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] minor_ver Minor version of the service or service instance
     * \return tx_find_service instance
     */
    std::shared_ptr<tx_find_service> get_tx_find_service(service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_ver,
                                                         minor_version_t minor_ver);
    /**
     * \brief Gets tx_find_service instance from m_tx_find_map (contained ANY instance and ANY minor version)
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] minor_ver Minor version of the service or service instance
     * \return tx_find_service instance
     */
    ara::core::Vector<std::shared_ptr<tx_find_service>> get_tx_find_service_any(service_id_t service_id,
                                                                                instance_id_t instance_id,
                                                                                major_version_t major_ver,
                                                                                minor_version_t minor_ver);
    /**
     * \brief Gets m_tx_find_map
     * \return m_tx_find_map
     */
    tx_find_map_t get_tx_find_map();
    /**
     * \brief Removes specific entry from m_tx_find_map based on service-instance-major-minor combination
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] minor_ver Minor version of the service or service instance
     */
    void del_tx_find_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_ver,
                             minor_version_t minor_ver);
    /**
     * \brief Clears m_tx_find_map
     */
    void clear_tx_find_map();
    /**
     * \brief Adds (Rx) rx_find_service instance in m_rx_find_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] minor_ver Minor version of the service or service instance
     * \param[in] insert_find rx_find_service instance to be inserted in map
     */
    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_rx_find_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_ver,
                             minor_version_t minor_ver,
                             std::shared_ptr<rx_find_service> insert_find);
    /**
     * \brief Gets rx_find_service instance from m_rx_find_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] minor_ver Minor version of the service or service instance
     * \return rx_find_service instance
     */
    std::shared_ptr<rx_find_service> get_rx_find_service(service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_ver,
                                                         minor_version_t minor_ver);
    /**
     * \brief Removes specific entry from m_rx_find_map based on service-instance-major-minor combination
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] minor_ver Minor version of the service or service instance
     */
    void del_rx_find_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_ver,
                             minor_version_t minor_ver);
    /**
     * \brief Removes specific entry from m_rx_find_map based on service-instance-major-minor combination
     * (instance containes ANY_INSTANCE)
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] minor_ver Minor version of the service or service instance
     */
    void del_rx_find_service_any(service_id_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major_ver,
                                 minor_version_t minor_ver);
    /**
     * \brief Clears m_rx_find_map
     */
    void clear_rx_find_map();
    /**
     * \brief Gets m_rx_find_map
     * \return m_rx_find_map
     */
    rx_find_map_t get_rx_find_map();
    /**
     * \brief Adds (Tx) tx_subscribe instance in m_tx_subscribe_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] insert_subscriber tx_subscribe instance to be inserted in map
     * \return true if emplacement in map is successful otherwise false
     */
    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool add_tx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major_ver,
                          eventgroup_id_t eventgroup_id,
                          std::shared_ptr<tx_subscribe> insert_subscriber);
    /**
     * \brief Gets tx_subscribe instance from m_tx_subscribe_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \return tx_subscribe instance
     */
    std::shared_ptr<tx_subscribe> get_tx_subscribe(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major_ver,
                                                   eventgroup_id_t eventgroup_id);
    /**
     * \brief Gets tx_subscribe instance list based on service-instance-major (includes all eventgroups)
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \return vector of tx_subscribe instances
     */
    ara::core::Vector<std::shared_ptr<tx_subscribe>> get_tx_subscribe_list(service_id_t service_id,
                                                                           instance_id_t instance_id,
                                                                           major_version_t major_ver);
    /**
     * \brief Gets tx_subscribe instance list based on someip AA application name
     * \param[in] app_name as application name of someip AA
     * \return vector of tx_subscribe instances
     */
    ara::core::Vector<std::shared_ptr<tx_subscribe>> get_tx_subscribe_list(const ara::core::String& app_name);
    /**
     * \brief Gets m_tx_subscribe_map
     * \return m_tx_subscribe_map
     */
    tx_subscribe_map_t get_tx_subscribe_map();
    /**
     * \brief Removes specific entry from m_tx_subscribe_map based on
     * service-instance-major-eventgroup combination
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     */
    void del_tx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major_ver,
                          eventgroup_id_t eventgroup_id);
    /**
     * \brief Clears m_tx_subscribe_map
     */
    void clear_tx_subscribe_map();
    /**
     * \brief Adds (Rx) rx_subscribe instance in m_rx_subscribe_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] insert_subscriber rx_subscribe instance to be inserted in map
     * \return true if insertion in map is successful otherwise false
     */
    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool add_rx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major_ver,
                          eventgroup_id_t eventgroup_id,
                          std::shared_ptr<rx_subscribe> insert_subscriber);
    /**
     * \brief Helper function to add the counter into a map so that it can be used to discriminate between subscribes on the same endpoint
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] src_endpoint The endpoint from which the subscribe arrived
     * \param[in] counter Counter of the service or service instance
     * \return true if the counter could be added, false otherwise
     */
    bool add_rx_susbcribe_counter(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major_ver,
                                  eventgroup_id_t eventgroup_id,
                                  ip_endpoint_t src_endpoint,
                                  counter_t counter);
    /**
     * \brief Gets rx_subscribe instance from m_rx_subscribe_map
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \return rx_subscribe instance
     */
    std::shared_ptr<rx_subscribe> get_rx_subscribe(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major_ver,
                                                   eventgroup_id_t eventgroup_id);
    /**
     * \brief Gets rx_subscribe instance list based on service-instance-major (includes all eventgroups)
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \return vector of rx_subscribe instances
     */
    ara::core::Vector<std::shared_ptr<rx_subscribe>> get_rx_subscribe_list(service_id_t service_id,
                                                                           instance_id_t instance_id,
                                                                           major_version_t major_ver);
    /**
     * \brief Gets m_rx_subscribe_map
     * \return rx_subscribe_map_t
     */
    rx_subscribe_map_t get_rx_subscribe_map();
    /**
     * \brief Removes specific entry from m_rx_subscribe_map based on
     * service-instance-major-eventgroup combination
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     */
    void del_rx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major_ver,
                          eventgroup_id_t eventgroup_id);
    /**
     * \brief
     * param[in] service_id Service ID of the service or service instance
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_ver Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] src_endpoint The endpoint from which the Stop Subscribe arrived
     * \param[in] counter Counter of the service or service instance
     * \return the amount of counters left for the Susbcribe identified with the key on the source enpoint
     */
    size_t del_rx_subscribe_counter(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major_ver,
                                    eventgroup_id_t eventgroup_id,
                                    ip_endpoint_t src_endpoint,
                                    counter_t counter);
    /**
     * \brief Clears m_rx_subscribe_map
     */
    void clear_rx_subscribe_map();
    /**
     * \brief Gets reboot flag to be set in message from m_tx_session_map
     * \param[in] dst_endpoint destination endpoint of the message to be sent
     * \return reboot flag in boolean format
     */
    bool get_tx_reboot_flag(const ip_endpoint_t& dst_endpoint);
    /**
     * \brief Gets next session id to be set in message from m_tx_session_map
     * automatically updates session id and reboot flag based on dst_endpoint
     * \param[in] dst_endpoint destination endpoint of the message to be sent
     * \return session ID in session_id_t format
     */
    session_id_t get_tx_session_id(const ip_endpoint_t& dst_endpoint);
    /**
     * \brief clears map of session IDs (m_tx_session_map)
     */
    void clear_tx_session();
    /**
     * \brief Add/Updates session ID from received SD Message in m_rx_session_map
     * \param[in] key_endpoint Source and Destination Endpoint of Sender as key of m_rx_session_map
     * \param[in] session Session ID
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void set_rx_session(const src_dst_endpoint_s& key_endpoint, std::shared_ptr<reboot_session_s> session);
    /**
     * \brief Gets reboot and session information from m_rx_session_map
     * \param[in] key_endpoint Source and Destination Endpoint of Sender as key of m_rx_session_map
     * \return struct reboot flag and session ID as reboot_session_s
     */
    std::shared_ptr<reboot_session_s> get_rx_session(const src_dst_endpoint_s& key_endpoint);
    /**
     * \brief when reboot is detected, set session IDs of same src endpoint to 0
     * except with same dst endpoint. set reboot flag of same src endpoint
     * from src and dst endpoint reboot flag key of m_rx_session_map
     * \param[in] src_endpoint Source Endpoint of Sender
     * \param[in] dst_endpoint Destination Endpoint of Sender
     */
    void update_rx_reboot(const ip_endpoint_t& src_endpoint, const ip_endpoint_t& dst_endpoint);
    /**
     * \brief Clears map of reboot and session information (m_rx_session_map)
     */
    void clear_rx_session();
    /**
     * \brief Adds/Updates wrapped sd message to be sent in map
     * \param[in] key_endpoint Source and Destination Endpoint of the sd message
     * \param[in] sd_message wrapped sd message
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_sd_message(const src_dst_endpoint_s& key_endpoint, std::shared_ptr<sd_msg_collection_s> sd_msg_collection);
    /**
     * \brief Deletes wrapped sd message from map
     * \param[in] key_endpoint Source and Destination Endpoint of the sd message
     */
    void del_sd_message(const src_dst_endpoint_s& key_endpoint);
    /**
     * \brief Gets wrapped sd message to be sent from map
     * \param[in] key_endpoint Source and Destination Endpoint of the sd message
     * \param[in] sd_message wrapped sd message
     */
    std::shared_ptr<sd_msg_collection_s> get_sd_message(const src_dst_endpoint_s& key_endpoint);
    /**
     * \brief Clears all elements in m_sd_message_map
     */
    void clear_sd_message_map();

private:
    sd_map_handler();
    ~sd_map_handler();
    // rule of five
    sd_map_handler(const sd_map_handler&) = delete;
    sd_map_handler(sd_map_handler&&)      = delete;
    sd_map_handler& operator=(const sd_map_handler&) = delete;
    sd_map_handler& operator=(sd_map_handler&&) = delete;

    tx_offer_map_t m_tx_offer_map{};
    rx_offer_map_t m_rx_offer_map{};
    tx_find_map_t m_tx_find_map{};
    rx_find_map_t m_rx_find_map{};
    tx_subscribe_map_t m_tx_subscribe_map{};
    rx_subscribe_map_t m_rx_subscribe_map{};
    rx_subscribe_counter_map_t m_rx_subscribe_counter_map{};

    session_map_t m_tx_session_map{};
    reboot_map_t m_rx_session_map{};

    sd_message_map_t m_sd_message_map{};

    std::mutex m_tx_offer_mutex{};
    std::mutex m_rx_offer_mutex{};
    std::mutex m_tx_find_mutex{};
    std::mutex m_rx_find_mutex{};
    std::mutex m_tx_subscribe_mutex{};
    std::mutex m_rx_subscribe_mutex{};
    std::mutex m_rx_subscribe_counter_mutex{};

    std::mutex m_session_mutex{};
    std::mutex m_reboot_mutex{};

    std::mutex m_req_resp_mutex{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_MAP_H
