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

#include "sd_map_handler.h"

namespace ara
{
namespace com
{
namespace someip
{
sd_map_handler::sd_map_handler()
{
}

sd_map_handler::~sd_map_handler()
{
}

sd_map_handler& sd_map_handler::get()
{
    static sd_map_handler the_sd_map_handler;
    return the_sd_map_handler;
}

/* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void sd_map_handler::add_tx_offer_service(service_id_t service_id,
                                          instance_id_t instance_id,
                                          major_version_t major_ver,
                                          minor_version_t minor_ver,
                                          std::shared_ptr<tx_offer_service> insert_offer)
{
    if (insert_offer != nullptr)
    {
        offer_service_keys_s offer_keys = {service_id, instance_id, major_ver};
        std::lock_guard<std::mutex> tx_offer_lock(m_tx_offer_mutex);
        static_cast<void>(m_tx_offer_map.emplace(offer_keys, tx_offer_minor_map_t{{minor_ver, insert_offer}}));
    }
}

std::shared_ptr<tx_offer_service> sd_map_handler::get_tx_offer_service(service_id_t service_id,
                                                                       instance_id_t instance_id,
                                                                       major_version_t major_ver)
{
    std::shared_ptr<tx_offer_service> get_tx_offer = nullptr;
    {
        std::lock_guard<std::mutex> tx_offer_lock(m_tx_offer_mutex);
        auto it_tx_offer = m_tx_offer_map.find(offer_service_keys_s{service_id, instance_id, major_ver});
        if (it_tx_offer != m_tx_offer_map.end())
        {
            get_tx_offer = it_tx_offer->second.begin()->second;
        }
    }
    return get_tx_offer;
}

minor_version_t sd_map_handler::get_tx_offer_minor(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major_ver)
{
    minor_version_t minor = 0U;
    {
        std::lock_guard<std::mutex> tx_offer_lock(m_tx_offer_mutex);
        auto it_tx_offer = m_tx_offer_map.find(offer_service_keys_s{service_id, instance_id, major_ver});
        if (it_tx_offer != m_tx_offer_map.end())
        {
            minor = it_tx_offer->second.begin()->first;
        }
    }
    return minor;
}

tx_offer_list_t sd_map_handler::get_active_tx_offer_service_list(service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major_ver,
                                                                 minor_version_t minor_ver)
{
    tx_offer_list_t tx_offer_list;
    std::lock_guard<std::mutex> tx_offer_lock(m_tx_offer_mutex);

    if ((instance_id == ANY_INSTANCE) || (minor_ver == ANY_MINOR))
    {
        for (auto& minor_map : m_tx_offer_map)
        {
            if ((service_id == minor_map.first.service_id)
                && ((instance_id == ANY_INSTANCE) || (instance_id == minor_map.first.instance_id))
                && (major_ver == minor_map.first.major_ver)
                && ((minor_ver == ANY_MINOR) || (minor_ver == minor_map.second.begin()->first)))
            {
                for (auto& map : minor_map.second)
                {
                    if ((service_phase::MAIN == map.second->get_service_phase())
                        || (service_phase::REPETITION == map.second->get_service_phase()))
                    {
                        static_cast<void>(tx_offer_list.emplace(tx_offer_list.cend(), map.second));
                    }
                }
            }
        }
    }
    else
    {
        auto it_tx_offer = m_tx_offer_map.find(offer_service_keys_s{service_id, instance_id, major_ver});

        if (m_tx_offer_map.end() != it_tx_offer)
        {
            auto it = it_tx_offer->second.begin();
            if ((service_phase::MAIN == it->second->get_service_phase())
                || (service_phase::REPETITION == it->second->get_service_phase()))
            {
                static_cast<void>(tx_offer_list.emplace(tx_offer_list.cend(), it->second));
            }
        }
    }

    return tx_offer_list;
}

tx_offer_map_t sd_map_handler::get_tx_offer_map()
{
    std::lock_guard<std::mutex> tx_offer_lock(m_tx_offer_mutex);
    return m_tx_offer_map;
}

void sd_map_handler::del_tx_offer_service(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver)
{
    std::lock_guard<std::mutex> tx_offer_lock(m_tx_offer_mutex);

    auto it_tx_offer = m_tx_offer_map.find(offer_service_keys_s{service_id, instance_id, major_ver});
    if (it_tx_offer != m_tx_offer_map.end())
    {
        static_cast<void>(m_tx_offer_map.erase(it_tx_offer));
    }
    else
    {
        LOG_DEBUG("could not delete Tx OfferService : key not found {"
                  << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_ver) << "}")
    }
}

void sd_map_handler::clear_tx_offer_map()
{
    std::lock_guard<std::mutex> tx_offer_lock(m_tx_offer_mutex);
    m_tx_offer_map.clear();
}

/* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void sd_map_handler::add_rx_offer_service(service_id_t service_id,
                                          instance_id_t instance_id,
                                          major_version_t major_ver,
                                          minor_version_t,
                                          std::shared_ptr<rx_offer_service> insert_offer)
{
    if (insert_offer != nullptr)
    {
        offer_service_keys_s offer_keys = {service_id, instance_id, major_ver};
        std::lock_guard<std::mutex> rx_offer_lock(m_rx_offer_mutex);
        static_cast<void>(m_rx_offer_map.emplace(offer_keys, insert_offer));
    }
}

std::shared_ptr<rx_offer_service> sd_map_handler::get_rx_offer_service(service_id_t service_id,
                                                                       instance_id_t instance_id,
                                                                       major_version_t major_ver)
{
    std::shared_ptr<rx_offer_service> get_rx_offer = nullptr;
    {
        std::lock_guard<std::mutex> rx_offer_lock(m_rx_offer_mutex);
        auto it_rx_offer = m_rx_offer_map.find(offer_service_keys_s{service_id, instance_id, major_ver});
        if (it_rx_offer != m_rx_offer_map.end())
        {
            get_rx_offer = it_rx_offer->second;
        }
    }
    return get_rx_offer;
}

rx_offer_map_t sd_map_handler::get_rx_offer_map()
{
    std::lock_guard<std::mutex> rx_offer_lock(m_rx_offer_mutex);
    return m_rx_offer_map;
}

void sd_map_handler::del_rx_offer_service(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver)
{
    std::lock_guard<std::mutex> rx_offer_lock(m_rx_offer_mutex);
    auto it_rx_offer = m_rx_offer_map.find(offer_service_keys_s{service_id, instance_id, major_ver});
    if (it_rx_offer != m_rx_offer_map.end())
    {
        static_cast<void>(m_rx_offer_map.erase(it_rx_offer));
    }
    else
    {
        LOG_DEBUG("could not delete Rx OfferService : key not found {"
                  << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_ver) << "}")
    }
}

void sd_map_handler::clear_rx_offer_map()
{
    std::lock_guard<std::mutex> rx_offer_lock(m_rx_offer_mutex);
    m_rx_offer_map.clear();
}

/* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void sd_map_handler::add_tx_find_service(service_id_t service_id,
                                         instance_id_t instance_id,
                                         major_version_t major_ver,
                                         minor_version_t minor_ver,
                                         std::shared_ptr<tx_find_service> insert_find)
{
    if (insert_find != nullptr)
    {
        find_service_keys_s find_keys = {service_id, instance_id, major_ver, minor_ver};
        std::lock_guard<std::mutex> tx_find_lock(m_tx_find_mutex);
        static_cast<void>(m_tx_find_map.emplace(find_keys, insert_find));
    }
}

std::shared_ptr<tx_find_service> sd_map_handler::get_tx_find_service(service_id_t service_id,
                                                                     instance_id_t instance_id,
                                                                     major_version_t major_ver,
                                                                     minor_version_t minor_ver)
{
    std::shared_ptr<tx_find_service> get_tx_find = nullptr;
    {
        std::lock_guard<std::mutex> tx_find_lock(m_tx_find_mutex);
        auto it_tx_find = m_tx_find_map.find(find_service_keys_s{service_id, instance_id, major_ver, minor_ver});
        if (it_tx_find != m_tx_find_map.end())
        {
            get_tx_find = it_tx_find->second;
        }
    }
    return get_tx_find;
}

ara::core::Vector<std::shared_ptr<tx_find_service>> sd_map_handler::get_tx_find_service_any(service_id_t service_id,
                                                                                            instance_id_t instance_id,
                                                                                            major_version_t major_ver,
                                                                                            minor_version_t minor_ver)
{
    ara::core::Vector<std::shared_ptr<tx_find_service>> get_tx_find;
    {
        std::lock_guard<std::mutex> tx_find_lock(m_tx_find_mutex);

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

tx_find_map_t sd_map_handler::get_tx_find_map()
{
    std::lock_guard<std::mutex> tx_find_lock(m_tx_find_mutex);
    return m_tx_find_map;
}

void sd_map_handler::del_tx_find_service(service_id_t service_id,
                                         instance_id_t instance_id,
                                         major_version_t major_ver,
                                         minor_version_t minor_ver)
{
    std::lock_guard<std::mutex> tx_find_lock(m_tx_find_mutex);
    auto it_tx_find = m_tx_find_map.find(find_service_keys_s{service_id, instance_id, major_ver, minor_ver});
    if (it_tx_find != m_tx_find_map.end())
    {
        static_cast<void>(m_tx_find_map.erase(it_tx_find));
    }
    else
    {
        LOG_DEBUG("could not delete Tx FindService : key not found {"
                  << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_ver) << "minor:" << HEX_FORMAT(minor_ver) << "}")
    }
}

void sd_map_handler::clear_tx_find_map()
{
    std::lock_guard<std::mutex> tx_find_lock(m_tx_find_mutex);
    m_tx_find_map.clear();
}

/* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void sd_map_handler::add_rx_find_service(service_id_t service_id,
                                         instance_id_t instance_id,
                                         major_version_t major_ver,
                                         minor_version_t minor_ver,
                                         std::shared_ptr<rx_find_service> insert_find)
{
    if (insert_find != nullptr)
    {
        find_service_keys_s find_keys = {service_id, instance_id, major_ver, minor_ver};
        std::lock_guard<std::mutex> rx_find_lock(m_rx_find_mutex);
        static_cast<void>(m_rx_find_map.emplace(find_keys, insert_find));
    }
}

std::shared_ptr<rx_find_service> sd_map_handler::get_rx_find_service(service_id_t service_id,
                                                                     instance_id_t instance_id,
                                                                     major_version_t major_ver,
                                                                     minor_version_t minor_ver)
{
    std::shared_ptr<rx_find_service> get_rx_find = nullptr;
    {
        std::lock_guard<std::mutex> rx_find_lock(m_rx_find_mutex);
        auto it_rx_find = m_rx_find_map.find(find_service_keys_s{service_id, instance_id, major_ver, minor_ver});
        if (it_rx_find != m_rx_find_map.end())
        {
            get_rx_find = it_rx_find->second;
        }
    }
    return get_rx_find;
}

void sd_map_handler::del_rx_find_service(service_id_t service_id,
                                         instance_id_t instance_id,
                                         major_version_t major_ver,
                                         minor_version_t minor_ver)
{
    std::lock_guard<std::mutex> rx_find_lock(m_rx_find_mutex);
    auto it_rx_find = m_rx_find_map.find(find_service_keys_s{service_id, instance_id, major_ver, minor_ver});
    if (it_rx_find != m_rx_find_map.end())
    {
        static_cast<void>(m_rx_find_map.erase(it_rx_find));
    }
    else
    {
        LOG_DEBUG("could not delete Rx FindService : key not found {"
                  << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_ver) << "minor:" << HEX_FORMAT(minor_ver) << "}")
    }
}

void sd_map_handler::del_rx_find_service_any(service_id_t service_id,
                                             instance_id_t instance_id,
                                             major_version_t major_ver,
                                             minor_version_t minor_ver)
{
    std::lock_guard<std::mutex> rx_find_lock(m_rx_find_mutex);

    if ((instance_id == ANY_INSTANCE) || (minor_ver == ANY_MINOR))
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
            static_cast<void>(m_rx_find_map.erase(it_rx_find));
        }
        else
        {
            LOG_DEBUG("could not delete Rx FindService : key not found {"
                      << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "major:" << HEX_FORMAT(major_ver) << "minor:" << HEX_FORMAT(minor_ver) << "}")
        }
    }
}

void sd_map_handler::clear_rx_find_map()
{
    std::lock_guard<std::mutex> rx_find_lock(m_rx_find_mutex);
    m_rx_find_map.clear();
}

rx_find_map_t sd_map_handler::get_rx_find_map()
{
    std::lock_guard<std::mutex> rx_find_lock(m_rx_find_mutex);
    return m_rx_find_map;
}

/* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool sd_map_handler::add_rx_subscribe(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major_ver,
                                      eventgroup_id_t eventgroup_id,
                                      std::shared_ptr<rx_subscribe> insert_subscriber)
{
    if (insert_subscriber != nullptr)
    {
        eventgroup_entry_key_s eventgroup_entry_keys = {service_id, instance_id, major_ver, eventgroup_id};
        std::lock_guard<std::mutex> rx_subscribe_lock(m_rx_subscribe_mutex);
        std::pair<rx_subscribe_map_t::iterator, bool> result = m_rx_subscribe_map.insert(
            std::make_pair(eventgroup_entry_keys, insert_subscriber));
        return result.second;
    }
    else
    {
        return false;
    }
}

bool sd_map_handler::add_rx_susbcribe_counter(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major_ver,
                                              eventgroup_id_t eventgroup_id,
                                              ip_endpoint_t src_endpoint,
                                              counter_t counter)
{
    eventgroup_entry_counter_key_s eventgroup_entry_keys = {
        service_id, instance_id, major_ver, eventgroup_id, std::move(src_endpoint)
    };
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

std::shared_ptr<rx_subscribe> sd_map_handler::get_rx_subscribe(service_id_t service_id,
                                                               instance_id_t instance_id,
                                                               major_version_t major_ver,
                                                               eventgroup_id_t eventgroup_id)
{
    std::shared_ptr<rx_subscribe> get_rx_subscribe = nullptr;
    {
        std::lock_guard<std::mutex> rx_subscribe_lock(m_rx_subscribe_mutex);
        auto it_rx_subscribe = m_rx_subscribe_map.find(
            eventgroup_entry_key_s{service_id, instance_id, major_ver, eventgroup_id});
        if (it_rx_subscribe != m_rx_subscribe_map.end())
        {
            get_rx_subscribe = it_rx_subscribe->second;
        }
    }
    return get_rx_subscribe;
}

ara::core::Vector<std::shared_ptr<rx_subscribe>> sd_map_handler::get_rx_subscribe_list(service_id_t service_id,
                                                                                       instance_id_t instance_id,
                                                                                       major_version_t major_ver)
{
    ara::core::Vector<std::shared_ptr<rx_subscribe>> rx_subscribe_list;
    {
        std::lock_guard<std::mutex> rx_subscribe_lock(m_rx_subscribe_mutex);
        for (auto& map : m_rx_subscribe_map)
        {
            if (map.first.service_id == service_id)
            {
                if (map.first.instance_id == instance_id)
                {
                    if (map.first.major_ver == major_ver)
                    {
                        static_cast<void>(rx_subscribe_list.emplace(rx_subscribe_list.cend(), map.second));
                    }
                }
            }
        }
    }
    return rx_subscribe_list;
}

rx_subscribe_map_t sd_map_handler::get_rx_subscribe_map()
{
    std::lock_guard<std::mutex> rx_subscribe_lock(m_rx_subscribe_mutex);
    return m_rx_subscribe_map;
}

void sd_map_handler::del_rx_subscribe(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major_ver,
                                      eventgroup_id_t eventgroup_id)
{
    std::lock_guard<std::mutex> rx_subscribe_lock(m_rx_subscribe_mutex);
    auto it_rx_subscribe = m_rx_subscribe_map.find(
        eventgroup_entry_key_s{service_id, instance_id, major_ver, eventgroup_id});
    if (it_rx_subscribe != m_rx_subscribe_map.end())
    {
        static_cast<void>(m_rx_subscribe_map.erase(it_rx_subscribe));
    }
    else
    {
        LOG_DEBUG("could not delete Rx Subscribe : key not found {"
                  << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_ver) << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
    }
}

size_t sd_map_handler::del_rx_subscribe_counter(service_id_t service_id,
                                                instance_id_t instance_id,
                                                major_version_t major_ver,
                                                eventgroup_id_t eventgroup_id,
                                                ip_endpoint_t src_endpoint,
                                                counter_t counter)
{
    size_t counters_left = 0U;
    const auto eventgroup_entry_keys = eventgroup_entry_counter_key_s{
        service_id, instance_id, major_ver, eventgroup_id, std::move(src_endpoint)
    };
    std::unique_lock<std::mutex> rx_subscribe_counter_lock(m_rx_subscribe_counter_mutex);
    const auto it_rx_subscribe = m_rx_subscribe_counter_map.find(eventgroup_entry_keys);
    if (it_rx_subscribe != m_rx_subscribe_counter_map.end())
    {
        static_cast<void>(it_rx_subscribe->second.erase(counter));
        counters_left = it_rx_subscribe->second.size();
    }
    rx_subscribe_counter_lock.unlock(); // unlock the mutex as fast as possible
    return counters_left;
}

void sd_map_handler::clear_rx_subscribe_map()
{
    std::lock_guard<std::mutex> rx_subscribe_lock(m_rx_subscribe_mutex);
    m_rx_subscribe_map.clear();
}

/* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool sd_map_handler::add_tx_subscribe(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major_ver,
                                      eventgroup_id_t eventgroup_id,
                                      std::shared_ptr<tx_subscribe> insert_subscriber)
{
    bool is_added = false;
    if (insert_subscriber != nullptr)
    {
        eventgroup_entry_key_s eventgroup_entry_keys = {service_id, instance_id, major_ver, eventgroup_id};
        std::lock_guard<std::mutex> tx_subscribe_lock(m_tx_subscribe_mutex);
        std::pair<tx_subscribe_map_t::iterator, bool> result = m_tx_subscribe_map.emplace(eventgroup_entry_keys,
                                                                                          insert_subscriber);
        is_added                                             = result.second;
    }

    return is_added;
}

std::shared_ptr<tx_subscribe> sd_map_handler::get_tx_subscribe(service_id_t service_id,
                                                               instance_id_t instance_id,
                                                               major_version_t major_ver,
                                                               eventgroup_id_t eventgroup_id)
{
    std::shared_ptr<tx_subscribe> get_tx_subscribe = nullptr;
    {
        std::lock_guard<std::mutex> tx_subscribe_lock(m_tx_subscribe_mutex);
        auto it_tx_subscribe = m_tx_subscribe_map.find(
            eventgroup_entry_key_s{service_id, instance_id, major_ver, eventgroup_id});
        if (it_tx_subscribe != m_tx_subscribe_map.end())
        {
            get_tx_subscribe = it_tx_subscribe->second;
        }
    }
    return get_tx_subscribe;
}

ara::core::Vector<std::shared_ptr<tx_subscribe>> sd_map_handler::get_tx_subscribe_list(service_id_t service_id,
                                                                                       instance_id_t instance_id,
                                                                                       major_version_t major_ver)
{
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;
    {
        std::lock_guard<std::mutex> tx_subscribe_lock(m_tx_subscribe_mutex);
        for (auto& map : m_tx_subscribe_map)
        {
            if (map.first.service_id == service_id)
            {
                if (map.first.instance_id == instance_id)
                {
                    if (map.first.major_ver == major_ver)
                    {
                        static_cast<void>(tx_subscribe_list.emplace(tx_subscribe_list.cend(), map.second));
                    }
                }
            }
        }
    }
    return tx_subscribe_list;
}

ara::core::Vector<std::shared_ptr<tx_subscribe>> sd_map_handler::get_tx_subscribe_list(const ara::core::String& app_name)
{
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;
    {
        std::lock_guard<std::mutex> tx_subscribe_lock(m_tx_subscribe_mutex);
        for (auto& map : m_tx_subscribe_map)
        {
            for (auto& client_endpoint : map.second->get_client_endpoint_list())
            {
                for (auto& client_app : client_endpoint->client_name_list)
                {
                    if (client_app == app_name)
                    {
                        static_cast<void>(tx_subscribe_list.emplace(tx_subscribe_list.cend(), map.second));
                    }
                }
            }
        }
    }
    return tx_subscribe_list;
}

tx_subscribe_map_t sd_map_handler::get_tx_subscribe_map()
{
    std::lock_guard<std::mutex> tx_subscribe_lock(m_tx_subscribe_mutex);
    return m_tx_subscribe_map;
}

void sd_map_handler::del_tx_subscribe(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major_ver,
                                      eventgroup_id_t eventgroup_id)
{
    std::lock_guard<std::mutex> tx_subscribe_lock(m_tx_subscribe_mutex);
    auto it_tx_subscribe = m_tx_subscribe_map.find(
        eventgroup_entry_key_s{service_id, instance_id, major_ver, eventgroup_id});
    if (it_tx_subscribe != m_tx_subscribe_map.end())
    {
        static_cast<void>(m_tx_subscribe_map.erase(it_tx_subscribe));
    }
    else
    {
        LOG_DEBUG("could not delete Tx Subscribe : key not found {"
                  << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_ver) << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
    }
}

void sd_map_handler::clear_tx_subscribe_map()
{
    std::lock_guard<std::mutex> tx_subscribe_lock(m_tx_subscribe_mutex);
    m_tx_subscribe_map.clear();
}

session_id_t sd_map_handler::get_tx_session_id(const ip_endpoint_t& dst_endpoint)
{
    session_id_t session_id = 0U;
    {
        std::lock_guard<std::mutex> session_lock(m_session_mutex);
        auto it_session = m_tx_session_map.find(dst_endpoint);
        if (it_session != m_tx_session_map.end())
        {
            // [PRS_SOMEIPSD_00255]
            // The reboot flag of the SOME/IP-SD Header shall bet set to one
            // one for all messages after reboot until the Session-ID in the
            // SOME/IP-Header wraps around and thus starts with one again
            // After this wrap around the Reboot flag is set to 0
            if (0xFFFFU == it_session->second->session_id)
            {
                it_session->second->reboot_flag = false;
                it_session->second->session_id  = 0x1U;
            }
            else
            {
                it_session->second->session_id++;
            }
            session_id = it_session->second->session_id;
        }
        else
        {
            std::shared_ptr<reboot_session_s> new_session = std::make_shared<reboot_session_s>();
            new_session->session_id                       = 0x1U;
            new_session->reboot_flag                      = true;
            m_tx_session_map[dst_endpoint]                = new_session;
            session_id                                    = m_tx_session_map[dst_endpoint]->session_id;
        }
    }
    return session_id;
}

bool sd_map_handler::get_tx_reboot_flag(const ip_endpoint_t& dst_endpoint)
{
    bool ret = true;
    {
        std::lock_guard<std::mutex> session_lock(m_session_mutex);
        auto it_session = m_tx_session_map.find(dst_endpoint);
        if (it_session != m_tx_session_map.end())
        {
            ret = it_session->second->reboot_flag;
        }
    }
    return ret;
}

void sd_map_handler::clear_tx_session()
{
    std::lock_guard<std::mutex> session_lock(m_session_mutex);
    m_tx_session_map.clear();
}

/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void sd_map_handler::set_rx_session(const src_dst_endpoint_s& key_endpoint, std::shared_ptr<reboot_session_s> session)
{
    if (session != nullptr)
    {
        std::lock_guard<std::mutex> reboot_lock(m_reboot_mutex);
        m_rx_session_map[key_endpoint] = session;
    }
}

std::shared_ptr<reboot_session_s> sd_map_handler::get_rx_session(const src_dst_endpoint_s& key_endpoint)
{
    std::shared_ptr<reboot_session_s> ret = nullptr;
    {
        std::lock_guard<std::mutex> reboot_lock(m_reboot_mutex);
        auto it = m_rx_session_map.find(key_endpoint);
        if (it != m_rx_session_map.end())
        {
            ret = it->second;
        }
    }
    return ret;
}

void sd_map_handler::clear_rx_session()
{
    std::lock_guard<std::mutex> reboot_lock(m_reboot_mutex);
    m_rx_session_map.clear();
}

void sd_map_handler::update_rx_reboot(const ip_endpoint_t& src_endpoint, const ip_endpoint_t& dst_endpoint)
{
    src_dst_endpoint_s key_endpoint = {src_endpoint, dst_endpoint};
    std::lock_guard<std::mutex> reboot_lock(m_reboot_mutex);
    auto it = m_rx_session_map.find(key_endpoint);
    if (it != m_rx_session_map.end())
    {
        bool rx_reboot_flag = m_rx_session_map[key_endpoint]->reboot_flag;
        for (auto& rx_session : m_rx_session_map)
        {
            if (rx_session.first == key_endpoint)
            {
                continue;
            }

            if ((rx_session.first.src_endpoint.first == src_endpoint.first)
                && (rx_session.first.src_endpoint.second == src_endpoint.second))
            {
                rx_session.second->session_id  = 0U;
                rx_session.second->reboot_flag = rx_reboot_flag;
            }
        }
    }
}

/* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void sd_map_handler::add_sd_message(const src_dst_endpoint_s& key_endpoint,
                                    std::shared_ptr<sd_msg_collection_s> sd_msg_collection)
{
    if (sd_msg_collection != nullptr)
    {
        m_sd_message_map[key_endpoint] = sd_msg_collection;
    }
}

void sd_map_handler::del_sd_message(const src_dst_endpoint_s& key_endpoint)
{
    static_cast<void>(m_sd_message_map.erase(key_endpoint));
}

std::shared_ptr<sd_msg_collection_s> sd_map_handler::get_sd_message(const src_dst_endpoint_s& key_endpoint)
{
    std::shared_ptr<sd_msg_collection_s> ret = nullptr;
    auto it                                  = m_sd_message_map.find(key_endpoint);
    if (it != m_sd_message_map.end())
    {
        ret = it->second;
    }
    return ret;
}

void sd_map_handler::clear_sd_message_map()
{
    LOG_TRACE("START")
    for (auto& wrap_sd_ptr : m_sd_message_map)
    {
        if (!wrap_sd_ptr.second->timer_ptr.expired())
        {
            wrap_sd_ptr.second->timer_ptr.lock()->stop_timer();
            m_tmr_thr_pool.release_timer_thread(wrap_sd_ptr.second->timer_ptr);
        }
    }
    m_sd_message_map.clear();
    LOG_TRACE("STOP")
}

} // namespace someip
} // namespace com
} // namespace ara
