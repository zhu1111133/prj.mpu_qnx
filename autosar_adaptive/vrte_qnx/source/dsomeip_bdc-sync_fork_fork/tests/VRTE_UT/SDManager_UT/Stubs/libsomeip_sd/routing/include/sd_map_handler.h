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

namespace ara
{
namespace com
{
namespace someip
{
struct offer_service_keys_s
{
    service_id_t service_id;
    instance_id_t instance_id;
    major_version_t major_ver;

    inline bool operator==(const offer_service_keys_s value) const
    {
        return (service_id == value.service_id && instance_id == value.instance_id && major_ver == value.major_ver);
    }

    inline bool operator<(const offer_service_keys_s value) const
    {
        return (std::tie(service_id, instance_id, major_ver)
                < std::tie(value.service_id, value.instance_id, value.major_ver));
    }
};

struct find_service_keys_s
{
    service_id_t service_id;
    instance_id_t instance_id;
    major_version_t major_ver;
    minor_version_t minor_ver;

    inline bool operator==(const find_service_keys_s value) const
    {
        return (service_id == value.service_id && instance_id == value.instance_id && major_ver == value.major_ver
                && minor_ver == value.minor_ver);
    }

    inline bool operator<(const find_service_keys_s value) const
    {
        return (std::tie(service_id, instance_id, major_ver, minor_ver)
                < std::tie(value.service_id, value.instance_id, value.major_ver, value.minor_ver));
    }
};

struct eventgroup_entry_key_s
{
    service_id_t service_id;
    instance_id_t instance_id;
    major_version_t major_ver;
    eventgroup_id_t eventgroup_id;

    inline bool operator==(const eventgroup_entry_key_s value) const
    {
        return (service_id == value.service_id && instance_id == value.instance_id && major_ver == value.major_ver
                && eventgroup_id == value.eventgroup_id);
    }

    inline bool operator<(const eventgroup_entry_key_s value) const
    {
        return (std::tie(service_id, instance_id, major_ver, eventgroup_id)
                < std::tie(value.service_id, value.instance_id, value.major_ver, value.eventgroup_id));
    }
};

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

struct reboot_session_s
{
    session_id_t session_id = 0;
    bool reboot_flag;
};

struct sd_msg_collection_s
{
    std::weak_ptr<timer_thread_impl> timer_ptr;
    std::shared_ptr<message_sd_impl> wrapped_sd_msg = nullptr;
    ara::core::Map<uint8_t, event_endpoint_s> event_endpoint_map;
    ara::core::Map<uint8_t, source_endpoint_s> src_endpoint_map;
};

using tx_offer_minor_map_t       = ara::core::Map<minor_version_t, std::shared_ptr<tx_offer_service>>;
using tx_offer_map_t             = ara::core::Map<offer_service_keys_s, tx_offer_minor_map_t>;
using rx_offer_map_t             = ara::core::Map<offer_service_keys_s, std::shared_ptr<rx_offer_service>>;
using tx_find_map_t              = ara::core::Map<find_service_keys_s, std::shared_ptr<tx_find_service>>;
using rx_find_map_t              = ara::core::Map<find_service_keys_s, std::shared_ptr<rx_find_service>>;
using tx_subscribe_map_t         = std::map<eventgroup_entry_key_s, std::shared_ptr<tx_subscribe>>;
using rx_subscribe_map_t         = std::map<eventgroup_entry_key_s, std::shared_ptr<rx_subscribe>>;
using rx_subscribe_counter_map_t = std::map<eventgroup_entry_counter_key_s, std::set<counter_t>>;

using sd_message_map_t = ara::core::Map<src_dst_endpoint_s, std::shared_ptr<sd_msg_collection_s>>;
using reboot_map_t     = ara::core::Map<src_dst_endpoint_s, std::shared_ptr<reboot_session_s>>;
using session_map_t    = ara::core::Map<ip_endpoint_t, std::shared_ptr<reboot_session_s>>;

class sd_map_handler
{
public:
    static sd_map_handler& get()
    {
        static sd_map_handler value;
        return value;
    }

    void add_tx_offer_service(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major_ver,
                              minor_version_t minor_ver,
                              std::shared_ptr<tx_offer_service> insert_offer)
    {
        offer_service_keys_s offer_keys = {service_id, instance_id, major_ver};
        m_tx_offer_map.emplace(offer_keys, tx_offer_minor_map_t{{minor_ver, insert_offer}});
    }
    std::shared_ptr<tx_offer_service> get_tx_offer_service(service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major_ver)
    {
        is_get_tx_offer_invoked                        = true;
        std::shared_ptr<tx_offer_service> get_tx_offer = nullptr;
        offer_service_keys_s offer_keys                = {service_id, instance_id, major_ver};
        auto it_tx_offer                               = m_tx_offer_map.find(offer_keys);
        if (it_tx_offer != m_tx_offer_map.end())
        {
            get_tx_offer = it_tx_offer->second.begin()->second;
        }
        return get_tx_offer;
    }
    tx_offer_list_t get_active_tx_offer_service_list(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major_ver,
                                                     minor_version_t minor_ver)
    {
        get_tx_offer_list = true;
        tx_offer_list_t tx_offer_list;
        for (auto& map : m_tx_offer_map)
        {
            if (service_id == map.first.service_id)
            {
                if (instance_id == map.first.instance_id)
                {
                    if (major_ver == map.first.major_ver)
                    {
                        tx_offer_list.emplace(tx_offer_list.end(), map.second.begin()->second);
                    }
                }
            }
        }
        return tx_offer_list;
    }
    tx_offer_map_t get_tx_offer_map()
    {
        return m_tx_offer_map;
    }
    void del_tx_offer_service(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver)
    {
        offer_service_keys_s offer_keys = {service_id, instance_id, major_ver};
        auto it_tx_offer                = m_tx_offer_map.find(offer_keys);
        if (it_tx_offer != m_tx_offer_map.end())
        {
            m_tx_offer_map.erase(it_tx_offer);
        }
    }
    void clear_tx_offer_map()
    {
        m_tx_offer_map.clear();
    }

    void add_rx_offer_service(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major_ver,
                              minor_version_t minor_ver,
                              std::shared_ptr<rx_offer_service> insert_offer)
    {
        is_add_rx_offer_invoked         = true;
        offer_service_keys_s offer_keys = {service_id, instance_id, major_ver};
        m_rx_offer_map.emplace(offer_keys, insert_offer);
    }
    std::shared_ptr<rx_offer_service> get_rx_offer_service(service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major_ver)
    {
        iter_count++;
        std::shared_ptr<rx_offer_service> get_rx_offer = nullptr;
        offer_service_keys_s offer_keys                = {service_id, instance_id, major_ver};
        auto it_rx_offer                               = m_rx_offer_map.find(offer_keys);
        if (it_rx_offer != m_rx_offer_map.end())
        {
            get_rx_offer = it_rx_offer->second;
        }
        return get_rx_offer;
    }
    rx_offer_map_t get_rx_offer_map()
    {
        return m_rx_offer_map;
    }
    void del_rx_offer_service(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver)
    {
        is_del_rx_offer_invoked         = true;
        offer_service_keys_s offer_keys = {service_id, instance_id, major_ver};
        auto it_rx_offer                = m_rx_offer_map.find(offer_keys);
        if (it_rx_offer != m_rx_offer_map.end())
        {
            m_rx_offer_map.erase(it_rx_offer);
        }
    }
    void clear_rx_offer_map()
    {
        m_rx_offer_map.clear();
    }

    void add_tx_find_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_ver,
                             minor_version_t minor_ver,
                             std::shared_ptr<tx_find_service> insert_find)
    {
        find_service_keys_s find_keys = {service_id, instance_id, major_ver, minor_ver};
        m_tx_find_map.emplace(find_keys, insert_find);
    }
    std::shared_ptr<tx_find_service> get_tx_find_service(service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_ver,
                                                         minor_version_t minor_ver)
    {
        std::shared_ptr<tx_find_service> get_tx_find = nullptr;
        find_service_keys_s find_keys                = {service_id, instance_id, major_ver, minor_ver};
        auto it_tx_find                              = m_tx_find_map.find(find_keys);
        if (it_tx_find != m_tx_find_map.end())
        {
            get_tx_find = it_tx_find->second;
        }
        return get_tx_find;
    }
    ara::core::Vector<std::shared_ptr<tx_find_service>> get_tx_find_service_any(service_id_t service_id,
                                                                                instance_id_t instance_id,
                                                                                major_version_t major_ver,
                                                                                minor_version_t minor_ver)
    {
        ara::core::Vector<std::shared_ptr<tx_find_service>> get_tx_find;
        {
            auto it_tx_find = m_tx_find_map.find(find_service_keys_s{service_id, instance_id, major_ver, minor_ver});
            if (it_tx_find != m_tx_find_map.end())
            {
                get_tx_find.push_back(it_tx_find->second);
            }

            it_tx_find = m_tx_find_map.find(find_service_keys_s{service_id, ANY_INSTANCE, major_ver, minor_ver});
            if (it_tx_find != m_tx_find_map.end())
            {
                get_tx_find.push_back(it_tx_find->second);
            }

            it_tx_find = m_tx_find_map.find(find_service_keys_s{service_id, instance_id, major_ver, ANY_MINOR});
            if (it_tx_find != m_tx_find_map.end())
            {
                get_tx_find.push_back(it_tx_find->second);
            }

            it_tx_find = m_tx_find_map.find(find_service_keys_s{service_id, ANY_INSTANCE, major_ver, ANY_MINOR});
            if (it_tx_find != m_tx_find_map.end())
            {
                get_tx_find.push_back(it_tx_find->second);
            }
        }
        return get_tx_find;
    }
    tx_find_map_t get_tx_find_map()
    {
        return m_tx_find_map;
    }
    void del_tx_find_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_ver,
                             minor_version_t minor_ver)
    {
        is_del_tx_find_invoked        = true;
        find_service_keys_s find_keys = {service_id, instance_id, major_ver, minor_ver};
        auto it_tx_find               = m_tx_find_map.find(find_keys);
        if (it_tx_find != m_tx_find_map.end())
        {
            m_tx_find_map.erase(it_tx_find);
        }
    }
    void clear_tx_find_map()
    {
        m_tx_find_map.clear();
    }

    void add_rx_find_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_ver,
                             minor_version_t minor_ver,
                             std::shared_ptr<rx_find_service> insert_find)
    {
        is_add_rx_find_invoked        = true;
        find_service_keys_s find_keys = {service_id, instance_id, major_ver, minor_ver};
        m_rx_find_map.emplace(find_keys, insert_find);
    }
    std::shared_ptr<rx_find_service> get_rx_find_service(service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_ver,
                                                         minor_version_t minor_ver)
    {
        std::shared_ptr<rx_find_service> get_rx_find = nullptr;
        find_service_keys_s find_keys                = {service_id, instance_id, major_ver, minor_ver};
        auto it_rx_find                              = m_rx_find_map.find(find_keys);
        if (it_rx_find != m_rx_find_map.end())
        {
            get_rx_find = it_rx_find->second;
        }
        return get_rx_find;
    }
    void del_rx_find_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_ver,
                             minor_version_t minor_ver = 0xFFFFFFFF)
    {
        is_del_rx_find_invoked = true;
        auto it_rx_find        = m_rx_find_map.find(find_service_keys_s{service_id, instance_id, major_ver, minor_ver});
        if (it_rx_find != m_rx_find_map.end())
        {
            m_rx_find_map.erase(it_rx_find);
        }
    }
    void del_rx_find_service_any(service_id_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major_ver,
                                 minor_version_t minor_ver)
    {
        if ((instance_id == 0xFFFF) || (minor_ver == 0xFFFFFFFF))
        {
            for (auto it = m_rx_find_map.begin(); it != m_rx_find_map.end();)
            {
                if ((it->first.service_id == service_id)
                    && ((it->first.instance_id == instance_id) || (it->first.instance_id == ANY_INSTANCE)
                        || (instance_id == ANY_INSTANCE))
                    && (it->first.major_ver == major_ver)
                    && ((it->first.minor_ver == minor_ver) || (it->first.minor_ver == ANY_MINOR)
                        || (minor_ver == ANY_MINOR)))
                {
                    it = m_rx_find_map.erase(it);
                }
                else
                {
                    ++it;
                }
            }
        }
        else
        {
            auto it_rx_find = m_rx_find_map.find(find_service_keys_s{service_id, instance_id, major_ver, minor_ver});
            if (it_rx_find != m_rx_find_map.end())
            {
                m_rx_find_map.erase(it_rx_find);
            }
        }
    }
    rx_find_map_t get_rx_find_map()
    {
        return m_rx_find_map;
    }
    void clear_rx_find_map()
    {
        m_rx_find_map.clear();
    }

    bool add_tx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major_ver,
                          eventgroup_id_t eventgroup_id,
                          std::shared_ptr<tx_subscribe> insert_subscriber)
    {
        eventgroup_entry_key_s eventgroup_entry_keys         = {service_id, instance_id, major_ver, eventgroup_id};
        std::pair<tx_subscribe_map_t::iterator, bool> result = m_tx_subscribe_map.emplace(eventgroup_entry_keys,
                                                                                          insert_subscriber);
        return result.second;
    }
    std::shared_ptr<tx_subscribe> get_tx_subscribe(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major_ver,
                                                   eventgroup_id_t eventgroup_id)
    {
        std::shared_ptr<tx_subscribe> get_tx_subscribe = nullptr;
        eventgroup_entry_key_s eventgroup_entry_keys   = {service_id, instance_id, major_ver, eventgroup_id};
        auto it_tx_subscribe                           = m_tx_subscribe_map.find(eventgroup_entry_keys);
        if (it_tx_subscribe != m_tx_subscribe_map.end())
        {
            get_tx_subscribe = it_tx_subscribe->second;
        }
        return get_tx_subscribe;
    }
    ara::core::Vector<std::shared_ptr<tx_subscribe>> get_tx_subscribe_list(service_id_t service_id,
                                                                           instance_id_t instance_id,
                                                                           major_version_t major_ver)
    {
        ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;
        for (auto& map : m_tx_subscribe_map)
        {
            if (map.first.service_id == service_id)
            {
                if (map.first.instance_id == instance_id)
                {
                    if (map.first.major_ver == major_ver)
                    {
                        tx_subscribe_list.emplace(tx_subscribe_list.end(), map.second);
                    }
                }
            }
        }
        return tx_subscribe_list;
    }
    ara::core::Vector<std::shared_ptr<tx_subscribe>> get_tx_subscribe_list(const ara::core::String& app_name)
    {
        ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;
        for (auto& map : m_tx_subscribe_map)
        {
            for (auto& client_endpoint : map.second->get_client_endpoint_list())
            {
                for (auto& client_app : client_endpoint->client_name_list)
                {
                    if (client_app == app_name)
                    {
                        tx_subscribe_list.emplace(tx_subscribe_list.end(), map.second);
                    }
                }
            }
        }
        return tx_subscribe_list;
    }
    tx_subscribe_map_t get_tx_subscribe_map()
    {
        return m_tx_subscribe_map;
    }
    void del_tx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major_ver,
                          eventgroup_id_t eventgroup_id)
    {
        is_del_tx_subs_invoked                       = true;
        eventgroup_entry_key_s eventgroup_entry_keys = {service_id, instance_id, major_ver, eventgroup_id};
        auto it_tx_subscribe                         = m_tx_subscribe_map.find(eventgroup_entry_keys);
        if (it_tx_subscribe != m_tx_subscribe_map.end())
        {
            m_tx_subscribe_map.erase(it_tx_subscribe);
        }
    }
    void clear_tx_subscribe_map()
    {
        m_tx_subscribe_map.clear();
    }

    bool add_rx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major_ver,
                          eventgroup_id_t eventgroup_id,
                          std::shared_ptr<rx_subscribe> insert_subscriber)
    {
        is_add_rx_sub_invoked                                = true;
        eventgroup_entry_key_s eventgroup_entry_keys         = {service_id, instance_id, major_ver, eventgroup_id};
        std::pair<rx_subscribe_map_t::iterator, bool> result = m_rx_subscribe_map.insert(
            std::make_pair(eventgroup_entry_keys, insert_subscriber));
        return result.second;
    }
    bool add_rx_susbcribe_counter(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major_ver,
                                              eventgroup_id_t eventgroup_id,
                                              ip_endpoint_t src_endpoint,
                                              counter_t counter)
{
    eventgroup_entry_counter_key_s eventgroup_entry_keys = {service_id, instance_id, major_ver, eventgroup_id, std::move(src_endpoint)};
    bool success = true;
    std::unique_lock<std::mutex> rx_susbcribe_counter_lock(m_rx_subscribe_counter_mutex);
    const auto it = m_rx_subscribe_counter_map.find(eventgroup_entry_keys);
    if (it != m_rx_subscribe_counter_map.end())
    {
        if (it->second.find(counter) == it->second.end())
        {
            success = it->second.insert(counter).second;
        }
    }
    else
    {
        success = m_rx_subscribe_counter_map.insert(std::make_pair(
            eventgroup_entry_keys, std::set<counter_t>{counter})).second;
    }
    rx_susbcribe_counter_lock.unlock(); // unlock the mutex as fast as possible
    return success;
}
    std::shared_ptr<rx_subscribe> get_rx_subscribe(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major_ver,
                                                   eventgroup_id_t eventgroup_id)
    {
        std::shared_ptr<rx_subscribe> get_rx_subscribe = nullptr;
        eventgroup_entry_key_s eventgroup_entry_keys   = {service_id, instance_id, major_ver, eventgroup_id};
        auto it_rx_subscribe                           = m_rx_subscribe_map.find(eventgroup_entry_keys);
        if (it_rx_subscribe != m_rx_subscribe_map.end())
        {
            get_rx_subscribe = it_rx_subscribe->second;
        }
        return get_rx_subscribe;
    }
    ara::core::Vector<std::shared_ptr<rx_subscribe>> get_rx_subscribe_list(service_id_t service_id,
                                                                           instance_id_t instance_id,
                                                                           major_version_t major_ver)
    {
        ara::core::Vector<std::shared_ptr<rx_subscribe>> rx_subscribe_list;
        for (auto& map : m_rx_subscribe_map)
        {
            if (map.first.service_id == service_id)
            {
                if (map.first.instance_id == instance_id)
                {
                    if (map.first.major_ver == major_ver)
                    {
                        rx_subscribe_list.emplace(rx_subscribe_list.end(), map.second);
                    }
                }
            }
        }
        return rx_subscribe_list;
    }
    rx_subscribe_map_t get_rx_subscribe_map()
    {
        return m_rx_subscribe_map;
    }
    void del_rx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major_ver,
                          eventgroup_id_t eventgroup_id)
    {
        is_del_rx_sub_invoked                        = true;
        eventgroup_entry_key_s eventgroup_entry_keys = {service_id, instance_id, major_ver, eventgroup_id};
        auto it_rx_subscribe                         = m_rx_subscribe_map.find(eventgroup_entry_keys);
        if (it_rx_subscribe != m_rx_subscribe_map.end())
        {
            m_rx_subscribe_map.erase(it_rx_subscribe);
        }
    }
    size_t del_rx_subscribe_counter(service_id_t service_id,
                                                instance_id_t instance_id,
                                                major_version_t major_ver,
                                                eventgroup_id_t eventgroup_id,
                                                ip_endpoint_t src_endpoint,
                                                counter_t counter)
    {
        size_t counters_left = 0U;
        const auto eventgroup_entry_keys = eventgroup_entry_counter_key_s{service_id, instance_id, major_ver, eventgroup_id, std::move(src_endpoint)};
        std::unique_lock<std::mutex> rx_subscribe_counter_lock(m_rx_subscribe_counter_mutex);
        const auto it_rx_subscribe = m_rx_subscribe_counter_map.find(eventgroup_entry_keys);
        if(it_rx_subscribe != m_rx_subscribe_counter_map.end())
        {
            static_cast<void>(it_rx_subscribe->second.erase(counter));
            counters_left = it_rx_subscribe->second.size();
        }
        rx_subscribe_counter_lock.unlock(); // unlock the mutex as fast as possible
        return counters_left;
    }
    void clear_rx_subscribe_map()
    {
        m_rx_subscribe_map.clear();
    }

    bool get_tx_reboot_flag(const ip_endpoint_t& dst_endpoint)
    {
        bool value{false};
        return value;
    }
    session_id_t get_tx_session_id(const ip_endpoint_t& dst_endpoint)
    {
        session_id_t value{0};
        return value;
    }
    void clear_tx_session()
    {
        m_tx_session_map.clear();
    }

    void set_rx_session(const src_dst_endpoint_s& key_endpoint, std::shared_ptr<reboot_session_s> session)
    {
        m_rx_session_map[key_endpoint] = session;
    }
    std::shared_ptr<reboot_session_s> get_rx_session(const src_dst_endpoint_s& key_endpoint)
    {
        std::shared_ptr<reboot_session_s> ret = nullptr;
        auto it                               = m_rx_session_map.find(key_endpoint);
        if (it != m_rx_session_map.end())
        {
            ret = it->second;
        }
        return ret;
    }
    void update_rx_reboot(const ip_endpoint_t& src_endpoint, const ip_endpoint_t& dst_endpoint)
    {
        is_update_rx_rb_invoked = true;
        if (!m_rx_session_map.empty())
        {
            src_dst_endpoint_s key_endpoint = {src_endpoint, dst_endpoint};
            bool rx_reboot_flag             = m_rx_session_map[key_endpoint]->reboot_flag;
            for (auto& rx_session : m_rx_session_map)
            {
                if (rx_session.first == key_endpoint)
                {
                    continue;
                }

                if ((rx_session.first.src_endpoint.first == src_endpoint.first)
                    && (rx_session.first.src_endpoint.second == src_endpoint.second))
                {
                    rx_session.second->session_id  = 0;
                    rx_session.second->reboot_flag = rx_reboot_flag;
                }
            }
        }
    }
    void clear_rx_session()
    {
        m_rx_session_map.clear();
    }

    void add_sd_message(const src_dst_endpoint_s& key_endpoint, std::shared_ptr<sd_msg_collection_s> sd_msg_collection)
    {
        m_sd_message_map[key_endpoint] = sd_msg_collection;
    }
    void del_sd_message(const src_dst_endpoint_s& key_endpoint)
    {
        is_del_sd_msg_invoked = true;
        m_sd_message_map.erase(key_endpoint);
    }
    std::shared_ptr<sd_msg_collection_s> get_sd_message(const src_dst_endpoint_s& key_endpoint)
    {
        std::shared_ptr<sd_msg_collection_s> ret = nullptr;
        auto it                                  = m_sd_message_map.find(key_endpoint);
        if (it != m_sd_message_map.end())
        {
            ret = it->second;
        }
        return ret;
    }
    void clear_sd_message_map()
    {
        for (auto& wrap_sd_ptr : m_sd_message_map)
        {
            if (!wrap_sd_ptr.second->timer_ptr.expired())
            {
                wrap_sd_ptr.second->timer_ptr.lock()->stop_timer();
                m_tmr_thr_pool.release_timer_thread(wrap_sd_ptr.second->timer_ptr);
            }
        }
        m_sd_message_map.clear();
    }

    static bool is_del_tx_subs_invoked;
    bool is_add_rx_find_invoked;
    bool is_add_rx_offer_invoked;
    bool is_add_rx_sub_invoked;
    bool is_del_tx_find_invoked;
    bool is_del_rx_find_invoked;
    bool is_del_rx_offer_invoked;
    bool is_del_rx_sub_invoked;
    bool is_del_sd_msg_invoked;
    bool is_update_rx_rb_invoked;
    bool is_get_tx_offer_invoked;
    bool get_tx_offer_list;

    int iter_count;

    sd_message_map_t m_sd_message_map;

    tx_offer_map_t m_tx_offer_map;
    rx_offer_map_t m_rx_offer_map;
    tx_find_map_t m_tx_find_map;
    rx_find_map_t m_rx_find_map;
    tx_subscribe_map_t m_tx_subscribe_map;
    rx_subscribe_map_t m_rx_subscribe_map;
    rx_subscribe_counter_map_t m_rx_subscribe_counter_map;

    std::mutex m_rx_subscribe_counter_mutex;

    reboot_map_t m_rx_session_map;
    session_map_t m_tx_session_map;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_MAP_H
