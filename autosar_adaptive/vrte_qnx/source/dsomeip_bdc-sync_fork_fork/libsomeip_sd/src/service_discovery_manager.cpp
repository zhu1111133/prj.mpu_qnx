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
#include "service_discovery_manager.h"

#include "ara/log/sync.h"
#include "sd_validator.h"
#include "thread_pool.h"
#include "timer_thread_pool.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
service_discovery_manager& service_discovery_manager::get()
{
    static service_discovery_manager the_sd_manager;
    return the_sd_manager;
}

/**
 * \brief Constructor
 */
service_discovery_manager::service_discovery_manager()
    : m_map_handler(sd_map_handler::get()),
      m_cfg_mgr(config_manager::get_instance()),
      m_udp_handler(std::make_shared<udp_handler>()),
      m_comm_link_status(e_link_status::CLS_INIT)
{
}

bool service_discovery_manager::init()
{
    LOG_TRACE("START")
    bool initialized = false;

    // Get working directory name
    const char* ptr_cfg_path = getenv("DSOMEIP_CONFIGURATION");

    // Checks if the DSOMEIP_CONFIGURATION is exported in the environment
    // getenv() returns null if it founds nothing
    if (nullptr == ptr_cfg_path)
    {
        LOG_FATAL("could not get configuration path : 'DSOMEIP_CONFIGURATION' is not defined in the environment")
    }
    else
    {
        ara::core::String cfg_path(ptr_cfg_path);

        LOG_DEBUG("loading configuration file { path:" << cfg_path << "}")
        if (!config_manager::get_instance().load_json_configuration(e_config_app::SD, cfg_path))
        {
            LOG_FATAL("could not load configuration { path:" << cfg_path << "}")
        }
        else
        {
            m_comm_link_status = e_link_status::CLS_LINK_UP;
            initialized        = true;
        }
    }

    LOG_TRACE("END")
    return initialized;
}

void service_discovery_manager::start()
{
    LOG_TRACE("START")

    // set udp message handler callback
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the argument of std::function is set to pass by value", false) */
    m_udp_handler->set_msg_handler([](const ip_endpoint_t& src_endpoint,
                                      const ip_endpoint_t& dst_endpoint,
                                      ara::core::Vector<uint8_t> received_msg_vec,
                                      bool is_reliable) {
        if (!is_reliable)
        {
            service_discovery_manager::get().on_rx_udp_msg(src_endpoint, dst_endpoint, received_msg_vec);
        }
    });

    // set udp link state callback
    m_udp_handler->set_link_state_handler([](const service_instance_t service_instance, e_link_state_type link_state) {
        service_discovery_manager::get().on_udp_link_state_change(service_instance, link_state);
    });

    // Get all multicast endpoints from config
    m_multicast_grp_list = m_cfg_mgr.get_all_sd_multicast_info();

    // Join Multicast Group
    if (!m_multicast_grp_list.empty())
    {
        service_instance_t service_instance{SD_SERVICE_ID, SD_SERVICE_ID, SD_INTERFACE_VERSION};
        for (auto& endpoint : m_multicast_grp_list)
        {
            static_cast<void>(m_udp_handler->init_udp(std::make_pair(endpoint.second, endpoint.first.second),
                                                      endpoint.first,
                                                      service_instance,
                                                      e_socket_type::UDP_MULTICAST,
                                                      endpoint.first,
                                                      false,
                                                      true));
        }
    }
    else
    {
        LOG_ERROR("could not join multicast groups : no Multicast Endpoint configured")
    }

    LOG_TRACE("END")
}

void service_discovery_manager::stop()
{
    LOG_TRACE("START")
    // stop processes as a client
    stop_all_tx_find();
    stop_all_rx_offer();
    stop_all_tx_subscribe();

    // stop processes as a server
    stop_all_tx_offers();
    m_map_handler.clear_rx_find_map();
    stop_all_rx_subscribe();

    // clear session IDs
    m_map_handler.clear_tx_session();
    m_map_handler.clear_rx_session();

    // Mutex is used to ensure that sd collection map is accessed 1 thread at a time
    {
        std::lock_guard<std::mutex> lock(m_sd_collection_mutex);
        // stop wrap sd message timers and clear the map
        m_map_handler.clear_sd_message_map();
    }

    // stop active thread and timers used in UDP handler
    m_udp_handler->stop();

    // close previously joined multicast groups
    for (auto& endpoint : m_multicast_grp_list)
    {
        static_cast<void>(m_udp_handler->close_connection(endpoint.first.first,
                                                          static_cast<int>(endpoint.first.second),
                                                          true,
                                                          SD_SERVICE_ID,
                                                          SD_SERVICE_ID,
                                                          SD_INTERFACE_VERSION));
    }
    m_multicast_grp_list.clear();

    // close previously opened unicast connections
    for (auto& unicast : m_udp_instance)
    {
        for (auto& instance : unicast.second)
        {
            static_cast<void>(m_udp_handler->close_connection(unicast.first.first,
                                                              static_cast<int>(unicast.first.second),
                                                              true,
                                                              instance.first.service_id,
                                                              instance.first.instance_id));
        }
    }
    m_udp_instance.clear();
    LOG_TRACE("STOP")
}

/**
 * \brief Send SD message to UDP, Checks first if message is for wrapping
 * otherwise, send immediately
 * \param[in] key_endpoint as src_dst_endpoint_s to store message in map
 * \param[in] tx_sd_message as message_sd_impl <shared_ptr> to be wrapped in an sd message
 * \param[in] event_endpoints as event_endpoint_s for handling sent suback message
 * \param[in] src_endpoint as source_endpoint_s for handling sent subscribe message
 */
/* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::send_sd_message(const src_dst_endpoint_s& key_endpoint,
                                                std::shared_ptr<message_sd_impl> tx_sd_message,
                                                const event_endpoint_s& event_endpoints,
                                                const source_endpoint_s& src_endpoint)
{
    LOG_TRACE("START")

    std::unique_lock<std::mutex> lock(m_send_sd_msg_mutex);

    if (0U == m_cfg_mgr.m_sd_config->m_sd_collection_timeout.value)
    {
        // set session id and reboot flag per message
        session_id_t session_id = m_map_handler.get_tx_session_id(key_endpoint.dst_endpoint);
        bool reboot_flag        = m_map_handler.get_tx_reboot_flag(key_endpoint.dst_endpoint);
        tx_sd_message->set_reboot_flag(reboot_flag);
        tx_sd_message->set_session_id(session_id);

        tx_sd_message->serialize_message();
        ara::core::Vector<uint8_t> sd_msg_vec = tx_sd_message->get_message();

        LOG_DEBUG("sending SOMEIP-SD message"
                  << "{ src_addr:" << key_endpoint.src_endpoint.first << "src_port:" << key_endpoint.src_endpoint.second
                  << "dst_addr:" << key_endpoint.dst_endpoint.first << "dst_port:" << key_endpoint.dst_endpoint.second
                  << "session:" << HEX_FORMAT(session_id) << "size:" << sd_msg_vec.size() << "}")
        // pass src endpoint, dst endpoint and msg vec to UDP handler to send message
        auto entries = tx_sd_message->get_entries();
        handle_before_send_sd_message(entries, event_endpoints);

        bool is_sent = m_udp_handler->send_message(std::move(sd_msg_vec),
                                                   key_endpoint.src_endpoint,
                                                   key_endpoint.dst_endpoint);
        lock.unlock();

        handle_sent_sd_message(entries, src_endpoint, is_sent, event_endpoints);
    }
    else
    {
        lock.unlock();
        wrap_sd_message(key_endpoint, tx_sd_message, src_endpoint, event_endpoints);
    }

    LOG_TRACE("END")
}

/**
 * \brief Invoke server subscribe state change callback after sending suback per entry
 * \param[in] eventgroup_entry as eventgroup_entry_ptr_t sent
 * \param[in] is_sent is True if sending successful, otherwise false
 * \param[in] event_endpoints as event_endpoint_s for handling sent suback message
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::notify_lg_sent_subscribe_ack(eventgroup_entry_ptr_t eventgroup_entry,
                                                             bool is_sent,
                                                             const event_endpoint_s& event_endpoints)
{
    LOG_TRACE("START")

    auto get_rx_subs = m_map_handler.get_rx_subscribe(eventgroup_entry->get_service_id(),
                                                      eventgroup_entry->get_instance_id(),
                                                      eventgroup_entry->get_major_ver(),
                                                      eventgroup_entry->get_eventgroup_id());
    if (get_rx_subs != nullptr)
    {
        auto remote_subscriber = get_rx_subs->find_client_in_list(event_endpoints);
        if (remote_subscriber != nullptr)
        {
            bool init_data_requested = true;

            if (is_sent)
            {
                get_rx_subs->start_server_subscribe_ttl_timer(remote_subscriber->event_endpoint,
                                                              remote_subscriber->server_ttl);
                if ((remote_subscriber->should_invoke_callback) && (m_lg_server_subscribe_cbk))
                {
                    m_lg_server_subscribe_cbk(eventgroup_entry->get_service_id(),
                                              eventgroup_entry->get_instance_id(),
                                              eventgroup_entry->get_eventgroup_id(),
                                              eventgroup_entry->get_major_ver(),
                                              true,
                                              false,
                                              remote_subscriber->ipv4_options,
                                              init_data_requested,
                                              true);

                    // Reset flag
                    remote_subscriber->should_invoke_callback = false;
                }
            }
            else
            {
                get_rx_subs->stop_server_subscribe_ttl_timer(remote_subscriber->event_endpoint);

                static_cast<void>(get_rx_subs->del_client_from_list(event_endpoints));
                if (0U == get_rx_subs->get_client_count())
                {
                    m_map_handler.del_rx_subscribe(eventgroup_entry->get_service_id(),
                                                   eventgroup_entry->get_instance_id(),
                                                   eventgroup_entry->get_major_ver(),
                                                   eventgroup_entry->get_eventgroup_id());
                }

                if (m_lg_server_subscribe_cbk)
                {
                    m_lg_server_subscribe_cbk(eventgroup_entry->get_service_id(),
                                              eventgroup_entry->get_instance_id(),
                                              eventgroup_entry->get_eventgroup_id(),
                                              eventgroup_entry->get_major_ver(),
                                              false,
                                              false,
                                              remote_subscriber->ipv4_options,
                                              init_data_requested,
                                              false);
                }
            }
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Wraps SD Message and Stores to sd message map
 * \param[in] key_endpoint as src_dst_endpoint_s to store message in map
 * \param[in] tx_sd_message as message_sd_impl <shared_ptr> to be wrapped in an sd message
 * \param[in] src_endpoint as source_endpoint_s for handling sent subscribe message
 * \param[in] event_endpoint as event_endpoint_s for handling sent suback message
 */
/* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::wrap_sd_message(const src_dst_endpoint_s& key_endpoint,
                                                std::shared_ptr<message_sd_impl> tx_sd_message,
                                                const source_endpoint_s& src_endpoint,
                                                const event_endpoint_s& event_endpoint)
{
    LOG_TRACE("START")

    // Mutex is used to ensure that the map is updated before collection is started
    std::unique_lock<std::mutex> lock(m_sd_collection_mutex);
    std::shared_ptr<sd_msg_collection_s> sd_msg_collection = m_map_handler.get_sd_message(key_endpoint);

    if (sd_msg_collection && tx_sd_message)
    {
        LOG_DEBUG("accumulating SOMEIP-SD Entries {"
                  << "src_addr:" << key_endpoint.src_endpoint.first << "src_port:" << key_endpoint.src_endpoint.second
                  << "dst_addr:" << key_endpoint.dst_endpoint.first << "dst_port:" << key_endpoint.dst_endpoint.second
                  << "}")
        // insert entries into wrapped message
        for (auto entry : tx_sd_message->get_entries())
        {
            auto index = sd_msg_collection->wrapped_sd_msg->get_entries().size();

            /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
            entry->set_parent_message(sd_msg_collection->wrapped_sd_msg);
            entry->add_option(static_cast<int>(sd_msg_collection->wrapped_sd_msg->get_options().size()),
                              tx_sd_message->get_options());
            sd_msg_collection->wrapped_sd_msg->insert(entry);

            if (!event_endpoint.tcp.first.empty() || !event_endpoint.udp.first.empty())
            {
                static_cast<void>(sd_msg_collection->event_endpoint_map.emplace(index, event_endpoint));
            }

            if (!src_endpoint.ip_addr.empty())
            {
                static_cast<void>(sd_msg_collection->src_endpoint_map.emplace(index, src_endpoint));
            }
        }
        if (tx_sd_message->get_entries().size() > 0U)
        {
            // insert all options from tx_sd_message
            sd_msg_collection->wrapped_sd_msg->insert(tx_sd_message->get_options());
            lock.unlock();
        }
    }
    else if (tx_sd_message)
    {
        sd_msg_collection = std::make_shared<sd_msg_collection_s>();
        m_map_handler.add_sd_message(key_endpoint, sd_msg_collection);

        sd_msg_collection->wrapped_sd_msg = tx_sd_message;
        std::weak_ptr<timer_thread_impl> timer_ptr{m_tmr_thr_pool.get_timer_thread()};
        sd_msg_collection->timer_ptr = timer_ptr;

        if (!event_endpoint.tcp.first.empty() || !event_endpoint.udp.first.empty())
        {
            static_cast<void>(sd_msg_collection->event_endpoint_map.emplace(0, event_endpoint));
        }

        if (!src_endpoint.ip_addr.empty())
        {
            static_cast<void>(sd_msg_collection->src_endpoint_map.emplace(0, src_endpoint));
        }
        lock.unlock();
        std::shared_ptr<timer_thread_impl> collection_timer_ptr{timer_ptr.lock()};
        if (collection_timer_ptr)
        {
            LOG_DEBUG("starting SOMEIP-SD collection timer {"
                      << "src_addr:" << key_endpoint.src_endpoint.first << "src_port:"
                      << key_endpoint.src_endpoint.second << "dst_addr:" << key_endpoint.dst_endpoint.first
                      << "dst_port:" << key_endpoint.dst_endpoint.second
                      << "timeout:" << m_cfg_mgr.m_sd_config->m_sd_collection_timeout.value << "ms }")
            collection_timer_ptr->set_timer(std::chrono::milliseconds(
                                                m_cfg_mgr.m_sd_config->m_sd_collection_timeout.value),
                                            false);
            collection_timer_ptr->start_timer(
                [key_endpoint]() { service_discovery_manager::get().send_accumulated_sd_msg(key_endpoint); });
        }
        else
        {
            LOG_ERROR("could not start SOMEIP-SD collection timer : no available timer {"
                      << "src_addr:" << key_endpoint.src_endpoint.first << "src_port:"
                      << key_endpoint.src_endpoint.second << "dst_addr:" << key_endpoint.dst_endpoint.first
                      << "dst_port:" << key_endpoint.dst_endpoint.second << "}")
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Starts sd accumulation timer, message is accumulated until timeout
 * \param[in] key_endpoint as src_dst_endpoint_s to pass to send_accumulated_sd_msg()
 */
void service_discovery_manager::send_accumulated_sd_msg(const src_dst_endpoint_s& key_endpoint)
{
    LOG_TRACE("START")

    // Mutex is used to ensure that sd collection will only send sd messages
    // accumulated before timer expired
    std::unique_lock<std::mutex> lock(m_sd_collection_mutex);
    std::shared_ptr<sd_msg_collection_s> sd_msg_collection = m_map_handler.get_sd_message(key_endpoint);

    if (nullptr != sd_msg_collection)
    {
        if (!sd_msg_collection->timer_ptr.expired())
        {
            m_tmr_thr_pool.release_timer_thread(sd_msg_collection->timer_ptr);
            sd_msg_collection->timer_ptr = std::weak_ptr<timer_thread_impl>();
        }

        m_map_handler.del_sd_message(key_endpoint);

        // set session id and reboot flag per message
        session_id_t session_id = m_map_handler.get_tx_session_id(key_endpoint.dst_endpoint);
        bool reboot_flag        = m_map_handler.get_tx_reboot_flag(key_endpoint.dst_endpoint);
        sd_msg_collection->wrapped_sd_msg->set_reboot_flag(reboot_flag);
        sd_msg_collection->wrapped_sd_msg->set_session_id(session_id);

        sd_msg_collection->wrapped_sd_msg->serialize_message();
        ara::core::Vector<uint8_t> sd_msg_vec = sd_msg_collection->wrapped_sd_msg->get_message();

        // pass src endpoint, dst endpoint and msg vec to UDP handler to send message
        bool is_sent = m_udp_handler->send_message(std::move(sd_msg_vec),
                                                   key_endpoint.src_endpoint,
                                                   key_endpoint.dst_endpoint);
        lock.unlock();

        handle_sent_accumulated_sd_message(sd_msg_collection, is_sent);
    }

    LOG_TRACE("END")
}

/**
 * \brief Handles accumulated sd message after sending (success or failed)
 * \param[in] sd_msg_collection as sd_msg_collection_s<shared_ptr> to accumulate sd messages
 * \param[in] is_sent is True if sending successful, otherwise false
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::handle_sent_accumulated_sd_message(std::shared_ptr<sd_msg_collection_s> sd_msg_collection,
                                                                   bool is_sent)
{
    LOG_TRACE("START")

    uint8_t index = 0U;
    for (const auto& entry : sd_msg_collection->wrapped_sd_msg->get_entries())
    {
        switch (entry->get_type())
        {
        case entry_type::FIND_SERVICE:
        case entry_type::OFFER_SERVICE:
            break;
        case entry_type::SUBS_EVENT_GRP:
            if (entry->get_ttl() != 0U)
            {
                if (sd_msg_collection->src_endpoint_map.find(index) != sd_msg_collection->src_endpoint_map.end())
                {
                    notify_lg_sent_subscribe(std::dynamic_pointer_cast<eventgroup_entry_impl>(entry),
                                             sd_msg_collection->src_endpoint_map[index],
                                             is_sent);
                }
            }
            break;
        case entry_type::SUBS_EVENT_GRP_ACK:
            if (entry->get_ttl() != 0U)
            {
                if (sd_msg_collection->event_endpoint_map.find(index) != sd_msg_collection->event_endpoint_map.end())
                {
                    notify_lg_sent_subscribe_ack(std::dynamic_pointer_cast<eventgroup_entry_impl>(entry),
                                                 is_sent,
                                                 sd_msg_collection->event_endpoint_map[index]);
                }
            }
            break;
        default:
            LOG_TRACE("invalid entry : unrecognized type { type:" << HEX_FORMAT(static_cast<uint8_t>(entry->get_type()))
                                                                  << "}")
            break;
        }
        index++;
    }

    LOG_TRACE("END")
}

/**
 * \brief Handles sd message before sending
 * \param[in] vector of entries sent
 * \param[in] event_endpoints as event_endpoint_s for handling sent suback message
 */
void service_discovery_manager::handle_before_send_sd_message(const ara::core::Vector<entry_ptr_t>& entries,
                                                              const event_endpoint_s& event_endpoints)
{
    LOG_TRACE("START")

    for (const auto& entry : entries)
    {
        switch (entry->get_type())
        {
        case entry_type::FIND_SERVICE:
        case entry_type::OFFER_SERVICE:
        case entry_type::SUBS_EVENT_GRP:
            break;
        case entry_type::SUBS_EVENT_GRP_ACK:
            if (entry->get_ttl() != 0U)
            {
                notify_lg_sent_subscribe_ack(std::dynamic_pointer_cast<eventgroup_entry_impl>(entry),
                                             true,
                                             event_endpoints);
            }
            break;
        default:
            LOG_TRACE("invalid entry : unrecognized type { type:" << HEX_FORMAT(static_cast<uint8_t>(entry->get_type()))
                                                                  << "}")
            break;
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Handles sd message after sending (success or failed)
 * \param[in] vector of entries sent
 * \param[in] src_endpoint as source_endpoint_s for handling sent subscribe message
 * \param[in] is_sent is True if sending successful, otherwise false
 * \param[in] event_endpoints as event_endpoint_s for handling sent suback message
 */
void service_discovery_manager::handle_sent_sd_message(const ara::core::Vector<entry_ptr_t>& entries,
                                                       const source_endpoint_s& src_endpoint,
                                                       bool is_sent,
                                                       const event_endpoint_s& event_endpoints)
{
    LOG_TRACE("START")

    for (const auto& entry : entries)
    {
        switch (entry->get_type())
        {
        case entry_type::FIND_SERVICE:
        case entry_type::OFFER_SERVICE:
            break;
        case entry_type::SUBS_EVENT_GRP:
            if (entry->get_ttl() != 0U)
            {
                notify_lg_sent_subscribe(std::dynamic_pointer_cast<eventgroup_entry_impl>(entry), src_endpoint, is_sent);
            }
            break;
        case entry_type::SUBS_EVENT_GRP_ACK:
            if (entry->get_ttl() != 0U)
            {
                notify_lg_sent_subscribe_ack(std::dynamic_pointer_cast<eventgroup_entry_impl>(entry),
                                             is_sent,
                                             event_endpoints);
            }
            break;
        default:
            LOG_TRACE("invalid entry : unrecognized type { type:" << HEX_FORMAT(static_cast<uint8_t>(entry->get_type()))
                                                                  << "}")
            break;
        }
    }

    LOG_TRACE("END")
}
/**
 * \brief Handles subscribe message after sending (success or failed)
 * \param[in] eventgroup_entry as eventgroup_entry_ptr_t sent
 * \param[in] src_endpoint as source_endpoint_s for handling sent subscribe message
 * \param[in] is_sent is True if sending successful, otherwise false
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::notify_lg_sent_subscribe(eventgroup_entry_ptr_t eventgroup_entry,
                                                         const source_endpoint_s& src_endpoint,
                                                         bool is_sent)
{
    LOG_TRACE("START")

    std::shared_ptr<tx_subscribe> get_tx_subscribe = m_map_handler
                                                         .get_tx_subscribe(eventgroup_entry->get_service_id(),
                                                                           eventgroup_entry->get_instance_id(),
                                                                           eventgroup_entry->get_major_ver(),
                                                                           eventgroup_entry->get_eventgroup_id());
    std::shared_ptr<local_subscriber_s> get_local_subscribe = nullptr;

    if (get_tx_subscribe != nullptr)
    {
        get_local_subscribe = get_tx_subscribe->get_client_endpoint(src_endpoint);
    }

    if (get_local_subscribe != nullptr)
    {
        if (!is_sent)
        {
            static_cast<void>(get_tx_subscribe->del_client_endpoint(src_endpoint));
            if (0U == get_tx_subscribe->get_client_endpoint_count())
            {
                // del tx subscribe
                m_map_handler.del_tx_subscribe(eventgroup_entry->get_service_id(),
                                               eventgroup_entry->get_instance_id(),
                                               eventgroup_entry->get_major_ver(),
                                               eventgroup_entry->get_eventgroup_id());
            }
            // inform AA
            option_arr_t multicast_option;

            // callback for notify subscription state handler
            if (m_lg_client_subscribe_cbk)
            {
                m_lg_client_subscribe_cbk(eventgroup_entry->get_service_id(),
                                          eventgroup_entry->get_instance_id(),
                                          eventgroup_entry->get_eventgroup_id(),
                                          eventgroup_entry->get_major_ver(),
                                          false,
                                          false,
                                          multicast_option,
                                          false,
                                          false);
            }
        }
        else
        {
            // start ttl
            get_tx_subscribe->start_subscribe_ttl(src_endpoint);
            // check if not triggered from retry_subscribe()
            if (!get_local_subscribe->is_sent_by_retry_subscribe)
            {
                start_retry_subscribe_thread(get_tx_subscribe, get_local_subscribe);
            }
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Function invoked when UDP link state is changed
 * \param[in] service_instance Service ID, Instance ID and Major Version of the service instance
 * \param[in] link_state link state of UDP
 */
void service_discovery_manager::on_udp_link_state_change(const service_instance_t service_instance,
                                                         e_link_state_type link_state)
{
    LOG_TRACE("START")
    if (e_link_state_type::E_LINK_DOWN == link_state)
    {
        {
            std::lock_guard<std::mutex> lock(m_set_link_state_mutex);
            m_set_link_state.erase(service_instance);
        }
        // for client SD Behavior
        // stop all find services for the specific service instance
        tx_find_map_t tx_find_map = m_map_handler.get_tx_find_map();
        for (const auto& tx_find : tx_find_map)
        {
            service_instance_t tx_find_service_instance{tx_find.second->get_service_id(), 
                                                        tx_find.second->get_instance_id(),
                                                        tx_find.second->get_major_ver()};
            if (service_instance == tx_find_service_instance )
            {
                tx_find.second->stop_find_service();
            }
        }
        // remove received offers for the specific service instance
        rx_offer_map_t rx_offer_map = m_map_handler.get_rx_offer_map();
        for (const auto& rx_offer : rx_offer_map)
        {
            service_instance_t rx_offer_service_instance{rx_offer.second->get_service_id(), 
                                                         rx_offer.second->get_instance_id(),
                                                         rx_offer.second->get_major_ver()};
            if (service_instance == rx_offer_service_instance)
            {   
                m_map_handler.del_rx_offer_service(rx_offer_service_instance.service_id,
                                                   rx_offer_service_instance.instance_id,
                                                   rx_offer_service_instance.major_ver);
                // Remove Subscriptions
                ara::core::Vector<std::shared_ptr<tx_subscribe>> subscribed_list
                    = m_map_handler.get_tx_subscribe_list(rx_offer_service_instance.service_id,
                                                          rx_offer_service_instance.instance_id,
                                                          rx_offer_service_instance.major_ver);
                tx_unsubscribe_all(subscribed_list);

                // Inform SOMEIP AA of Removed RX Offers, Tx Subscribe will be automatically changed to UNSUBSCRIBED
                option_arr_t endpoints = rx_offer.second->get_ipv4_options();
                if (m_lg_availability_cbk)
                {
                    m_lg_availability_cbk(rx_offer_service_instance.service_id,
                                        rx_offer_service_instance.instance_id,
                                        rx_offer_service_instance.major_ver,
                                        rx_offer.second->get_minor_ver(),
                                        false,
                                        false,
                                        endpoints);
                }
            }
        }
        // for Server SD Behavior
        // Stop Tx Offer Services
        tx_offer_map_t tx_offer_map = m_map_handler.get_tx_offer_map();
        for (const auto& tx_minor_map : tx_offer_map)
        {
            for (const auto& tx_offer : tx_minor_map.second)
            {
                service_instance_t tx_offer_service_instance{tx_offer.second->get_service_id(), 
                                                             tx_offer.second->get_instance_id(),
                                                             tx_offer.second->get_major_ver()};
                if (service_instance == tx_offer_service_instance)
                {
                    tx_offer.second->stop_offer_service();
                    // Remove Rx Subscriptions
                    ara::core::Vector<std::shared_ptr<rx_subscribe>> rx_subscriber_list
                        = m_map_handler.get_rx_subscribe_list(tx_offer_service_instance.service_id,
                                                              tx_offer_service_instance.instance_id,
                                                              tx_offer_service_instance.major_ver);
                    rx_unsubscribe_all(rx_subscriber_list, true);
                }
            }
        }
        // Remove Rx Find Services
        rx_find_map_t rx_find_map = m_map_handler.get_rx_find_map();
        for (const auto& rx_find : rx_find_map)
        {
            service_instance_t rx_find_service_instance{rx_find.second->get_service_id(), 
                                                        rx_find.second->get_instance_id(),
                                                        rx_find.second->get_major_ver()};
            if (service_instance == rx_find_service_instance )
            {
                m_map_handler.del_rx_find_service(rx_find_service_instance.service_id,
                                                  rx_find_service_instance.instance_id,
                                                  rx_find_service_instance.major_ver,
                                                  rx_find.second->get_minor_ver());
            }
        }
        m_map_handler.clear_tx_session();
        m_map_handler.clear_rx_session();
    }
    else if (e_link_state_type::E_LINK_UP == link_state)
    {
        {
            std::lock_guard<std::mutex> lock(m_set_link_state_mutex);
            m_set_link_state.insert(service_instance);
        }
        // for client SD Behavior
        // Restart find service
        for (const auto& tx_find : m_stopped_tx_find)
        {
            auto& key = tx_find.first;
            // Add into map stopped service to start state_machine
            m_map_handler.add_tx_find_service(key.service_id,
                                              key.instance_id,
                                              key.major_ver,
                                              key.minor_ver,
                                              tx_find.second);
        }

        m_stopped_tx_find.clear();

        tx_find_map_t tx_find_map = m_map_handler.get_tx_find_map();
        for (const auto& tx_find : tx_find_map)
        {
            // resume state machine as link is up
            tx_find.second->resume_state_machine();
            service_instance_t tx_find_service_instance{tx_find.second->get_service_id(), 
                                                        tx_find.second->get_instance_id(),
                                                        tx_find.second->get_major_ver()};
            if (service_instance == tx_find_service_instance)
            {
                tx_find.second->start_find_service();
            }
        }
        // for Server SD Behavior
        // Resend Tx Offer Services
        tx_offer_map_t tx_offer_map = m_map_handler.get_tx_offer_map();
        for (const auto& tx_minor_map : tx_offer_map)
        {
            for (const auto& tx_offer : tx_minor_map.second)
            {
                tx_offer.second->resume_state_machine();
                service_instance_t tx_offer_service_instance{tx_offer.second->get_service_id(), 
                                                             tx_offer.second->get_instance_id(),
                                                             tx_offer.second->get_major_ver()};
                if (service_instance == tx_offer_service_instance)
                {
                    tx_offer.second->start_offer_service();
                }
            }
        }
    }
    else
    {
        LOG_DEBUG("could not process UDP link state change : Link state is unknown"
                  << "{ service:" << HEX_FORMAT(service_instance.service_id) << "instance:"
                  << HEX_FORMAT(service_instance.instance_id) << "major:" << HEX_FORMAT(service_instance.major_ver)
                  << "link state:" << HEX_FORMAT(static_cast<uint8_t>(link_state)) << "}")
    }
    m_link_callback_called_map[service_instance].store(true, std::memory_order_release);
    LOG_TRACE("END")
}

/**
 * \brief Function invoked when (Rx) offer TTL has expired
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 */
void service_discovery_manager::on_offer_ttl_expire(service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major,
                                                    minor_version_t minor)
{
    LOG_TRACE("START")
    std::shared_ptr<rx_offer_service> get_rx_offer = m_map_handler.get_rx_offer_service(service_id, instance_id, major);

    service_instance_t service_instance_key{service_id, instance_id, major};
    try_initialize_callback_flag(service_instance_key);

    if (nullptr != get_rx_offer)
    {
        get_rx_offer->set_offer_state(offer_service_state::NOT_READY);
        m_map_handler.del_rx_offer_service(service_id, instance_id, major);
        auto tx_find_vec = m_map_handler.get_tx_find_service_any(service_id, instance_id, major, minor);
        bool is_link_up{false};
        {
            std::lock_guard<std::mutex> lock(m_set_link_state_mutex);
            std::set<service_instance_t>::iterator iter = m_set_link_state.find(service_instance_key);
            // if the service instance exist in the set then link is up
            if (iter != m_set_link_state.end())
            {
                is_link_up = true;
            }
        }

        for (auto& tx_find : tx_find_vec)
        {
            if (is_link_up || !(m_link_callback_called_map[service_instance_key].load(std::memory_order_acquire)))
            {
                // resume state machine flag
                tx_find->resume_state_machine();
            }
            else
            {
                LOG_DEBUG("Could not resume state_machine_flag, link is down for"
                          << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                          << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
            }
            tx_find->start_find_service();
        }
        ara::core::Vector<std::shared_ptr<tx_subscribe>> subscribed_list
            = m_map_handler.get_tx_subscribe_list(service_id, instance_id, major);
        tx_unsubscribe_all(subscribed_list);
        if (m_lg_offer_ttl_expiry_cbk)
        {
            m_lg_offer_ttl_expiry_cbk(service_id, instance_id, major, minor);
        }
    }
    else
    {
        LOG_DEBUG("could not process OfferService TTL expiration : OfferService not found"
                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function invoked when (Tx) Find TTL has expired
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 */
void service_discovery_manager::on_find_ttl_expire(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major,
                                                   minor_version_t minor)
{
    LOG_TRACE("START")

    std::shared_ptr<tx_find_service> get_tx_find = m_map_handler.get_tx_find_service(service_id,
                                                                                     instance_id,
                                                                                     major,
                                                                                     minor);
    if (nullptr != get_tx_find)
    {
        ara::core::Vector<ara::core::String> client_list = get_tx_find->get_client_list();
        m_map_handler.del_tx_find_service(service_id, instance_id, major, minor);

        if (m_lg_find_ttl_expiry_cbk)
        {
            for (const auto& client_name : client_list)
            {
                m_lg_find_ttl_expiry_cbk(service_id, instance_id, major, minor, client_name);
            }
        }
    }
    else
    {
        LOG_DEBUG("could not process FindService TTL expiration : FindService not found"
                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Callback Function invoked when (Tx) client-subscribe TTL has expired
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] src_endpoint endpoint of local someip application (client) subscriber
 */
void service_discovery_manager::on_subscribe_client_ttl_expire(service_id_t service_id,
                                                               instance_id_t instance_id,
                                                               major_version_t major,
                                                               eventgroup_id_t eventgroup_id,
                                                               const source_endpoint_s& src_endpoint)
{
    LOG_TRACE("START")

    std::shared_ptr<tx_subscribe> get_tx_subscribe = m_map_handler.get_tx_subscribe(service_id,
                                                                                    instance_id,
                                                                                    major,
                                                                                    eventgroup_id);

    if (nullptr != get_tx_subscribe)
    {
        std::shared_ptr<local_subscriber_s> get_local_subscribe = get_tx_subscribe->get_client_endpoint(src_endpoint);
        if (nullptr != get_local_subscribe)
        {
            // stop retry subscribe under the get_local_subscribe
            {
                std::unique_lock<std::mutex> lock(get_local_subscribe->retry_subscribe_mutex);
                if (get_local_subscribe->is_retry_subscribe_running)
                {
                    get_local_subscribe->is_retry_subscribe_running = false;
                    get_local_subscribe->stop_flag                  = true;
                    lock.unlock();
                    get_local_subscribe->retry_subscribe_cv.notify_one();
                }
            }

            m_map_handler.del_tx_subscribe(service_id, instance_id, major, eventgroup_id);

            option_arr_t multicast_option;

            if (m_lg_client_subscribe_cbk)
            {
                // callback for notify subscription state handler
                m_lg_client_subscribe_cbk(service_id,
                                          instance_id,
                                          eventgroup_id,
                                          major,
                                          false,
                                          true,
                                          multicast_option,
                                          false,
                                          true);
            }
        }
        else
        {
            LOG_DEBUG("could not process Subscribe TTL expiration : local subscriber not found"
                      << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id)
                      << "tcp_addr:" << src_endpoint.ip_addr << "tcp_port:" << src_endpoint.tcp_port
                      << "udp_addr:" << src_endpoint.ip_addr << "udp_port:" << src_endpoint.udp_port << "}")
        }
    }
    else
    {
        LOG_DEBUG("could not process Subscribe TTL expiration : local subscription not found"
                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id)
                  << "tcp_addr:" << src_endpoint.ip_addr << "tcp_port:" << src_endpoint.tcp_port
                  << "udp_addr:" << src_endpoint.ip_addr << "udp_port:" << src_endpoint.udp_port << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Callback Function invoked when (Rx) server-subscribe TTL has expired
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] event_endpoint endpoint of remote someip application (client) subscriber
 */
void service_discovery_manager::on_subscribe_server_ttl_expire(service_id_t service_id,
                                                               instance_id_t instance_id,
                                                               major_version_t major,
                                                               eventgroup_id_t eventgroup_id,
                                                               const event_endpoint_s& event_endpoint)
{
    LOG_TRACE("START")
    std::shared_ptr<tx_offer_service> get_tx_offer = m_map_handler.get_tx_offer_service(service_id, instance_id, major);
    if (nullptr != get_tx_offer)
    {
        ara::core::String app_name                     = get_tx_offer->get_server_app_name();
        std::shared_ptr<rx_subscribe> get_rx_subscribe = m_map_handler.get_rx_subscribe(service_id,
                                                                                        instance_id,
                                                                                        major,
                                                                                        eventgroup_id);

        if (nullptr != get_rx_subscribe)
        {
            std::shared_ptr<remote_subscriber_s> subscriber_client = get_rx_subscribe->find_client_in_list(
                event_endpoint);
            if (nullptr != subscriber_client)
            {
                // Delete subscriber
                static_cast<void>(get_rx_subscribe->del_client_from_list(event_endpoint));
                if (0U == get_rx_subscribe->get_client_count())
                {
                    m_map_handler.del_rx_subscribe(service_id, instance_id, major, eventgroup_id);
                }

                if (m_lg_server_subscribe_cbk)
                {
                    m_lg_server_subscribe_cbk(service_id,
                                              instance_id,
                                              eventgroup_id,
                                              major,
                                              false,
                                              true,
                                              subscriber_client->ipv4_options,
                                              false,
                                              true);
                }
            }
            else
            {
                LOG_DEBUG("could not process Subscribe TTL expiration : remote subscriber not found"
                          << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                          << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id)
                          << "udp_addr:" << event_endpoint.udp.first << "udp_port:" << event_endpoint.udp.second
                          << "tcp_addr:" << event_endpoint.tcp.first << "tcp_port:" << event_endpoint.tcp.second << "}")
            }
        }
        else
        {
            LOG_DEBUG("could not process Subscribe TTL expiration : remote subscription not found"
                      << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
        }
    }
    else
    {
        LOG_DEBUG("could not process Subscribe TTL expiration : OfferService not found"
                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Callback function invoked from tx_offer_service class to send unicast offer
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] dst_endpoint unicast endpoint as destination of offer
 */
void service_discovery_manager::on_send_unicast_offer(service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major,
                                                      minor_version_t minor,
                                                      const ip_endpoint_t& dst_endpoint)
{
    LOG_TRACE("START")

    std::shared_ptr<rx_find_service> get_rx_find = m_map_handler.get_rx_find_service(service_id,
                                                                                     instance_id,
                                                                                     major,
                                                                                     minor);

    if (get_rx_find != nullptr)
    {
        tx_offer_list_t reply_tx_offer_list = get_rx_find->get_offer_service_list();

        if (!reply_tx_offer_list.empty())
        {
            for (auto& reply_tx_offer : reply_tx_offer_list)
            {
                if (reply_tx_offer != nullptr)
                {
                    create_unicast_offer(reply_tx_offer, dst_endpoint);
                }
            }
        }
        else
        {
            LOG_DEBUG("could not send unicast OfferService : reply list is empty"
                      << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
        }

        // Delete rx_find_service if running timers for rx find is 0
        if (get_rx_find->get_running_timers_count() == 0U)
        {
            m_map_handler.del_rx_find_service(get_rx_find->get_service_id(),
                                              get_rx_find->get_instance_id(),
                                              get_rx_find->get_major_ver(),
                                              get_rx_find->get_minor_ver());
        }
    }
    else
    {
        LOG_DEBUG("could not send unicast OfferService : FindService not found"
                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Callback function invoked from tx_offer_service class to send multicast offer
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 */
void service_discovery_manager::on_send_multicast_offer(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        major_version_t major,
                                                        minor_version_t minor)
{
    LOG_TRACE("START")

    std::shared_ptr<tx_offer_service> send_tx_offer = nullptr;
    send_tx_offer = m_map_handler.get_tx_offer_service(service_id, instance_id, major);

    if (nullptr != send_tx_offer)
    {
        create_multicast_offer(send_tx_offer);
    }
    else
    {
        LOG_DEBUG("could not send multicast OfferService : OfferService not found"
                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Callback function invoked from tx_find_service class to send find service
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 */
void service_discovery_manager::on_send_find_service(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major,
                                                     minor_version_t minor)
{
    LOG_TRACE("START")

    std::shared_ptr<tx_find_service> send_tx_find = nullptr;
    send_tx_find = m_map_handler.get_tx_find_service(service_id, instance_id, major, minor);

    if (nullptr != send_tx_find)
    {
        create_find_message(send_tx_find);
    }
    else
    {
        LOG_DEBUG("could not send FindService : FindService not found"
                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Helper Function for creating and sending multicast offer
 * \param[in] tx_offer tx_offer_service class that contains offer information
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::create_multicast_offer(std::shared_ptr<tx_offer_service> tx_offer)
{
    LOG_TRACE("START")

    std::shared_ptr<message_sd_impl> sd_message_obj = std::make_shared<message_sd_impl>();
    sd_message_factory::create_message_sd_header(sd_message_obj);

    std::shared_ptr<service_instance_config_s> svc_cfg = nullptr;
    config_param_s<ttl_t> offer_ttl;
    port_t udp_port  = 0U;
    port_t tcp_port  = 0U;
    uint32_t ip_addr = 0U;

    svc_cfg = m_cfg_mgr.get_service(e_config_app::SD,
                                    tx_offer->get_service_id(),
                                    tx_offer->get_instance_id(),
                                    tx_offer->get_major_ver());
    if (nullptr != svc_cfg)
    {
        offer_ttl = svc_cfg->ttl;
        auto vlan = svc_cfg->vlans.cbegin();
        udp_port  = vlan->src_ports.udp_port;
        tcp_port  = vlan->src_ports.tcp_port;
        ip_addr   = someip_utility::convert_ipv4_address_from_string(vlan->src_address);
    }

    sd_message_factory::create_offer_entry_and_options(sd_message_obj,
                                                       tx_offer->get_service_id(),
                                                       tx_offer->get_instance_id(),
                                                       tx_offer->get_major_ver(),
                                                       offer_ttl.value,
                                                       tx_offer->get_minor_ver(),
                                                       udp_port,
                                                       protocol_type::UDP,
                                                       ip_addr,
                                                       tcp_port);

    ip_endpoint_t src_endpoint(tx_offer->get_sd_src_ipv4_addr(), tx_offer->get_sd_port());
    ip_endpoint_t dst_endpoint(tx_offer->get_sd_dst_ipv4_multicast_addr(), tx_offer->get_sd_port());
    src_dst_endpoint_s key_endpoint = {src_endpoint, dst_endpoint};

    send_sd_message(key_endpoint, sd_message_obj);

    LOG_TRACE("END")
}

/**
 * \brief Helper Functions for creating and sending unicast offer
 * \param[in] tx_offer tx_offer_service_class that contains offer information
 * \param[in] dst_endpoint unicast endpoint for destination of offer service
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::create_unicast_offer(std::shared_ptr<tx_offer_service> tx_offer,
                                                     const ip_endpoint_t& dst_endpoint)
{
    LOG_TRACE("START")

    std::shared_ptr<message_sd_impl> sd_message_obj = std::make_shared<message_sd_impl>();
    sd_message_factory::create_message_sd_header(sd_message_obj);

    std::shared_ptr<service_instance_config_s> svc_cfg = nullptr;
    config_param_s<ttl_t> offer_ttl;
    port_t udp_port  = 0U;
    port_t tcp_port  = 0U;
    uint32_t ip_addr = 0U;

    svc_cfg = m_cfg_mgr.get_service(e_config_app::SD,
                                    tx_offer->get_service_id(),
                                    tx_offer->get_instance_id(),
                                    tx_offer->get_major_ver());
    if (nullptr != svc_cfg)
    {
        offer_ttl = svc_cfg->ttl;
        auto vlan = svc_cfg->vlans.cbegin();
        udp_port  = vlan->src_ports.udp_port;
        tcp_port  = vlan->src_ports.tcp_port;
        ip_addr   = someip_utility::convert_ipv4_address_from_string(vlan->src_address);
    }

    sd_message_factory::create_offer_entry_and_options(sd_message_obj,
                                                       tx_offer->get_service_id(),
                                                       tx_offer->get_instance_id(),
                                                       tx_offer->get_major_ver(),
                                                       offer_ttl.value,
                                                       tx_offer->get_minor_ver(),
                                                       udp_port,
                                                       protocol_type::UDP,
                                                       ip_addr,
                                                       tcp_port);

    ip_endpoint_t src_endpoint(tx_offer->get_sd_src_ipv4_addr(), tx_offer->get_sd_port());
    src_dst_endpoint_s key_endpoint = {src_endpoint, dst_endpoint};

    send_sd_message(key_endpoint, sd_message_obj);

    LOG_TRACE("END")
}

/**
 * \brief Helper function for creating unsubscribe message
 * \param[in] tx_subscribe tx_subscribe class that contains subscribe information
 * \param[in] subscriber local_subscriber_s struct that contains local someip client information
 * \param[out] sd_message_obj message_sd_impl object for SD message
 */
/* RULECHECKER_comment(1, 3, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::create_unsubscribe_message(std::shared_ptr<tx_subscribe> tx_subscribe,
                                                           std::shared_ptr<local_subscriber_s> subscriber,
                                                           std::shared_ptr<message_sd_impl> sd_message_obj)
{
    LOG_TRACE("START")

    sd_message_factory::create_message_sd_header(sd_message_obj);

    uint32_t counter       = subscriber->counter;
    uint16_t service_id    = tx_subscribe->get_service_id();
    uint16_t instance_id   = tx_subscribe->get_instance_id();
    uint8_t major          = tx_subscribe->get_major_ver();
    uint16_t eventgroup_id = tx_subscribe->get_eventgroup_id();
    uint32_t ttl           = 0U;
    port_t port_1          = subscriber->src_endpoint.udp_port;
    protocol_type p_type   = protocol_type::UDP;
    uint32_t ipv4_addr     = someip_utility::convert_ipv4_address_from_string(subscriber->src_endpoint.ip_addr);
    port_t port_2          = subscriber->src_endpoint.tcp_port;

    sd_message_factory::create_subscribe_event_entry_and_options(
        sd_message_obj, service_id, instance_id, major, eventgroup_id, counter, ttl, port_1, p_type, ipv4_addr, port_2);

    LOG_TRACE("END")
}

/**
 * \brief Helper function for creating subscribe message
 * \param[in] tx_subscribe tx_subscribe class that contains subscribe information
 * \param[in] subscriber local_subscriber_s struct that contains local someip client information
 * \param[out] sd_message_obj message_sd_impl object for SD message
 */
/* RULECHECKER_comment(1, 3, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::create_subscribe_message(std::shared_ptr<tx_subscribe> tx_subscribe,
                                                         std::shared_ptr<local_subscriber_s> subscriber,
                                                         std::shared_ptr<message_sd_impl> sd_message_obj)
{
    LOG_TRACE("START")

    sd_message_factory::create_message_sd_header(sd_message_obj);

    uint32_t counter       = subscriber->counter;
    uint16_t service_id    = tx_subscribe->get_service_id();
    uint16_t instance_id   = tx_subscribe->get_instance_id();
    uint8_t major          = tx_subscribe->get_major_ver();
    uint16_t eventgroup_id = tx_subscribe->get_eventgroup_id();
    uint32_t ttl           = tx_subscribe->get_subscribe_ttl().value;
    port_t port_1          = subscriber->src_endpoint.udp_port;
    protocol_type p_type   = protocol_type::UDP;
    uint32_t ipv4_addr     = someip_utility::convert_ipv4_address_from_string(subscriber->src_endpoint.ip_addr);
    port_t port_2          = subscriber->src_endpoint.tcp_port;

    sd_message_factory::create_subscribe_event_entry_and_options(
        sd_message_obj, service_id, instance_id, major, eventgroup_id, counter, ttl, port_1, p_type, ipv4_addr, port_2);

    LOG_TRACE("END")
}

/**
 * \brief Helper function for creating subscribe message
 * \param[in] tx_subscribe tx_subscribe class that contains subscribe information
 * \param[in] subscriber local_subscriber_s struct that contains local someip client information
 * \param[out] sd_message_obj message_sd_impl object for SD message
 * \param[in] initial_events Send Initial Events
 */
/* RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::process_tx_subscribe_message(std::shared_ptr<tx_subscribe> tx_subscribe,
                                                             std::shared_ptr<local_subscriber_s> subscriber,
                                                             bool initial_events)
{
    LOG_TRACE("START")

    std::shared_ptr<message_sd_impl> sd_msg_obj         = std::make_shared<message_sd_impl>();
    std::shared_ptr<message_sd_impl> sd_sub_message_obj = std::make_shared<message_sd_impl>();
    uint16_t service_id                                 = tx_subscribe->get_service_id();
    uint16_t instance_id                                = tx_subscribe->get_instance_id();
    uint8_t major                                       = tx_subscribe->get_major_ver();

    if (initial_events)
    {
        create_unsubscribe_message(tx_subscribe, subscriber, sd_msg_obj);

        create_subscribe_message(tx_subscribe, subscriber, sd_sub_message_obj);
        for (auto entry : sd_sub_message_obj->get_entries())
        {
            /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
            entry->set_parent_message(sd_msg_obj);
            sd_msg_obj->insert(entry); //, sd_sub_message_obj->get_options());
        }
    }
    else
    {
        create_subscribe_message(tx_subscribe, subscriber, sd_msg_obj);
    }

    subscriber->state = e_subscriber_state::PENDING;
    static_cast<void>(send_subscribe_message(service_id, instance_id, major, sd_msg_obj, subscriber->src_endpoint));

    LOG_TRACE("END")
}

/**
 * \brief Helper function for creating unsubscribe message
 * \param[in] tx_subscribe tx_subscribe class that contains subscribe information
 * \param[in] subscriber local_subscriber_s struct that contains local someip client information
 * \param[out] sd_message_obj message_sd_impl object for SD message
 */
/* RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::process_tx_unsubscribe_message(std::shared_ptr<tx_subscribe> tx_subscribe,
                                                               std::shared_ptr<local_subscriber_s> subscriber)
{
    LOG_TRACE("START")

    std::shared_ptr<message_sd_impl> sd_message_obj = std::make_shared<message_sd_impl>();
    uint16_t service_id                             = tx_subscribe->get_service_id();
    uint16_t instance_id                            = tx_subscribe->get_instance_id();
    uint8_t major                                   = tx_subscribe->get_major_ver();

    create_unsubscribe_message(tx_subscribe, subscriber, sd_message_obj);
    static_cast<void>(send_subscribe_message(service_id, instance_id, major, sd_message_obj, subscriber->src_endpoint));

    LOG_TRACE("END")
}

/**
 * \brief Helper function for creating subscribe nack message
 * \param[in] eventgroup_entry eventgroup entry information of the subscribe message received
 * \param[in] src_endpoint as ip_endpoint_t source endpoint
 * \param[in] dst_endpoint as ip_endpoint_t destination endpoint
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::create_subscribe_nack_message(eventgroup_entry_ptr_t eventgroup_entry,
                                                              const ip_endpoint_t& src_endpoint,
                                                              const ip_endpoint_t& dst_endpoint)
{
    LOG_TRACE("START")

    std::shared_ptr<message_sd_impl> sd_message_obj = std::make_shared<message_sd_impl>();
    sd_message_factory::create_message_sd_header(sd_message_obj);

    sd_message_factory::create_subscribe_event_nack_entry_and_options(sd_message_obj,
                                                                      eventgroup_entry->get_service_id(),
                                                                      eventgroup_entry->get_instance_id(),
                                                                      eventgroup_entry->get_major_ver(),
                                                                      eventgroup_entry->get_eventgroup_id(),
                                                                      eventgroup_entry->get_reserved(),
                                                                      eventgroup_entry->get_counter());

    send_suback_nack_message(eventgroup_entry->get_service_id(),
                             eventgroup_entry->get_instance_id(),
                             eventgroup_entry->get_major_ver(),
                             dst_endpoint,
                             src_endpoint,
                             sd_message_obj);

    LOG_TRACE("END")
}

/**
 * \brief Helper function for creating subscribe ack message
 * \param[in] eventgroup_entry eventgroup entry information of the subscribe message received
 * \param[in] multicast_endpoint multicast endpoint to be included as option in message
 * \param[in] src_endpoint as ip_endpoint_t source endpoint
 * \param[in] dst_endpoint as ip_endpoint_t destination endpoint
 * \param[in] event_endpoint_s as event_endpoint_s for handling sent suback messaage
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::create_subscribe_ack_message(eventgroup_entry_ptr_t eventgroup_entry,
                                                             const ip_endpoint_t& multicast_endpoint,
                                                             const ip_endpoint_t& src_endpoint,
                                                             const ip_endpoint_t& dst_endpoint,
                                                             const event_endpoint_s& event_endpoints)
{
    LOG_TRACE("START")

    std::shared_ptr<message_sd_impl> sd_message_obj = std::make_shared<message_sd_impl>();
    sd_message_factory::create_message_sd_header(sd_message_obj);

    sd_message_factory::create_subscribe_event_ack_entry_and_options(sd_message_obj,
                                                                     eventgroup_entry->get_service_id(),
                                                                     eventgroup_entry->get_instance_id(),
                                                                     eventgroup_entry->get_major_ver(),
                                                                     eventgroup_entry->get_eventgroup_id(),
                                                                     eventgroup_entry->get_ttl(),
                                                                     static_cast<uint16_t>(multicast_endpoint.second),
                                                                     protocol_type::UDP,
                                                                     someip_utility::convert_ipv4_address_from_string(
                                                                         multicast_endpoint.first),
                                                                     eventgroup_entry->get_reserved(),
                                                                     eventgroup_entry->get_reserved_second(),
                                                                     eventgroup_entry->get_counter());

    send_suback_nack_message(eventgroup_entry->get_service_id(),
                             eventgroup_entry->get_instance_id(),
                             eventgroup_entry->get_major_ver(),
                             dst_endpoint,
                             src_endpoint,
                             sd_message_obj,
                             event_endpoints);

    LOG_TRACE("END")
}

/**
 * \brief Helper function for creating and sending find service
 * \param[in] tx_find tx_find_service class that contains Find information
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::create_find_message(std::shared_ptr<tx_find_service> tx_find)
{
    LOG_TRACE("START")

    std::shared_ptr<message_sd_impl> sd_message_obj = std::make_shared<message_sd_impl>();
    sd_message_factory::create_message_sd_header(sd_message_obj);

    sd_message_factory::create_find_entry(sd_message_obj,
                                          tx_find->get_service_id(),
                                          tx_find->get_instance_id(),
                                          tx_find->get_major_ver(),
                                          tx_find->get_minor_ver(),
                                          tx_find->get_find_ttl().value);

    for (service_discovery_config_s& sd_endpoint_cfg : tx_find->get_sd_endpoint_list())
    {
        ip_endpoint_t dst_endpoint(sd_endpoint_cfg.dst_ipv4_multicast_address, sd_endpoint_cfg.port);
        ip_endpoint_t src_endpoint(sd_endpoint_cfg.src_ipv4_address, sd_endpoint_cfg.port);
        src_dst_endpoint_s key_endpoint = {src_endpoint, dst_endpoint};

        send_sd_message(key_endpoint, sd_message_obj);
    }

    LOG_TRACE("END")
}

/**
 * \brief Helper Function for creating and sending stop offer service
 * \param[in] tx_offer tx_offer_service class that contains offer information
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::create_stop_offer_message(std::shared_ptr<tx_offer_service> tx_offer)
{
    LOG_TRACE("START")

    std::shared_ptr<message_sd_impl> sd_message_obj = std::make_shared<message_sd_impl>();
    sd_message_factory::create_message_sd_header(sd_message_obj);

    std::shared_ptr<service_instance_config_s> svc_cfg = nullptr;
    config_param_s<ttl_t> offer_ttl;
    port_t udp_port  = 0U;
    port_t tcp_port  = 0U;
    uint32_t ip_addr = 0U;

    svc_cfg = m_cfg_mgr.get_service(e_config_app::SD,
                                    tx_offer->get_service_id(),
                                    tx_offer->get_instance_id(),
                                    tx_offer->get_major_ver());
    if (nullptr != svc_cfg)
    {
        auto vlan = svc_cfg->vlans.cbegin();
        udp_port  = vlan->src_ports.udp_port;
        tcp_port  = vlan->src_ports.tcp_port;
        ip_addr   = someip_utility::convert_ipv4_address_from_string(vlan->src_address);
    }

    sd_message_factory::create_stop_offer_entry_and_options(sd_message_obj,
                                                            tx_offer->get_service_id(),
                                                            tx_offer->get_instance_id(),
                                                            tx_offer->get_major_ver(),
                                                            tx_offer->get_minor_ver(),
                                                            udp_port,
                                                            protocol_type::UDP,
                                                            ip_addr,
                                                            tcp_port);

    ip_endpoint_t dst_endpoint(tx_offer->get_sd_dst_ipv4_multicast_addr(), tx_offer->get_sd_port());
    ip_endpoint_t src_endpoint(tx_offer->get_sd_src_ipv4_addr(), tx_offer->get_sd_port());
    src_dst_endpoint_s key_endpoint = {src_endpoint, dst_endpoint};

    send_sd_message(key_endpoint, sd_message_obj);

    // remove subscribers
    ara::core::Vector<std::shared_ptr<rx_subscribe>> rx_subscriber_list
        = m_map_handler.get_rx_subscribe_list(tx_offer->get_service_id(),
                                              tx_offer->get_instance_id(),
                                              tx_offer->get_major_ver());
    rx_unsubscribe_all(rx_subscriber_list);

    // remove service from map
    m_map_handler.del_tx_offer_service(tx_offer->get_service_id(),
                                       tx_offer->get_instance_id(),
                                       tx_offer->get_major_ver());

    LOG_TRACE("END")
}

/**
 * \brief Helper Function for sending subscribe/unsubscribe message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] sd_message_obj message_sd_impl object message to be sent
 * \param[in] src_endpoint as source_endpoint_s for handling sent subscribe message
 * \return true if sending is successfull otherwise false
 */
/* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool service_discovery_manager::send_subscribe_message(service_id_t service_id,
                                                       instance_id_t instance_id,
                                                       major_version_t major,
                                                       std::shared_ptr<message_sd_impl> sd_message_obj,
                                                       const source_endpoint_s& src_endpoint)
{
    LOG_TRACE("START")
    bool result                                    = false;
    std::shared_ptr<rx_offer_service> get_rx_offer = m_map_handler.get_rx_offer_service(service_id, instance_id, major);
    if (nullptr != get_rx_offer)
    {
        ara::core::String src_addr = "";
        port_t src_port            = 0U;

        std::shared_ptr<service_instance_config_s> get_required_service
            = m_cfg_mgr.get_required_service(e_config_app::SD, service_id, instance_id, major);

        if (nullptr != get_required_service)
        {
            auto vlan = get_required_service->vlans.cbegin();
            src_addr  = vlan->sd_config.src_ipv4_address;
            src_port  = vlan->sd_config.port;
        }

        // Open UDP Sockets
        ip_endpoint_t src(src_addr, src_port);
        ip_endpoint_t dst("", 0);
        ip_endpoint_t server_endpoint("", 0);

        server_endpoint = get_rx_offer->get_server_endpoint();
        result          = process_unicast_init(src, dst, service_id, instance_id, major);

        src_dst_endpoint_s key_endpoint = {src, server_endpoint};
        send_sd_message(key_endpoint, sd_message_obj, event_endpoint_s(), src_endpoint);
    }
    else
    {
        LOG_WARN("could not send Subscribe : OfferService not found"
                 << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                 << "major:" << HEX_FORMAT(major) << " }")
        handle_sent_sd_message(sd_message_obj->get_entries(), src_endpoint, false);
    }

    LOG_TRACE("END")
    return result;
}

/**
 * \brief Helper function for sending subscribe ack/nack message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] src_endpoint Major version of the service or service instance
 * \param[in] dst_endpoint endpoint destionation of suback/nack message
 * \param[in] sd_message_obj message_sd_impl object message to be sent
 */
/* RULECHECKER_comment(6, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::send_suback_nack_message(service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major,
                                                         const ip_endpoint_t& src_endpoint,
                                                         const ip_endpoint_t& dst_endpoint,
                                                         std::shared_ptr<message_sd_impl> sd_message_obj,
                                                         const event_endpoint_s& event_endpoints)
{
    LOG_TRACE("START")

    std::shared_ptr<service_instance_config_s> get_service = m_cfg_mgr.get_service(e_config_app::SD,
                                                                                   service_id,
                                                                                   instance_id,
                                                                                   major);
    if (sd_message_obj != nullptr)
    {
        ara::core::String src_addr;
        port_t src_port;
        if (nullptr != get_service)
        {
            // get source endpoints from local_subscriber and destination endpoints from rx_offer_service
            auto vlan = get_service->vlans.cbegin();
            src_addr  = vlan->sd_config.src_ipv4_address;
            src_port  = vlan->sd_config.port;
        }
        else
        {
            src_addr = src_endpoint.first;
            src_port = src_endpoint.second;
        }
        // Open UDP Sockets
        ip_endpoint_t src(src_addr, src_port);
        ip_endpoint_t dst("", 0);
        static_cast<void>(process_unicast_init(src, dst, service_id, instance_id, major));

        src_dst_endpoint_s key_endpoint = {src, dst_endpoint};
        send_sd_message(key_endpoint, sd_message_obj, event_endpoints);
    }

    LOG_TRACE("END")
}

void service_discovery_manager::set_apl_name(const ara::core::String& app_name)
{
    m_apl_name = std::move(app_name);
}

void service_discovery_manager::local_find_service(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major,
                                                   minor_version_t minor,
                                                   bool send_find)
{
    LOG_TRACE("START")

    std::shared_ptr<rx_offer_service> get_rx_offer = m_map_handler.get_rx_offer_service(service_id, instance_id, major);

    try_initialize_callback_flag({service_id, instance_id, major});

    if ((nullptr == get_rx_offer) || ((minor != get_rx_offer->get_minor_ver()) && (minor != ANY_MINOR)))
    {
        bool open_udp_result = false;

        std::shared_ptr<tx_find_service> get_tx_find = m_map_handler.get_tx_find_service(service_id,
                                                                                         instance_id,
                                                                                         major,
                                                                                         minor);

        if (nullptr == get_tx_find)
        {
            // declare cfg variables
            config_param_s<delay_t> init_delay_min;
            config_param_s<delay_t> init_delay_max;
            config_param_s<uint32_t> rep_base_delay;
            config_param_s<ttl_t> find_ttl;
            config_param_s<uint8_t> rep_max;
            ara::core::String src_ip_addr;
            ara::core::String dst_multi_ip_addr;
            ara::core::Vector<service_discovery_config_s> endpoint_list;
            service_discovery_config_s sd_endpoint_cfg;

            // get required service configuration values
            init_delay_min = m_cfg_mgr.get_sd_required_init_min(service_id, instance_id, major);
            init_delay_max = m_cfg_mgr.get_sd_required_init_max(service_id, instance_id, major);
            rep_base_delay = m_cfg_mgr.get_sd_required_rep_base(service_id, instance_id, major);
            rep_max        = m_cfg_mgr.get_sd_required_rep_max(service_id, instance_id, major);
            find_ttl       = m_cfg_mgr.get_sd_find_ttl(service_id, instance_id, major);

            if (instance_id == ANY_INSTANCE)
            {
                for (auto& endpoint : m_cfg_mgr.get_all_required_sd_cfg(service_id, major))
                {
                    // Open UDP Sockets
                    ip_endpoint_t src(endpoint.src_ipv4_address, endpoint.port);
                    ip_endpoint_t dst("", 0);
                    open_udp_result = process_unicast_init(src, dst, service_id, instance_id, major);
                    if (open_udp_result)
                    {
                        static_cast<void>(endpoint_list.emplace(endpoint_list.cend(), endpoint));
                    }
                }
            }
            else
            {
                std::shared_ptr<service_instance_config_s> rqrd_services_cfg_
                    = m_cfg_mgr.get_required_service(e_config_app::SD, service_id, instance_id, major);

                if (rqrd_services_cfg_ != nullptr)
                {
                    auto vlan       = rqrd_services_cfg_->vlans.cbegin();
                    sd_endpoint_cfg = vlan->sd_config;

                    // Open UDP Sockets
                    ip_endpoint_t src(vlan->sd_config.src_ipv4_address, vlan->sd_config.port);
                    ip_endpoint_t dst("", 0);

                    open_udp_result = process_unicast_init(src, dst, service_id, instance_id, major);
                    if (open_udp_result)
                    {
                        static_cast<void>(endpoint_list.emplace(endpoint_list.cend(), sd_endpoint_cfg));
                    }
                }
            }

            if (!endpoint_list.empty())
            {
                state_handling_cfg_s state_handling_cfg = {init_delay_min, init_delay_max, rep_base_delay, rep_max};

                // create tx find service instance
                std::shared_ptr<tx_find_service> add_tx_find = std::make_shared<tx_find_service>(service_id,
                                                                                                 instance_id,
                                                                                                 major,
                                                                                                 minor);

                // set configurations
                add_tx_find->set_state_handling_cfg(state_handling_cfg);
                add_tx_find->set_sd_endpoint_cfg_list(endpoint_list);
                add_tx_find->set_find_ttl(find_ttl);

                // set client name
                add_tx_find->add_to_client_list(m_apl_name);

                // set callbacks
                add_tx_find->set_send_find_service_cbk(
                    [](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
                        service_discovery_manager::get().on_send_find_service(service_id, instance_id, major, minor);
                    });

                add_tx_find->set_find_ttl_expire_cbk(
                    [](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
                        service_discovery_manager::get().on_find_ttl_expire(service_id, instance_id, major, minor);
                    });

                // insert in map
                m_map_handler.add_tx_find_service(service_id, instance_id, major, minor, add_tx_find);
                if (!m_stopped_tx_find.empty())
                {
                    // Delete elements with he same key from the Stopped state map
                    static_cast<void>(m_stopped_tx_find.erase({service_id, instance_id, major, minor}));
                }
                service_instance_t service_instance_key{service_id, instance_id, major};
                {
                    std::lock_guard<std::mutex> lock(m_set_link_state_mutex);
                    std::set<service_instance_t>::iterator iter = m_set_link_state.find(service_instance_key);
                    // if the service instance exist in the set then link is up
                    if ((iter != m_set_link_state.end())
                        || (!(m_link_callback_called_map[{service_id, instance_id, major}].load(std::memory_order_acquire))))
                    {
                        // resume state machine flag
                        add_tx_find->resume_state_machine();
                    }
                    else
                    {
                        LOG_DEBUG("Could not resume state_machine_flag, link is down for"
                                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                                  << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
                    }
                }
                // start state handling
                if (send_find)
                {
                    add_tx_find->start_find_service();
                }
            }
            else
            {
                LOG_ERROR("could not send FindService : failed to open unicast port"
                          << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                          << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
            }
        }
        else
        {
            get_tx_find->add_to_client_list(m_apl_name);
        }
    }
    else
    {
        LOG_DEBUG("FindService not sent : service already available"
                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
        option_arr_t endpoints = get_rx_offer->get_ipv4_options();
        if (m_lg_availability_cbk)
        {
            m_lg_availability_cbk(service_id, instance_id, major, minor, true, false, endpoints);
        }
    }

    LOG_TRACE("END")
}

void service_discovery_manager::local_stop_find_service(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        major_version_t major,
                                                        minor_version_t minor)
{
    LOG_TRACE("START")

    std::shared_ptr<tx_find_service> get_tx_find = m_map_handler.get_tx_find_service(service_id,
                                                                                     instance_id,
                                                                                     major,
                                                                                     minor);

    if (nullptr != get_tx_find)
    {
        static_cast<void>(get_tx_find->del_from_client_list(m_apl_name));
        if (0U == get_tx_find->get_client_count())
        {
            get_tx_find->stop_find_service();
            m_map_handler.del_tx_find_service(service_id, instance_id, major, minor);
        }
    }
    else
    {
        LOG_TRACE("could not stop FindService : FindService not found"
                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
    }

    LOG_TRACE("END")
}

void service_discovery_manager::local_offer_service(service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major,
                                                    minor_version_t minor)
{
    LOG_TRACE("START")

    bool open_udp_result                                             = false;
    std::shared_ptr<ara::com::someip::tx_offer_service> get_tx_offer = m_map_handler.get_tx_offer_service(service_id,
                                                                                                          instance_id,
                                                                                                          major);

    try_initialize_callback_flag({service_id, instance_id, major});

    if (get_tx_offer == nullptr)
    {
        config_param_s<delay_t> init_delay_min;
        config_param_s<delay_t> init_delay_max;
        config_param_s<uint32_t> rep_base_delay;
        config_param_s<uint32_t> cyclic_delay;
        config_param_s<delay_t> resp_min;
        config_param_s<delay_t> resp_max;
        config_param_s<uint8_t> rep_max;
        ara::core::String src_ip_addr;
        ara::core::String dst_multi_ip_addr;
        ara::core::Vector<eventgroup_id_t> eventgroup_list;
        service_discovery_config_s sd_endpoint_cfg;

        // get service configuration values
        std::shared_ptr<service_instance_config_s> services_cfg_ = m_cfg_mgr.get_service(e_config_app::SD,
                                                                                         service_id,
                                                                                         instance_id,
                                                                                         major);

        if (services_cfg_ != nullptr)
        {
            init_delay_min  = services_cfg_->initial_delay.minimum_delay;
            init_delay_max  = services_cfg_->initial_delay.maximum_delay;
            rep_base_delay  = services_cfg_->initial_delay.repetitions_base;
            rep_max         = services_cfg_->initial_delay.repetitions_max;
            cyclic_delay    = services_cfg_->cyclic_offer_delay;
            resp_min        = services_cfg_->response_delay.minimum_delay;
            resp_max        = services_cfg_->response_delay.maximum_delay;
            auto vlan       = services_cfg_->vlans.cbegin();
            sd_endpoint_cfg = vlan->sd_config;

            eventgroup_list = m_cfg_mgr.get_service_eventgroup_id(e_config_app::SD, service_id, instance_id, major);

            // Open UDP Sockets
            ip_endpoint_t src(vlan->sd_config.src_ipv4_address, vlan->sd_config.port);
            ip_endpoint_t dst("", 0);
            open_udp_result = process_unicast_init(src, dst, service_id, instance_id, major);
        }

        if (open_udp_result)
        {
            state_handling_cfg_s state_handling_cfg = {init_delay_min, init_delay_max, rep_base_delay, rep_max};

            // create tx offer service instance
            std::shared_ptr<tx_offer_service> add_tx_offer = std::make_shared<tx_offer_service>(m_apl_name,
                                                                                                service_id,
                                                                                                instance_id,
                                                                                                major,
                                                                                                minor);

            // set configurations
            add_tx_offer->set_state_handling_cfg(state_handling_cfg);
            add_tx_offer->set_cyclic_delay(cyclic_delay);
            add_tx_offer->set_resp_delay_min(resp_min);
            add_tx_offer->set_resp_delay_max(resp_max);
            add_tx_offer->set_sd_endpoint_cfg(sd_endpoint_cfg);
            add_tx_offer->set_eventgroup_list(eventgroup_list);

            // set callback function
            add_tx_offer->set_send_offer_service_cbk(
                [](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
                    service_discovery_manager::get().on_send_multicast_offer(service_id, instance_id, major, minor);
                });
            // insert in map
            m_map_handler.add_tx_offer_service(service_id, instance_id, major, minor, add_tx_offer);
            service_instance_t service_instance_key{service_id, instance_id, major};
            {
                std::lock_guard<std::mutex> lock(m_set_link_state_mutex);
                std::set<service_instance_t>::iterator iter = m_set_link_state.find(service_instance_key);
                // if the service instance exist in the set then link is up
                if ((iter != m_set_link_state.end()) || (!(m_link_callback_called_map[{service_id, instance_id, major}].load(std::memory_order_acquire))))
                {
                    // resume state machine flag
                    add_tx_offer->resume_state_machine();
                    // start state handling
                    add_tx_offer->start_offer_service();
                }
                else
                {
                    LOG_WARN("Could not resume state_machine_flag and start OfferService : link is down for"
                              << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                              << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
                }
            }
        }
        else
        {
            LOG_ERROR("could not send OfferService : failed to open unicast port"
                      << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
        }
    }
    else
    {
        LOG_DEBUG("could not send OfferService : service already offered"
                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
    }

    LOG_TRACE("END")
}

void service_discovery_manager::local_stop_offer_service(service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major,
                                                         minor_version_t minor)
{
    LOG_TRACE("START")

    std::shared_ptr<ara::com::someip::tx_offer_service> get_tx_offer = m_map_handler.get_tx_offer_service(service_id,
                                                                                                          instance_id,
                                                                                                          major);

    if (get_tx_offer != nullptr)
    {
        m_map_handler.del_rx_find_service_any(service_id, instance_id, major, ANY_MINOR);
        get_tx_offer->stop_offer_service();
        create_stop_offer_message(get_tx_offer);
        ara::core::Vector<eventgroup_id_t> eventgroup_list = get_tx_offer->get_eventgroup_list();
        for (auto& eventgroup : eventgroup_list)
        {
            std::shared_ptr<rx_subscribe> get_rx_subs = m_map_handler.get_rx_subscribe(service_id,
                                                                                       instance_id,
                                                                                       major,
                                                                                       eventgroup);
            if (get_rx_subs != nullptr)
            {
                m_map_handler.del_rx_subscribe(service_id, instance_id, major, eventgroup);
            }
        }
    }
    else
    {
        LOG_TRACE("could not send StopOfferService : OfferService not found"
                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor) << "}")
    }

    LOG_TRACE("END")
}

/* RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::retry_subscribe(std::shared_ptr<tx_subscribe> tx_subscribe,
                                                std::shared_ptr<local_subscriber_s> subscriber)
{
    LOG_TRACE("START")
    uint8_t retry = 0U;

    config_param_s<delay_t> subscribe_delay = tx_subscribe->get_subscribe_retry_delay();
    config_param_s<uint8_t> max_retry       = tx_subscribe->get_subscribe_retry_max();
    bool is_retry_infinite                  = tx_subscribe->is_subscribe_retry_infinite();

    /* RULECHECKER_comment(1, 9, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    LOG_DEBUG("starting retry Subscribe"
              << "{ service:" << HEX_FORMAT(tx_subscribe->get_service_id()) << "instance:"
              << HEX_FORMAT(tx_subscribe->get_instance_id()) << "major:" << HEX_FORMAT(tx_subscribe->get_major_ver())
              << "eventgroup:" << HEX_FORMAT(tx_subscribe->get_eventgroup_id())
              << "tcp_addr:" << subscriber->src_endpoint.ip_addr << "tcp_port:" << subscriber->src_endpoint.tcp_port
              << "udp_addr:" << subscriber->src_endpoint.ip_addr << "udp_port:" << subscriber->src_endpoint.tcp_port
              << "max:" << max_retry.value << "infinite:" << (is_retry_infinite ? "true" : "false")
              << "delay:" << subscribe_delay.value << "ms"
              << "}")

    while ((retry < max_retry.value) && (!subscriber->stop_flag))
    {
        std::unique_lock<std::mutex> lock(subscriber->retry_subscribe_mutex);
        auto weak_ptr_subscriber = std::weak_ptr<local_subscriber_s>(subscriber);
        static_cast<void>(
            subscriber->retry_subscribe_cv
                .wait_for(lock, std::chrono::milliseconds(subscribe_delay.value), [weak_ptr_subscriber]() {
                    auto weak_ptr_subscriber_copy = weak_ptr_subscriber.lock();
                    bool ret                      = true;
                    if (weak_ptr_subscriber_copy)
                    {
                        ret = (weak_ptr_subscriber_copy->stop_flag);
                    }
                    else
                    {
                        LOG_DEBUG("could not proceed retry subscribe wait_for() : subscriber object already expired")
                    }
                    return ret;
                }));

        lock.unlock();

        if (!subscriber->stop_flag)
        {
            subscriber->is_sent_by_retry_subscribe         = true;
            std::shared_ptr<rx_offer_service> get_rx_offer = m_map_handler
                                                                 .get_rx_offer_service(tx_subscribe->get_service_id(),
                                                                                       tx_subscribe->get_instance_id(),
                                                                                       tx_subscribe->get_major_ver());
            if (nullptr != get_rx_offer)
            {
                process_tx_subscribe_message(tx_subscribe, subscriber, true);
            }

            if (!is_retry_infinite)
            {
                retry++;
            }
        }
    }

    if (retry >= max_retry.value)
    {
        LOG_DEBUG("stopping retry Subscribe : max retries reached"
                  << "{ service:" << HEX_FORMAT(tx_subscribe->get_service_id())
                  << "instance:" << HEX_FORMAT(tx_subscribe->get_instance_id())
                  << "major:" << HEX_FORMAT(tx_subscribe->get_major_ver()) << "eventgroup:"
                  << HEX_FORMAT(tx_subscribe->get_eventgroup_id()) << "tcp_addr:" << subscriber->src_endpoint.ip_addr
                  << "tcp_port:" << subscriber->src_endpoint.tcp_port << "udp_addr:" << subscriber->src_endpoint.ip_addr
                  << "udp_port:" << subscriber->src_endpoint.tcp_port << "}")
    }
    // reset values before ending thread
    {
        std::lock_guard<std::mutex> lock(subscriber->retry_subscribe_mutex);
        subscriber->is_retry_subscribe_running = false;
    }
    // notify end of thread
    subscriber->thread_end_cv.notify_one();
    LOG_TRACE("END")
}

void service_discovery_manager::local_subscribe(service_id_t service_id,
                                                instance_id_t instance_id,
                                                major_version_t major,
                                                eventgroup_id_t eventgroup_id,
                                                const source_endpoint_s& src_endpoint)
{
    LOG_TRACE("START")

    // get required service configuration values
    std::shared_ptr<eventgroup_config_s> get_required_eventgroup = m_cfg_mgr.get_required_eventgroup(e_config_app::SD,
                                                                                                     service_id,
                                                                                                     instance_id,
                                                                                                     major,
                                                                                                     eventgroup_id);

    if (nullptr != get_required_eventgroup)
    {
        std::shared_ptr<local_subscriber_s> local_subscriber = std::make_shared<local_subscriber_s>();

        // find eventgroup to map
        std::shared_ptr<tx_subscribe> get_tx_subscribe = m_map_handler.get_tx_subscribe(service_id,
                                                                                        instance_id,
                                                                                        major,
                                                                                        eventgroup_id);

        if (get_tx_subscribe == nullptr)
        {
            local_subscriber->src_endpoint = src_endpoint;
            static_cast<void>(
                local_subscriber->client_name_list.emplace(local_subscriber->client_name_list.cend(), m_apl_name));

            std::shared_ptr<tx_subscribe> add_tx_subscriber = std::make_shared<tx_subscribe>(service_id,
                                                                                             instance_id,
                                                                                             major,
                                                                                             eventgroup_id);

            // add eventgroup to map
            static_cast<void>(
                m_map_handler.add_tx_subscribe(service_id, instance_id, major, eventgroup_id, add_tx_subscriber));

            add_tx_subscriber->set_tx_subscribe_callback([](service_id_t service_id,
                                                            instance_id_t instance_id,
                                                            major_version_t major,
                                                            eventgroup_id_t eventgroup_id,
                                                            const source_endpoint_s& src_endpoint) {
                service_discovery_manager::get().on_subscribe_client_ttl_expire(service_id,
                                                                                instance_id,
                                                                                major,
                                                                                eventgroup_id,
                                                                                src_endpoint);
            });

            add_tx_subscriber->add_client_endpoint(src_endpoint, local_subscriber);
            add_tx_subscriber->set_req_min_delay(get_required_eventgroup->request_delay.minimum_delay);
            add_tx_subscriber->set_req_max_delay(get_required_eventgroup->request_delay.maximum_delay);
            add_tx_subscriber->set_subscribe_retry_delay(get_required_eventgroup->subscribe_retry_delay);
            add_tx_subscriber->set_subscribe_retry_max(get_required_eventgroup->subscribe_retry_max);
            add_tx_subscriber->set_subscribe_ttl(get_required_eventgroup->ttl);
            // Subscribe retry max is considered infinite if the subscribe retry max
            // is set to 255 in the required services SD configuration of the eventgroup.
            bool is_subscribe_retry_infinite = (MAX_RETRY_SUBSCRIBE
                                                == get_required_eventgroup->subscribe_retry_max.value);
            add_tx_subscriber->set_subscribe_retry_infinite(is_subscribe_retry_infinite);
            local_subscriber->is_sent_by_retry_subscribe = false;
            process_tx_subscribe_message(add_tx_subscriber, local_subscriber, true);
        }
        else
        {
            // check map of local subscribers if it does not exist
            std::shared_ptr<local_subscriber_s> get_local_subscribe = get_tx_subscribe->get_client_endpoint(
                src_endpoint);
            if (nullptr == get_local_subscribe)
            {
                local_subscriber->src_endpoint = src_endpoint;
                static_cast<void>(
                    local_subscriber->client_name_list.emplace(local_subscriber->client_name_list.cend(), m_apl_name));

                get_tx_subscribe->add_client_endpoint(src_endpoint, local_subscriber);
                local_subscriber->is_sent_by_retry_subscribe = false;
                process_tx_subscribe_message(get_tx_subscribe, local_subscriber, true);
            }
            else
            {
                // check if client name already exists
                if (!get_tx_subscribe->add_app_name_in_list(get_local_subscribe, m_apl_name))
                {
                    if (e_subscriber_state::PENDING == get_local_subscribe->state)
                    {
                        std::shared_ptr<rx_offer_service> get_rx_offer = m_map_handler.get_rx_offer_service(service_id,
                                                                                                            instance_id,
                                                                                                            major);
                        if (get_rx_offer != nullptr)
                        {
                            get_local_subscribe->is_sent_by_retry_subscribe = false;
                            process_tx_subscribe_message(get_tx_subscribe, get_local_subscribe, true);
                        }
                    }
                    else if (e_subscriber_state::SUBSCRIBED == get_local_subscribe->state)
                    {
                        option_arr_t multicast_option = get_tx_subscribe->get_multicast_option();

                        if (m_lg_client_subscribe_cbk)
                        {
                            m_lg_client_subscribe_cbk(service_id,
                                                      instance_id,
                                                      eventgroup_id,
                                                      major,
                                                      true,
                                                      false,
                                                      multicast_option,
                                                      false,
                                                      true);
                        }
                    }
                }
                else
                {
                    if (e_subscriber_state::UNSUBSCRIBED == get_local_subscribe->state)
                    {
                        local_subscriber->is_sent_by_retry_subscribe = false;
                        process_tx_subscribe_message(get_tx_subscribe, local_subscriber, true);
                    }
                }
            }
        }
    }
    else
    {
        LOG_DEBUG("could not send Subscribe : service not configured"
                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id)
                  << "tcp_addr:" << src_endpoint.ip_addr << "tcp_port:" << src_endpoint.tcp_port
                  << "udp_addr:" << src_endpoint.ip_addr << "udp_port:" << src_endpoint.tcp_port << "}")
    }

    LOG_TRACE("END")
}

void service_discovery_manager::local_unsubscribe(service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major,
                                                  eventgroup_id_t eventgroup_id,
                                                  const source_endpoint_s& src_endpoint)
{
    LOG_TRACE("START")

    std::shared_ptr<rx_offer_service> get_rx_offer = m_map_handler.get_rx_offer_service(service_id, instance_id, major);
    if (nullptr != get_rx_offer)
    {
        std::shared_ptr<tx_subscribe> get_tx_subscribe = m_map_handler.get_tx_subscribe(service_id,
                                                                                        instance_id,
                                                                                        major,
                                                                                        eventgroup_id);

        if (nullptr != get_tx_subscribe)
        {
            std::shared_ptr<local_subscriber_s> get_local_subscribe = get_tx_subscribe->get_client_endpoint(
                src_endpoint);
            if (nullptr == get_local_subscribe)
            {
                LOG_DEBUG("could not Unsubscribe : endpoint not subscribed"
                          << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                          << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id)
                          << "tcp_addr:" << src_endpoint.ip_addr << "tcp_port:" << src_endpoint.tcp_port
                          << "udp_addr:" << src_endpoint.ip_addr << "udp_port:" << src_endpoint.udp_port << "}")
            }
            else
            {
                if (get_tx_subscribe->check_app_name_exists(get_local_subscribe, m_apl_name))
                {
                    static_cast<void>(get_tx_subscribe->del_app_name_in_list(get_local_subscribe, m_apl_name));
                    if (0U == get_tx_subscribe->get_app_name_count(get_local_subscribe))
                    {
                        // stop retry subscribe thread under the get_local_subscribe
                        {
                            std::unique_lock<std::mutex> lock(get_local_subscribe->retry_subscribe_mutex);
                            if (get_local_subscribe->is_retry_subscribe_running)
                            {
                                get_local_subscribe->is_retry_subscribe_running = false;
                                get_local_subscribe->stop_flag                  = true;
                                lock.unlock();
                                get_local_subscribe->retry_subscribe_cv.notify_one();
                            }
                        }
                        get_local_subscribe->state = e_subscriber_state::UNSUBSCRIBED;
                        get_tx_subscribe->stop_subscribe_ttl(src_endpoint);

                        process_tx_unsubscribe_message(get_tx_subscribe, get_local_subscribe);

                        static_cast<void>(get_tx_subscribe->del_client_endpoint(src_endpoint));
                        if (0U == get_tx_subscribe->get_client_endpoint_count())
                        {
                            m_map_handler.del_tx_subscribe(service_id, instance_id, major, eventgroup_id);
                        }
                    }
                }
                else
                {
                    LOG_DEBUG("could not Unsubscribe : application not subscribed"
                              << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                              << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id)
                              << "tcp_addr:" << src_endpoint.ip_addr << "tcp_port:" << src_endpoint.tcp_port
                              << "udp_addr:" << src_endpoint.ip_addr << "udp_port:" << src_endpoint.udp_port << "}")
                }
            }
        }
        else
        {
            LOG_DEBUG("could not Unsubscribe : eventgroup not subscribed"
                      << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id)
                      << "tcp_addr:" << src_endpoint.ip_addr << "tcp_port:" << src_endpoint.tcp_port
                      << "udp_addr:" << src_endpoint.ip_addr << "udp_port:" << src_endpoint.udp_port << "}")
        }
    }
    else
    {
        LOG_DEBUG("could not Unsubscribe : OfferService not found"
                  << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id)
                  << "tcp_addr:" << src_endpoint.ip_addr << "tcp_port:" << src_endpoint.tcp_port
                  << "udp_addr:" << src_endpoint.ip_addr << "udp_port:" << src_endpoint.udp_port << "}")
    }
    LOG_TRACE("END")
}

/**
 * \brief Sends Subscribe as a response to Offer Service
 *
 * \param[in] service_id    Identifier of the service
 * \param[in] instance_id   Identifier of the service's instance
 * \param[in] major         Major version of the service
 */
void service_discovery_manager::send_offer_response(service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major)
{
    LOG_TRACE("START")

    ara::core::Vector<std::shared_ptr<tx_subscribe>> subscribed_list = m_map_handler.get_tx_subscribe_list(service_id,
                                                                                                           instance_id,
                                                                                                           major);

    int sl = 0;
    for (auto& subscription : subscribed_list)
    {
        int ls = 0;
        for (auto& local_subscriber : subscription->get_client_endpoint_list())
        {
            LOG_DEBUG("sl: " << sl << " lsub: " << ls << " isRetry: " << local_subscriber->is_sent_by_retry_subscribe
                             << " isRRun: " << local_subscriber->is_retry_subscribe_running)
            local_subscriber->is_sent_by_retry_subscribe = false;
            if (e_subscriber_state::PENDING == local_subscriber->state)
            {
                process_tx_subscribe_message(subscription, local_subscriber, true);
            }
            else
            {
                process_tx_subscribe_message(subscription,
                                             local_subscriber,
                                             local_subscriber->is_sent_by_retry_subscribe);
            }
            ls++;
        }
        sl++;
    }

    LOG_TRACE("END")
}

void service_discovery_manager::on_change_link_status(e_link_status p_link_status)
{
    LOG_TRACE("START")
    LOG_TRACE("link status is updated { current:" << static_cast<int32_t>(m_comm_link_status)
                                                  << "new:" << static_cast<int32_t>(p_link_status) << "}")

    m_comm_link_status = p_link_status;
    if (e_link_status::CLS_LINK_DOWN == m_comm_link_status)
    {
        stop_all_tx_offers();
        stop_all_tx_find();
        stop_all_rx_offer();
        m_map_handler.clear_tx_session();
        m_map_handler.clear_rx_session();
    }
    else
    {
        start_all_tx_offers();
        start_all_tx_find();
    }
    LOG_TRACE("END")
}

/**
 * \brief Helper Function to stop all active tx offer
 */
void service_discovery_manager::stop_all_tx_offers()
{
    LOG_TRACE("START")
    tx_offer_map_t tx_offer_map = m_map_handler.get_tx_offer_map();
    for (auto& tx_minor_map : tx_offer_map)
    {
        for (auto& map : tx_minor_map.second)
        {
            map.second->stop_offer_service();
        }
    }
    m_map_handler.clear_tx_offer_map();
    LOG_TRACE("STOP")
}

/**
 * \brief Helper Function to stop all active tx find
 */
void service_discovery_manager::stop_all_tx_find()
{
    LOG_TRACE("START")
    tx_find_map_t tx_find_map = m_map_handler.get_tx_find_map();
    for (auto& map : tx_find_map)
    {
        map.second->stop_find_service();
    }
    m_map_handler.clear_tx_find_map();
    LOG_TRACE("STOP")
}

/**
 * \brief Helper Function to stop all active rx offer
 */
void service_discovery_manager::stop_all_rx_offer()
{
    LOG_TRACE("START")
    rx_offer_map_t rx_offer_map = m_map_handler.get_rx_offer_map();
    for (auto& map : rx_offer_map)
    {
        map.second->stop_offer_ttl_timer();
    }
    m_map_handler.clear_rx_offer_map();
    LOG_TRACE("STOP")
}

/**
 * \brief Helper Function to stop all active tx subscribe
 */
void service_discovery_manager::stop_all_tx_subscribe()
{
    LOG_TRACE("START")
    tx_subscribe_map_t tx_subscribe_map = m_map_handler.get_tx_subscribe_map();
    for (auto& map : tx_subscribe_map)
    {
        for (auto& tx_subscriber : map.second->get_client_endpoint_list())
        {
            {
                // stop retry subscribe thread under the get_local_subscriber
                std::unique_lock<std::mutex> lock(tx_subscriber->retry_subscribe_mutex);
                if (tx_subscriber->is_retry_subscribe_running)
                {
                    tx_subscriber->is_retry_subscribe_running = false;
                    tx_subscriber->stop_flag                  = true;
                    lock.unlock();
                    tx_subscriber->retry_subscribe_cv.notify_one();
                }
            }
            map.second->stop_subscribe_ttl(tx_subscriber->src_endpoint);
        }
    }
    m_map_handler.clear_tx_subscribe_map();
    LOG_TRACE("STOP")
}

/**
 * \brief Helper Function to stop all active trx subscribe
 */
void service_discovery_manager::stop_all_rx_subscribe()
{
    LOG_TRACE("START")
    rx_subscribe_map_t rx_subscribe_map = m_map_handler.get_rx_subscribe_map();
    for (auto& map : rx_subscribe_map)
    {
        for (auto& rx_subscriber : map.second->get_clients_list())
        {
            map.second->stop_server_subscribe_ttl_timer(rx_subscriber->event_endpoint);
        }
    }
    m_map_handler.clear_rx_subscribe_map();
    LOG_TRACE("STOP")
}

/**
 * \brief Helper Function to re-start all tx offer
 */
void service_discovery_manager::start_all_tx_offers()
{
    LOG_TRACE("START")
    tx_offer_map_t tx_offer_map = m_map_handler.get_tx_offer_map();
    for (auto& tx_minor_map : tx_offer_map)
    {
        for (auto& map : tx_minor_map.second)
        {
            map.second->start_offer_service();
        }
    }
    LOG_TRACE("END")
}

/**
 * \brief Helper Function to re-start all tx find
 */
void service_discovery_manager::start_all_tx_find()
{
    LOG_TRACE("START")
    tx_find_map_t tx_find_map = m_map_handler.get_tx_find_map();
    for (auto& map : tx_find_map)
    {
        map.second->start_find_service();
    }
    LOG_TRACE("END")
}

void service_discovery_manager::set_find_ttl_expiry_cbk(const lg_find_ttl_expiry_cbk_t& cbk)
{
    m_lg_find_ttl_expiry_cbk = cbk;
}

void service_discovery_manager::set_offer_ttl_expiry_cbk(const lg_offer_ttl_expiry_cbk_t& cbk)
{
    m_lg_offer_ttl_expiry_cbk = cbk;
}

void service_discovery_manager::set_availability_cbk(const lg_availability_cbk_t& cbk)
{
    m_lg_availability_cbk = cbk;
}

void service_discovery_manager::set_client_subscribe_cbk(const lg_client_subscription_cbk_t& cbk)
{
    m_lg_client_subscribe_cbk = cbk;
}

void service_discovery_manager::set_server_subscribe_cbk(const lg_server_subscription_cbk_t& cbk)
{
    m_lg_server_subscribe_cbk = cbk;
}

/**
 * \brief Callback Function invoked from udp_handler when udp message is received
 * \param[in] src_endpoint source endpoint of sender
 * \param[in] dst_endpoint intended destination endpoint of sender
 * \param[in] received_msg_vec vector message received from sender
 */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
void service_discovery_manager::on_rx_udp_msg(const ip_endpoint_t& src_endpoint,
                                              const ip_endpoint_t& dst_endpoint,
                                              ara::core::Vector<uint8_t> received_msg_vec)
{
    LOG_TRACE("START")

    if (e_link_status::CLS_LINK_UP == m_comm_link_status)
    {
        if (sd_validator::is_valid_sd_someip_header(received_msg_vec))
        {
            remote_sd_message(src_endpoint, dst_endpoint, std::move(received_msg_vec));
        }
        else
        {
            LOG_WARN("discarding SOMEIP-SD message : invalid header"
                     << "{ addr:" << src_endpoint.first << "port:" << src_endpoint.second << "}")
        }
    }
    else
    {
        LOG_ERROR("could not process received SOMEIP-SD message : COMM is currently down")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function invoked when SD Message is received
 * \param[in] src_endpoint source endpoint of sender
 * \param[in] dst_endpoint intended destination endpoint of sender
 * \param[in] received_msg_vec vector message received from sender
 */
void service_discovery_manager::remote_sd_message(const ip_endpoint_t& src_endpoint,
                                                  const ip_endpoint_t& dst_endpoint,
                                                  ara::core::Vector<uint8_t>&& received_msg_vec)
{
    LOG_TRACE("START")

    LOG_TRACE("received SOMEIP-SD message"
              << "{ src_addr:" << src_endpoint.first << "src_port:" << src_endpoint.second
              << "dst_addr:" << dst_endpoint.first << "dst_port:" << dst_endpoint.second << "session:"
              << HEX_FORMAT(static_cast<session_id_t>(
                     static_cast<session_id_t>(static_cast<session_id_t>(received_msg_vec[IDX_SESSION_ID]) << 8U)
                     | static_cast<session_id_t>(received_msg_vec[IDX_SESSION_ID + 1U])))
              << "size:" << received_msg_vec.size() << "}")

    ara::core::Vector<entry_ptr_t> entries;
    ara::core::Vector<option_ptr_t> options;
    bool is_reboot_detected = false;
    bool has_suback_entry   = false;

    // Performs object conversion of the receive SD message if it is valid
    if (sd_validator::has_valid_length(received_msg_vec))
    {
        // Resize based Length in SOMEIP header before deserializing
        uint32_t msg_len = someip_utility::get_uint32_value(received_msg_vec, IDX_LENGTH);
        if (received_msg_vec.size() > (static_cast<size_t>(SOMEIP_HDR_LEN) + msg_len))
        {
            try
            {
                received_msg_vec.resize(static_cast<size_t>(SOMEIP_HDR_LEN) + msg_len);
            }
            catch (std::exception& e)
            {
                LOG_ERROR("exception occurred:" << e.what())
                ara::log::Sync();
                throw;
            }
        }

        std::shared_ptr<message_sd_impl> rcv_sd_message = std::make_shared<message_sd_impl>(std::move(received_msg_vec));
        rcv_sd_message->deserialize_message();

        entries = rcv_sd_message->get_entries();
        options = rcv_sd_message->get_options();

        is_reboot_detected = check_reboot(src_endpoint, dst_endpoint, rcv_sd_message);
        LOG_DEBUG("SD reboot detected:" << is_reboot_detected)

        if (is_reboot_detected)
        {
            // store in container offered service-instance-major from message (if any)
            offered_service_list_t offered_list;

            for (auto& entry : entries)
            {
                if (entry_type::SUBS_EVENT_GRP_ACK == entry->get_type())
                {
                    has_suback_entry = true;
                }
                else if (entry_type::OFFER_SERVICE == entry->get_type())
                {
                    offer_service_keys_s offer_service = {entry->get_service_id(),
                                                          entry->get_instance_id(),
                                                          entry->get_major_ver()};

                    // check if offered service not yet in container
                    if (std::find(offered_list.begin(), offered_list.end(), offer_service) == offered_list.end())
                    {
                        // emplace, if offered service is not yet in container
                        offered_list.emplace_back(offer_service);
                    }
                }
            }

            on_reboot_detected(src_endpoint, dst_endpoint, has_suback_entry, offered_list);
        }
    }

    for (auto entry : entries)
    {
        auto rx_options = get_rx_options(entry, options);
        switch (entry->get_type())
        {
        case entry_type::FIND_SERVICE:
            if (sd_validator::is_valid_find_service(entry, rx_options))
            {
                remote_find_service(src_endpoint, std::move(entry));
            }
            break;
        case entry_type::OFFER_SERVICE:
            if (sd_validator::is_valid_offer_service(entry, rx_options))
            {
                if (0U == entry->get_ttl())
                {
                    remote_stop_offer_service(std::move(entry), std::move(rx_options));
                }
                else
                {
                    remote_offer_service(src_endpoint,
                                         dst_endpoint,
                                         std::move(entry),
                                         std::move(rx_options),
                                         is_reboot_detected);
                }
            }
            break;
        case entry_type::SUBS_EVENT_GRP:
            if (sd_validator::is_valid_subscribe(entry, rx_options))
            {
                if (0U == entry->get_ttl())
                {
                    remote_unsubscribe_eventgroup(src_endpoint, std::move(entry), std::move(rx_options));
                }
                else
                {
                    remote_subscribe_eventgroup(src_endpoint, dst_endpoint, std::move(entry), std::move(rx_options));
                }
            }
            else
            {
                if (0U != entry->get_ttl())
                {
                    create_subscribe_nack_message(std::dynamic_pointer_cast<eventgroup_entry_impl>(entry),
                                                  src_endpoint,
                                                  dst_endpoint);
                }
            }
            break;
        case entry_type::SUBS_EVENT_GRP_ACK:
            if (sd_validator::is_valid_subscribe_ack_nack(entry, rx_options))
            {
                if (0U == entry->get_ttl())
                {
                    remote_subnack_eventgroup(std::move(entry));
                }
                else
                {
                    remote_suback_eventgroup(std::move(entry), std::move(rx_options));
                }
            }
            break;
        default:
            LOG_ERROR("invalid Entry : unrecognized type { type:" << HEX_FORMAT(static_cast<uint8_t>(entry->get_type()))
                                                                  << "}")
            break;
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Handles the processing of received Offer Service entry
 *
 * \param[in] src_endpoint Source endpoint of the received Offer Service entry
 * \param[in] dst_endpoint Destination endpoint of the received Offer Service entry
 * \param[in] entry Pointer to the received Offer Service entry
 * \param[in] options List of options referenced by the received Offer Service entry
 * \param[in] is_reboot_detected Flag to determine if reboot was detected
 */
void service_discovery_manager::remote_offer_service(const ip_endpoint_t& src_endpoint,
                                                     const ip_endpoint_t& dst_endpoint,
                                                     entry_ptr_t&& entry,
                                                     ara::core::Vector<option_ptr_t>&& options,
                                                     bool is_reboot_detected)
{
    LOG_TRACE("START")

    if (service_entry_ptr_t service_entry = std::dynamic_pointer_cast<service_entry_impl>(entry))
    {
        service_id_t service_id   = service_entry->get_service_id();
        instance_id_t instance_id = service_entry->get_instance_id();
        major_version_t major_ver = service_entry->get_major_ver();
        minor_version_t minor_ver = service_entry->get_minor_version();
        uint32_t offer_ttl        = service_entry->get_ttl();

        // Get Endpoints from SD message options
        option_arr_t endpoints = get_req_options(options, option_type::IPv4_ENDPOINT);

        // Stop Client State Machine
        ara::core::Vector<std::shared_ptr<tx_find_service>> tx_find_vec
            = m_map_handler.get_tx_find_service_any(service_id, instance_id, major_ver, minor_ver);
        if (tx_find_vec.empty())
        {
            local_find_service(service_id, instance_id, major_ver, minor_ver, false);

            /// Get tx_find_vec after update
            tx_find_vec = m_map_handler.get_tx_find_service_any(service_id, instance_id, major_ver, minor_ver);
        }

        for (auto& tx_find : tx_find_vec)
        {
            tx_find->find_service_seen();
            tx_find->set_server_endpoint(src_endpoint);
        }

        // Process received Offer Service
        std::shared_ptr<rx_offer_service> rx_offer = m_map_handler.get_rx_offer_service(service_id,
                                                                                        instance_id,
                                                                                        major_ver);
        if (rx_offer == nullptr)
        {
            rx_offer = std::make_shared<rx_offer_service>(service_id, instance_id, major_ver, minor_ver);
            rx_offer->set_offer_ttl_expire_callback(
                [](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
                    service_discovery_manager::get().on_offer_ttl_expire(service_id, instance_id, major, minor);
                });
            rx_offer->set_response_callback(
                [](service_id_t service_id, instance_id_t instance_id, major_version_t major_ver) {
                    service_discovery_manager::get().send_offer_response(service_id, instance_id, major_ver);
                });
            rx_offer->set_eventgroup_list(
                m_cfg_mgr.get_required_eventgroup_id(e_config_app::SD, service_id, instance_id, major_ver));
            rx_offer->set_server_endpoint(src_endpoint);
            m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);
        }

        rx_offer->set_ipv4_options(endpoints);
        rx_offer->set_offer_state(offer_service_state::READY);
        rx_offer->set_offer_ttl(offer_ttl);
        rx_offer->start_offer_ttl_timer();

        // Answer Received Offer Service
        auto subscriptions = m_map_handler.get_tx_subscribe_list(service_id, instance_id, major_ver);

        if (!subscriptions.empty())
        {
            delay_t response_delay = 0U;
            ip_addr_t dst_ip       = someip_utility::convert_ipv4_address_from_string(dst_endpoint.first);

            if (sd_validator::is_within_ipv4_address_range(dst_ip, true))
            {
                response_delay = get_offer_response_delay(subscriptions);
            }

            if (0U == response_delay)
            {
                send_offer_response(service_id, instance_id, major_ver);
            }
            else
            {
                rx_offer->start_response_timer(response_delay);
            }
        }

        // Notify applications that the service is already available
        if (m_lg_availability_cbk)
        {
            m_lg_availability_cbk(service_id, instance_id, major_ver, minor_ver, true, is_reboot_detected, endpoints);
        }
    }
    else
    {
        LOG_ERROR("invalid entry")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function to handle received remote stop offer service entry
 * \param[in] entry stop offer service entry pointer that contains stop offer information
 * \param[in] options vector for stop offer service options
 */
void service_discovery_manager::remote_stop_offer_service(entry_ptr_t&& entry, ara::core::Vector<option_ptr_t>&& options)
{
    LOG_TRACE("START")
    if (service_entry_ptr_t service_entry = std::dynamic_pointer_cast<service_entry_impl>(entry))
    {
        service_id_t service_id   = service_entry->get_service_id();
        instance_id_t instance_id = service_entry->get_instance_id();
        major_version_t major_ver = service_entry->get_major_ver();
        minor_version_t minor_ver = service_entry->get_minor_version();

        ara::core::Vector<std::shared_ptr<tx_find_service>> get_tx_find_vec
            = m_map_handler.get_tx_find_service_any(service_id, instance_id, major_ver, minor_ver);
        if (!get_tx_find_vec.empty())
        {
            m_stopped_tx_find[find_service_keys_s{service_id, instance_id, major_ver, minor_ver}] = *get_tx_find_vec
                                                                                                         .begin();
        }
        for (auto& get_tx_find : get_tx_find_vec)
        {
            get_tx_find->stop_find_service();
            m_map_handler.del_tx_find_service(service_id, instance_id, major_ver, minor_ver);
        }

        std::shared_ptr<rx_offer_service> get_rx_offer = m_map_handler.get_rx_offer_service(service_id,
                                                                                            instance_id,
                                                                                            major_ver);
        if (nullptr != get_rx_offer)
        {
            get_rx_offer->set_offer_state(offer_service_state::NOT_READY);
            get_rx_offer->stop_offer_ttl_timer();
            m_map_handler.del_rx_offer_service(service_id, instance_id, major_ver);
            ara::core::Vector<std::shared_ptr<tx_subscribe>> subscribed_list
                = m_map_handler.get_tx_subscribe_list(service_id, instance_id, major_ver);
            tx_unsubscribe_all(subscribed_list);
            // Notify applications that the service is no longer available
            option_arr_t endpoints = get_req_options(options, option_type::IPv4_ENDPOINT);
            if (m_lg_availability_cbk)
            {
                m_lg_availability_cbk(service_id, instance_id, major_ver, minor_ver, false, false, endpoints);
            }
        }
        else
        {
            LOG_TRACE("discarding StopOfferService : OfferService not found"
                      << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << " major:" << HEX_FORMAT(major_ver) << "minor:" << HEX_FORMAT(minor_ver) << "}")
        }
    }
    else
    {
        LOG_ERROR("invalid entry")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function to handle received remote find service entry
 * \param[in] src_endpoint source endpoint of sender
 * \param[in] entry find service entry pointer that contains find information
 */
void service_discovery_manager::remote_find_service(const ip_endpoint_t& src_endpoint, entry_ptr_t&& entry)
{
    LOG_TRACE("START")

    if (service_entry_ptr_t service_entry = std::dynamic_pointer_cast<service_entry_impl>(entry))
    {
        service_id_t service_id   = service_entry->get_service_id();
        instance_id_t instance_id = service_entry->get_instance_id();
        major_version_t major_ver = service_entry->get_major_ver();
        minor_version_t minor_ver = service_entry->get_minor_version();

        std::shared_ptr<rx_find_service> get_rx_find = m_map_handler.get_rx_find_service(service_id,
                                                                                         instance_id,
                                                                                         major_ver,
                                                                                         minor_ver);

        tx_offer_list_t get_tx_offer_list = m_map_handler.get_active_tx_offer_service_list(service_id,
                                                                                           instance_id,
                                                                                           major_ver,
                                                                                           minor_ver);

        if (!get_tx_offer_list.empty())
        {
            if (get_rx_find == nullptr)
            {
                get_rx_find = std::make_shared<rx_find_service>(service_id, instance_id, major_ver, minor_ver);
                m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find);

                get_rx_find->set_send_offer_service_cbk([](service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major,
                                                           minor_version_t minor,
                                                           const ip_endpoint_t& dst_endpoint) {
                    service_discovery_manager::get().on_send_unicast_offer(service_id,
                                                                           instance_id,
                                                                           major,
                                                                           minor,
                                                                           dst_endpoint);
                });
            }

            get_rx_find->set_offer_service_list(get_tx_offer_list);

            delay_t response_delay = get_find_response_delay(get_tx_offer_list);
            if (0U == response_delay)
            {
                on_send_unicast_offer(service_id, instance_id, major_ver, minor_ver, src_endpoint);
            }
            else
            {
                get_rx_find->start_response_timer(response_delay, src_endpoint);
            }
        }
        else
        {
            LOG_DEBUG("discarding FindService : OfferService not found or OfferService not in main or repetition phase"
                      << "{ service:" << HEX_FORMAT(service_id) << " instance:" << HEX_FORMAT(instance_id)
                      << " major:" << HEX_FORMAT(major_ver) << " minor:" << HEX_FORMAT(minor_ver) << "}")
        }
    }
    else
    {
        LOG_ERROR("invalid entry")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function to handle received remote subscribe eventgroup entry
 * \param[in] src_endpoint source endpoint of sender
 * \param[out] dst_endpoint as ip_endpoint_t destination endpoint
 * \param[in] entry eventgroup entry pointer that contains subscribe eventgroup information
 * \param[in] options vector for subscribe eventgroup options
 */
void service_discovery_manager::remote_subscribe_eventgroup(const ip_endpoint_t& src_endpoint,
                                                            const ip_endpoint_t& dst_endpoint,
                                                            entry_ptr_t&& entry,
                                                            ara::core::Vector<option_ptr_t>&& options)
{
    LOG_TRACE("START")

    const ip_endpoint_t uninit_endpoint("", 0);

    if (eventgroup_entry_ptr_t eventgroup_entry = std::dynamic_pointer_cast<eventgroup_entry_impl>(entry))
    {
        option_arr_t ipv4_options = get_req_options(options, option_type::IPv4_ENDPOINT);

        service_id_t service_id       = eventgroup_entry->get_service_id();
        instance_id_t instance_id     = eventgroup_entry->get_instance_id();
        major_version_t major_ver     = eventgroup_entry->get_major_ver();
        eventgroup_id_t eventgroup_id = eventgroup_entry->get_eventgroup_id();
        counter_t counter             = eventgroup_entry->get_counter();

        ip_endpoint_t tcp_endpoint("", 0);
        ip_endpoint_t udp_endpoint("", 0);
        ip_endpoint_t mcast_endpoint("", 0);

        bool valid_entry           = true;
        ara::core::String err      = "";
        ara::core::String app_name = "";

        // checks if Service is available
        std::shared_ptr<tx_offer_service> get_tx_offer = m_map_handler.get_tx_offer_service(service_id,
                                                                                            instance_id,
                                                                                            major_ver);

        if (get_tx_offer == nullptr)
        {
            valid_entry = false;
            err         = "service not available";
        }

        // Check if Eventgroup is configured
        if (valid_entry)
        {
            ara::core::Vector<eventgroup_id_t> eventgroups = get_tx_offer->get_eventgroup_list();
            if (std::find(eventgroups.begin(), eventgroups.end(), eventgroup_id) == eventgroups.end())
            {
                valid_entry = false;
                err         = "eventgroup not configured";
            }
        }

        // Check if Endpoints are valid
        if (valid_entry)
        {
            std::shared_ptr<service_instance_config_s> service_cfg = m_cfg_mgr.get_service(e_config_app::SD,
                                                                                           service_id,
                                                                                           instance_id,
                                                                                           major_ver);
            for (auto& opt : ipv4_options)
            {
                if (ip_option_ptr_t ip_option = std::dynamic_pointer_cast<ip_option_impl>(opt))
                {
                    if (ip_option->get_protocol() == protocol_type::TCP)
                    {
                        if ((service_cfg != nullptr) && (service_cfg->vlans[0U].src_ports.tcp_port > 0U))
                        {
                            tcp_endpoint.first = someip_utility::convert_ipv4_addr_to_string(
                                ip_option->get_IP_address_integer());
                            tcp_endpoint.second = ip_option->get_port();
                        }
                    }
                    else if (ip_option->get_protocol() == protocol_type::UDP)
                    {
                        if ((service_cfg != nullptr) && (service_cfg->vlans[0U].src_ports.udp_port > 0U))
                        {
                            udp_endpoint.first = someip_utility::convert_ipv4_addr_to_string(
                                ip_option->get_IP_address_integer());
                            udp_endpoint.second = ip_option->get_port();
                        }
                    }
                }
            }

            // Check if at least 1 endpoint is configured
            if ((tcp_endpoint == uninit_endpoint) && (udp_endpoint == uninit_endpoint))
            {
                valid_entry = false;
                err         = "entry should have at least one (1) valid endpoint";
            }
        }

        if (valid_entry)
        {
            uint32_t server_subscribe_ttl = eventgroup_entry->get_ttl();

            std::shared_ptr<remote_subscriber_s> remote_subscriber = std::make_shared<remote_subscriber_s>();
            remote_subscriber->event_endpoint.tcp                  = tcp_endpoint;
            remote_subscriber->event_endpoint.udp                  = udp_endpoint;
            remote_subscriber->src_endpoint                        = src_endpoint;
            remote_subscriber->dst_endpoint                        = dst_endpoint;
            remote_subscriber->counter                             = eventgroup_entry->get_counter();
            remote_subscriber->server_ttl                          = server_subscribe_ttl;
            remote_subscriber->ipv4_options                        = ipv4_options;
            remote_subscriber->init_requested_flag                 = false;

            app_name = get_tx_offer->get_server_app_name();

            // Get Multicast Endpoint
            std::shared_ptr<eventgroup_config_s> eventgroup_cfg = m_cfg_mgr.get_services_eventgroup(e_config_app::SD,
                                                                                                    service_id,
                                                                                                    instance_id,
                                                                                                    major_ver,
                                                                                                    eventgroup_id);
            if (eventgroup_cfg != nullptr)
            {
                mcast_endpoint.first                        = eventgroup_cfg->multicast_endpoint.first;
                mcast_endpoint.second                       = eventgroup_cfg->multicast_endpoint.second;
                remote_subscriber->event_endpoint.multicast = mcast_endpoint;
            }

            std::shared_ptr<rx_subscribe> rx_sub = m_map_handler.get_rx_subscribe(service_id,
                                                                                  instance_id,
                                                                                  major_ver,
                                                                                  eventgroup_id);
            if (rx_sub == nullptr)
            {
                // Add Subscribe to map
                rx_sub = std::make_shared<rx_subscribe>(service_id, instance_id, eventgroup_id, major_ver);
                static_cast<void>(
                    m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub));

                // Set TTL Expiry callback
                rx_sub->set_rx_subscribe_callback([](service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major,
                                                     eventgroup_id_t eventgroup_id,
                                                     const event_endpoint_s& event_endpoint) {
                    service_discovery_manager::get().on_subscribe_server_ttl_expire(service_id,
                                                                                    instance_id,
                                                                                    major,
                                                                                    eventgroup_id,
                                                                                    event_endpoint);
                });
            }

            if (m_map_handler.add_rx_susbcribe_counter(service_id,
                                                       instance_id,
                                                       major_ver,
                                                       eventgroup_id,
                                                       src_endpoint,
                                                       counter) == false)
            {
                LOG_ERROR("The counter of the subscribe could not be added to the map")
            }

            // Add if new remote_subscriber
            if (rx_sub->add_client_to_list(remote_subscriber))
            {
                remote_subscriber->state                  = e_subscriber_state::PENDING;
                remote_subscriber->should_invoke_callback = true;
                remote_subscriber->server_app_name        = app_name;
            }

            // If Subscribe has a TCP endpoint
            if ((tcp_endpoint != uninit_endpoint))
            {
                // Request TCP connection status from application
                if (m_lg_request_tcp_state_cbk)
                {
                    m_lg_request_tcp_state_cbk(service_id,
                                               instance_id,
                                               major_ver,
                                               eventgroup_id,
                                               remote_subscriber->ipv4_options);
                }
            }
            else
            {
                remote_subscriber->state = e_subscriber_state::SUBSCRIBED;
                create_subscribe_ack_message(eventgroup_entry,
                                             mcast_endpoint,
                                             src_endpoint,
                                             dst_endpoint,
                                             remote_subscriber->event_endpoint);
            }
        }
        else
        {
            LOG_ERROR("invalid Subscribe :" << err << "{ service:" << HEX_FORMAT(service_id) << "instance:"
                                            << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major_ver)
                                            << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
            create_subscribe_nack_message(eventgroup_entry, src_endpoint, dst_endpoint);
        }
    }
    else
    {
        LOG_ERROR("invalid Subscribe :entry is empty")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function to handle received remote subscribe eventgroup ack entry
 * \param[in] entry vector for subscribe eventgroup ack options
 * \param[in] options vector for subscribe eventgroup ack options
 */
void service_discovery_manager::remote_suback_eventgroup(entry_ptr_t&& entry, ara::core::Vector<option_ptr_t>&& options)
{
    LOG_TRACE("START")

    if (eventgroup_entry_ptr_t eventgroup_entry = std::dynamic_pointer_cast<eventgroup_entry_impl>(entry))
    {
        std::shared_ptr<tx_subscribe> get_tx_subscribe = m_map_handler
                                                             .get_tx_subscribe(eventgroup_entry->get_service_id(),
                                                                               eventgroup_entry->get_instance_id(),
                                                                               eventgroup_entry->get_major_ver(),
                                                                               eventgroup_entry->get_eventgroup_id());

        if (nullptr != get_tx_subscribe)
        {
            std::shared_ptr<local_subscriber_s> get_local_subscriber = get_tx_subscribe->get_client_endpoint_by_counter(
                eventgroup_entry->get_counter());

            if (nullptr != get_local_subscriber)
            {
                // stop retry subscribe thread under the get_local_subscriber
                {
                    std::unique_lock<std::mutex> lock(get_local_subscriber->retry_subscribe_mutex);
                    if (get_local_subscriber->is_retry_subscribe_running)
                    {
                        get_local_subscriber->is_retry_subscribe_running = false;
                        get_local_subscriber->stop_flag                  = true;
                        lock.unlock();
                        get_local_subscriber->retry_subscribe_cv.notify_one();
                    }
                }
                if (e_subscriber_state::SUBSCRIBED != get_local_subscriber->state)
                {
                    get_local_subscriber->state = e_subscriber_state::SUBSCRIBED;

                    option_arr_t multicast_options = get_req_options(options, option_type::IPv4_MULTICAST);
                    get_tx_subscribe->set_multicast_option(multicast_options);

                    // callback for notify subscription state handler
                    if (m_lg_client_subscribe_cbk)
                    {
                        m_lg_client_subscribe_cbk(eventgroup_entry->get_service_id(),
                                                  eventgroup_entry->get_instance_id(),
                                                  eventgroup_entry->get_eventgroup_id(),
                                                  eventgroup_entry->get_major_ver(),
                                                  true,
                                                  false,
                                                  multicast_options,
                                                  false,
                                                  true);
                    }
                }
            }
            else
            {
                LOG_DEBUG("could not process SubscribeAck : local subscriber not found"
                          << "{ service:" << HEX_FORMAT(eventgroup_entry->get_service_id())
                          << "instance:" << HEX_FORMAT(eventgroup_entry->get_instance_id())
                          << "major:" << HEX_FORMAT(eventgroup_entry->get_major_ver())
                          << "eventgroup:" << HEX_FORMAT(eventgroup_entry->get_eventgroup_id())
                          << "counter:" << eventgroup_entry->get_counter() << " }")
            }
        }
        else
        {
            LOG_DEBUG("could not process SubscribeAck : local subscription not found"
                      << "{ service:" << HEX_FORMAT(eventgroup_entry->get_service_id())
                      << "instance:" << HEX_FORMAT(eventgroup_entry->get_instance_id())
                      << "major:" << HEX_FORMAT(eventgroup_entry->get_major_ver())
                      << "eventgroup:" << HEX_FORMAT(eventgroup_entry->get_eventgroup_id()) << " }")
        }
    }
    else
    {
        LOG_DEBUG("could not process SubscribeAck : entry is empty")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function to handle received remote subscribe eventgroup nack entry
 * \param[in] entry vector for subscribe eventgroup nack options
 */
void service_discovery_manager::remote_subnack_eventgroup(entry_ptr_t&& entry)
{
    LOG_TRACE("START")

    if (eventgroup_entry_ptr_t eventgroup_entry = std::dynamic_pointer_cast<eventgroup_entry_impl>(entry))
    {
        std::shared_ptr<tx_subscribe> get_tx_subscribe = m_map_handler
                                                             .get_tx_subscribe(eventgroup_entry->get_service_id(),
                                                                               eventgroup_entry->get_instance_id(),
                                                                               eventgroup_entry->get_major_ver(),
                                                                               eventgroup_entry->get_eventgroup_id());

        if (nullptr != get_tx_subscribe)
        {
            std::shared_ptr<local_subscriber_s> get_local_subscriber = get_tx_subscribe->get_client_endpoint_by_counter(
                eventgroup_entry->get_counter());
            if (nullptr != get_local_subscriber)
            {
                // stop retry subscribe thread under the get_local_subscriber
                {
                    std::unique_lock<std::mutex> lock(get_local_subscriber->retry_subscribe_mutex);
                    if (get_local_subscriber->is_retry_subscribe_running)
                    {
                        get_local_subscriber->is_retry_subscribe_running = false;
                        get_local_subscriber->stop_flag                  = true;
                        lock.unlock();
                        get_local_subscriber->retry_subscribe_cv.notify_one();
                    }
                }
                get_local_subscriber->state = e_subscriber_state::UNSUBSCRIBED;
                get_tx_subscribe->stop_subscribe_ttl(get_local_subscriber->src_endpoint);

                static_cast<void>(get_tx_subscribe->del_client_endpoint(get_local_subscriber->src_endpoint));
                if (0U == get_tx_subscribe->get_client_endpoint_count())
                {
                    m_map_handler.del_tx_subscribe(eventgroup_entry->get_service_id(),
                                                   eventgroup_entry->get_instance_id(),
                                                   eventgroup_entry->get_major_ver(),
                                                   eventgroup_entry->get_eventgroup_id());
                }

                option_arr_t multicast_option;
                if (m_lg_client_subscribe_cbk)
                {
                    m_lg_client_subscribe_cbk(eventgroup_entry->get_service_id(),
                                              eventgroup_entry->get_instance_id(),
                                              eventgroup_entry->get_eventgroup_id(),
                                              eventgroup_entry->get_major_ver(),
                                              false,
                                              false,
                                              multicast_option,
                                              false,
                                              true);
                }
            }
            else
            {
                LOG_DEBUG("could not process SubscribeNack : local subscriber not found"
                          << "{ service:" << HEX_FORMAT(eventgroup_entry->get_service_id())
                          << "instance:" << HEX_FORMAT(eventgroup_entry->get_instance_id())
                          << "major:" << HEX_FORMAT(eventgroup_entry->get_major_ver())
                          << "eventgroup:" << HEX_FORMAT(eventgroup_entry->get_eventgroup_id())
                          << "counter:" << eventgroup_entry->get_counter() << " }")
            }
        }
        else
        {
            LOG_DEBUG("could not process SubscribeNack : subscription not found"
                      << "{ service:" << HEX_FORMAT(eventgroup_entry->get_service_id())
                      << "instance:" << HEX_FORMAT(eventgroup_entry->get_instance_id())
                      << "major:" << HEX_FORMAT(eventgroup_entry->get_major_ver())
                      << "eventgroup:" << HEX_FORMAT(eventgroup_entry->get_eventgroup_id()) << " }")
        }
    }
    else
    {
        LOG_DEBUG("could not process SubscribeNack : entry is empty")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function to handle received remote unsubscribe eventgroupentry
 * \param[in] entry vector for unsubscribe eventgroupoptions
 * \param[in] options vector for unsubscribe eventgroupoptions
 */
void service_discovery_manager::remote_unsubscribe_eventgroup(ip_endpoint_t src_endpoint,
                                                              entry_ptr_t&& entry,
                                                              ara::core::Vector<option_ptr_t>&& options)
{
    LOG_TRACE("START")
    if (eventgroup_entry_ptr_t eventgroup_entry = std::dynamic_pointer_cast<eventgroup_entry_impl>(entry))
    {
        std::shared_ptr<tx_offer_service> get_tx_offer = m_map_handler
                                                             .get_tx_offer_service(eventgroup_entry->get_service_id(),
                                                                                   eventgroup_entry->get_instance_id(),
                                                                                   eventgroup_entry->get_major_ver());
        if (nullptr != get_tx_offer)
        {
            event_endpoint_s event_endpoint;
            ara::core::String app_name = get_tx_offer->get_server_app_name();

            std::shared_ptr<rx_subscribe> get_rx_subscribe
                = m_map_handler.get_rx_subscribe(eventgroup_entry->get_service_id(),
                                                 eventgroup_entry->get_instance_id(),
                                                 eventgroup_entry->get_major_ver(),
                                                 eventgroup_entry->get_eventgroup_id());

            if (nullptr != get_rx_subscribe)
            {
                option_arr_t ipv4_options = get_req_options(options, option_type::IPv4_ENDPOINT);
                for (auto& opt : ipv4_options)
                {
                    if (ip_option_ptr_t ip_option = std::dynamic_pointer_cast<ip_option_impl>(opt))
                    {
                        ip_addr_t ip_int         = ip_option->get_IP_address_integer();
                        ara::core::String ip_add = someip_utility::convert_ipv4_addr_to_string(ip_int);
                        uint16_t port            = ip_option->get_port();
                        ip_endpoint_t ip_endpoint(ip_add, port);
                        if (ip_option->get_protocol() == protocol_type::TCP)
                        {
                            event_endpoint.tcp = ip_endpoint;
                        }
                        else if (ip_option->get_protocol() == protocol_type::UDP)
                        {
                            event_endpoint.udp = ip_endpoint;
                        }
                    }
                }
                if (m_map_handler.del_rx_subscribe_counter(eventgroup_entry->get_service_id(),
                                                           eventgroup_entry->get_instance_id(),
                                                           eventgroup_entry->get_major_ver(),
                                                           eventgroup_entry->get_eventgroup_id(),
                                                           src_endpoint,
                                                           eventgroup_entry->get_counter()) == 0U)
                {
                    get_rx_subscribe->stop_server_subscribe_ttl_timer(event_endpoint);

                    static_cast<void>(get_rx_subscribe->del_client_from_list(event_endpoint));
                    if (0U == get_rx_subscribe->get_client_count())
                    {
                        m_map_handler.del_rx_subscribe(eventgroup_entry->get_service_id(),
                                                       eventgroup_entry->get_instance_id(),
                                                       eventgroup_entry->get_major_ver(),
                                                       eventgroup_entry->get_eventgroup_id());
                    }

                    // Notify subscriber status to AA
                    if (m_lg_server_subscribe_cbk)
                    {
                        m_lg_server_subscribe_cbk(eventgroup_entry->get_service_id(),
                                                  eventgroup_entry->get_instance_id(),
                                                  eventgroup_entry->get_eventgroup_id(),
                                                  eventgroup_entry->get_major_ver(),
                                                  false,
                                                  false,
                                                  ipv4_options,
                                                  false,
                                                  true);
                    }
                }
            }
            else
            {
                LOG_DEBUG("could not process Unsubscribe : remote subscription not found"
                          << "{ service:" << HEX_FORMAT(eventgroup_entry->get_service_id())
                          << "instance:" << HEX_FORMAT(eventgroup_entry->get_instance_id())
                          << "major:" << HEX_FORMAT(eventgroup_entry->get_major_ver())
                          << "eventgroup:" << HEX_FORMAT(eventgroup_entry->get_eventgroup_id()) << " }")
            }
        }
        else
        {
            LOG_DEBUG("could not process Unsubscribe : OfferService not found"
                      << "{ service:" << HEX_FORMAT(eventgroup_entry->get_service_id())
                      << "instance:" << HEX_FORMAT(eventgroup_entry->get_instance_id())
                      << "major:" << HEX_FORMAT(eventgroup_entry->get_major_ver())
                      << "eventgroup:" << HEX_FORMAT(eventgroup_entry->get_eventgroup_id()) << " }")
        }
    }
    else
    {
        LOG_DEBUG("could not process Unsubscribe : entry is empty")
    }

    LOG_TRACE("END")
}

/**
 * \brief Gets the Request-Response delay for answering multicast Offer Service
 *
 * The actual delay is a random value from the minimum and maximum delay. If client is subscribed to multiple
 * eventgroups, the lowest minimum delay and highest maximum delay in all subscribed eventgroups will be used
 *
 * \param[in] subscriptions The list of current subscriptions
 * \return The response delay
 */
delay_t service_discovery_manager::get_offer_response_delay(
    const ara::core::Vector<std::shared_ptr<tx_subscribe>>& subscriptions)
{
    delay_t min_delay{0U};
    delay_t max_delay{0U};
    delay_t response_delay{0U};

    if (!subscriptions.empty())
    {
        // Set initial value to first element in the list
        min_delay = subscriptions.front()->get_req_min_delay().value;
        max_delay = subscriptions.front()->get_req_max_delay().value;

        for (auto subscription : subscriptions)
        {
            if (subscription->get_req_min_delay().value < min_delay)
            {
                min_delay = subscription->get_req_min_delay().value;
            }

            if (subscription->get_req_max_delay().value > max_delay)
            {
                max_delay = subscription->get_req_max_delay().value;
            }
        }
    }

    if ((max_delay > 0U) && (max_delay >= min_delay))
    {
        response_delay = someip_utility::get_random_num(min_delay, max_delay);
    }

    return response_delay;
}

/**
 * \brief Gets the Request-Response delay for answering find Service
 *
 * The actual delay is a random value from the minimum and maximum delay. If there are multiple active offers,
 * the lowest minimum delay and highest maximum delay in all offers will be used
 *
 * \param[in] active tx offer list
 * \return The response delay
 */
delay_t service_discovery_manager::get_find_response_delay(const tx_offer_list_t& tx_offer_list)
{
    delay_t min_delay{0U};
    delay_t max_delay{0U};
    delay_t response_delay{0U};

    if (!tx_offer_list.empty())
    {
        // Set initial value to first element in the list
        min_delay = tx_offer_list.back()->get_resp_delay_min().value;
        max_delay = tx_offer_list.back()->get_resp_delay_max().value;

        for (auto tx_offer : tx_offer_list)
        {
            if (min_delay > tx_offer->get_resp_delay_min().value)
            {
                min_delay = tx_offer->get_resp_delay_min().value;
            }

            if (max_delay < tx_offer->get_resp_delay_max().value)
            {
                max_delay = tx_offer->get_resp_delay_max().value;
            }
        }
    }

    if ((max_delay > 0U) && (max_delay >= min_delay))
    {
        response_delay = someip_utility::get_random_num(min_delay, max_delay);
    }

    return response_delay;
}

/**
 * \brief Helper Function to get required options based on option_type
 * \param[in] options vector that contains received options
 * \param[in] req_option_type indicates required endpoint option type
 * \return vector of options as option_arr_t
 */
option_arr_t service_discovery_manager::get_req_options(option_arr_t& options, option_type req_option_type)
{
    LOG_TRACE("START")
    ara::core::Vector<option_ptr_t> req_options;

    for (auto option : options)
    {
        if (option->get_type() == req_option_type)
        {
            static_cast<void>(req_options.emplace(req_options.cend(), option));
        }
    }

    LOG_TRACE("END")
    return req_options;
}

/**
 * \brief Helper Function to get received options based on entry number of options and index
 * \param[in] options vector that contains received options
 * \return vector of options as option_arr_t
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
option_arr_t service_discovery_manager::get_rx_options(entry_ptr_t entry, option_arr_t& options)
{
    LOG_TRACE("START")

    ara::core::Vector<option_ptr_t> rx_options;

    if (entry->get_num_first_option() != 0U)
    {
        size_t limit = static_cast<size_t>(entry->get_first_option_run()) + entry->get_num_first_option();
        if (limit <= options.size())
        {
            for (size_t index = entry->get_first_option_run(); index < limit; index++)
            {
                static_cast<void>(rx_options.emplace(rx_options.cend(), options[index]));
            }
        }
        else
        {
            LOG_ERROR("could not get First Option : "
                      << "Number of Options 1 and Index First Option Run exceeds Options Array size"
                      << "{ index_first_option_run:" << entry->get_first_option_run() << "number_of_options_2:"
                      << entry->get_num_first_option() << "options_array_size:" << options.size() << "}")
        }
    }

    if (entry->get_num_second_option() != 0U)
    {
        size_t limit = static_cast<size_t>(entry->get_second_option_run()) + entry->get_num_second_option();
        if (limit <= options.size())
        {
            for (size_t index = entry->get_second_option_run(); index < limit; index++)
            {
                static_cast<void>(rx_options.emplace(rx_options.cend(), options[index]));
            }
        }
        else
        {
            LOG_ERROR("could not get Second Option : "
                      << "Number of Options 2 and Index Second Option Run exceeds Options Array size"
                      << "{ index_second_option_run:" << entry->get_second_option_run() << "number_of_options_2:"
                      << entry->get_num_second_option() << "options_array_size:" << options.size() << "}")
        }
    }

    LOG_TRACE("END")
    return rx_options;
}

/**
 * \brief Helper Function to check state of UDP connection
 * \param[in] service_instance Service ID, Instance ID and Major Version of the service instance
 * \param[in] port indicates port of endpoint to be checked
 * \param[in] addr indicates ip address of endpoint to be checked
 * \return status of UDP connection as e_launch_flag
 */
e_launch_flag service_discovery_manager::is_udp_launched(service_instance_t service_instance,
                                                         int port,
                                                         const ara::core::String& addr)
{
    LOG_TRACE("START")
    e_launch_flag launch_flag = e_launch_flag::DONT_LAUNCH;
    auto key_itr              = m_udp_instance.find(ip_endpoint_t{addr, port});
    if (key_itr != m_udp_instance.end())
    {
        launch_flag  = e_launch_flag::SHARED_PORT_LAUNCH;
        auto val_itr = key_itr->second.find(service_instance);
        if (val_itr != key_itr->second.end())
        {
            if (true == val_itr->second)
            {
                launch_flag = e_launch_flag::PORT_LAUNCHED;
            }
        }
    }
    else
    {
        launch_flag = e_launch_flag::NEW_PORT_LAUNCH;
    }

    LOG_TRACE("END")
    return launch_flag;
}

/**
 * \brief Helper Function to open unicast UDP connections
 * \param[in] src source port
 * \param[in] dst destination port
 * \param[in] service Service ID of the service or service instance
 * \param[in] instance Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \return true if openning of UDP connection is successful otherwise false
 */
bool service_discovery_manager::process_unicast_init(const ip_endpoint_t& src,
                                                     const ip_endpoint_t& dst,
                                                     service_id_t service,
                                                     instance_id_t instance,
                                                     major_version_t major)
{
    LOG_TRACE("START")
    bool success = false;
    std::lock_guard<std::mutex> lock(m_udp_instance_mutex);
    service_instance_t service_instance{service, instance, major};
    e_launch_flag launch = is_udp_launched(service_instance, static_cast<int>(src.second), src.first);
    if (launch == e_launch_flag::NEW_PORT_LAUNCH)
    {
        LOG_DEBUG("opening UDP connection"
                  << "{ service:" << HEX_FORMAT(service) << "instance:" << HEX_FORMAT(instance) << "addr:" << src.first
                  << "port:" << src.second << "}")
        success = m_udp_handler
                      ->init_udp(src, dst, service_instance, e_socket_type::UDP, ip_endpoint_t("", 0), false, true);
    }
    else if (launch == e_launch_flag::SHARED_PORT_LAUNCH)
    {
        success = m_udp_handler
                      ->init_udp(src, dst, service_instance, e_socket_type::UDP, ip_endpoint_t("", 0), true, true);
    }
    else
    {
        success = true;
    }
    if (success)
    {
        ip_endpoint_t key{src.first, src.second};
        service_instance_t instance_key{service, instance, major};
        m_udp_instance[key][instance_key] = true;
    }

    LOG_TRACE("END")
    return success;
}

/**
 * \brief Function to detect reboot from received SD Message
 * \param[in] src_endpoint source endpoint of sender
 * \param[in] dst_endpoint intended destination endpoint of sender
 * \param[in] msg message_sd_impl object message received from sender
 * \return true if reboot detected otherwise false
 */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool service_discovery_manager::check_reboot(const ip_endpoint_t& src_endpoint,
                                             const ip_endpoint_t& dst_endpoint,
                                             std::shared_ptr<message_sd_impl> msg)
{
    LOG_TRACE("START")

    session_id_t old_session_id = 0U;
    session_id_t new_session_id = msg->get_session_id();
    bool old_reboot             = false;
    bool new_reboot_flag        = msg->get_reboot_flag();
    bool is_reboot              = false;

    src_dst_endpoint_s key_endpoint              = {src_endpoint, dst_endpoint};
    std::shared_ptr<reboot_session_s> rx_session = m_map_handler.get_rx_session(key_endpoint);

    if (nullptr != rx_session)
    {
        old_reboot     = rx_session->reboot_flag;
        old_session_id = rx_session->session_id;

        // [PRS_SOMEIPSD_00258]
        // if old.reboot == 0 and new.reboot == 1 then reboot detected,
        // if old.reboot == 1 and new.reboot == 1 and
        // old.session >= new.session then reboot detected.
        if (!old_reboot && new_reboot_flag)
        {
            LOG_DEBUG("reboot detected"
                      << "{ src_addr:" << src_endpoint.first << "src_port:" << src_endpoint.second
                      << "dst_addr:" << dst_endpoint.first << "dst_port:" << dst_endpoint.second
                      << "old_reboot_flag:" << old_reboot << "new_reboot_flag:" << new_reboot_flag << "}")
            is_reboot = true;
        }
        else if (old_reboot && new_reboot_flag)
        {
            if (old_session_id >= new_session_id)
            {
                LOG_DEBUG("reboot detected"
                          << "{ src_addr:" << src_endpoint.first << "src_port:" << src_endpoint.second
                          << "dst_addr:" << dst_endpoint.first << "dst_port:" << dst_endpoint.second
                          << "old_session:" << old_session_id << "new_session:" << new_session_id << "}")
                is_reboot = true;
            }
        }
    }
    else
    {
        rx_session = std::make_shared<reboot_session_s>();
    }

    rx_session->reboot_flag = new_reboot_flag;
    rx_session->session_id  = new_session_id;
    m_map_handler.set_rx_session(key_endpoint, rx_session);

    LOG_TRACE("END")
    return is_reboot;
}

/**
 * \brief Function invoked when reboot is detected from received SD Message
 * \param[in] src_endpoint source endpoint of sender
 * \param[in] dst_endpoint destination endpoint of sender
 */
void service_discovery_manager::on_reboot_detected(const ip_endpoint_t& src_endpoint,
                                                   const ip_endpoint_t& dst_endpoint,
                                                   bool has_suback_entry,
                                                   const offered_service_list_t& offered_list)
{
    LOG_TRACE("START")

    // update reboot received session, reboot info with same source endpoint
    // to prevent reboot detection from the next suceeding messages
    m_map_handler.update_rx_reboot(src_endpoint, dst_endpoint);

    // as a client
    auto rx_offer_map = m_map_handler.get_rx_offer_map();
    for (const auto& rx_offer : rx_offer_map)
    {
        ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribed_list;

        if (src_endpoint == rx_offer.second->get_server_endpoint())
        {
            // check if service-instance-major from rx offer map is not offered in SD Message
            offer_service_keys_s rx_offer_service = {rx_offer.second->get_service_id(),
                                                     rx_offer.second->get_instance_id(),
                                                     rx_offer.second->get_major_ver()};
            if (std::find(offered_list.begin(), offered_list.end(), rx_offer_service) == offered_list.end())
            {
                // stop rx offer TTL timer
                rx_offer.second->stop_offer_ttl_timer();

                // remove received offer entries
                m_map_handler.del_rx_offer_service(rx_offer.second->get_service_id(),
                                                   rx_offer.second->get_instance_id(),
                                                   rx_offer.second->get_major_ver());

                // inform SOMEIP AA of removed rx offers
                option_arr_t endpoints = rx_offer.second->get_ipv4_options();
                if (m_lg_availability_cbk)
                {
                    m_lg_availability_cbk(rx_offer.second->get_service_id(),
                                          rx_offer.second->get_instance_id(),
                                          rx_offer.second->get_major_ver(),
                                          rx_offer.second->get_minor_ver(),
                                          false,
                                          true,
                                          endpoints);
                }
            }

            tx_subscribed_list = m_map_handler.get_tx_subscribe_list(rx_offer.second->get_service_id(),
                                                                     rx_offer.second->get_instance_id(),
                                                                     rx_offer.second->get_major_ver());
            if (!tx_subscribed_list.empty())
            {
                // delete subscriptions
                tx_unsubscribe_all(tx_subscribed_list);

                if (has_suback_entry)
                {
                    notify_suback_reboot(tx_subscribed_list);
                }
            }
        }
    }

    // restart client state machine, if service is not yet offered
    tx_find_map_t tx_find_map = m_map_handler.get_tx_find_map();
    for (const auto& tx_find : tx_find_map)
    {
        if (src_endpoint == tx_find.second->get_server_endpoint())
        {
            // check if service-instance-major from tx find map is not offered in SD Message
            offer_service_keys_s tx_find_service = {tx_find.second->get_service_id(),
                                                    tx_find.second->get_instance_id(),
                                                    tx_find.second->get_major_ver()};
            if (std::find(offered_list.begin(), offered_list.end(), tx_find_service) == offered_list.end())
            {
                tx_find.second->stop_find_service();
                tx_find.second->start_find_service();
            }
        }
    }

    // as a server
    auto rx_subscribe_map = m_map_handler.get_rx_subscribe_map();

    for (const auto& subscriber : rx_subscribe_map)
    {
        auto remote_subscriber_list = subscriber.second->get_clients_list();
        for (const auto& remote_subscriber : remote_subscriber_list)
        {
            if (src_endpoint == remote_subscriber->src_endpoint)
            {
                subscriber.second->stop_server_subscribe_ttl_timer(remote_subscriber->event_endpoint);

                static_cast<void>(subscriber.second->del_client_from_list(remote_subscriber->event_endpoint));
                if (0U == subscriber.second->get_client_count())
                {
                    m_map_handler.del_rx_subscribe(subscriber.second->get_service_id(),
                                                   subscriber.second->get_instance_id(),
                                                   subscriber.second->get_major_ver(),
                                                   subscriber.second->get_eventgroup_id());
                }

                auto get_tx_offer = m_map_handler.get_tx_offer_service(subscriber.second->get_service_id(),
                                                                       subscriber.second->get_instance_id(),
                                                                       subscriber.second->get_major_ver());

                if ((nullptr != get_tx_offer) && m_lg_server_subscribe_cbk)
                {
                    m_lg_server_subscribe_cbk(subscriber.second->get_service_id(),
                                              subscriber.second->get_instance_id(),
                                              subscriber.second->get_eventgroup_id(),
                                              subscriber.second->get_major_ver(),
                                              false,
                                              false,
                                              remote_subscriber->ipv4_options,
                                              false,
                                              true);
                }
            }
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Helper Function to notify AA when reboot is detected on subscribe ack
 * \param[in] tx_subscribe_list vector that contains active subscriptions
 */
void service_discovery_manager::notify_suback_reboot(
    const ara::core::Vector<std::shared_ptr<tx_subscribe>>& tx_subscribe_list) const
{
    if (m_lg_client_subscribe_cbk)
    {
        for (auto& subscription : tx_subscribe_list)
        {
            // callback for notify subscription state handler
            option_arr_t multicast_option = subscription->get_multicast_option();
            m_lg_client_subscribe_cbk(subscription->get_service_id(),
                                      subscription->get_instance_id(),
                                      subscription->get_eventgroup_id(),
                                      subscription->get_major_ver(),
                                      true,
                                      false,
                                      multicast_option,
                                      true,
                                      true);
        }
    }
}

/**
 * \brief Helper Function to process all (Tx subscribe) unsubscription
 * based on the given active subscription list
 * \param[in] tx_subscribe_list vector that contains active subscriptions
 */
void service_discovery_manager::tx_unsubscribe_all(
    const ara::core::Vector<std::shared_ptr<tx_subscribe>>& tx_subscribe_list)
{
    LOG_TRACE("START")
    {
        std::lock_guard<std::mutex> lock(m_sd_tx_unsubscribe_all_mutex);
        for (auto& subscription : tx_subscribe_list)
        {
            for (auto& get_local_subscriber : subscription->get_client_endpoint_list())
            {
                // stop retry subscribe thread under the get_local_subscriber
                std::unique_lock<std::mutex> lk(get_local_subscriber->retry_subscribe_mutex);
                if (get_local_subscriber->is_retry_subscribe_running)
                {
                    get_local_subscriber->is_retry_subscribe_running = false;
                    get_local_subscriber->stop_flag                  = true;
                    lk.unlock();
                    get_local_subscriber->retry_subscribe_cv.notify_one();
                }
            }
            m_map_handler.del_tx_subscribe(subscription->get_service_id(),
                                           subscription->get_instance_id(),
                                           subscription->get_major_ver(),
                                           subscription->get_eventgroup_id());
        }
    }
    LOG_TRACE("END")
}

/**
 * \brief Helper Function to process all unsubscribe request
 * based on the given active subscriber list from (Rx) subscribe list
 * \param[in] app_name server someip application name where rx unsubscribe is to be sent
 * \param[in] rx_subscribe_list vector that contains active subscribers
 */
void service_discovery_manager::rx_unsubscribe_all(
    const ara::core::Vector<std::shared_ptr<rx_subscribe>>& rx_subscribe_list,
    bool is_link_down)
{
    LOG_TRACE("START")

    for (auto& rx_subscriber : rx_subscribe_list)
    {
        remote_subscribers_list_t remote_subscriber_list = rx_subscriber->get_clients_list();
        for (auto& remote_subscriber : remote_subscriber_list)
        {
            rx_subscriber->stop_server_subscribe_ttl_timer(remote_subscriber->event_endpoint);
            static_cast<void>(rx_subscriber->del_client_from_list(remote_subscriber->event_endpoint));
            if (0U == rx_subscriber->get_client_count())
            {
                m_map_handler.del_rx_subscribe(rx_subscriber->get_service_id(),
                                               rx_subscriber->get_instance_id(),
                                               rx_subscriber->get_major_ver(),
                                               rx_subscriber->get_eventgroup_id());
            }

            if (is_link_down && m_lg_server_subscribe_cbk)
            {
                // Inform SOMEIP AA of Removed Rx Subscriptions
                m_lg_server_subscribe_cbk(rx_subscriber->get_service_id(),
                                          rx_subscriber->get_instance_id(),
                                          rx_subscriber->get_eventgroup_id(),
                                          rx_subscriber->get_major_ver(),
                                          false,
                                          false,
                                          remote_subscriber->ipv4_options,
                                          false,
                                          true);
            }
        }
    }

    LOG_TRACE("END")
}

void service_discovery_manager::set_request_tcp_state_cbk(const lg_request_tcp_state_cbk_t& cbk)
{
    m_lg_request_tcp_state_cbk = cbk;
}

void service_discovery_manager::send_subscribe_response(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        major_version_t major,
                                                        eventgroup_id_t eventgroup_id,
                                                        const event_endpoint_s& endpoints,
                                                        bool suback)
{
    eventgroup_entry_ptr_t entry                    = nullptr;
    std::shared_ptr<remote_subscriber_s> subscriber = nullptr;

    // Get rx_subscribe based from parameters
    std::shared_ptr<rx_subscribe> rx_sub = m_map_handler.get_rx_subscribe(service_id, instance_id, major, eventgroup_id);
    if (rx_sub != nullptr)
    {
        subscriber = rx_sub->find_client_in_list(endpoints);
    }

    // Create eventgroup entry
    if (subscriber != nullptr)
    {
        entry = std::make_shared<eventgroup_entry_impl>();
        entry->set_service_id(service_id);
        entry->set_instance_id(instance_id);
        entry->set_major_ver(major);
        entry->set_ttl(subscriber->server_ttl);
        entry->set_eventgroup_id(eventgroup_id);
        entry->set_counter(static_cast<uint8_t>(subscriber->counter));
    }

    if (entry != nullptr)
    {
        if (suback)
        {
            subscriber->state = e_subscriber_state::SUBSCRIBED;
            create_subscribe_ack_message(entry,
                                         subscriber->event_endpoint.multicast,
                                         subscriber->src_endpoint,
                                         subscriber->dst_endpoint,
                                         endpoints);
        }
        else
        {
            LOG_ERROR("invalid Subscribe : TCP connection not established"
                      << "{ service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")

            rx_sub->stop_server_subscribe_ttl_timer(subscriber->event_endpoint);
            create_subscribe_nack_message(entry, subscriber->src_endpoint, subscriber->dst_endpoint);

            static_cast<void>(rx_sub->del_client_from_list(subscriber->event_endpoint));
            if (rx_sub->get_client_count() == 0U)
            {
                m_map_handler.del_rx_subscribe(service_id, instance_id, major, eventgroup_id);
            }
        }
    }
}

/**
 * \brief Utility function to start the retry subscribe thread
 * \param[in] tx_subscribe Contains subscribe information
 * \param[in] subscriber Struct that contains local someip client information
 */
/* RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void service_discovery_manager::start_retry_subscribe_thread(std::shared_ptr<tx_subscribe> subscription,
                                                             std::shared_ptr<local_subscriber_s> local_subscriber)
{
    LOG_TRACE("START")

    if (subscription && local_subscriber)
    {
        // stop retry subscribe thread under the local_subscriber
        {
            std::unique_lock<std::mutex> lock(local_subscriber->retry_subscribe_mutex);
            if (local_subscriber->is_retry_subscribe_running)
            {
                local_subscriber->stop_flag = true;
                lock.unlock();
                local_subscriber->retry_subscribe_cv.notify_one();
                lock.lock();
                auto weak_ptr_subscriber = std::weak_ptr<local_subscriber_s>(local_subscriber);
                local_subscriber->thread_end_cv.wait(lock, [weak_ptr_subscriber]() {
                    auto weak_ptr_subscriber_copy = weak_ptr_subscriber.lock();
                    bool ret                      = true;
                    if (weak_ptr_subscriber_copy)
                    {
                        ret = (weak_ptr_subscriber_copy->is_retry_subscribe_running == false);
                    }
                    else
                    {
                        LOG_DEBUG("could not proceed retry subscribe wait() : subscriber object already expired")
                    }
                    return ret;
                });
            }
        }
        // Start retry subscribe thread if the following are true:
        // a) [PRS_SOMEIPSD_00808] The client shall retry to subscribe to an eventgroup if the subscribe retry
        // max is configured to a value greater than 0.
        // b) A thread from the thread pool is available.
        if (0U < subscription->get_subscribe_retry_max().value)
        {
            std::weak_ptr<thread_impl> retry_subscribe_ptr{m_thr_pool.get_thread()};
            if (!retry_subscribe_ptr.expired())
            {
                {
                    std::lock_guard<std::mutex> lock(local_subscriber->retry_subscribe_mutex);
                    local_subscriber->is_retry_subscribe_running = true;
                    local_subscriber->stop_flag                  = false;
                }

                retry_subscribe_ptr.lock()->run([subscription, local_subscriber]() {
                    service_discovery_manager::get().retry_subscribe(subscription, local_subscriber);
                });
            }
            else
            {
                LOG_ERROR("could not retry Subscribe : no available thread"
                          << "{ service:" << HEX_FORMAT(subscription->get_service_id())
                          << "instance:" << HEX_FORMAT(subscription->get_instance_id())
                          << "major:" << HEX_FORMAT(subscription->get_major_ver())
                          << "eventgroup:" << HEX_FORMAT(subscription->get_eventgroup_id())
                          << "tcp_addr:" << local_subscriber->src_endpoint.ip_addr
                          << "tcp_port:" << local_subscriber->src_endpoint.tcp_port
                          << "udp_addr:" << local_subscriber->src_endpoint.ip_addr
                          << "udp_port:" << local_subscriber->src_endpoint.tcp_port << "}")
            }
        }
    }
    LOG_TRACE("END")
}

} // namespace someip
} // namespace com
} // namespace ara
