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

#include "application_gateway.h"

#include "config_validator.h"
#include "someip_utility.h"

namespace ara
{
namespace com
{
namespace someip
{
someip_map_handler m_someip_map_handler;

/**
 * \brief Constructor
 * \param[in] apl_name Application name
 */
application_gateway::application_gateway(const ara::core::String& apl_name)
    : m_apl_name(apl_name), m_cfg_mgr(config_manager::get_instance()), m_is_handler_processed(false)
{
}

/**
 * \brief Destructor
 */
application_gateway::~application_gateway()
{
    stop();
}

/**
 * \brief Initializes application gateway class
 */
void application_gateway::init()
{
    LOG_TRACE("START")

    auto weak_ptr_self = std::weak_ptr<application_gateway>(shared_from_this());
    /* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    m_someip_map_handler.set_tx_method_route_handler(
        [weak_ptr_self](tx_route_key_s key, tx_request_route_ptr_t route, e_map_entry_state state) {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                weak_ptr_self_copy->on_update_tx_request_route(key, route, state);
            }
            else
            {
                LOG_ERROR("could not proceed callback: application_gateway object already expired { function: "
                          "on_update_tx_request_route() }")
            }
        });

    /* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    m_someip_map_handler.set_rx_method_route_handler(
        [weak_ptr_self](const rx_route_key_s& key, rx_request_route_ptr_t route, e_map_entry_state state) {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                weak_ptr_self_copy->on_update_rx_request_route(key, route, state);
            }
            else
            {
                LOG_ERROR("could not proceed callback: application_gateway object already expired { function: "
                          "on_update_rx_request_route() }")
            }
        });

    m_someip_handler = std::make_shared<someip_handler>();
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    m_someip_handler->set_message_handler([weak_ptr_self](std::shared_ptr<message> msg, e_serializer serializer) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            weak_ptr_self_copy->on_message(std::move(msg), serializer);
        }
        else
        {
            LOG_ERROR(
                "could not proceed callback: application_gateway object already expired { function: on_message() }")
        }
    });

    m_someip_handler->init();

    // Load Static SD configuration
    load_static_config();

    // Initialize SD library
    m_sd_runtime = std::make_shared<sd_runtime>(m_apl_name);
    if (!m_sd_runtime->init())
    {
        m_sd_runtime.reset();
        LOG_ERROR("could not initialize SD library: failed to load configuration }")
    }
    else
    {
        m_sd_runtime->register_availability_handler(
            [weak_ptr_self](service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            minor_version_t minor_version,
                            const ara::core::Map<protocol_type, endpoint_t>& ipv4_endpoints,
                            bool is_reboot_detected,
                            bool is_available,
                            bool has_expired,
                            e_availability_status availability_status) {
                auto weak_ptr_self_copy = weak_ptr_self.lock();
                if (weak_ptr_self_copy)
                {
                    if (availability_status == e_availability_status::E_FIND_TTL_EXPIRED)
                    {
                        weak_ptr_self_copy->on_expiry_find_service(service_id,
                                                                   instance_id,
                                                                   major_version,
                                                                   minor_version,
                                                                   is_available,
                                                                   has_expired);
                    }
                    else if (availability_status == e_availability_status::E_OFFER_TTL_EXPIRED)
                    {
                        weak_ptr_self_copy->on_expiry_offer_service(service_id,
                                                                    instance_id,
                                                                    major_version,
                                                                    minor_version);
                    }
                    else
                    {
                        if (is_available)
                        {
                            weak_ptr_self_copy->on_rx_offer_service(service_id,
                                                                    instance_id,
                                                                    major_version,
                                                                    minor_version,
                                                                    is_reboot_detected,
                                                                    ipv4_endpoints);
                        }
                        else
                        {
                            weak_ptr_self_copy->on_rx_stop_offer_service(service_id,
                                                                         instance_id,
                                                                         major_version,
                                                                         minor_version);
                        }
                    }
                }
                else
                {
                    LOG_ERROR("could not proceed callback: application_gateway object already expired")
                }
            });

        m_sd_runtime->register_subscription_handler([weak_ptr_self](service_id_t service_id,
                                                                    instance_id_t instance_id,
                                                                    major_version_t major_version,
                                                                    eventgroup_id_t eventgroup_id,
                                                                    const endpoint_t& ipv4_endpoints,
                                                                    bool is_reboot_detected,
                                                                    bool is_subscribed,
                                                                    bool has_expired,
                                                                    bool is_subscribe_sent) {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                if (!is_subscribe_sent)
                {
                    weak_ptr_self_copy->on_failure_to_send_subscribe(service_id,
                                                                     instance_id,
                                                                     major_version,
                                                                     eventgroup_id);
                }
                else
                {
                    if ((is_subscribed) && (!has_expired))
                    {
                        // SUBSCRIBE ACK was received
                        weak_ptr_self_copy->on_rx_subscribe_ack(service_id,
                                                                instance_id,
                                                                major_version,
                                                                eventgroup_id,
                                                                ipv4_endpoints,
                                                                is_reboot_detected);
                    }
                    else if ((!is_subscribed) && (has_expired))
                    {
                        // SUBSCRIBE TTL has expired
                        weak_ptr_self_copy->on_expiry_tx_subscribe(service_id,
                                                                   instance_id,
                                                                   major_version,
                                                                   eventgroup_id);
                    }
                    else if ((!is_subscribed) && (!has_expired))
                    {
                        // SUBSCRIBE NACK was received
                        weak_ptr_self_copy->on_rx_subscribe_nack(service_id, instance_id, major_version, eventgroup_id);
                    }
                    else
                    {
                        LOG_TRACE("is_subscribed and has_expired cannot be both true")
                    }
                }
            }
            else
            {
                LOG_ERROR("could not proceed callback: application_gateway object already expired")
            }
        });

        m_sd_runtime->register_subscriber_handler(
            [weak_ptr_self](service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            eventgroup_id_t eventgroup_id,
                            const ara::core::Map<protocol_type, endpoint_t>& ipv4_endpoints,
                            bool is_initial_data,
                            bool is_subscribed,
                            bool is_expired,
                            bool is_suback_sent) {
                auto weak_ptr_self_copy = weak_ptr_self.lock();
                if (weak_ptr_self_copy)
                {
                    if ((is_subscribed) && (!is_expired) && (is_suback_sent))
                    {
                        weak_ptr_self_copy->on_rx_subscribe(service_id,
                                                            instance_id,
                                                            major_version,
                                                            eventgroup_id,
                                                            ipv4_endpoints,
                                                            is_initial_data);
                    }
                    else if ((!is_subscribed) && (!is_expired) && (is_suback_sent))
                    {
                        weak_ptr_self_copy->on_rx_unsubscribe(service_id,
                                                              instance_id,
                                                              major_version,
                                                              eventgroup_id,
                                                              ipv4_endpoints);
                    }
                    else if ((!is_subscribed) && (is_expired) && (is_suback_sent))
                    {
                        weak_ptr_self_copy->on_rx_unsubscribe(service_id,
                                                              instance_id,
                                                              major_version,
                                                              eventgroup_id,
                                                              ipv4_endpoints);
                    }
                    else if ((!is_subscribed) && (!is_expired) && (!is_suback_sent))
                    {
                        weak_ptr_self_copy->on_failure_to_send_subscribe_ack(service_id,
                                                                             instance_id,
                                                                             major_version,
                                                                             eventgroup_id,
                                                                             ipv4_endpoints);
                    }
                    else
                    {
                        LOG_TRACE("is_subscribed and has_expired cannot be both true")
                    }
                }
                else
                {
                    LOG_ERROR("could not proceed callback: application_gateway object already expired")
                }
            });

        m_sd_runtime->register_tcp_state_handler(
            [weak_ptr_self](service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            const ara::core::Map<protocol_type, endpoint_t>& ipv4_endpoints,
                            bool& is_connected) {
                auto weak_ptr_self_copy = weak_ptr_self.lock();
                if (weak_ptr_self_copy)
                {
                    weak_ptr_self_copy->on_rx_tcp_state_request(service_id,
                                                                instance_id,
                                                                major_version,
                                                                ipv4_endpoints,
                                                                is_connected);
                }
                else
                {
                    LOG_ERROR("could not proceed callback: application_gateway object already expired")
                }
            });
    }

    LOG_TRACE("END")
}

/**
 * \brief Starts the application_gateway, sd_runtime and the dispatch thread
 */
void application_gateway::start()
{
    LOG_TRACE("START")

    // Start thread for Message Handler Dispatch
    std::weak_ptr<thread_impl> dispatch_ptr{m_thr_pool.get_thread()};
    if (!dispatch_ptr.expired())
    {
        LOG_DEBUG("starting message handler Rx thread { app:" << m_apl_name << "}")
        auto weak_ptr_self = std::weak_ptr<application_gateway>(shared_from_this());
        dispatch_ptr.lock()->run([weak_ptr_self]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                weak_ptr_self_copy->dequeue_message();
            }
            else
            {
                LOG_ERROR("could not proceed message handler Rx thread: application_gateway object already expired")
            }
        });
    }
    else
    {
        LOG_ERROR("could not start message handler Rx thread : no available thread"
                  << "{ app:" << m_apl_name << "}")
    }

    // Start service_discovery_manager
    if (m_sd_runtime)
    {
        m_sd_runtime->start();
    }

    LOG_TRACE("END")
}

/**
 * \brief Stops thread for processing queues and stops further SOME/IP
 * processing for the application
 */
void application_gateway::stop()
{
    stop_handler = true;

    {
        std::unique_lock<std::mutex> lock(m_msg_handler_mutex);
        static_cast<void>(m_msg_handler_cv.wait_for(lock, std::chrono::milliseconds(100), [&]() {
            return (m_running_msg_handlers.value == 0U);
        }));
        lock.unlock();
    }

    {
        std::lock_guard<std::mutex> lock(m_dispatch_mutex);
        stop_dispatch = true;
    }
    m_dequeue_msg_cv.notify_one();
    m_enqueue_msg_cv.notify_all();
    m_handler_process_cv.notify_one();

    // If there are existing subscriptions stop threads and clear tx subscription map
    auto tx_subscribe_map = m_someip_map_handler.get_tx_subscribe_map();
    for (auto& tx_subscribe : tx_subscribe_map)
    {
        std::unique_lock<std::mutex> lock(tx_subscribe.second->m_retry_connect_mutex);
        if (tx_subscribe.second->retry_connect)
        {
            tx_subscribe.second->retry_connect = false;
            tx_subscribe.second->stopped       = true;
            lock.unlock();
            tx_subscribe.second->retry_connect_cv.notify_all();
        }
    }
    m_someip_map_handler.clear_tx_subscribe_map();
    if (nullptr != m_someip_handler)
    {
        static_cast<void>(m_someip_handler->stop());
    }

    // Stop service_discovery_manager
    if (m_sd_runtime)
    {
        m_sd_runtime->stop();
    }
}

/**
 * \brief Gets initial events from eventgroup
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \return vector of initial events
 */
ara::core::Vector<std::shared_ptr<message>> application_gateway::get_initial_events(service_id_t service_id,
                                                                                    instance_id_t instance_id,
                                                                                    major_version_t major,
                                                                                    eventgroup_id_t eventgroup_id) const
{
    LOG_TRACE("START")
    ara::core::Vector<std::shared_ptr<message>> initial_events;

    // get list of events from eventgroup
    std::shared_ptr<eventgroup_config_s> evtgrp_cfg{
        m_cfg_mgr.get_aa_services_eventgroup(service_id, instance_id, major, eventgroup_id)};

    if (nullptr != evtgrp_cfg)
    {
        // get events list and loop events
        for (const auto& event_id : evtgrp_cfg->events)
        {
            // get event info from config
            tx_route_event_ptr_t route_event = m_someip_map_handler.get_tx_route_event(service_id,
                                                                                       instance_id,
                                                                                       major,
                                                                                       event_id);
            if ((nullptr != route_event) && route_event->is_field && (route_event->payload.size() > 0U))
            {
                // create message for initial events
                ara::core::Vector<uint8_t> payload(route_event->payload.size());
                static_cast<void>(memcpy(payload.data(), route_event->payload.data(), route_event->payload.size()));
                std::shared_ptr<message> evt_msg = std::make_shared<message_impl>();

                evt_msg->set_service_id(service_id);
                evt_msg->set_instance_id(instance_id);
                evt_msg->set_event_id(event_id);
                length_t evt_len = static_cast<length_t>(payload.size());
                if (e_serializer::E_SOMEIP == route_event->serializer)
                {
                    evt_len = static_cast<length_t>(8U + payload.size());
                    evt_msg->set_session_id(route_event->session_id);
                    evt_msg->set_client_id(route_event->client_id);
                    evt_msg->set_message_type(e_message_type::NOTIFICATION);
                    evt_msg->set_protocol_version(static_cast<protocol_ver_t>(COM_PROTOCOL_VERSION));
                    evt_msg->set_interface_version(route_event->if_version);
                    evt_msg->set_return_code(e_return_code::E_OK);
                }
                evt_msg->set_length(evt_len);
                evt_msg->set_payload(std::move(payload));

                initial_events.emplace_back(std::move(evt_msg));
            }
        }
    }
    else
    {
        LOG_DEBUG("could not get Initial Events : eventgroup was not configured { eventgroup:"
                  << HEX_FORMAT(eventgroup_id) << "}")
    }

    return initial_events;
}

/**
 * \brief Sends initial events
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] initial_events Vector of initial events to be sent
 * \param[in] endpoints Event endpoints
 */
void application_gateway::send_initial_events(eventgroup_id_t eventgroup_id,
                                              ara::core::Vector<std::shared_ptr<message>>&& initial_events,
                                              const event_endpoint_s& endpoints) const
{
    LOG_TRACE("START")

    auto it{initial_events.begin()};
    while (it != initial_events.end())
    {
        // send message
        bool success = m_someip_handler->send_initial_event(*it, endpoints);
        if (success)
        {
            LOG_DEBUG("sent Initial Event { event:" << HEX_FORMAT((*it)->get_event_id())
                                                    << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
        }
        else
        {
            LOG_DEBUG("could not send Initial Event { event:" << HEX_FORMAT((*it)->get_event_id())
                                                              << "eventrgoup:" << HEX_FORMAT(eventgroup_id) << "}")
        }

        ++it;
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used for sending SOME/IP messages
 * \param[out] tx_msg Message to be sent
 * \return True if success, otherwise False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool application_gateway::send_message(std::shared_ptr<message> tx_msg) const
{
    LOG_TRACE("START")

    bool success = m_someip_handler->send_someip_msg(tx_msg);
    /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    LOG_DEBUG((success ? "sent SOMEIP message" : "could not send SOMEIP message"))

    LOG_TRACE("END")
    return success;
}

/**
 * \brief Invokes message handler after receiving valid SOME/IP message
 * \param[in] msg Message received
 * \param[in] serializer Serializer of the message
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::invoke_msg_handler(std::shared_ptr<message> msg, e_serializer serializer)
{
    LOG_TRACE("START")

    if (nullptr != msg)
    {
        message_handler_t handler;
        {
            std::pair<message_handler_t, bool> handler_pair = m_someip_map_handler
                                                                  .get_message_handler(msg->get_service_id(),
                                                                                       msg->get_instance_id(),
                                                                                       msg->get_method_id(),
                                                                                       msg->get_interface_version(),
                                                                                       serializer);

            handler = handler_pair.first;
        }

        if (nullptr != handler)
        {
#if !defined(UT_ENABLE) || UT_ENABLE == 0
            if (e_serializer::E_SOMEIP == serializer)
            {
                LOG_DEBUG("invoking message handler {" << msg << "}")
            }
            else
            {
                msg->set_message_type(e_message_type::NOTIFICATION);
                LOG_DEBUG("invoking message handler { [ event ] service:"
                          << HEX_FORMAT(msg->get_service_id()) << "instance:" << HEX_FORMAT(msg->get_instance_id())
                          << "event:" << HEX_FORMAT(msg->get_event_id()) << "length:" << msg->get_length()
                          << "payload size:" << msg->get_payload().size() << "}")
            }
#elif UT_ENABLE == 1
            std::stringstream ss;
            ss << std::this_thread::get_id();

            if (e_serializer::E_SOMEIP == serializer)
            {
                LOG_DEBUG("invoking message handler {" << msg << "thread id:" << ss.str() << "}")
            }
            else
            {
                msg->set_message_type(e_message_type::NOTIFICATION);
                LOG_DEBUG("invoking message handler { [ event ] service:"
                          << HEX_FORMAT(msg->get_service_id()) << "instance:" << HEX_FORMAT(msg->get_instance_id())
                          << "event:" << HEX_FORMAT(msg->get_event_id()) << "length:" << msg->get_length()
                          << "payload size:" << msg->get_payload().size() << "thread ID:" << ss.str() << "}")
            }
#endif
            if (!stop_handler)
            {
                handler(msg);
            }
            m_someip_map_handler.set_available_handler(msg->get_service_id(),
                                                       msg->get_instance_id(),
                                                       msg->get_method_id(),
                                                       msg->get_interface_version(),
                                                       serializer,
                                                       true);
            {
                std::lock_guard<std::mutex> process_handler_lock(m_handler_process_mutex);
                m_is_handler_processed.store(true, std::memory_order_release);
            }
            m_handler_process_cv.notify_one();
        }
        else
        {
            LOG_DEBUG("could not invoke message handler : message handler is not set")
        }
    }
    else
    {
        LOG_WARN("could not invoke message handler : message is null")
    }

    LOG_TRACE("END")
}

/**
 * \brief Helper function to send subscribe to all UNSUBSCRIBED state
 * based on service, instance and major version combination
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 */
void application_gateway::re_subscribe_all(service_id_t service_id, instance_id_t instance_id, major_version_t major)
{
    LOG_TRACE("START")

    auto tx_subscribe_map = m_someip_map_handler.get_tx_subscribe_map();
    for (auto& tx_subscribe : tx_subscribe_map)
    {
        if ((tx_subscribe.first.service != service_id) || (tx_subscribe.first.instance != instance_id)
            || (tx_subscribe.first.major != major))
        {
            continue;
        }

        if (tx_subscribe.second->state == e_subscriber_state::UNSUBSCRIBED)
        {
            subscribe(tx_subscribe.first.service,
                      tx_subscribe.first.instance,
                      tx_subscribe.first.major,
                      tx_subscribe.second->rx_event_list.begin()->first);
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used for sending find_service message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 */
void application_gateway::find_service(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major_version,
                                       minor_version_t minor_version) const
{
    LOG_TRACE("START")
    if (m_sd_runtime)
    {
        m_sd_runtime->find_service(service_id, instance_id, major_version, minor_version);
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used for sending stop find service message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 */
void application_gateway::stop_find_service(service_id_t service_id,
                                            instance_id_t instance_id,
                                            major_version_t major_version,
                                            minor_version_t minor_version) const
{
    LOG_TRACE("START")

    if (m_sd_runtime)
    {
        m_sd_runtime->stop_find_service(service_id, instance_id, major_version, minor_version);
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used for sending offer service message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 */
void application_gateway::offer_service(service_id_t service_id,
                                        instance_id_t instance_id,
                                        major_version_t major_version,
                                        minor_version_t minor_version)
{
    LOG_TRACE("START")

    std::shared_ptr<service_instance_config_s> config = m_cfg_mgr.get_service(e_config_app::AA,
                                                                              service_id,
                                                                              instance_id,
                                                                              major_version);

    if (nullptr != config)
    {
        if (!config->static_sd_enabled)
        {
            // Add to map
            m_someip_map_handler.add_tx_offer(service_id, instance_id, major_version, minor_version);
            add_rx_request_route(config);

            if (m_sd_runtime)
            {
                m_sd_runtime->offer_service(service_id, instance_id, major_version, minor_version);
            }
        }
    }
    else
    {
        LOG_DEBUG("could not send OfferService : service instance not found in services { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used for sending stop offer service message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 */
void application_gateway::stop_offer_service(service_id_t service_id,
                                             instance_id_t instance_id,
                                             major_version_t major_version,
                                             minor_version_t minor_version)
{
    LOG_TRACE("START")

    std::shared_ptr<service_instance_config_s> config = m_cfg_mgr.get_service(e_config_app::AA,
                                                                              service_id,
                                                                              instance_id,
                                                                              major_version);

    if (nullptr != config)
    {
        if (!config->static_sd_enabled)
        {
            ip_endpoint_t tcp_src = std::make_pair(config->src_addresses.front(), config->src_ports.tcp_port);

            // proceeds with stop offer, if offer is available
            if (m_someip_map_handler.get_tx_offer(service_id, instance_id, major_version))
            {
                m_someip_map_handler.del_tx_offer(service_id, instance_id, major_version, minor_version);
                del_rx_request_route(service_id, major_version, config);

                bool is_server_closed = false;

                //  if number of connected TCP clients is 0, close the server
                if (0 == m_someip_handler->get_client_count(tcp_src))
                {
                    // close Server
                    is_server_closed = m_someip_handler->close_server(tcp_src);
                }

                // if server was successfully closed, remove endpoint from map
                // else, endpoint is not deleted but, service-instance availability status is updated to false
                if (is_server_closed)
                {
                    // remove endpoint from connection-instance map
                    m_someip_handler->update_connection_instance(true,
                                                                 static_cast<int>(config->src_ports.tcp_port),
                                                                 config->src_addresses.front());
                }
                else
                {
                    m_someip_handler->stop_service_instance(tcp_src,
                                                            service_instance_t{service_id, instance_id, major_version});
                }

                // Delete in rx_subscribe map
                m_someip_map_handler.del_rx_subscribers(service_id, instance_id, major_version);

                if (m_sd_runtime)
                {
                    m_sd_runtime->stop_offer_service(service_id, instance_id, major_version, minor_version);
                }
            }
        }
    }
    else
    {
        LOG_DEBUG("could not send StopOfferService : service instance not found in services { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "}")
    }
    LOG_TRACE("END")
}

/**
 * \brief Function used for sending subscribe message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] event_id Event ID  of the service or service instance
 */
void application_gateway::subscribe(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major,
                                    event_id_t event_id)
{
    LOG_TRACE("START")

    std::shared_ptr<service_instance_config_s> r_service = m_cfg_mgr.get_required_service(e_config_app::AA,
                                                                                          service_id,
                                                                                          instance_id,
                                                                                          major);
    bool is_subscribe_error                              = true;
    bool is_service_available                            = false;
    tx_request_route_ptr_t route_event                   = nullptr;
    ara::core::String error_message                      = "";

    if (nullptr != r_service)
    {
        is_service_available = m_someip_map_handler.is_available(service_id, instance_id, major, ANY_MINOR);
    }
    else
    {
        error_message = "service-instance not found in required-services";
    }

    ara::core::Vector<eventgroup_id_t> eventgroup_id_list = m_cfg_mgr.get_req_services_eventgroup_id_list(service_id,
                                                                                                          instance_id,
                                                                                                          major,
                                                                                                          event_id);

    for (const auto& eventgroup_id : eventgroup_id_list)
    {
        if (is_service_available)
        {
            auto get_eventgroup = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

            if ((nullptr != get_eventgroup) && (e_subscriber_state::SUBSCRIBED == get_eventgroup->state))
            {
                is_subscribe_error = false;

                // add new event id in map
                static_cast<void>(
                    m_someip_map_handler
                        .add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event_id, get_eventgroup));

                // connection is assumed established as long as state is SUBSCRIBED
                notify_subscription_status(service_id, instance_id, eventgroup_id, major, event_id, true);
            }
            else
            {
                // initialize eventgroup information
                auto eventgroup_info         = std::make_shared<tx_subscribe_info>();
                eventgroup_info->state       = e_subscriber_state::PENDING;
                eventgroup_info->service_id  = service_id;
                eventgroup_info->instance_id = instance_id;
                eventgroup_info->major       = major;
                eventgroup_info->eventgroup  = eventgroup_id;

                // add eventgroup information in map
                static_cast<void>(
                    m_someip_map_handler
                        .add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event_id, eventgroup_info));

                // check if protocol is defined for eventgroup
                protocol_type transport_protocol = m_cfg_mgr.get_eventgroup_protocol(r_service, eventgroup_id, event_id);

                if (protocol_type::UNKNOWN != transport_protocol)
                {
                    // get routing information from received offer
                    route_event = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major);

                    // check if routing information is available
                    if (nullptr != route_event)
                    {
                        is_subscribe_error = false;

                        // Initialize subscribe endpoints
                        ara::core::Map<protocol_type, endpoint_t> endpoints;
                        initialize_subscribe_endpoints(transport_protocol, r_service, endpoints, eventgroup_info);

                        // [PRS_SOMEIP_00708]
                        // The TCP connection shall be opened by the client,
                        // when the first method call shall be transported
                        // or the client tries to receive the first notifications
                        bool connect_result = false;
                        connect_result      = m_someip_handler->init_connection(service_id,
                                                                           instance_id,
                                                                           major,
                                                                           *route_event,
                                                                           transport_protocol);

                        if (connect_result)
                        {
                            if (!r_service->static_sd_enabled)
                            {
                                if (m_sd_runtime)
                                {
                                    m_sd_runtime->subscribe(service_id, instance_id, major, eventgroup_id, endpoints);
                                }
                            }
                            else
                            {
                                eventgroup_info->state = e_subscriber_state::SUBSCRIBED;
                                notify_subscription_status(service_id, instance_id, eventgroup_id, major, event_id, true);
                            }
                        }
                        else
                        {
                            start_retry_connection(transport_protocol,
                                                   route_event,
                                                   eventgroup_info,
                                                   endpoints,
                                                   r_service->static_sd_enabled);
                        }
                    }
                    else
                    {
                        error_message = "routing information is not available";
                    }
                }
                else
                {
                    error_message = "transport protocol is not defined in configuration";
                }
            }
        }
        else
        {
            error_message = "service is unavailable";
        }

        if (is_subscribe_error)
        {
            LOG_DEBUG("could not proceed Subscribe"
                      << error_message << "{ service:" << HEX_FORMAT(service_id)
                      << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                      << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "event:" << HEX_FORMAT(event_id) << "}")
            notify_subscription_status(service_id, instance_id, eventgroup_id, major, event_id, false);
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used to initialize subscribe ipv4 endpoint options
 * \param[in] protocol_type Transport protocol to use
 * \param[in] r_service Required services configuration
 * \param[out] endpoints Endpoints to subscribe
 * \param[in] eventgroup_info contains eventgroup information
 */
/* RULECHECKER_comment(2, 3, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::initialize_subscribe_endpoints(protocol_type transport_protocol,
                                                         std::shared_ptr<service_instance_config_s> r_service,
                                                         ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                                         std::shared_ptr<tx_subscribe_info> eventgroup_info)
{
    LOG_TRACE("START")

    if (!r_service->static_sd_enabled)
    {
        uint32_t src_ip = someip_utility::convert_ipv4_address_from_string(r_service->src_addresses.front());
        if ((protocol_type::UDP_TCP == transport_protocol) || (protocol_type::TCP == transport_protocol))
        {
            eventgroup_info->endpoints.tcp.first  = r_service->src_addresses.front();
            eventgroup_info->endpoints.tcp.second = r_service->src_ports.tcp_port;
            static_cast<void>(
                endpoints.emplace(protocol_type::TCP, std::make_pair(src_ip, r_service->src_ports.tcp_port)));
        }

        if ((protocol_type::UDP_TCP == transport_protocol) || (protocol_type::UDP == transport_protocol))
        {
            eventgroup_info->endpoints.udp.first  = r_service->src_addresses.front();
            eventgroup_info->endpoints.udp.second = r_service->src_ports.udp_port;
            static_cast<void>(
                endpoints.emplace(protocol_type::UDP, std::make_pair(src_ip, r_service->src_ports.udp_port)));
        }
    }
    else
    {
        event_endpoint_s endpoints;
        endpoints.multicast = std::make_pair(r_service->static_sd_config.src_multicast_ip_addr.first,
                                             r_service->static_sd_config.src_multicast_ip_addr.second);
        endpoints.tcp       = std::make_pair(r_service->static_sd_config.src_ip_addr.ip_addr,
                                       r_service->static_sd_config.src_ip_addr.tcp_port);
        endpoints.udp       = std::make_pair(r_service->static_sd_config.src_ip_addr.ip_addr,
                                       r_service->static_sd_config.src_ip_addr.udp_port);

        eventgroup_info->endpoints = endpoints;
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used to start retry connect thread for subscribe
 * \param[in] protocol_type Transport protocol to use
 * \param[in] route_event    TCP/UDP information
 * \param[in] eventgroup_info contains eventgroup information
 * \param[in] endpoints Endpoints to subscribe
 * \param[in] static_sd_enabled if static is enabled then value is true,
 * otherwise false
 */
/* RULECHECKER_comment(2, 2, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::start_retry_connection(protocol_type transport_protocol,
                                                 tx_request_route_ptr_t route_event,
                                                 std::shared_ptr<tx_subscribe_info> eventgroup_info,
                                                 const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                                 bool static_sd_enabled)
{
    LOG_TRACE("START")
    auto eventgroup_cfg = m_cfg_mgr.get_required_eventgroup(e_config_app::AA,
                                                            eventgroup_info->service_id,
                                                            eventgroup_info->instance_id,
                                                            eventgroup_info->major,
                                                            eventgroup_info->eventgroup);
    std::unique_lock<std::mutex> lock(eventgroup_info->m_retry_connect_mutex);
    if ((!eventgroup_info->retry_connect) && (eventgroup_cfg != nullptr))
    {
        // for static, default value of subscribe_retry_max is INF
        // subscribe_retry_max is INF when it is not set
        // for dynamic, default value of subscribe_retry_max is 0
        bool is_retry_infinite = ((static_sd_enabled) && (!eventgroup_cfg->subscribe_retry_max.is_set));

        if ((is_retry_infinite) || (eventgroup_cfg->subscribe_retry_max.value > 0U))
        {
            std::weak_ptr<thread_impl> retry_connect_ptr{m_thr_pool.get_thread()};
            if (!retry_connect_ptr.expired())
            {
                eventgroup_info->retry_connect = true;
                lock.unlock();
                auto weak_ptr_self = std::weak_ptr<application_gateway>(shared_from_this());
                retry_connect_ptr.lock()->run([weak_ptr_self,
                                               transport_protocol,
                                               route_event,
                                               eventgroup_info,
                                               eventgroup_cfg,
                                               endpoints,
                                               is_retry_infinite,
                                               static_sd_enabled]() {
                    auto weak_ptr_self_copy = weak_ptr_self.lock();
                    if (weak_ptr_self_copy)
                    {
                        weak_ptr_self_copy->retry_connection(transport_protocol,
                                                             route_event,
                                                             eventgroup_info,
                                                             eventgroup_cfg,
                                                             endpoints,
                                                             is_retry_infinite,
                                                             static_sd_enabled);
                    }
                    else
                    {
                        LOG_ERROR("could not proceed retry Subscribe sequence: application_gateway "
                                  "object already "
                                  "expired")
                    }
                });
            }
            else
            {
                LOG_ERROR("could not start retry Subscribe sequence : all threads in use { service:"
                          << HEX_FORMAT(eventgroup_info->service_id) << "instance:"
                          << HEX_FORMAT(eventgroup_info->instance_id) << "major:" << HEX_FORMAT(eventgroup_info->major)
                          << "eventgroup:" << HEX_FORMAT(eventgroup_info->eventgroup))
            }
        }
    }
    LOG_TRACE("END")
}

/**
 * \brief Function used to establish static connect for subscribe
 * \param[in] protocol_type Transport protocol to use
 * \param[in] route_event    TCP/UDP information
 * \param[in] eventgroup_info contains eventgroup information
 * \param[in] eventgroup_cfg contains eventgroup configuration
 * \param[in] endpoints Endpoints to subscribe
 * \param[in] is_retry_infinite if subscribe retry max is INF then value is
 * \param[in] static_sd_enabled if static is enabled then true, otherwise false
 *
 */
/* RULECHECKER_comment(2, 3, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::retry_connection(protocol_type transport_protocol,
                                           tx_request_route_ptr_t route_event,
                                           std::shared_ptr<tx_subscribe_info> eventgroup_info,
                                           std::shared_ptr<eventgroup_config_s> eventgroup_cfg,
                                           const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                           bool is_retry_infinite,
                                           bool static_sd_enabled) const
{
    bool result   = false;
    uint8_t retry = 0U;

    uint32_t subscribe_delay    = eventgroup_cfg->subscribe_retry_delay.value;
    uint8_t subscribe_retry_max = eventgroup_cfg->subscribe_retry_max.value;

    if (is_retry_infinite)
    {
        subscribe_retry_max = D_UINT8_ONE;
    }

    /* RULECHECKER_comment(1, 9, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    LOG_DEBUG("starting retry connection"
              << "{ service:" << HEX_FORMAT(eventgroup_info->service_id) << "instance:"
              << HEX_FORMAT(eventgroup_info->instance_id) << "major:" << HEX_FORMAT(eventgroup_info->major)
              << "eventgroup:" << HEX_FORMAT(eventgroup_info->eventgroup) << "tcp_addr:"
              << eventgroup_info->endpoints.udp.first << "tcp_port:" << eventgroup_info->endpoints.tcp.second
              << "udp_addr:" << eventgroup_info->endpoints.udp.first
              << "udp_port:" << eventgroup_info->endpoints.udp.second << "max:" << subscribe_retry_max
              << "infinite:" << (is_retry_infinite ? "true" : "false") << "delay:" << subscribe_delay << "ms"
              << "}")

    while ((retry < subscribe_retry_max) && (!eventgroup_info->stopped))
    {
        std::unique_lock<std::mutex> lock(eventgroup_info->m_retry_connect_mutex);
        auto weak_ptr_eventgroup = std::weak_ptr<tx_subscribe_info>(eventgroup_info);
        static_cast<void>(eventgroup_info->retry_connect_cv
                              .wait_for(lock, std::chrono::milliseconds(subscribe_delay), [weak_ptr_eventgroup]() {
                                  auto weak_ptr_eventgroup_copy = weak_ptr_eventgroup.lock();
                                  bool ret                      = true;
                                  if (weak_ptr_eventgroup_copy)
                                  {
                                      ret = (weak_ptr_eventgroup_copy->stopped);
                                  }
                                  return ret;
                              }));

        if (!eventgroup_info->stopped)
        {
            lock.unlock();
            result = m_someip_handler->init_connection(eventgroup_info->service_id,
                                                       eventgroup_info->instance_id,
                                                       eventgroup_info->major,
                                                       *route_event,
                                                       transport_protocol);

            if (result)
            {
                break;
            }

            if (!is_retry_infinite)
            {
                retry++;
            }
        }
    }

    auto get_eventgroup = m_someip_map_handler.get_tx_subscribe(eventgroup_info->service_id,
                                                                eventgroup_info->instance_id,
                                                                eventgroup_info->eventgroup,
                                                                eventgroup_info->major);

    // call all registered event handlers in an eventgroup
    if (get_eventgroup != nullptr)
    {
        if (static_sd_enabled)
        {
            if (result)
            {
                get_eventgroup->state = e_subscriber_state::SUBSCRIBED;
            }

            for (auto& get_event : get_eventgroup->rx_event_list)
            {
                notify_subscription_status(get_eventgroup->service_id,
                                           get_eventgroup->instance_id,
                                           get_eventgroup->eventgroup,
                                           get_eventgroup->major,
                                           get_event.first,
                                           result);
            }
        }
        else
        {
            if (result)
            {
                if (m_sd_runtime)
                {
                    m_sd_runtime->subscribe(get_eventgroup->service_id,
                                            get_eventgroup->instance_id,
                                            get_eventgroup->major,
                                            get_eventgroup->eventgroup,
                                            endpoints);
                }
            }
            else
            {
                for (auto& get_event : get_eventgroup->rx_event_list)
                {
                    notify_subscription_status(get_eventgroup->service_id,
                                               get_eventgroup->instance_id,
                                               get_eventgroup->eventgroup,
                                               get_eventgroup->major,
                                               get_event.first,
                                               false);
                }
            }
        }
    }

    {
        std::lock_guard<std::mutex> lock(eventgroup_info->m_retry_connect_mutex);
        eventgroup_info->retry_connect = false;
    }
}

/**
 * \brief Function used for sending unsubscribe message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] event_id Event ID  of the service or service instance
 */
void application_gateway::unsubscribe(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major,
                                      event_id_t event_id)
{
    LOG_TRACE("START")

    std::shared_ptr<service_instance_config_s> r_service = m_cfg_mgr.get_required_service(e_config_app::AA,
                                                                                          service_id,
                                                                                          instance_id,
                                                                                          major);

    if (nullptr != r_service)
    {
        ara::core::Vector<eventgroup_id_t> eventgroup_id_list
            = m_cfg_mgr.get_req_services_eventgroup_id_list(service_id, instance_id, major, event_id);

        for (const auto& eventgroup_id : eventgroup_id_list)
        {
            std::shared_ptr<tx_subscribe_info> tx_subscribe = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                                                    instance_id,
                                                                                                    eventgroup_id,
                                                                                                    major);
            if (nullptr != tx_subscribe)
            {
                // Delete event in subscribe map
                if (0
                    == m_someip_map_handler
                           .del_event_in_tx_subscribe(service_id, instance_id, eventgroup_id, major, event_id))
                {
                    bool is_sent = false;
                    if (!r_service->static_sd_enabled)
                    {
                        // Notify SD to send Unsubscribe
                        ara::core::Map<protocol_type, endpoint_t> endpoints;

                        if ((!tx_subscribe->endpoints.tcp.first.empty()) && (0U != tx_subscribe->endpoints.tcp.second))
                        {
                            uint32_t src_ip = someip_utility::convert_ipv4_address_from_string(
                                tx_subscribe->endpoints.tcp.first);
                            uint16_t src_port = static_cast<uint16_t>(tx_subscribe->endpoints.tcp.second);
                            static_cast<void>(endpoints.emplace(protocol_type::TCP, std::make_pair(src_ip, src_port)));
                        }

                        if ((!tx_subscribe->endpoints.udp.first.empty()) && (0U != tx_subscribe->endpoints.udp.second))
                        {
                            uint32_t src_ip = someip_utility::convert_ipv4_address_from_string(
                                tx_subscribe->endpoints.udp.first);
                            uint16_t src_port = static_cast<uint16_t>(tx_subscribe->endpoints.udp.second);
                            static_cast<void>(endpoints.emplace(protocol_type::UDP, std::make_pair(src_ip, src_port)));
                        }

                        if (!endpoints.empty())
                        {
                            if (m_sd_runtime)
                            {
                                m_sd_runtime->unsubscribe(service_id, instance_id, major, eventgroup_id, endpoints);
                                is_sent = true;
                            }
                        }
                        else
                        {
                            LOG_DEBUG("could not send Unsubscribe : no endpoints set { service:"
                                      << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                                      << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id)
                                      << "event:" << HEX_FORMAT(event_id)
                                      << "tcp_addr:" << tx_subscribe->endpoints.tcp.first
                                      << "tcp_port:" << r_service->src_ports.tcp_port
                                      << "udp_addr:" << tx_subscribe->endpoints.udp.first
                                      << "udp_port:" << r_service->src_ports.udp_port << "}")
                        }
                    }

                    // stop existing threads
                    std::unique_lock<std::mutex> lock(tx_subscribe->m_retry_connect_mutex);
                    if (tx_subscribe->retry_connect)
                    {
                        tx_subscribe->retry_connect = false;
                        tx_subscribe->stopped       = true;
                        lock.unlock();
                        tx_subscribe->retry_connect_cv.notify_all();
                    }

                    if ((r_service->static_sd_enabled) || ((!r_service->static_sd_enabled) && (is_sent)))
                    {
                        m_someip_map_handler.del_tx_subscribe(service_id, instance_id, eventgroup_id, major);
                    }
                }
                else
                {
                    LOG_DEBUG("Eventgroup will not be deleted from map : Eventgroup has active subscription for other "
                              "events { service:"
                              << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                              << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id)
                              << "event:" << HEX_FORMAT(event_id) << "}")
                }
            }

            notify_subscription_status(service_id, instance_id, eventgroup_id, major, event_id, false);
        }
    }
    else
    {
        LOG_DEBUG("could not send Unsubscribe : service instance not found in required-services { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Invoked when a valid SOME/IP message is received
 * \param[in] msg Received message
 * \param[in] serializer Serializer of the message
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::on_message(std::shared_ptr<message> msg, e_serializer serializer)
{
    LOG_TRACE("START")
    if (msg != nullptr)
    {
        enqueue_message(std::move(msg), serializer);
    }
    else
    {
        LOG_DEBUG("could not process received message : message is null")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function to process reboot detected
 * \param[in] udp endpoint of reboot sender
 * \param[in] tcp endpoint of reboot sender
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 */
void application_gateway::on_reboot_detected(const ip_endpoint_sock_s& udp,
                                             const ip_endpoint_sock_s& tcp,
                                             service_id_t service_id,
                                             instance_id_t instance_id,
                                             major_version_t major_version,
                                             minor_version_t minor_version)
{
    LOG_TRACE("START")

    // get service instance that has same endpoint
    auto tx_request_map = m_someip_map_handler.get_tx_request_route_map();

    for (auto& tx_request : tx_request_map)
    {
        // skip if it does not match endpoint
        if ((tx_request.second->udp.dst != udp) || (tx_request.second->tcp.dst != tcp))
        {
            continue;
        }

        // skip if does not exist in JSON or service-instance is static
        std::shared_ptr<service_instance_config_s> config = m_cfg_mgr.get_required_service(e_config_app::AA,
                                                                                           tx_request.first.service,
                                                                                           tx_request.first.instance,
                                                                                           major_version);

        if ((nullptr == config) || (config->static_sd_enabled))
        {
            continue;
        }

        // Delete in rx_offer map other service-instances that has the same endpoint
        if ((tx_request.first.service != service_id) || (tx_request.first.instance != instance_id)
            || (tx_request.first.major != major_version))
        {
            m_someip_map_handler.del_rx_offer(service_id, instance_id, major_version, minor_version);

            notify_availability_status(service_id, instance_id, major_version, minor_version, false, false);
        }

        // set subscription status to UNSUBSCRIBED for all eventgroups
        m_someip_map_handler.set_tx_subscribers_status(tx_request.first.service,
                                                       tx_request.first.instance,
                                                       tx_request.first.major,
                                                       e_subscriber_state::UNSUBSCRIBED);

        // Delete in tx_method map to close connections
        del_tx_request_route(tx_request.first.service, tx_request.first.instance, tx_request.first.major);
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used for registering availability handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] any_flag Flag indicated whether minor version of FindService is minor version or ANY
 * \param[in] handler function to be called when service is available
 */
void application_gateway::register_availability_handler(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        major_version_t major,
                                                        minor_version_t minor,
                                                        bool any_flag,
                                                        const availability_handler_t& handler) const
{
    LOG_TRACE("START")

    if (service_id == ANY_SERVICE)
    {
        LOG_ERROR("Does not support FindService of Service ID = 0xFFFF")
    }

    minor_version_t minor_ver = minor;
    if (any_flag == true)
    {
        minor_ver = ANY_MINOR;
    }

    // Add availability handler
    m_someip_map_handler.add_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    rx_offer_map_t rx_offer_map = m_someip_map_handler.get_rx_offer_map(service_id, instance_id, major, minor_ver);
    if (!rx_offer_map.empty())
    {
        if (!stop_handler)
        {
            for (auto& rx_offer : rx_offer_map)
            {
                // Service is already available; invoke handler
                LOG_DEBUG("invoking availability handler { service:"
                          << HEX_FORMAT(rx_offer.first.service) << "instance:" << HEX_FORMAT(rx_offer.first.instance)
                          << "major:" << HEX_FORMAT(rx_offer.first.major)
                          << "minor:" << HEX_FORMAT(rx_offer.second.minor) << "available: true expired: false }")
                if (handler != nullptr)
                {
                    handler(rx_offer.first.service,
                            rx_offer.first.instance,
                            rx_offer.first.major,
                            rx_offer.second.minor,
                            true,
                            false);
                }
            }
        }
    }
    else
    {
        // Get required services from config
        service_instance_map_t r_services = m_cfg_mgr.get_required_services(e_config_app::AA);

        // Check if all required services are available
        bool svc_exists = false;
        for (const auto& r_service : r_services)
        {
            if ((r_service.second->service_id == service_id)
                && ((r_service.second->instance_id == instance_id) || (r_service.second->instance_id == ANY_INSTANCE)
                    || (instance_id == ANY_INSTANCE))
                && ((r_service.second->major_version.value == major)
                    || (r_service.second->major_version.value == ANY_MAJOR) || (major == ANY_MAJOR))
                && ((r_service.second->minor_version.value == minor)
                    || (r_service.second->minor_version.value == ANY_MINOR) || (minor == ANY_MINOR)))
            {
                svc_exists = true;
                break;
            }
        }

        if (svc_exists == true)
        {
            find_service(service_id, instance_id, major, minor_ver);
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used for unregistering availability handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] any_flag Flag indicated whether minor version of FindService is minor version or ANY
 */
void application_gateway::unregister_availability_handler(service_id_t service_id,
                                                          instance_id_t instance_id,
                                                          major_version_t major,
                                                          minor_version_t minor,
                                                          bool any_flag) const
{
    LOG_TRACE("START")

    minor_version_t minor_ver = minor;
    if (any_flag == true)
    {
        minor_ver = ANY_MINOR;
    }

    stop_find_service(service_id, instance_id, major, minor_ver);
    m_someip_map_handler.del_availability_handler(service_id, instance_id, major, minor, any_flag);

    LOG_TRACE("END")
}

/**
 * \brief Function used for registering subscription handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] event Event ID  of the service or service instance
 * \param[in] handler function to be called when subscriptionstate is available
 */
void application_gateway::register_subscriptionstate_handler(service_id_t service_id,
                                                             instance_id_t instance_id,
                                                             major_version_t major,
                                                             event_id_t event,
                                                             const sub_state_handler_t& handler)
{
    ara::core::Vector<eventgroup_id_t> eventgroup_id_list = m_cfg_mgr.get_req_services_eventgroup_id_list(service_id,
                                                                                                          instance_id,
                                                                                                          major,
                                                                                                          event);

    for (const auto& eventgroup_id : eventgroup_id_list)
    {
        m_someip_map_handler.add_subscriptionstate_handler(service_id, instance_id, major, eventgroup_id, event, handler);
    }
}

/**
 * \brief Function used for unregistering subscription handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] event Event ID  of the service or service instance
 */
void application_gateway::unregister_subscriptionstate_handler(service_id_t service_id,
                                                               instance_id_t instance_id,
                                                               major_version_t major,
                                                               event_id_t event)
{
    ara::core::Vector<eventgroup_id_t> eventgroup_id_list = m_cfg_mgr.get_req_services_eventgroup_id_list(service_id,
                                                                                                          instance_id,
                                                                                                          major,
                                                                                                          event);

    for (const auto& eventgroup_id : eventgroup_id_list)
    {
        m_someip_map_handler.del_subscriptionstate_handler(service_id, instance_id, major, eventgroup_id, event);
    }
}

/**
 * \brief Function used for registering message handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] method_id Method ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] handler function to be called when message with the same method ID
 * is received
 */
void application_gateway::register_message_handler(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   method_id_t method_id,
                                                   major_version_t major,
                                                   const message_handler_t& handler)
{
    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major, handler);
}

/**
 * \brief Function used for unregistering message handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] method_id Method ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 */
void application_gateway::unregister_message_handler(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     method_id_t method_id,
                                                     major_version_t major)
{
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major);
}

/**
 * \brief Function used to check if service instance is available
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 */
bool application_gateway::is_available(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       minor_version_t minor)
{
    return m_someip_map_handler.is_available(service_id, instance_id, major, minor);
}

/**
 * \brief Function used to get all available service instances
 * \param[out] instances list of service instances
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::get_available_instances(std::shared_ptr<available_instance_map_t> instances)
{
    m_someip_map_handler.get_available_instances(instances);
}

/**
 * \brief Function used to notify availability status
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 * \param[in] is_available True if available, otherwise False
 * \param[in] has_expired True if expired, otherwise False
 */
void application_gateway::notify_availability_status(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major_version,
                                                     minor_version_t minor_version,
                                                     bool is_available,
                                                     bool has_expired) const
{
    LOG_TRACE("START")

    ara::core::Vector<availability_handler_t> handler_vec
        = m_someip_map_handler.get_availability_handler(service_id, instance_id, major_version, minor_version);

    if (!handler_vec.empty())
    {
        if (!stop_handler)
        {
            for (auto& handler : handler_vec)
            {
                /* RULECHECKER_comment(1, 5, check_conditional_as_sub_expression, "since this is not sub expression", false) */
                LOG_DEBUG("invoking availability handler { service:"
                          << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                          << "major:" << HEX_FORMAT(major_version) << "minor:" << HEX_FORMAT(minor_version)
                          << "available:" << (is_available ? "true" : "false")
                          << "expired:" << (has_expired ? "true" : "false") << "}")
                handler(service_id,
                        instance_id,
                        major_version,
                        minor_version,
                        is_available, // is_available
                        has_expired); // ttl_expiration
                break;
            }
        }
    }
    else
    {
        LOG_DEBUG("could not invoke availability handler : availability handler is not set { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used to notify subscription status
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] event_id Event ID  of the service or service instance
 * \param[in] is_subscribed True if subscribed, otherwise False
 */
void application_gateway::notify_subscription_status(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     eventgroup_id_t eventgroup_id,
                                                     major_version_t major,
                                                     event_id_t event_id,
                                                     bool is_subscribed) const
{
    sub_state_handler_t handler = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                                     instance_id,
                                                                                     major,
                                                                                     eventgroup_id,
                                                                                     event_id);

    if ((handler != nullptr) && (!stop_handler))
    {
        handler(service_id, instance_id, major, event_id, is_subscribed);
    }
}

/**
 * \brief Function used to process expired find service
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 * \param[in] is_available True if service is available, otherwise False
 * \param[in] has_expired True if expired, otherwise False
 */
void application_gateway::on_expiry_find_service(service_id_t service_id,
                                                 instance_id_t instance_id,
                                                 major_version_t major_version,
                                                 minor_version_t minor_version,
                                                 bool is_available,
                                                 bool has_expired) const
{
    LOG_TRACE("START")
    notify_availability_status(service_id, instance_id, major_version, minor_version, is_available, has_expired);
    LOG_TRACE("END")
}

/**
 * \brief Function used to process received offer service
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 * \param[in] is_reboot_detected True if reboot is detected, otherwise False
 * \param[in] ipv4_endpoints IPv4 endpoints
 */
void application_gateway::on_rx_offer_service(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major_version,
                                              minor_version_t minor_version,
                                              bool is_reboot_detected,
                                              const ara::core::Map<protocol_type, endpoint_t>& ipv4_endpoints)
{
    LOG_TRACE("START")

    std::shared_ptr<ip_endpoint_sock_s> tcp_dst = std::make_shared<ip_endpoint_sock_s>();
    std::shared_ptr<ip_endpoint_sock_s> udp_dst = std::make_shared<ip_endpoint_sock_s>();

    for (const auto& endpoint : ipv4_endpoints)
    {
        if (endpoint.first == protocol_type::TCP)
        {
            tcp_dst->addr = someip_utility::convert_ipv4_addr_to_string(endpoint.second.first);
            tcp_dst->port = endpoint.second.second;
        }
        else if (endpoint.first == protocol_type::UDP)
        {
            udp_dst->addr = someip_utility::convert_ipv4_addr_to_string(endpoint.second.first);
            udp_dst->port = endpoint.second.second;
        }
        // else, invalid protocol
    }

    if (is_reboot_detected)
    {
        on_reboot_detected(*udp_dst, *tcp_dst, service_id, instance_id, major_version, minor_version);
    }

    std::shared_ptr<service_instance_config_s> config = m_cfg_mgr.get_required_service(e_config_app::AA,
                                                                                       service_id,
                                                                                       instance_id,
                                                                                       major_version);

    if (nullptr != config)
    {
        // Add to rx_offer map
        m_someip_map_handler.add_rx_offer(service_id, instance_id, major_version, minor_version);

        // Add to tx_method_route map
        add_tx_request_route(config, std::move(tcp_dst), std::move(udp_dst));
        notify_availability_status(service_id, instance_id, major_version, minor_version, true, false);
    }
    else
    {
        LOG_DEBUG("could not receive OfferService : service instance not found in services { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "}")
    }

    // [PRS_SOMEIPSD_00704]
    // Reasons to send re-subscription:
    // client is currently not subscribed to the Eventgroup
    // client has seen a link-down/up after the last Subscribe Eventgroup entry
    // client has not received SUBACK
    // client has detected a reboot of the server of this Services
    re_subscribe_all(service_id, instance_id, major_version);

    LOG_TRACE("END")
}

/**
 * \brief Function used to process received stop offer service
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 */
void application_gateway::on_rx_stop_offer_service(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major_version,
                                                   minor_version_t minor_version) const
{
    LOG_TRACE("START")
    // Delete in rx_offer map
    m_someip_map_handler.del_rx_offer(service_id, instance_id, major_version, minor_version);

    // set subscription status to UNSUBSCRIBED for all eventgroups
    m_someip_map_handler.set_tx_subscribers_status(service_id,
                                                   instance_id,
                                                   major_version,
                                                   e_subscriber_state::UNSUBSCRIBED);

    // Delete in tx_method map
    del_tx_request_route(service_id, instance_id, major_version);
    notify_availability_status(service_id, instance_id, major_version, minor_version, false, false);

    eventgroup_event_list_pair_t eventgroup_event_list
        = m_someip_map_handler.get_tx_eventgroup_event_list_pair(service_id, instance_id, major_version);

    for (auto& get_eventgroup_event_list : eventgroup_event_list)
    {
        for (auto& get_event : get_eventgroup_event_list.second)
        {
            notify_subscription_status(service_id,
                                       instance_id,
                                       get_eventgroup_event_list.first,
                                       major_version,
                                       get_event,
                                       false);
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used to process received expired offer service
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 */
void application_gateway::on_expiry_offer_service(service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major_version,
                                                  minor_version_t minor_version) const
{
    LOG_TRACE("START")
    // Delete in rx_offer map
    m_someip_map_handler.del_rx_offer(service_id, instance_id, major_version, minor_version);

    // set subscription status to UNSUBSCRIBED for all eventgroups
    m_someip_map_handler.set_tx_subscribers_status(service_id,
                                                   instance_id,
                                                   major_version,
                                                   e_subscriber_state::UNSUBSCRIBED);

    // Delete in tx_method map
    del_tx_request_route(service_id, instance_id, major_version);
    notify_availability_status(service_id, instance_id, major_version, minor_version, false, true);

    eventgroup_event_list_pair_t eventgroup_event_list
        = m_someip_map_handler.get_tx_eventgroup_event_list_pair(service_id, instance_id, major_version);

    for (auto& get_eventgroup_event_list : eventgroup_event_list)
    {
        for (auto& get_event : get_eventgroup_event_list.second)
        {
            notify_subscription_status(service_id,
                                       instance_id,
                                       get_eventgroup_event_list.first,
                                       major_version,
                                       get_event,
                                       false);
        }
    }
    LOG_TRACE("END")
}

/**
 * \brief Callback function invoked when SubscribeAck is received
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] eventgroup_id Unique identifier of the Eventgroup
 * \param[in] mcast_endpoint Multicast endpoint
 * \param[in] is_reboot_detected Flag to determine if reboot was detected
 */
void application_gateway::on_rx_subscribe_ack(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major_version,
                                              eventgroup_id_t eventgroup_id,
                                              const endpoint_t& mcast_endpoint,
                                              bool is_reboot_detected) const
{
    LOG_TRACE("START")
    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major_version);

    if (event_info != nullptr)
    {
        if (e_subscriber_state::SUBSCRIBED != event_info->state)
        {
            // Update status of client in map for that eventgroup
            event_info->state = e_subscriber_state::SUBSCRIBED;

            event_info->endpoints.multicast.first  = someip_utility::convert_ipv4_addr_to_string(mcast_endpoint.first);
            event_info->endpoints.multicast.second = mcast_endpoint.second;

            if ((!event_info->endpoints.multicast.first.empty()) && (0U != event_info->endpoints.multicast.second))
            {
                static_cast<void>(
                    m_someip_handler->init_multicast(event_info->service_id,
                                                     event_info->instance_id,
                                                     major_version,
                                                     event_info->endpoints.udp.first,
                                                     static_cast<int>(event_info->endpoints.udp.second),
                                                     event_info->endpoints.multicast.first,
                                                     static_cast<int>(event_info->endpoints.multicast.second)));
            }
            else
            {
                LOG_DEBUG("could not join multicast group : multicast endpoint not configured")
            }

            for (auto& get_event : event_info->rx_event_list)
            {
                notify_subscription_status(event_info->service_id,
                                           event_info->instance_id,
                                           event_info->eventgroup,
                                           event_info->major,
                                           get_event.first,
                                           true);

                // Process saved initial event
                m_someip_handler->process_initial_event_msg(event_info->service_id,
                                                            event_info->instance_id,
                                                            event_info->major,
                                                            event_info->eventgroup,
                                                            get_event.first);

                event_id_t key = get_event.first;
                event_info->rx_event_list[key].reset();
                event_info->rx_event_list[key] = nullptr;
            }
        }
        if (is_reboot_detected)
        {
            event_info->state = e_subscriber_state::UNSUBSCRIBED;
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used to process received subscribe NACK
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] eventgroup_id Unique identifier of the Eventgroup
 */
void application_gateway::on_rx_subscribe_nack(service_id_t service_id,
                                               instance_id_t instance_id,
                                               major_version_t major_version,
                                               eventgroup_id_t eventgroup_id) const
{
    LOG_TRACE("START")
    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major_version);

    if (event_info != nullptr)
    {
        if (e_subscriber_state::PENDING == event_info->state)
        {
            // Delete eventgroup in subscribe map in client side
            m_someip_map_handler.del_tx_subscribe(service_id, instance_id, eventgroup_id, major_version);

            for (auto& get_event : event_info->rx_event_list)
            {
                notify_subscription_status(service_id, instance_id, eventgroup_id, major_version, get_event.first, false);
            }
        }

        // Send Magic Cookie if TCP is configured
        tx_request_route_ptr_t route = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major_version);
        if (route != nullptr)
        {
            if ((!route->tcp.src.addr.empty()) && (route->tcp.src.port > 0U) && (!route->tcp.dst.addr.empty())
                && (route->tcp.dst.port > 0U))
            {
                static_cast<void>(
                    m_someip_handler->send_magic_cookie(std::make_pair(route->tcp.src.addr, route->tcp.src.port),
                                                        std::make_pair(route->tcp.dst.addr, route->tcp.dst.port)));
            }
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Callback function invoked when Subscribe TTL expires
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] eventgroup_id Unique identifier of the Eventgroup
 */
void application_gateway::on_expiry_tx_subscribe(service_id_t service_id,
                                                 instance_id_t instance_id,
                                                 major_version_t major_version,
                                                 eventgroup_id_t eventgroup_id) const
{
    LOG_TRACE("START")

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major_version);

    if (event_info != nullptr)
    {
        // Update status of client in map for that eventgroup
        event_info->state = e_subscriber_state::UNSUBSCRIBED;

        for (auto& get_event : event_info->rx_event_list)
        {
            event_id_t key = get_event.first;
            event_info->rx_event_list[key].reset();
            event_info->rx_event_list[key] = nullptr;
            notify_subscription_status(event_info->service_id,
                                       event_info->instance_id,
                                       event_info->eventgroup,
                                       event_info->major,
                                       get_event.first,
                                       false);
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Callback function invoked when sending of Subscribe fails
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] eventgroup_id Unique identifier of the Eventgroup
 */
void application_gateway::on_failure_to_send_subscribe(service_id_t service_id,
                                                       instance_id_t instance_id,
                                                       major_version_t major_version,
                                                       eventgroup_id_t eventgroup_id) const
{
    LOG_TRACE("START")

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major_version);

    if (event_info != nullptr)
    {
        // Update status of client in map for that eventgroup
        event_info->state = e_subscriber_state::UNSUBSCRIBED;

        for (auto& get_event : event_info->rx_event_list)
        {
            event_id_t key = get_event.first;
            event_info->rx_event_list[key].reset();
            event_info->rx_event_list[key] = nullptr;
            notify_subscription_status(event_info->service_id,
                                       event_info->instance_id,
                                       event_info->eventgroup,
                                       event_info->major,
                                       get_event.first,
                                       false);
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used to process subscribe ack message sent failed
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] ipv4_endpoints IPv4 endpoints
 */
void application_gateway::on_failure_to_send_subscribe_ack(
    service_id_t service_id,
    instance_id_t instance_id,
    major_version_t major_version,
    eventgroup_id_t eventgroup_id,
    const ara::core::Map<protocol_type, endpoint_t>& ipv4_endpoints) const
{
    LOG_TRACE("START")

    event_endpoint_s endpoints;

    std::shared_ptr<eventgroup_config_s> srv_eventgroup_cfg = m_cfg_mgr.get_services_eventgroup(e_config_app::AA,
                                                                                                service_id,
                                                                                                instance_id,
                                                                                                major_version,
                                                                                                eventgroup_id);

    if (nullptr != srv_eventgroup_cfg)
    {
        endpoints.multicast.first  = srv_eventgroup_cfg->multicast_endpoint.first;
        endpoints.multicast.second = srv_eventgroup_cfg->multicast_endpoint.second;
    }

    if (!ipv4_endpoints.empty())
    {
        for (auto& ep : ipv4_endpoints)
        {
            if (ep.first == protocol_type::TCP)
            {
                endpoints.tcp.first  = someip_utility::convert_ipv4_addr_to_string(ep.second.first);
                endpoints.tcp.second = ep.second.second;
            }
            else if (ep.first == protocol_type::UDP)
            {
                endpoints.udp.first  = someip_utility::convert_ipv4_addr_to_string(ep.second.first);
                endpoints.udp.second = ep.second.second;
            }
        }

        // Remove client in eventgroup subscribe map
        m_someip_map_handler.del_rx_subscribe(service_id, instance_id, eventgroup_id, major_version, endpoints);
    }
    else
    {
        LOG_DEBUG("could not process received Subscribe fail message : no "
                  "endpoints set { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "major:" << HEX_FORMAT(major_version) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used to process subscribe message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] ipv4_endpoints IPv4 endpoints
 * \param[in] counter subscriber count
 * \param[in] is_initial_data true if need to send initial events, otherwise false
 */
void application_gateway::on_rx_subscribe(service_id_t service_id,
                                          instance_id_t instance_id,
                                          major_version_t major_version,
                                          eventgroup_id_t eventgroup_id,
                                          const ara::core::Map<protocol_type, endpoint_t>& ipv4_endpoints,
                                          bool is_initial_data) const
{
    LOG_TRACE("START")

    event_endpoint_s endpoints;

    std::shared_ptr<eventgroup_config_s> srv_eventgroup_cfg = m_cfg_mgr.get_services_eventgroup(e_config_app::AA,
                                                                                                service_id,
                                                                                                instance_id,
                                                                                                major_version,
                                                                                                eventgroup_id);

    if (nullptr != srv_eventgroup_cfg)
    {
        endpoints.multicast.first  = srv_eventgroup_cfg->multicast_endpoint.first;
        endpoints.multicast.second = srv_eventgroup_cfg->multicast_endpoint.second;
    }

    if (!ipv4_endpoints.empty())
    {
        for (auto& ep : ipv4_endpoints)
        {
            if (ep.first == protocol_type::TCP)
            {
                endpoints.tcp.first  = someip_utility::convert_ipv4_addr_to_string(ep.second.first);
                endpoints.tcp.second = ep.second.second;
            }
            else if (ep.first == protocol_type::UDP)
            {
                endpoints.udp.first  = someip_utility::convert_ipv4_addr_to_string(ep.second.first);
                endpoints.udp.second = ep.second.second;
            }
        }
        bool service_offered = m_someip_map_handler.get_tx_offer(service_id, instance_id, major_version);
        if (service_offered)
        {
            m_someip_map_handler
                .add_rx_subscribe(service_id, instance_id, eventgroup_id, major_version, endpoints, is_initial_data);
            if (is_initial_data)
            {
                ara::core::Vector<std::shared_ptr<message>> initial_events{
                    get_initial_events(service_id, instance_id, major_version, eventgroup_id)};

                if (initial_events.size() > 0U)
                {
                    LOG_DEBUG("Initial Events :" << initial_events.size()
                                                 << "event(s) { eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
                    send_initial_events(eventgroup_id, std::move(initial_events), endpoints);
                }
                else
                {
                    LOG_DEBUG("No initial events { "
                              << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
                }
            }
        }
    }
    else
    {
        LOG_DEBUG("could not process received Subscribe message : no endpoints set "
                  "{ service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_version) << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used to process unsubscribe message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] ipv4_endpoints IPv4 endpoints
 */
void application_gateway::on_rx_unsubscribe(service_id_t service_id,
                                            instance_id_t instance_id,
                                            major_version_t major_version,
                                            eventgroup_id_t eventgroup_id,
                                            const ara::core::Map<protocol_type, endpoint_t>& ipv4_endpoints) const
{
    LOG_TRACE("START")

    event_endpoint_s endpoints;

    std::shared_ptr<eventgroup_config_s> srv_eventgroup_cfg = m_cfg_mgr.get_services_eventgroup(e_config_app::AA,
                                                                                                service_id,
                                                                                                instance_id,
                                                                                                major_version,
                                                                                                eventgroup_id);

    if (nullptr != srv_eventgroup_cfg)
    {
        endpoints.multicast.first  = srv_eventgroup_cfg->multicast_endpoint.first;
        endpoints.multicast.second = srv_eventgroup_cfg->multicast_endpoint.second;
    }

    if (!ipv4_endpoints.empty())
    {
        for (auto& ep : ipv4_endpoints)
        {
            if (ep.first == protocol_type::TCP)
            {
                endpoints.tcp.first  = someip_utility::convert_ipv4_addr_to_string(ep.second.first);
                endpoints.tcp.second = ep.second.second;
            }
            else if (ep.first == protocol_type::UDP)
            {
                endpoints.udp.first  = someip_utility::convert_ipv4_addr_to_string(ep.second.first);
                endpoints.udp.second = ep.second.second;
            }
        }

        // Remove client in eventgroup subscribe map
        m_someip_map_handler.del_rx_subscribe(service_id, instance_id, eventgroup_id, major_version, endpoints);
    }
    else
    {
        LOG_DEBUG("could not process received Unsubscribe message : no endpoints "
                  "set { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "major:" << HEX_FORMAT(major_version) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used to add request route information (Tx) in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[out] config configuration values
 * \param[out] tcp_dst TCP destination endpoints
 * \param[out] udp_dst UDP destination endpoints
 */
/* RULECHECKER_comment(1, 3, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::add_tx_request_route(std::shared_ptr<service_instance_config_s> config,
                                               std::shared_ptr<ip_endpoint_sock_s> tcp_dst,
                                               std::shared_ptr<ip_endpoint_sock_s> udp_dst) const
{
    LOG_TRACE("START")

    tx_request_route_ptr_t route = std::make_shared<tx_request_route_s>();
    set_tx_route_info(config, route, tcp_dst, udp_dst);
    set_tx_methods(config, route);
    route->minor = config->minor_version.value;

    // Add route info only if either TCP or UDP port is configured
    if (((!route->tcp.src.addr.empty()) && (0U < route->tcp.src.port) && (!route->tcp.dst.addr.empty())
         && (0U < route->tcp.dst.port))
        || ((!route->udp.src.addr.empty()) && (0U < route->udp.src.port) && (!route->udp.dst.addr.empty())
            && (0U < route->udp.dst.port)))
    {
        m_someip_map_handler.add_tx_request_route(config->service_id,
                                                  config->instance_id,
                                                  config->major_version.value,
                                                  route);

        if (config->static_sd_enabled
            && (!config->static_sd_config.src_multicast_ip_addr.first.empty()
                && (config->static_sd_config.src_multicast_ip_addr.second != 0U)))
        {
            // Initialize connection if static SD is enabled
            static_cast<void>(
                m_someip_handler->init_multicast(config->service_id,
                                                 config->instance_id,
                                                 config->major_version.value,
                                                 config->static_sd_config.src_ip_addr.ip_addr,
                                                 static_cast<int>(config->static_sd_config.src_ip_addr.udp_port),
                                                 config->static_sd_config.src_multicast_ip_addr.first,
                                                 static_cast<int>(
                                                     config->static_sd_config.src_multicast_ip_addr.second)));
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used to delete request route information (Tx) in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 */
void application_gateway::del_tx_request_route(service_id_t service_id, instance_id_t instance_id, major_version_t major)
{
    LOG_TRACE("START")
    m_someip_map_handler.del_tx_request_route(service_id, instance_id, major);
    LOG_TRACE("END")
}

/**
 * \brief Function used to add request route information (Rx) in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[out] config configuration values
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::add_rx_request_route(std::shared_ptr<service_instance_config_s> config)
{
    LOG_TRACE("START")

    ip_endpoint_sock_s tcp_src;
    ip_endpoint_sock_s udp_src;

    rx_request_route_ptr_t tcp_route = std::make_shared<rx_request_route_s>();
    rx_request_route_ptr_t udp_route = std::make_shared<rx_request_route_s>();
    set_rx_route_info(config, tcp_src, udp_src);
    set_rx_methods(config, tcp_route, udp_route);
    // Add TCP route info
    if (nullptr != tcp_route)
    {
        tcp_route->is_server = true;
        tcp_route->instance  = config->instance_id;
        tcp_route->minor     = config->minor_version.value;
        m_someip_map_handler.add_rx_request_route(tcp_src,
                                                  true,
                                                  config->service_id,
                                                  config->major_version.value,
                                                  tcp_route);
    }

    // Add UDP route info
    if (nullptr != udp_route)
    {
        udp_route->is_server = true;
        udp_route->instance  = config->instance_id;
        udp_route->minor     = config->minor_version.value;
        m_someip_map_handler.add_rx_request_route(udp_src,
                                                  false,
                                                  config->service_id,
                                                  config->major_version.value,
                                                  udp_route);
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used to delete request route information (Rx) in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[out] config configuration values
 */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::del_rx_request_route(service_id_t service_id,
                                               major_version_t major,
                                               std::shared_ptr<service_instance_config_s> config)
{
    LOG_TRACE("START")

    // Delete UDP route
    if (0U != config->src_ports.udp_port)
    {
        ip_endpoint_sock_s src;
        src.addr = config->src_addresses.front();
        src.port = config->src_ports.udp_port;
        m_someip_map_handler.del_rx_request_route(src, false, service_id, major);
    }

    // Delete TCP route
    if (0U != config->src_ports.tcp_port)
    {
        ip_endpoint_sock_s src;
        src.addr = config->src_addresses.front(), src.port = config->src_ports.tcp_port;
        m_someip_map_handler.del_rx_request_route(src, true, service_id, major);
    }

    LOG_TRACE("END")
}

/**
 * \brief Function invoked when request route information (Tx) is updated in the map
 * \param[in] key service instance information
 * \param[in] route endpoint information
 * \param[in] state map entry state
 */
/* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::on_update_tx_request_route(tx_route_key_s key,
                                                     tx_request_route_ptr_t route,
                                                     e_map_entry_state state) const
{
    LOG_TRACE("START")

    if (e_map_entry_state::E_ADDED == state)
    {
        // [PRS_SOMEIP_00708]
        // The TCP connection shall be opened by the client,
        // when the first method call shall be transported
        // or the client tries to receive the first notifications

        // Note: Also applied to UDP
    }
    else
    {
        // Close TCP source addr and port
        if ((0 != route->tcp.src.addr.compare("")) && (0U != route->tcp.src.port))
        {
            static_cast<void>(m_someip_handler->close_connection(true,
                                                                 route->tcp.src.addr,
                                                                 static_cast<int>(route->tcp.src.port),
                                                                 key.service,
                                                                 key.instance,
                                                                 key.major));
        }

        // Close UDP source addr and port
        if ((0 != route->udp.src.addr.compare("")) && (0U != route->udp.src.port))
        {
            static_cast<void>(m_someip_handler->close_connection(false,
                                                                 route->udp.src.addr,
                                                                 static_cast<int>(route->udp.src.port),
                                                                 key.service,
                                                                 key.instance,
                                                                 key.major));
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Function invoked when request route information (Rx) is updated in the map
 * \param[in] key service instance information
 * \param[in] route endpoint information
 * \param[in] state map entry state
 */
/* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::on_update_rx_request_route(const rx_route_key_s& key,
                                                     rx_request_route_ptr_t route,
                                                     e_map_entry_state state) const
{
    LOG_TRACE("START")
    service_instance_t service_instance{key.service, route->instance, key.major};
    if (e_map_entry_state::E_ADDED == state)
    {
        // Open TCP source addr and port
        if ((0 != key.addr.compare("")) && (0 != key.port) && key.is_reliable)
        {
            static_cast<void>(m_someip_handler->init_tcp(service_instance, key.addr, key.port, "", 0, route->is_server));
        }

        // Open UDP source addr and port
        if ((0 != key.addr.compare("")) && (0 != key.port) && !key.is_reliable)
        {
            static_cast<void>(m_someip_handler->init_udp(service_instance, key.addr, key.port));
        }
    }
    else
    {
        // [PRS_SOMEIP_00709]
        // The TCP connection shall be closed by the client,
        // when the TCP connection is not required anymore
    }

    LOG_TRACE("END")
}

/**
 * \brief Helper function for loading static config values
 */
void application_gateway::load_static_config()
{
    // Load static sd config
    LOG_DEBUG("loading configuration values for static services")
    service_instance_map_t p_services = m_cfg_mgr.get_services(e_config_app::AA);
    for (const auto& p_service : p_services)
    {
        if (p_service.second->static_sd_enabled)
        {
            m_someip_map_handler.add_tx_offer(p_service.second->service_id,
                                              p_service.second->instance_id,
                                              p_service.second->major_version.value,
                                              p_service.second->minor_version.value);

            add_rx_request_route(p_service.second);

            // Load events information
            for (const auto& p_evt : p_service.second->events)
            {
                tx_route_event_ptr_t route_info = std::make_shared<tx_route_event_s>();
                route_info->event_id            = p_evt.second->event_id;
                route_info->is_field            = p_evt.second->is_field;
                route_info->is_reliable         = p_evt.second->is_reliable;

                ara::core::Vector<eventgroup_id_t> eventgroup_id_list
                    = m_cfg_mgr.get_services_eventgroup_id_list(p_service.second->service_id,
                                                                p_service.second->instance_id,
                                                                p_service.second->major_version.value,
                                                                p_evt.second->event_id);

                route_info->eventgroup_list = eventgroup_id_list;

                m_someip_map_handler.add_tx_route_event(p_service.second->service_id,
                                                        p_service.second->instance_id,
                                                        p_service.second->major_version.value,
                                                        p_evt.second->event_id,
                                                        route_info);
            }

            // Load eventgroups information
            for (const auto& p_evtgrp : p_service.second->eventgroups)
            {
                event_endpoint_s endpoints;

                endpoints.multicast.first  = p_evtgrp.second->multicast_endpoint.first;
                endpoints.multicast.second = p_evtgrp.second->multicast_endpoint.second;

                for (auto& ep : p_service.second->static_sd_config.dst_addresses)
                {
                    endpoints.tcp.first  = ep.ip_addr;
                    endpoints.tcp.second = ep.tcp_port;
                    endpoints.udp.first  = ep.ip_addr;
                    endpoints.udp.second = ep.udp_port;

                    m_someip_map_handler.add_rx_subscribe(p_service.second->service_id,
                                                          p_service.second->instance_id,
                                                          p_evtgrp.second->eventgroup_id,
                                                          p_service.second->major_version.value,
                                                          endpoints,
                                                          false);
                }
            }
        }
    }

    LOG_DEBUG("loading configuration values for static required-services")
    service_instance_map_t r_services = m_cfg_mgr.get_required_services(e_config_app::AA);

    for (const auto& r_service : r_services)
    {
        if (r_service.second->static_sd_enabled)
        {
            m_someip_map_handler.add_rx_offer(r_service.second->service_id,
                                              r_service.second->instance_id,
                                              r_service.second->major_version.value,
                                              r_service.second->minor_version.value);

            add_tx_request_route(r_service.second);
        }
    }
}

/**
 * \brief Helper function used to for setting request route information (Tx)
 * \param[out] config configuration values
 * \param[out] route endpoint information
 * \param[out] tcp_dst TCP destination endpoints
 * \param[out] udp_dst UDP destination endpoints
 */
/* RULECHECKER_comment(1, 4, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::set_tx_route_info(std::shared_ptr<service_instance_config_s> config,
                                            tx_request_route_ptr_t route,
                                            std::shared_ptr<ip_endpoint_sock_s> tcp_dst,
                                            std::shared_ptr<ip_endpoint_sock_s> udp_dst)
{
    if (config->static_sd_enabled)
    {
        if (!config->static_sd_config.dst_addresses.empty())
        {
            // Set TCP route info
            route->tcp.src.addr = config->static_sd_config.src_ip_addr.ip_addr;
            route->tcp.src.port = config->static_sd_config.src_ip_addr.tcp_port;
            route->tcp.dst.addr = config->static_sd_config.dst_addresses.front().ip_addr;
            route->tcp.dst.port = config->static_sd_config.dst_addresses.front().tcp_port;

            // Set UDP route info
            route->udp.src.addr = config->static_sd_config.src_ip_addr.ip_addr;
            route->udp.src.port = config->static_sd_config.src_ip_addr.udp_port;
            route->udp.dst.addr = config->static_sd_config.dst_addresses.front().ip_addr;
            route->udp.dst.port = config->static_sd_config.dst_addresses.front().udp_port;
        }
        else
        {
            LOG_WARN("could not set Tx route info : static destination address array is not configured")
        }
    }
    else
    {
        if (!config->src_addresses.empty())
        {
            if (nullptr != tcp_dst)
            {
                route->tcp.src.addr = config->src_addresses.front();
                route->tcp.src.port = config->src_ports.tcp_port;
                route->tcp.dst.addr = tcp_dst->addr;
                route->tcp.dst.port = tcp_dst->port;
            }
            else
            {
                LOG_DEBUG("could not set Tx route info : dynamic TCP address is not configured")
            }
            if (nullptr != udp_dst)
            {
                route->udp.src.addr = config->src_addresses.front();
                route->udp.src.port = config->src_ports.udp_port;
                route->udp.dst.addr = udp_dst->addr;
                route->udp.dst.port = udp_dst->port;
            }
            else
            {
                LOG_DEBUG("could not set Tx route info : dynamic UDP address is not configured")
            }
        }
    }
}

/**
 * \brief Helper function used to for setting methods (Tx)
 * \param[out] config configuration values
 * \param[out] route endpoint information
 */
/* RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::set_tx_methods(std::shared_ptr<service_instance_config_s> config,
                                         tx_request_route_ptr_t route) const
{
    // Add methods
    for (const auto& method : config->methods)
    {
        bool method_exists{false};
        method_info_ptr_t method_info = std::make_shared<method_info_s>();
        method_info->is_reliable      = method.second->is_reliable;
        method_info->client_id        = m_cfg_mgr.get_client_id(config->service_id,
                                                         config->instance_id,
                                                         config->major_version.value,
                                                         method.first,
                                                         m_apl_name,
                                                         method_exists);

        if (method_exists)
        {
            static_cast<void>(route->methods.emplace(method.first, method_info));
        }
        else
        {
            LOG_DEBUG("could not set method : method not defined in client-server operations { method:"
                      << HEX_FORMAT(method.first) << "app:" << m_apl_name << "}")
        }
    }
}

/**
 * \brief Helper function used to for setting request route information (Rx)
 * \param[out] config configuration values
 * \param[out] tcp_route TCP endpoint information
 * \param[out] udp_route UDP endpoint information
 * \param[out] tcp_src TCP source endpoints
 * \param[out] udp_src UDP source endpoints
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::set_rx_route_info(std::shared_ptr<service_instance_config_s> config,
                                            ip_endpoint_sock_s& tcp_src,
                                            ip_endpoint_sock_s& udp_src)
{
    if (config->static_sd_enabled)
    {
        if (!config->static_sd_config.src_ip_addr.ip_addr.empty())
        {
            // Set TCP route info
            if (0U != config->static_sd_config.src_ip_addr.tcp_port)
            {
                tcp_src.addr = config->static_sd_config.src_ip_addr.ip_addr;
                tcp_src.port = config->static_sd_config.src_ip_addr.tcp_port;
            }
            else
            {
                LOG_DEBUG("could not set Rx route info : static TCP port is not configured")
            }

            // Set UDP route info
            if (0U != config->static_sd_config.src_ip_addr.udp_port)
            {
                udp_src.addr = config->static_sd_config.src_ip_addr.ip_addr;
                udp_src.port = config->static_sd_config.src_ip_addr.udp_port;
            }
            else
            {
                LOG_DEBUG("could not set Rx route info : static UDP port is not configured")
            }
        }
        else
        {
            LOG_WARN("could not set Rx route info : static source address is not configured")
        }
    }
    else
    {
        if (!config->src_addresses.empty())
        {
            if (!config->src_addresses.front().empty())
            {
                // Set TCP route info
                if (0U != config->src_ports.tcp_port)
                {
                    tcp_src.addr = config->src_addresses.front();
                    tcp_src.port = config->src_ports.tcp_port;
                }
                else
                {
                    LOG_DEBUG("could not set Rx route info : dynamic TCP port is not configured")
                }

                // Set UDP route info
                if (0U != config->src_ports.udp_port)
                {
                    udp_src.addr = config->src_addresses.front();
                    udp_src.port = config->src_ports.udp_port;
                }
                else
                {
                    LOG_DEBUG("could not set Rx route info : dynamic UDP port is not configured")
                }
            }
            else
            {
                LOG_WARN("could not set Rx route info : dynamic source address is not configured")
            }
        }
        else
        {
            LOG_WARN("could not set Rx route info : dynamic source address array is empty")
        }
    }
}

/**
 * \brief Helper function used to for setting methods (Rx)
 * \param[out] config configuration values
 * \param[out] tcp_route TCP endpoint information
 * \param[out] udp_route UDP endpoint information
 */
/* RULECHECKER_comment(1, 3, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::set_rx_methods(std::shared_ptr<service_instance_config_s> config,
                                         rx_request_route_ptr_t tcp_route,
                                         rx_request_route_ptr_t udp_route)
{
    // Add methods
    for (const auto& method : config->methods)
    {
        if (nullptr != tcp_route)
        {
            tcp_route->methods.emplace_back(method.first);
        }
        if (nullptr != udp_route)
        {
            udp_route->methods.emplace_back(method.first);
        }
    }
}

/**
 * \brief Processes request to check TCP connection and notifies SD of the result
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] endpoints IPv4 endpoints
 * \param[out] is_connected true if connection is established, otherwise false
 */
void application_gateway::on_rx_tcp_state_request(service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major_version,
                                                  const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                                  bool& is_connected)
{
    LOG_TRACE("START")

    const ip_endpoint_t uninit_endpoint("", 0);
    ip_endpoint_t server_endpoint("", 0);
    ip_endpoint_t client_endpoint("", 0);

    is_connected = false;

    // Get server endpoint from configuration
    std::shared_ptr<service_instance_config_s> cfg = m_cfg_mgr.get_service(e_config_app::AA,
                                                                           service_id,
                                                                           instance_id,
                                                                           major_version);
    if (cfg != nullptr)
    {
        server_endpoint.first  = cfg->src_addresses.front();
        server_endpoint.second = cfg->src_ports.tcp_port;
    }

    // Get client endpoint
    for (auto& ep : endpoints)
    {
        if (ep.first == protocol_type::TCP)
        {
            client_endpoint.first  = someip_utility::convert_ipv4_addr_to_string(ep.second.first);
            client_endpoint.second = static_cast<port_t>(ep.second.second);
        }
    }

    // Check if client is already connected
    if ((server_endpoint != uninit_endpoint) && (client_endpoint != uninit_endpoint))
    {
        if (m_someip_handler->has_tcp_client(server_endpoint, client_endpoint))
        {
            is_connected = true;
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Processes messages enqueued into the dispatch queue for message
 * handling
 *
 */
void application_gateway::dequeue_message()
{
    LOG_TRACE("START")
    auto weak_ptr_self = std::weak_ptr<application_gateway>(shared_from_this());
    while (!((stop_dispatch) && (m_dispatch_queue.empty())))
    {
        std::unique_lock<std::mutex> dispatch_lock(m_dispatch_mutex);
        m_dequeue_msg_cv.wait(dispatch_lock, [weak_ptr_self]() {
            bool ret                = true;
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                ret = ((!weak_ptr_self_copy->m_dispatch_queue.empty()) || (weak_ptr_self_copy->stop_dispatch));
            }
            else
            {
                LOG_DEBUG("could not proceed dequeue message wait(): application_gateway object already expired")
            }
            return ret;
        });

        if (stop_dispatch)
        {
            if (!m_dispatch_queue.empty())
            {
                m_dispatch_queue.clear();
            }
            break;
        }
        else if ((!stop_dispatch) && (!m_dispatch_queue.empty()))
        {
            bool was_full = (m_dispatch_queue.size() == config_manager::get_instance().get_dispatch_queue_limit());
            std::vector<method_handler_key_t> handler_key_vec;
            std::pair<message_handler_t, bool> handler                      = std::make_pair(nullptr, false);
            std::pair<std::shared_ptr<message>, e_serializer> dispatch_info = std::make_pair(nullptr,
                                                                                             e_serializer::E_SOMEIP);
            for (auto itr = m_dispatch_queue.begin(); itr != m_dispatch_queue.end();)
            {
                service_id_t service             = itr->first->get_service_id();
                instance_id_t instance           = itr->first->get_instance_id();
                method_id_t method               = itr->first->get_method_id();
                major_version_t major            = itr->first->get_interface_version();
                method_handler_key_t handler_key = {service, instance, method, major};

                auto key_result = std::find(handler_key_vec.begin(), handler_key_vec.end(), handler_key);
                if (key_result == handler_key_vec.end())
                {
                    handler = m_someip_map_handler.get_message_handler(service, instance, method, major, itr->second);
                    if ((handler.first != nullptr) && (handler.second))
                    {
                        handler_key_vec.push_back(handler_key);
                        m_someip_map_handler.set_available_handler(service, instance, method, major, itr->second, false);
                        dispatch_info = *itr;
                        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                        itr = m_dispatch_queue.erase(itr);
                        break;
                    }
                    else if ((handler.first != nullptr) && (!handler.second))
                    {
                        handler_key_vec.push_back(handler_key);
                        ++itr;
                    }
                    else
                    {
                        LOG_DEBUG("could not invoke message handler : message handler is not set { service:"
                                  << HEX_FORMAT(service) << "instance:" << HEX_FORMAT(instance)
                                  << "method:" << HEX_FORMAT(method) << "major:" << HEX_FORMAT(major) << "}")
                        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                        itr = m_dispatch_queue.erase(itr);
                    }
                }
                else
                {
                    ++itr;
                }
            }
            dispatch_lock.unlock();

            // if handler is available for use
            if (handler.second)
            {
                // Notify condition variable only if dispatch queue is previously full
                if (was_full)
                {
                    LOG_DEBUG("notifying enqueue thread { dispatch_queue_size:" << m_dispatch_queue.size() << "}")
                    m_enqueue_msg_cv.notify_all();
                }

                // Retrieve message handler thread using thread pool
                std::weak_ptr<thread_impl> msg_handler_thread{m_thr_pool.get_dispatcher()};
                if (msg_handler_thread.lock())
                {
                    {
                        std::lock_guard<std::mutex> handler_lock(m_msg_handler_mutex);
                        m_running_msg_handlers.value++;
                    }

                    msg_handler_thread.lock()->run([this, dispatch_info]() mutable {
                        // Invoke message handler
                        invoke_msg_handler(std::move(dispatch_info.first), dispatch_info.second);
                        std::unique_lock<std::mutex> handler_lock(m_msg_handler_mutex);
                        m_running_msg_handlers.value--;
                        handler_lock.unlock();
                        m_msg_handler_cv.notify_all();
                    });
                }
            }
            else
            {
                // Wait until the following conditions are satisfied:
                // (a) any message handler finished processing
                // (b) a new message is enqueued
                // (c) application_gateway::stop() is invoked
                std::unique_lock<std::mutex> process_handler_lock(m_handler_process_mutex);
                m_handler_process_cv.wait(process_handler_lock, [weak_ptr_self]() {
                    bool ret                = true;
                    auto weak_ptr_self_copy = weak_ptr_self.lock();
                    if (weak_ptr_self_copy)
                    {
                        ret = ((weak_ptr_self_copy->m_is_handler_processed.load(std::memory_order_acquire))
                               || (weak_ptr_self_copy->stop_dispatch.load(std::memory_order_acquire)));
                    }
                    else
                    {
                        LOG_DEBUG("could not proceed dequeue message wait(): application_gateway object "
                                  "already expired")
                    }
                    return ret;
                });

                m_is_handler_processed.store(false, std::memory_order_release);
                process_handler_lock.unlock();
            }
        }
    }
    LOG_TRACE("END")
}

/**
 * \brief Enqueues a message into the dispatch queue for message handling
 *
 * \param[in] msg Received message
 * \param[in] serializer Serializer of the message
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void application_gateway::enqueue_message(std::shared_ptr<message> msg, e_serializer serializer)
{
    std::unique_lock<std::mutex> lock(m_dispatch_mutex);
    if (m_dispatch_queue.size() == config_manager::get_instance().get_dispatch_queue_limit())
    {
        LOG_DEBUG("waiting to enqueue message : dispatch queue is full { dispatch_queue_size:"
                  << m_dispatch_queue.size() << "}")

        // Wait until the dispatch queue is not full or dispatch is stopped
        auto weak_ptr_self = std::weak_ptr<application_gateway>(shared_from_this());
        m_enqueue_msg_cv.wait(lock, [weak_ptr_self]() {
            bool ret                = true;
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                ret = ((weak_ptr_self_copy->m_dispatch_queue.size()
                        < config_manager::get_instance().get_dispatch_queue_limit())
                       || (weak_ptr_self_copy->stop_dispatch));
            }
            else
            {
                LOG_ERROR("could not proceed enqueue message wait() : application_gateway object already expired")
            }
            return ret;
        });
    }

    if (!stop_dispatch)
    {
        bool was_empty = m_dispatch_queue.empty();
        m_dispatch_queue.emplace_back(std::make_pair(std::move(msg), serializer));
        lock.unlock();
        {
            std::lock_guard<std::mutex> process_handler_lock(m_handler_process_mutex);
            m_is_handler_processed.store(true, std::memory_order_release);
        }
        m_handler_process_cv.notify_one();

        // Notify condition variable only if dispatch queue is previously empty
        if (was_empty)
        {
            m_dequeue_msg_cv.notify_one();
        }
    }
}

} // namespace someip
} // namespace com
} // namespace ara
