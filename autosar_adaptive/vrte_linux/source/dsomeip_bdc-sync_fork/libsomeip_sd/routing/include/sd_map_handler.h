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
#include <mutex>

namespace ara
{
namespace com
{
namespace someip
{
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

struct reboot_session_s
{
    session_id_t session_id = 0;
    bool reboot_flag        = false;
};

struct sd_msg_collection_s
{
    /* RULECHECKER_comment(1, 4, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    std::weak_ptr<timer_thread_impl> timer_ptr{};
    std::shared_ptr<message_sd_impl> wrapped_sd_msg = nullptr;
    ara::core::Map<uint8_t, event_endpoint_s> event_endpoint_map{};
    ara::core::Map<uint8_t, source_endpoint_s> src_endpoint_map{};
};

using tx_offer_minor_map_t = ara::core::Map<minor_version_t, std::shared_ptr<tx_offer_service>>;
using tx_offer_map_t       = ara::core::Map<offer_service_keys_s, tx_offer_minor_map_t>;
using rx_offer_map_t       = ara::core::Map<offer_service_keys_s, std::shared_ptr<rx_offer_service>>;
using tx_find_map_t        = ara::core::Map<find_service_keys_s, std::shared_ptr<tx_find_service>>;
using rx_find_map_t        = ara::core::Map<find_service_keys_s, std::shared_ptr<rx_find_service>>;
using tx_subscribe_map_t   = std::map<eventgroup_entry_key_s, std::shared_ptr<tx_subscribe>>;
using rx_subscribe_map_t   = std::map<eventgroup_entry_key_s, std::shared_ptr<rx_subscribe>>;

using session_map_t = ara::core::Map<ip_endpoint_t, std::shared_ptr<reboot_session_s>>;
using reboot_map_t  = ara::core::Map<src_dst_endpoint_s, std::shared_ptr<reboot_session_s>>;

using sd_message_map_t = ara::core::Map<src_dst_endpoint_s, std::shared_ptr<sd_msg_collection_s>>;

class sd_map_handler
{
public:
    static sd_map_handler& get();
    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_tx_offer_service(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major_ver,
                              minor_version_t minor_ver,
                              std::shared_ptr<tx_offer_service> insert_offer);
    std::shared_ptr<tx_offer_service> get_tx_offer_service(service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major_ver);
    minor_version_t get_tx_offer_minor(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver);
    tx_offer_list_t get_active_tx_offer_service_list(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major_ver,
                                                     minor_version_t minor_ver);
    tx_offer_map_t get_tx_offer_map();
    void del_tx_offer_service(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver);
    void clear_tx_offer_map();

    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_rx_offer_service(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major_ver,
                              minor_version_t,
                              std::shared_ptr<rx_offer_service> insert_offer);
    std::shared_ptr<rx_offer_service> get_rx_offer_service(service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major_ver);
    rx_offer_map_t get_rx_offer_map();
    void del_rx_offer_service(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver);
    void clear_rx_offer_map();

    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_tx_find_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_ver,
                             minor_version_t minor_ver,
                             std::shared_ptr<tx_find_service> insert_find);
    std::shared_ptr<tx_find_service> get_tx_find_service(service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_ver,
                                                         minor_version_t minor_ver);
    ara::core::Vector<std::shared_ptr<tx_find_service>> get_tx_find_service_any(service_id_t service_id,
                                                                                instance_id_t instance_id,
                                                                                major_version_t major_ver,
                                                                                minor_version_t minor_ver);
    tx_find_map_t get_tx_find_map();
    void del_tx_find_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_ver,
                             minor_version_t minor_ver);
    void clear_tx_find_map();

    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_rx_find_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_ver,
                             minor_version_t minor_ver,
                             std::shared_ptr<rx_find_service> insert_find);
    std::shared_ptr<rx_find_service> get_rx_find_service(service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_ver,
                                                         minor_version_t minor_ver);
    void del_rx_find_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_ver,
                             minor_version_t minor_ver);
    void del_rx_find_service_any(service_id_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major_ver,
                                 minor_version_t minor_ver);
    void clear_rx_find_map();
    rx_find_map_t get_rx_find_map();
    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool add_tx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major_ver,
                          eventgroup_id_t eventgroup_id,
                          std::shared_ptr<tx_subscribe> insert_subscriber);
    std::shared_ptr<tx_subscribe> get_tx_subscribe(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major_ver,
                                                   eventgroup_id_t eventgroup_id);
    ara::core::Vector<std::shared_ptr<tx_subscribe>> get_tx_subscribe_list(service_id_t service_id,
                                                                           instance_id_t instance_id,
                                                                           major_version_t major_ver);
    ara::core::Vector<std::shared_ptr<tx_subscribe>> get_tx_subscribe_list(const ara::core::String& app_name);
    tx_subscribe_map_t get_tx_subscribe_map();
    void del_tx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major_ver,
                          eventgroup_id_t eventgroup_id);
    void clear_tx_subscribe_map();

    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool add_rx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major_ver,
                          eventgroup_id_t eventgroup_id,
                          std::shared_ptr<rx_subscribe> insert_subscriber);
    std::shared_ptr<rx_subscribe> get_rx_subscribe(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major_ver,
                                                   eventgroup_id_t eventgroup_id);
    ara::core::Vector<std::shared_ptr<rx_subscribe>> get_rx_subscribe_list(service_id_t service_id,
                                                                           instance_id_t instance_id,
                                                                           major_version_t major_ver);
    rx_subscribe_map_t get_rx_subscribe_map();
    void del_rx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major_ver,
                          eventgroup_id_t eventgroup_id);
    void clear_rx_subscribe_map();

    bool get_tx_reboot_flag(const ip_endpoint_t& dst_endpoint);
    session_id_t get_tx_session_id(const ip_endpoint_t& dst_endpoint);
    void clear_tx_session();

    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void set_rx_session(const src_dst_endpoint_s& key_endpoint, std::shared_ptr<reboot_session_s> session);
    std::shared_ptr<reboot_session_s> get_rx_session(const src_dst_endpoint_s& key_endpoint);
    void update_rx_reboot(const ip_endpoint_t& src_endpoint, const ip_endpoint_t& dst_endpoint);
    void clear_rx_session();

    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_sd_message(const src_dst_endpoint_s& key_endpoint, std::shared_ptr<sd_msg_collection_s> sd_msg_collection);
    void del_sd_message(const src_dst_endpoint_s& key_endpoint);
    std::shared_ptr<sd_msg_collection_s> get_sd_message(const src_dst_endpoint_s& key_endpoint);
    void clear_sd_message_map();

private:
    sd_map_handler();
    ~sd_map_handler();
    // rule of five
    sd_map_handler(const sd_map_handler&)            = delete;
    sd_map_handler(sd_map_handler&&)                 = delete;
    sd_map_handler& operator=(const sd_map_handler&) = delete;
    sd_map_handler& operator=(sd_map_handler&&)      = delete;

    tx_offer_map_t m_tx_offer_map{};
    rx_offer_map_t m_rx_offer_map{};
    tx_find_map_t m_tx_find_map{};
    rx_find_map_t m_rx_find_map{};
    tx_subscribe_map_t m_tx_subscribe_map{};
    rx_subscribe_map_t m_rx_subscribe_map{};

    session_map_t m_tx_session_map{};
    reboot_map_t m_rx_session_map{};

    sd_message_map_t m_sd_message_map{};

    std::mutex m_tx_offer_mutex{};
    std::mutex m_rx_offer_mutex{};
    std::mutex m_tx_find_mutex{};
    std::mutex m_rx_find_mutex{};
    std::mutex m_tx_subscribe_mutex{};
    std::mutex m_rx_subscribe_mutex{};

    std::mutex m_session_mutex{};
    std::mutex m_reboot_mutex{};

    std::mutex m_req_resp_mutex{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_MAP_H
