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

#include "someip_handler.h"

#include "someip_validator.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 * \param[in] apl_name Application name string
 */
someip_handler::someip_handler()
    : m_session_id_request(0),
      m_cfg_mgr(config_manager::get_instance()),
      m_udp_handler(std::make_shared<udp_handler>()),
      m_tcp_handler(std::make_shared<tcp_handler>()),
      m_tp_handler(std::make_shared<tp_handler>()),
      m_accu_handler(std::make_shared<accumulation_handler>())
{
}

/**
 * \brief Destructor
 */
someip_handler::~someip_handler()
{
    static_cast<void>(stop());
}

/**
 * \brief Initializes someip_handler
 */
void someip_handler::init()
{
    auto weak_ptr_self = std::weak_ptr<someip_handler>(shared_from_this());
    // Connection handler for TCP
    m_tcp_handler->set_connection_update_handler(
        [weak_ptr_self](const ip_endpoint_t& server, const ip_endpoint_t& client, bool connected) {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                weak_ptr_self_copy->on_connection_update(server, client, connected);
            }
            else
            {
                LOG_ERROR("could not proceed callback : someip_handler object already expired { function: "
                          "TCP on_connection_update() }")
            }
        });

    // Delete handler for TCP message
    m_tcp_handler->set_delete_handler([weak_ptr_self](bool is_reliable, int port, const ara::core::String& addr) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            weak_ptr_self_copy->update_connection_instance(is_reliable, port, addr);
        }
        else
        {
            LOG_ERROR("could not proceed callback : someip_handler object already expired { function: TCP "
                      "update_connection_instance() }")
        }
    });

    // Delete handler for UDP message
    m_udp_handler->set_delete_handler([weak_ptr_self](bool is_reliable, int port, const ara::core::String& addr) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            weak_ptr_self_copy->update_connection_instance(is_reliable, port, addr);
        }
        else
        {
            LOG_ERROR("could not proceed callback : someip_handler object already expired { function: UDP "
                      "update_connection_instance() }")
        }
    });

    // Set callback for received TCP message
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    m_tcp_handler->set_msg_handler([weak_ptr_self](const ip_endpoint_t& src_endpoint,
                                                   const ip_endpoint_t& dst_endpoint,
                                                   ara::core::Vector<uint8_t> received_msg_vec,
                                                   bool is_reliable) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            weak_ptr_self_copy->process_rx_msg(src_endpoint, dst_endpoint, std::move(received_msg_vec), is_reliable);
        }
        else
        {
            LOG_ERROR(
                "could not proceed callback : someip_handler object already expired { function: TCP process_rx_msg() }")
        }
    });

    // Set callback for received UDP message
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    m_udp_handler->set_msg_handler([weak_ptr_self](const ip_endpoint_t& src_endpoint,
                                                   const ip_endpoint_t& dst_endpoint,
                                                   ara::core::Vector<uint8_t> received_msg_vec,
                                                   bool is_reliable) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            weak_ptr_self_copy->process_rx_msg(src_endpoint, dst_endpoint, std::move(received_msg_vec), is_reliable);
        }
        else
        {
            LOG_ERROR(
                "could not proceed callback : someip_handler object already expired { function: UDP process_rx_msg() }")
        }
    });

    // Call notify callback upon receiving complete TP message from TP handler
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    m_tp_handler->set_recv_callback([weak_ptr_self](const ip_endpoint_t& src_endpoint,
                                                    const ip_endpoint_t& dst_endpoint,
                                                    ara::core::Vector<uint8_t> received_msg_vec,
                                                    bool is_reliable,
                                                    instance_id_t instance_id) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            weak_ptr_self_copy->forward_rx_msg(src_endpoint,
                                               dst_endpoint,
                                               std::move(received_msg_vec),
                                               is_reliable,
                                               instance_id);
        }
        else
        {
            LOG_ERROR(
                "could not proceed callback : someip_handler object already expired { function: TP forward_rx_msg() }")
        }
    });
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    m_tp_handler->set_send_callback([weak_ptr_self](ara::core::Vector<uint8_t> tx_message,
                                                    const ip_endpoint_t& src,
                                                    const ip_endpoint_t& dst,
                                                    e_send_trigger trigger,
                                                    const service_instance_t instance) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            static_cast<void>(
                weak_ptr_self_copy->process_udp_message(std::move(tx_message), src, dst, trigger, instance));
        }
        else
        {
            LOG_ERROR("could not proceed callback : someip_handler object already expired { function: TP "
                      "process_udp_message() }")
        }
    });
    m_tp_handler->set_tp_config(m_cfg_mgr.m_aa_config->m_udp_config.rx_max_buffer_size,
                                m_cfg_mgr.m_aa_config->m_udp_config.cancel_overlapped_data_flag,
                                m_cfg_mgr.m_aa_config->m_udp_config.segmented_data_wait_timeout);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    m_accu_handler->set_send_callback([weak_ptr_self](ara::core::Vector<uint8_t> tx_message,
                                                      const ip_endpoint_t& src,
                                                      const ip_endpoint_t& dst,
                                                      e_send_trigger trigger,
                                                      const service_instance_t instance) {
        auto weak_ptr_self_copy = weak_ptr_self.lock();
        if (weak_ptr_self_copy)
        {
            static_cast<void>(
                weak_ptr_self_copy->process_udp_message(std::move(tx_message), src, dst, trigger, instance));
        }
        else
        {
            LOG_ERROR("could not proceed callback : someip_handler object already expired { function: Accumulation "
                      "process_udp_message() }")
        }
    });
    m_accu_handler->init();
}

/**
 * \brief Sets message handler
 * \param[in] handler Function which processes received message
 */
void someip_handler::set_message_handler(const msg_cbk_t& handler)
{
    m_msg_handler = handler;
}

/**
 * \brief Sends the SOME/IP message
 * \param[out] tx_msg Shared pointer of message to send
 * \return True if successfully sent, otherwise False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool someip_handler::send_someip_msg(std::shared_ptr<message> tx_msg)
{
    LOG_TRACE("START")
    bool success  = false;
    bool is_event = (tx_msg->get_method_id() & 0x8000U) > 0U;

    if (is_event)
    {
        success = process_notification(tx_msg);
    }
    else
    {
        e_message_type msg_type = tx_msg->get_message_type();

        if ((msg_type == e_message_type::REQUEST) || (msg_type == e_message_type::REQUEST_NO_RETURN))
        {
            success = process_request(tx_msg);
        }
        else if ((msg_type == e_message_type::RESPONSE) || (msg_type == e_message_type::ERROR))
        {
            success = process_response(tx_msg);
        }
        else
        {
            /* RULECHECKER_comment(1, 4, check_conditional_as_sub_expression, "since this is not sub expression", false) */
            LOG_WARN("could not send message : unexpected message type { service:"
                     << HEX_FORMAT(tx_msg->get_service_id()) << ((is_event) ? "event:" : "method:")
                     << HEX_FORMAT(tx_msg->get_method_id())
                     << "message_type:" << HEX_FORMAT(static_cast<uint8_t>(msg_type)) << "}")
        }
    }

    LOG_TRACE("END")
    return success;
}

/**
 * \brief Sends initial event
 * \param[out] tx_msg Shared pointer of message to send
 * \return True if successfully sent, otherwise False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool someip_handler::send_initial_event(std::shared_ptr<message> tx_msg, const event_endpoint_s& endpoints)
{
    LOG_TRACE("START")
    bool success = false;
    // get config values from JSON
    std::shared_ptr<service_instance_config_s> service_cfg = m_cfg_mgr.get_service(e_config_app::AA,
                                                                                   tx_msg->get_service_id(),
                                                                                   tx_msg->get_instance_id(),
                                                                                   tx_msg->get_interface_version());
    // if the message service ID and instance ID exists in config, continue processing
    if (nullptr != service_cfg)
    {
        // Find the event ID in the config
        std::shared_ptr<event_config_s> evt_info = m_cfg_mgr.get_event(service_cfg, tx_msg->get_event_id());
        if (evt_info != nullptr)
        {
            port_t src_port_udp;
            port_t src_port_tcp;
            ara::core::String src_addr;
            // if the event protocol is reliable in the config set to TCP_UNICAST_ONLY else UDP_UNICAST_ONLY
            // initial events are always sent in unicast
            /* RULECHECKER_comment(1, 2, check_enum_usage, "Enum value is not used in operand of operation.", false) */
            e_transport_protocol tx_protocol = (evt_info->is_reliable) ? e_transport_protocol::TCP_UNICAST_ONLY
                                                                       : e_transport_protocol::UDP_UNICAST_ONLY;
            bool is_tp_message{false};
            bool signal_based = (e_serializer::E_SIGNALBASED == evt_info->serializer) ? true : false;
            if (!evt_info->is_reliable)
            {
                if (signal_based)
                {
                    is_tp_message = (evt_info->tp_max_segment_len < tx_msg->get_length());
                }
                else
                {
                    if (tx_msg->get_length() >= SOMEIP_HDR_LEN)
                    {
                        is_tp_message = (evt_info->tp_max_segment_len < (tx_msg->get_length() - SOMEIP_HDR_LEN));
                    }
                }
            }
            // helper function to get source endpoints from the config, returns false if required port is not set
            get_event_src_endpoints(service_cfg, src_addr, src_port_udp, src_port_tcp);

            ip_endpoint_t tcp_src(src_addr, src_port_tcp);
            ip_endpoint_t udp_src(src_addr, src_port_udp);

            ara::core::Vector<ip_endpoint_t> sent_events;
            std::shared_ptr<message_impl> message = std::dynamic_pointer_cast<message_impl>(tx_msg);
            if ((signal_based) && (is_tp_message))
            {
                LOG_WARN(
                    "could not send Initial Event : signal-based serialization does not support TP messages { service:"
                    << HEX_FORMAT(tx_msg->get_service_id()) << "event:" << HEX_FORMAT(tx_msg->get_method_id()) << "}")
            }
            else
            {
                success
                    = send_events(tcp_src, udp_src, endpoints, sent_events, message, tx_protocol, evt_info->serializer);
            }
        }
    }
    LOG_TRACE("END")
    return success;
}

/**
 * \brief Retrieves event state
 * \param[in] src src.first is reliable src port src.second is unreliable src port
 * \param[in] dst dst.first is dst port, dst.second is multicast port
 * \param[in] multicast_info multicast_info.first is multicast threshold
 * multicast_info.second is number of subscibers
 * \param[in] is_reliable True if event is reliable otherwise False
 * \return Event transport protocol to be used
 */
e_transport_protocol someip_handler::get_event_transport_protocol(const std::pair<port_t, port_t>& src,
                                                                  const std::pair<port_t, port_t>& dst,
                                                                  const std::pair<int, int>& multicast_info,
                                                                  bool is_reliable)
{
    LOG_TRACE("START")
    e_transport_protocol tx_protocol = e_transport_protocol::CANNOT_SEND;
    bool multicast                   = false;
    // check if event is multicast
    if (multicast_info.first >= 1)
    {
        // check if all subscribed endpoints count is greater than or equal to the multicast
        // threshold in the config
        if (multicast_info.second >= multicast_info.first)
        {
            multicast = true;
        }
    }
    // check if src and dst ports are not equal to 0
    bool tcp_configured = is_port_set(true, src.first, dst.first);
    bool udp_configured = is_port_set(false, src.second, dst.first);
    if (multicast)
    {
        bool multicast_configured = is_port_set(false, src.second, dst.second);
        if (is_reliable)
        {
            if (tcp_configured)
            {
                tx_protocol = e_transport_protocol::TCP_UNICAST_ONLY;
            }
        }
        else
        {
            if (multicast_configured)
            {
                tx_protocol = e_transport_protocol::UDP_MULTICAST_ONLY;
            }
            else
            {
                if (udp_configured)
                {
                    tx_protocol = e_transport_protocol::UDP_UNICAST_ONLY;
                }
            }
        }
    }
    else
    {
        if (is_reliable)
        {
            if (tcp_configured)
            {
                tx_protocol = e_transport_protocol::TCP_UNICAST_ONLY;
            }
        }
        else
        {
            if (udp_configured)
            {
                tx_protocol = e_transport_protocol::UDP_UNICAST_ONLY;
            }
        }
    }

    LOG_TRACE("END")
    return tx_protocol;
}

/**
 * \brief Checks if event is successfully sent
 * \param[out] sent_events list of tx endpoints
 * \param[in] endpoint tx endpoint
 * \return True if successfully sent, otherwise False
 */
bool someip_handler::is_event_sent(ara::core::Vector<ip_endpoint_t>& sent_events, const ip_endpoint_t& endpoint)
{
    bool is_sent  = false;
    auto it_event = std::find(sent_events.begin(), sent_events.end(), endpoint);
    if (it_event != sent_events.end())
    {
        is_sent = true;
    }
    return is_sent;
}

/**
 * \brief Checks if port is set
 * \param[in] is_reliable True if reliable, otherwise False
 * \param[in] port config reliable/unreliable port for checking
 * \return True if set, otherwise False
 */
bool someip_handler::is_port_set(bool is_reliable, port_t src, port_t dst)
{
    bool success = true;

    if (src == UNDEFINED_PORT)
    {
        success = false;
        /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        LOG_DEBUG(((is_reliable) ? "tcp port not set { src_port: 0 }" : "udp port not set { src_port: 0 }"))
    }
    if (dst == UNDEFINED_PORT)
    {
        success = false;
        /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        LOG_DEBUG(((is_reliable) ? "tcp port not set { dst_port: 0 }" : "udp port not set { dst_port: 0 }"))
    }

    return success;
}

/**
 * \brief Helper function for sending normal, TP or accumulated UDP messages
 * \param[in] tx_message Message to be sent
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \param[in] trigger Distinguishes normal, TP or accumulated UDP messages
 * \param[in] instance Service ID, InstanceID and Major Version
 * \return True if successfully sent, otherwise False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
bool someip_handler::process_udp_message(ara::core::Vector<uint8_t> tx_message,
                                         const ip_endpoint_t& src,
                                         const ip_endpoint_t& dst,
                                         e_send_trigger trigger,
                                         const service_instance_t instance)
{
    bool return_value(true);
    bool is_in_config(false);
    method_id_t method_id = static_cast<method_id_t>(
        static_cast<method_id_t>(static_cast<method_id_t>(tx_message[2U]) << 8U)
        | static_cast<method_id_t>(tx_message[3U]));
    uint32_t burst_size(0U);
    uint16_t segment_len(0U);
    uint32_t separation_time(0U);
    uint16_t udp_threshold(0U);
    uint8_t udp_trigger(0U);
    uint32_t accu_timeout(0U);

    // To be separated into another function / equivalent to collect udp info
    std::shared_ptr<service_instance_config_s> service_cfg;
    bool is_event = (method_id & 0x8000U) > 0U;
    if (is_event)
    {
        service_cfg                              = m_cfg_mgr.get_service(e_config_app::AA,
                                            instance.service_id,
                                            instance.instance_id,
                                            instance.major_ver);
        std::shared_ptr<event_config_s> evt_info = m_cfg_mgr.get_event(service_cfg, method_id);
        if (evt_info != nullptr)
        {
            udp_threshold   = service_cfg->accumulation_buffer_size;
            burst_size      = evt_info->tp_burst_size;
            segment_len     = evt_info->tp_max_segment_len;
            separation_time = evt_info->tp_separation_time.value;
            udp_trigger     = evt_info->accumulation_trigger;
            accu_timeout    = evt_info->accumulation_timeout.value;
            is_in_config    = true;
        }
    }
    else
    {
        e_message_type msg_type = static_cast<e_message_type>(tx_message[14U]);
        std::shared_ptr<method_config_s> mtd_cfg;
        if ((msg_type == e_message_type::RESPONSE) || (msg_type == e_message_type::TP_RESPONSE)
            || (msg_type == e_message_type::ERROR) || (msg_type == e_message_type::TP_ERROR))
        {
            service_cfg = m_cfg_mgr.get_service(e_config_app::AA,
                                                instance.service_id,
                                                instance.instance_id,
                                                instance.major_ver);
            mtd_cfg     = m_cfg_mgr.get_method_cfg_response(instance.service_id,
                                                        instance.instance_id,
                                                        instance.major_ver,
                                                        method_id);
        }
        else
        {
            service_cfg = m_cfg_mgr.get_service(e_config_app::AA,
                                                instance.service_id,
                                                instance.instance_id,
                                                instance.major_ver,
                                                true);
            mtd_cfg     = m_cfg_mgr.get_method_cfg_request(instance.service_id,
                                                       instance.instance_id,
                                                       instance.major_ver,
                                                       method_id);
        }

        if (mtd_cfg != nullptr)
        {
            udp_threshold   = service_cfg->accumulation_buffer_size;
            burst_size      = mtd_cfg->tp_burst_size;
            segment_len     = mtd_cfg->tp_max_segment_len;
            separation_time = mtd_cfg->tp_separation_time.value;
            udp_trigger     = mtd_cfg->accumulation_trigger;
            accu_timeout    = mtd_cfg->accumulation_timeout.value;
            is_in_config    = true;
        }
    }

    // is in config, to be decided if needed or not
    if (is_in_config)
    {
        // will always check accumulation except when TP processing
        bool should_accumulate = true;
        // will always be sent immediately unless TP or Accumulation is processed
        bool send_immediately = true;
        if (trigger == e_send_trigger::NORMAL)
        {
            size_t payload_size = 0U;
            if (tx_message.size() >= SOMEIP_HDR_FULL_LEN)
            {
                payload_size = tx_message.size() - SOMEIP_HDR_FULL_LEN;
            }
            // check if for TP segmenting
            if (payload_size > segment_len)
            {
                send_immediately  = false;
                should_accumulate = false;
                m_tp_handler->process_tx_tp_message(instance,
                                                    burst_size,
                                                    static_cast<length_t>(segment_len),
                                                    separation_time,
                                                    src,
                                                    dst,
                                                    std::move(tx_message));
            }
        }
        if ((should_accumulate) && (trigger != e_send_trigger::ACCUMULATION_CALLBACK))
        {
            // check if for accumulation
            if (udp_threshold > 0U)
            {
                send_immediately = false;
                m_accu_handler->queue_for_accumulation(instance,
                                                       src,
                                                       dst,
                                                       std::move(tx_message),
                                                       udp_threshold,
                                                       udp_trigger,
                                                       accu_timeout);
            }
        }
        if (send_immediately)
        {
            // call udp_handler
            return_value = m_udp_handler->send_message(std::move(tx_message), src, dst);
        }
    }

    return return_value;
}

/**
 * \brief Processes event
 * \param[out] tx_msg Event message to be sent
 * \return True if successfully processed, otherwise False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool someip_handler::process_notification(std::shared_ptr<message> tx_msg)
{
    LOG_TRACE("START")
    bool success = false;
    // get config values from JSON
    std::shared_ptr<service_instance_config_s> service_cfg = m_cfg_mgr.get_service(e_config_app::AA,
                                                                                   tx_msg->get_service_id(),
                                                                                   tx_msg->get_instance_id(),
                                                                                   tx_msg->get_interface_version());
    // if the message service ID and instance ID exists in config, continue processing
    if (nullptr != service_cfg)
    {
        // Find the event ID in the config
        std::shared_ptr<event_config_s> get_event = m_cfg_mgr.get_event(service_cfg, tx_msg->get_event_id());
        if (get_event != nullptr)
        {
            // check if message is TP
            bool is_tp_message{false};
            bool signal_based = (e_serializer::E_SIGNALBASED == get_event->serializer) ? true : false;
            if (!get_event->is_reliable)
            {
                if (signal_based)
                {
                    is_tp_message = (get_event->tp_max_segment_len < tx_msg->get_length());
                }
                else
                {
                    if (tx_msg->get_length() >= SOMEIP_HDR_LEN)
                    {
                        is_tp_message = (get_event->tp_max_segment_len < (tx_msg->get_length() - SOMEIP_HDR_LEN));
                    }
                }
            }
            if ((signal_based) && (is_tp_message))
            {
                LOG_WARN("could not send Event : signal-based serialization does not support TP messages { service:"
                         << HEX_FORMAT(tx_msg->get_service_id()) << "event:" << HEX_FORMAT(tx_msg->get_method_id())
                         << "}")
            }
            else
            {
                port_t src_port_udp;
                port_t src_port_tcp;
                ara::core::String src_addr;
                // helper function to get source endpoints from the config, returns false if required port is not set
                get_event_src_endpoints(service_cfg, src_addr, src_port_udp, src_port_tcp);
                ip_endpoint_t tcp_src(src_addr, src_port_tcp);
                ip_endpoint_t udp_src(src_addr, src_port_udp);

                // reference for each eventgroups so that event will be not be sent twice
                ara::core::Vector<ip_endpoint_t> sent_events;
                // iterate through all eventgroups in the config
                for (auto& eventgroup : service_cfg->eventgroups)
                {
                    // check if event id exist in the eventgroup
                    auto it_event_id = eventgroup.second->events.find(tx_msg->get_event_id());
                    if (it_event_id != eventgroup.second->events.end())
                    {
                        add_event_info(tx_msg, get_event);
                        rx_eventgroup_endpoints_t subscribed_endpoints
                            = m_someip_map_handler.get_rx_subscribe_endpoints(tx_msg->get_service_id(),
                                                                              tx_msg->get_instance_id(),
                                                                              tx_msg->get_interface_version(),
                                                                              eventgroup.first);
                        // iterate through all endpoints in all the subscribed endpoints
                        for (auto& endpoint : subscribed_endpoints)
                        {
                            port_t dst_port = endpoint.udp.second;
                            if (get_event->is_reliable)
                            {
                                dst_port = endpoint.tcp.second;
                            }

                            // gets which type of sending will be done, UDP or TCP or UDP multicast or TCP multicast
                            std::pair<port_t, port_t> src(src_port_tcp, src_port_udp);
                            std::pair<port_t, port_t> dst(dst_port, endpoint.multicast.second);
                            std::pair<int, int> multicast_info(eventgroup.second->multicast_threshold,
                                                               subscribed_endpoints.size());
                            e_transport_protocol tx_protocol = get_event_transport_protocol(src,
                                                                                            dst,
                                                                                            multicast_info,
                                                                                            get_event->is_reliable);

                            if (tx_protocol != e_transport_protocol::CANNOT_SEND)
                            {
                                // Retrieve session id
                                std::shared_ptr<message_impl> message = std::dynamic_pointer_cast<message_impl>(tx_msg);
                                // helper function for sending the events depending on the event state
                                success = send_events(tcp_src,
                                                      udp_src,
                                                      endpoint,
                                                      sent_events,
                                                      message,
                                                      tx_protocol,
                                                      get_event->serializer);
                            }
                        }
                    }
                }
            }
        }
    }
    LOG_TRACE("END")
    return success;
}

/**
 * \brief Sends event
 * \param[in] tcp_src Source TCP endpoints
 * \param[in] udp_src Source UDP endpoints
 * \param[in] endpoint Destination endpoints
 * \param[out] sent_events list of tx endpoints
 * \param[in] message Message to be sent
 * \param[in] tx_protocol Event transport protocol to be used
 * \param[in] session_handling True if session handling is enabled, otherwise False
 * \param[in] is_tp_message True if TP message, otherwise False
 * \param[in] serializer Serializer of the event
 * \return True if successfully sent, otherwise False
 */
/* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool someip_handler::send_events(const ip_endpoint_t& tcp_src,
                                 const ip_endpoint_t& udp_src,
                                 const event_endpoint_s& endpoint,
                                 ara::core::Vector<ip_endpoint_t>& sent_events,
                                 std::shared_ptr<message_impl> message,
                                 e_transport_protocol tx_protocol,
                                 e_serializer serializer)
{
    bool is_success = false;
    service_instance_t service_instance{message->get_service_id(),
                                        message->get_instance_id(),
                                        message->get_interface_version()};

    // converts the message for TCP/UDP sending
    ara::core::Vector<uint8_t> vector_tx_msg;
    message->convert_to_bytes(vector_tx_msg, serializer);
    /* RULECHECKER_comment(1, 5, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    LOG_DEBUG("sending" << ((e_serializer::E_SOMEIP == serializer) ? "someip" : "signal-based")
                        << "serialized message { service:" << HEX_FORMAT(message->get_service_id())
                        << "instance:" << HEX_FORMAT(message->get_instance_id())
                        << "interface version:" << HEX_FORMAT(message->get_interface_version())
                        << "event:" << HEX_FORMAT(message->get_event_id()) << "}")

    if (tx_protocol == e_transport_protocol::TCP_UNICAST_ONLY)
    {
        // check if event is already sent, if already sent no need to send again
        if (!is_event_sent(sent_events, endpoint.tcp))
        {
            is_success = m_tcp_handler->send_message(std::move(vector_tx_msg), tcp_src, endpoint.tcp);
            if (is_success)
            {
                sent_events.emplace_back(endpoint.tcp);
            }
            else
            { // cannot send
                LOG_WARN("could not send Event : TCP Tx failed { service:"
                         << HEX_FORMAT(message->get_service_id()) << "instance:"
                         << HEX_FORMAT(message->get_instance_id()) << "event:" << HEX_FORMAT(message->get_event_id())
                         << "interface version:" << HEX_FORMAT(message->get_interface_version())
                         << "addr:" << endpoint.tcp.first << "port:" << endpoint.tcp.second << "}")
            }
        }
    }
    if ((tx_protocol == e_transport_protocol::UDP_MULTICAST_ONLY)
        || (tx_protocol == e_transport_protocol::UDP_UNICAST_ONLY))
    {
        ip_endpoint_t dst_endpoint(endpoint.multicast);
        if (tx_protocol == e_transport_protocol::UDP_UNICAST_ONLY)
        {
            dst_endpoint = endpoint.udp;
        }
        else
        {
            if ((dst_endpoint.first == "") || (dst_endpoint.second == 0U))
            {
                dst_endpoint = endpoint.udp;
            }
        }

        if (!is_event_sent(sent_events, dst_endpoint))
        {
            is_success = process_udp_message(std::move(vector_tx_msg),
                                             udp_src,
                                             dst_endpoint,
                                             e_send_trigger::NORMAL,
                                             service_instance);
            if (is_success)
            {
                sent_events.emplace_back(dst_endpoint);
            }
            else
            { // cannot send
                LOG_WARN("could not send Event : UDP Tx failed { service:"
                         << HEX_FORMAT(message->get_service_id()) << "instance:"
                         << HEX_FORMAT(message->get_instance_id()) << "event:" << HEX_FORMAT(message->get_event_id())
                         << "interface version:" << HEX_FORMAT(message->get_interface_version())
                         << "addr:" << endpoint.tcp.first << "port:" << endpoint.tcp.second << "}")
            }
        }
    }

    return is_success;
}

/**
 * \brief Processes request message
 * \param[out] message Request message to be sent
 * \return True if successfully processsed, otherwise False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool someip_handler::process_request(std::shared_ptr<message> message)
{
    LOG_TRACE("START")
    bool success = false;

    // Get Tx method route
    tx_request_route_ptr_t route = m_someip_map_handler.get_tx_request_route(message->get_service_id(),
                                                                             message->get_instance_id(),
                                                                             message->get_interface_version());

    if (nullptr != route)
    {
        auto method_itr = route->methods.find(message->get_method_id());
        if (route->methods.end() != method_itr)
        {
            // Set session ID and client ID
            m_session_id_request = update_session_id(m_session_id_request);
            if (ZERO_SESSION_ID != m_session_id_request)
            {
                message->set_session_id(m_session_id_request);
                message->set_client_id(method_itr->second->client_id);

                std::shared_ptr<message_impl> tx_msg = std::dynamic_pointer_cast<message_impl>(message);
                service_instance_t service_instance{message->get_service_id(),
                                                    message->get_instance_id(),
                                                    message->get_interface_version()};
                tx_request_info_ptr_t request_info;
                if (message->get_message_type() == e_message_type::REQUEST)
                {
                    request_info              = std::make_shared<tx_request_info_s>();
                    request_info->message_id  = tx_msg->get_message_id();
                    request_info->interface   = tx_msg->get_interface_version();
                    request_info->instance_id = tx_msg->get_instance_id();
                    request_info->is_reliable = method_itr->second->is_reliable;
                    /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
                    request_info->src = (request_info->is_reliable) ? route->tcp.src : route->udp.src;
                    /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
                    request_info->dst = (request_info->is_reliable) ? route->tcp.dst : route->udp.dst;
                    // Mutex is used to ensure that tx request map is updated before adding
                    std::lock_guard<std::mutex> lock(m_tx_request_mutex);
                    m_someip_map_handler.add_tx_request(tx_msg->get_request_id(), request_info);

                    request_info->timer_thread = m_tmr_thr_pool.get_timer_thread();
                    if (!request_info->timer_thread.expired())
                    {
                        // execute timeout for 10 minutes == 600 seconds
                        request_info->timer_thread.lock()->set_timer(std::chrono::seconds(REQUEST_TIMEOUT_SECONDS),
                                                                     false);
                        auto weak_ptr_self = std::weak_ptr<someip_handler>(shared_from_this());
                        request_info->timer_thread.lock()->start_timer([weak_ptr_self, tx_msg]() {
                            auto weak_ptr_self_copy = weak_ptr_self.lock();
                            if (weak_ptr_self_copy)
                            {
                                weak_ptr_self_copy->on_expiry_tx_request(tx_msg->get_request_id());
                            }
                            else
                            {
                                LOG_ERROR(
                                    "could not proceed request message timer : someip_handler object already expired")
                            }
                        });
                    }
                    else
                    {
                        LOG_ERROR("could not start request message timer : no available timer")
                    }
                }
                bool is_server = (method_itr->second->is_reliable) ? route->tcp.is_server : route->udp.is_server;
                ip_endpoint_t tcp_src(route->tcp.src.addr, route->tcp.src.port);
                ip_endpoint_t udp_src(route->udp.src.addr, route->udp.src.port);
                ip_endpoint_t tcp_dst(route->tcp.dst.addr, route->tcp.dst.port);
                ip_endpoint_t udp_dst(route->udp.dst.addr, route->udp.dst.port);

                /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
                ip_endpoint_t src = (method_itr->second->is_reliable) ? tcp_src : udp_src;
                /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
                ip_endpoint_t dst = (method_itr->second->is_reliable) ? tcp_dst : udp_dst;
                if (!is_port_set(method_itr->second->is_reliable, src.second, dst.second))
                {
                    return false;
                }

                bool is_initialized = check_protocol_launch(method_itr->second->is_reliable,
                                                            is_server,
                                                            service_instance,
                                                            src,
                                                            dst);
                if (is_initialized)
                {
                    LOG_TRACE("sending Request message {" << tx_msg << "}")
                    ara::core::Vector<uint8_t> vector_tx_msg;
                    tx_msg->convert_to_bytes(vector_tx_msg);

                    if (method_itr->second->is_reliable)
                    {
                        success = m_tcp_handler->send_message(std::move(vector_tx_msg), src, dst);
                    }
                    else
                    {
                        success = process_udp_message(std::move(vector_tx_msg),
                                                      src,
                                                      dst,
                                                      e_send_trigger::NORMAL,
                                                      service_instance);
                    }
                }
                else
                {
                    /* RULECHECKER_comment(1, 5, check_conditional_as_sub_expression, "since this is not sub expression", false) */
                    LOG_WARN("could not send Request message :"
                             << ((method_itr->second->is_reliable) ? "tcp endpoint uninitialized { service:"
                                                                   : "udp endpoint uninitialized { service:")
                             << HEX_FORMAT(message->get_service_id())
                             << "method:" << HEX_FORMAT(message->get_method_id()) << "}")
                }

                if (!success)
                {
                    if (message->get_message_type() == e_message_type::REQUEST)
                    {
                        // Mutex is used to ensure that tx request map is updated before deleting
                        std::lock_guard<std::mutex> lock(m_tx_request_mutex);
                        tx_request_info_ptr_t request_info = m_someip_map_handler.get_tx_request(
                            tx_msg->get_request_id());
                        if (nullptr != request_info)
                        {
                            if (!request_info->timer_thread.expired())
                            {
                                request_info->timer_thread.lock()->stop_timer();
                                m_tmr_thr_pool.release_timer_thread(request_info->timer_thread);
                            }

                            m_someip_map_handler.del_tx_request(tx_msg->get_request_id());
                        }
                    }
                }
            }
            else
            {
                LOG_WARN("could not send Request message : all session ids allocated { service:"
                         << HEX_FORMAT(message->get_service_id()) << "method:" << HEX_FORMAT(message->get_method_id())
                         << "}")
            }
        }
        else
        {
            LOG_WARN("could not send Request message : Tx route information not found { service:"
                     << HEX_FORMAT(message->get_service_id()) << "method:" << HEX_FORMAT(message->get_method_id())
                     << "}")
        }
    }

    LOG_TRACE("END")
    return success;
}

/**
 * \brief Checks if UDP or TCP instance is properly launched
 * \param[in] is_reliable True if reliable, otherwise False
 * \param[in] is_server True if server, otherwise False
 * \param[in] service_instance Service ID and Instance ID and Major Version
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \return True if successfully launched, otherwise False
 */
bool someip_handler::check_protocol_launch(bool is_reliable,
                                           bool is_server,
                                           const service_instance_t service_instance,
                                           const ip_endpoint_t& src,
                                           const ip_endpoint_t& dst)
{
    bool success       = true;
    e_socket_type type = e_socket_type::UNKNOWN;

    if (is_reliable)
    {
        if (is_server)
        {
            type = e_socket_type::TCP_SERVER;
        }
        else
        {
            type = e_socket_type::TCP_CLIENT;
        }
    }
    else
    {
        type = e_socket_type::UDP;
    }
    // If is_instance_launched and process_init are running on the same port at the same time,
    // prevent udp_handler::init_udp or tcp_handler::init_tcp from being called multiple times with a mutex
    std::lock_guard<std::mutex> lock(m_process_init_mutex);
    e_launch_flag launch = is_instance_launched(service_instance,
                                                is_reliable,
                                                static_cast<int>(src.second),
                                                src.first,
                                                type);
    if (launch == e_launch_flag::NEW_PORT_LAUNCH)
    {
        success = process_init(is_reliable,
                               static_cast<int>(src.second),
                               static_cast<int>(dst.second),
                               src.first,
                               dst.first,
                               type,
                               service_instance,
                               launch);
    }
    else if (launch == e_launch_flag::DONT_LAUNCH)
    {
        success = false;
    }

    return success;
}

/**
 * \brief Processes response message
 * \param[out] message Response message to be sent
 * \return True if successfully processed, otherwise False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool someip_handler::process_response(std::shared_ptr<message> message)
{
    LOG_TRACE("START")
    bool success = false;

    // Get Tx method route
    rx_request_info_ptr_t request_info = m_someip_map_handler.get_rx_request(message->get_request_id());

    if (nullptr != request_info)
    {
        if (!is_port_set(true, request_info->dst.port, request_info->src.port))
        {
            return false;
        }
        service_instance_t service_instance{message->get_service_id(),
                                            message->get_instance_id(),
                                            message->get_interface_version()};
        std::shared_ptr<message_impl> tx_msg = std::dynamic_pointer_cast<message_impl>(message);

        ara::core::Vector<uint8_t> vector_tx_msg;

        if ((tx_msg->get_message_id() == request_info->message_id)
            && (tx_msg->get_interface_version() == request_info->interface))
        {
            tx_msg->convert_to_bytes(vector_tx_msg);
        }

        if (!vector_tx_msg.empty())
        {
            LOG_TRACE("sending Response message {" << tx_msg << "}")
            ip_endpoint_t src(request_info->dst.addr, request_info->dst.port);
            ip_endpoint_t dst(request_info->src.addr, request_info->src.port);
            if (request_info->is_reliable)
            {
                success = m_tcp_handler->send_message(std::move(vector_tx_msg), src, dst);
            }
            else
            {
                success = process_udp_message(std::move(vector_tx_msg),
                                              src,
                                              dst,
                                              e_send_trigger::NORMAL,
                                              service_instance);
            }
        }

        m_someip_map_handler.del_rx_request(tx_msg->get_request_id());
    }

    LOG_TRACE("END")
    return success;
}

/**
 * \brief Initializes UDP connection
 * \param[in] service_instance Service ID, Instance Id and Major Version
 * \param[in] src_addr Source address
 * \param[in] src_port Source port
 * \return True if successfully initialized, otherwise False
 */
bool someip_handler::init_udp(service_instance_t service_instance, const ara::core::String& src_addr, int src_port)
{
    LOG_TRACE("START")
    bool success = false;
    LOG_DEBUG("opening UDP connection { service:" << HEX_FORMAT(service_instance.service_id)
                                                  << "instance:" << HEX_FORMAT(service_instance.instance_id)
                                                  << "major:" << HEX_FORMAT(service_instance.major_ver)
                                                  << "addr:" << src_addr << "port:" << src_port << "}")
    // If is_instance_launched and process_init are running on the same port at the same time,
    // prevent udp_handler::init_udp or tcp_handler::init_tcp from being called multiple times with a mutex
    std::lock_guard<std::mutex> lock(m_process_init_mutex);
    success = process_init(false, src_port, 0, src_addr, "", e_socket_type::UDP, service_instance);
    LOG_TRACE("END")
    return success;
}

/**
 * \brief Initializes multicast
 * \param[in] service Service ID of the service or service instance
 * \param[in] instance Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] src_addr Source address
 * \param[in] src_port Source port
 * \param[in] multicast_addr Multicast address
 * \return True if successfully initialized, otherwise False
 */
bool someip_handler::init_multicast(service_id_t service,
                                    instance_id_t instance,
                                    major_version_t major,
                                    const ara::core::String& src_addr,
                                    int src_port,
                                    const ara::core::String& multicast_addr,
                                    int multicast_port)
{
    LOG_TRACE("START")
    bool success = false;
    service_instance_t service_instance{service, instance, major};
    e_launch_flag launch = is_instance_launched(service_instance,
                                                false,
                                                multicast_port,
                                                multicast_addr,
                                                e_socket_type::UDP_MULTICAST);
    ip_endpoint_t src(src_addr, src_port);
    ip_endpoint_t dst(src_addr, src_port);
    ip_endpoint_t multicast(multicast_addr, multicast_port);
    LOG_DEBUG("opening multicast UDP connection { service:" << HEX_FORMAT(service)
                                                            << "instance:" << HEX_FORMAT(instance)
                                                            << "addr:" << src_addr << "port:" << src_port << "}")
    if (launch == e_launch_flag::NEW_PORT_LAUNCH)
    {
        success = m_udp_handler->init_udp(src, dst, service_instance, e_socket_type::UDP_MULTICAST, multicast, false);
    }
    else if (launch == e_launch_flag::SHARED_PORT_LAUNCH)
    {
        success = m_udp_handler->init_udp(src, dst, service_instance, e_socket_type::UDP_MULTICAST, multicast, true);
    }
    else if (launch == e_launch_flag::PORT_LAUNCHED)
    {
        success = true;
    }
    if (success && (launch != e_launch_flag::PORT_LAUNCHED))
    {
        so_addr_info protocol_key{false, multicast_port, multicast_addr, e_socket_type::UDP_MULTICAST};
        service_instance_t instance_key{service, instance, major};
        // check if connection was closed during init_udp()
        {
            std::lock_guard<std::mutex> lock(m_instance_mutex);
            auto key_itr = m_instance.find(protocol_key);
            if (key_itr != m_instance.end())
            {
                m_instance[protocol_key][instance_key] = true;
            }
        }
    }
    LOG_TRACE("END")
    return success;
}

/**
 * \brief Initializes TCP connection
 * \param[in] service_instance Service ID, Instance ID and Major Version
 * \param[in] src_addr Source address
 * \param[in] src_port Source port
 * \param[in] dst_addr Destination address
 * \param[in] dst_port Destination port
 * \param[in] server True if server, otherwise False
 * \return True if successfully initialized, otherwise False
 */
bool someip_handler::init_tcp(service_instance_t service_instance,
                              const ara::core::String& src_addr,
                              int src_port,
                              const ara::core::String& dst_addr,
                              int dst_port,
                              bool server)
{
    LOG_TRACE("START")

    e_socket_type socket_type = e_socket_type::TCP_CLIENT;
    if (server)
    {
        socket_type = e_socket_type::TCP_SERVER;
    }
    LOG_DEBUG("opening TCP connection { service:" << HEX_FORMAT(service_instance.service_id)
                                                  << "instance:" << HEX_FORMAT(service_instance.instance_id)
                                                  << "major:" << HEX_FORMAT(service_instance.major_ver)
                                                  << "addr:" << src_addr << "port:" << src_port << "}")
    // If is_instance_launched and process_init are running on the same port at the same time,
    // prevent udp_handler::init_udp or tcp_handler::init_tcp from being called multiple times with a mutex
    std::lock_guard<std::mutex> lock(m_process_init_mutex);
    bool success = process_init(true, src_port, dst_port, src_addr, dst_addr, socket_type, service_instance);
    LOG_TRACE("END")
    return success;
}

/**
 * \brief Stops connection and releases existing request timers
 * \return True if successfully stopped, otherwise False
 */
bool someip_handler::stop()
{
    bool success = false;
    ip_endpoint_t dst("", 0);
    // Mutex is used to prevent concurrent access to tx request map
    {
        std::lock_guard<std::mutex> request_lock(m_tx_request_mutex);
        tx_request_map_t request_map = m_someip_map_handler.get_tx_request_map();

        if (!request_map.empty())
        {
            for (auto& request : request_map)
            {
                if (!request.second->timer_thread.expired())
                {
                    request.second->timer_thread.lock()->stop_timer();
                    m_tmr_thr_pool.release_timer_thread(request.second->timer_thread);
                }
            }
        }
    }

    // stop active threads and timers used in accumulation handler
    m_accu_handler->stop();
    // stop active threads and timers used in TP handler
    m_tp_handler->stop();
    // stop active thread and timers used in TCP handler
    m_tcp_handler->stop();
    // stop active thread and timers used in UDP handler
    m_udp_handler->stop();

    instance_map_t instance;
    {
        std::lock_guard<std::mutex> lock(m_instance_mutex);
        instance = m_instance;
    }

    // clear all someip maps
    {
        std::lock_guard<std::mutex> lock(m_instance_mutex);
        m_instance.clear();
    }

    m_someip_map_handler.clear_all_someip_maps();

    return success;
}

/**
 * \brief Closes connection
 * \param[in] is_reliable True if reliable, otherwise False
 * \param[in] addr Source address
 * \param[in] port Source port
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \return True if successfully closed, otherwise False
 */
bool someip_handler::close_connection(bool is_reliable,
                                      const ara::core::String& addr,
                                      int port,
                                      service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major) const
{
    bool success = false;
    ip_endpoint_t dst("", 0);
    if (is_reliable)
    {
        success = m_tcp_handler->close_connection(addr, port, dst, true, service_id, instance_id, major);
    }
    else
    {
        success = m_udp_handler->close_connection(addr, port, true, service_id, instance_id, major);
    }
    return success;
}

/**
 * \brief Sends magic cookie in case of disconnection
 * \param[in] client True if client, otherwise False
 * \param[out] msg Magic cookie message
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \return True if successfully sent, otherwise False
 */
bool someip_handler::send_magic_cookie(const ip_endpoint_t& src, const ip_endpoint_t& dst) const
{
    LOG_TRACE("START")
    bool success = m_tcp_handler->send_magic_cookie(src, dst);
    LOG_TRACE("END")
    return success;
}

/**
 * \brief Processes received message
 * \param[in] src_endpoint Source endpoints
 * \param[in] dst_endpoint Destination endpoints
 * \param[in] received_msg_vec Message received
 * \param[in] is_reliable True if reliable, otherwise False
 */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
void someip_handler::process_rx_msg(const ip_endpoint_t& src_endpoint,
                                    const ip_endpoint_t& dst_endpoint,
                                    ara::core::Vector<uint8_t> received_msg_vec,
                                    bool is_reliable)
{
    LOG_TRACE("START")
    bool is_magic_cookie{false};
    std::list<byte_vector_t> messages;
    if (is_reliable)
    {
        is_magic_cookie = is_magic_cookie_message(received_msg_vec, src_endpoint);
        static_cast<void>(messages.emplace(messages.cend(), std::move(received_msg_vec)));
    }
    else
    {
        if (received_msg_vec.size() >= SIGNALBASED_HDR_FULL_LEN)
        {
            // Get message length
            uint32_t msg_len = 0U;

            msg_len = (static_cast<uint32_t>(received_msg_vec[IDX_LENGTH]) << 24U)
                      | (static_cast<uint32_t>(received_msg_vec[IDX_LENGTH + 1U]) << 16U)
                      | (static_cast<uint32_t>(received_msg_vec[IDX_LENGTH + 2U]) << 8U)
                      | static_cast<uint32_t>(received_msg_vec[IDX_LENGTH + 3U]);
            msg_len += MSG_ID_HEADER_SIZE;
            msg_len += LEN_HEADER_SIZE;

            // Check if accumulated message
            if (msg_len < received_msg_vec.size())
            {
                messages = m_accu_handler->parse_accumulated_data(received_msg_vec);
            }
            else if (msg_len == received_msg_vec.size())
            {
                static_cast<void>(messages.emplace(messages.cend(), std::move(received_msg_vec)));
            }
            else
            {
                LOG_WARN("could not process received message : malformed message , actual length is less than expected "
                         "length { src_addr:"
                         << src_endpoint.first << "src_port:" << src_endpoint.second
                         << "dst addr:" << dst_endpoint.first << "dst_port:" << dst_endpoint.second
                         << "actual length:" << received_msg_vec.size() << "expected length: " << msg_len << "}")
            }
        }
        else
        {
            LOG_WARN("could not process received message : malformed message , incomplete header { src addr:"
                     << src_endpoint.first << "src_port:" << src_endpoint.second << "dst addr:" << dst_endpoint.first
                     << "dst_port:" << dst_endpoint.second << "actual length:" << received_msg_vec.size() << "}")
        }
    }
    if (!is_magic_cookie)
    {
        for (byte_vector_t& msg : messages)
        {
            // get_instance id using msg, is_reliable, and dst_endpoint
            instance_id_t instance_id   = 0U;
            major_version_t major       = 0U;
            e_return_code return_status = get_instance_id_and_major(msg, is_reliable, dst_endpoint, instance_id, major);

            service_id_t service_id = static_cast<service_id_t>(
                static_cast<service_id_t>(static_cast<service_id_t>(msg[IDX_SERVICE_ID]) << 8U)
                | static_cast<service_id_t>(msg[IDX_SERVICE_ID + 1U]));
            method_id_t method_id = static_cast<method_id_t>(
                static_cast<method_id_t>(static_cast<method_id_t>(msg[IDX_METHOD_ID]) << 8U)
                | static_cast<method_id_t>(msg[IDX_METHOD_ID + 1U]));

            bool is_event = (method_id & 0x8000U) > 0U;

            if (e_return_code::E_OK == return_status)
            {
                bool signal_based{false};
                // validation
                e_return_code is_valid = someip_validator::validate_someip_message(msg,
                                                                                   is_reliable,
                                                                                   src_endpoint,
                                                                                   dst_endpoint,
                                                                                   instance_id,
                                                                                   major,
                                                                                   signal_based);
                // processing
                if (e_return_code::E_OK == is_valid)
                {
                    bool forward_msg{true};
                    if ((!is_reliable) && (!signal_based))
                    {
                        if ((msg[SOMEIP_MSG_TYPE_IDX] & TP_FLAG) == TP_FLAG)
                        {
                            forward_msg = false;
                            LOG_DEBUG("processing received TP message")
                            m_tp_handler->process_rx_tp_message(src_endpoint, dst_endpoint, std::move(msg), instance_id);
                        }
                    }
                    if (forward_msg)
                    {
                        LOG_DEBUG("processing received non-TP message")
                        forward_rx_msg(src_endpoint, dst_endpoint, std::move(msg), is_reliable, instance_id);
                    }
                }
                else
                {
                    if (is_reliable)
                    {
                        // Send magic cookie if message is not valid and TCP is configured
                        static_cast<void>(send_magic_cookie(dst_endpoint, src_endpoint));
                    }
                }
            }
            else if (e_return_code::E_UNKNOWN_EVENT == return_status)
            {
                auto event_info = m_someip_map_handler.get_event_info(service_id,
                                                                      instance_id,
                                                                      major,
                                                                      dst_endpoint,
                                                                      method_id);

                if ((event_info) && (e_subscriber_state::PENDING == event_info->state))
                {
                    // Execute when message is event and no ack/nack received yet
                    m_someip_map_handler.add_initial_event(service_id,
                                                           instance_id,
                                                           event_info->major,
                                                           event_info->eventgroup,
                                                           method_id,
                                                           src_endpoint,
                                                           dst_endpoint,
                                                           msg,
                                                           is_reliable);
                }
            }
            else
            {
                if (is_reliable)
                {
                    static_cast<void>(send_magic_cookie(dst_endpoint, src_endpoint));
                }

                /* Displays reason for discarding received event message when get_instance_id() does not return
                 * e_return_code::E_OK */
                if (e_return_code::E_NOT_OK == return_status)
                {
                    /* RULECHECKER_comment(1, 3, check_conditional_as_sub_expression, "since this is not sub expression", false) */
                    LOG_WARN("could not process received message : instance id not found { service:"
                             << HEX_FORMAT(service_id) << ((is_event) ? "event:" : "method:") << HEX_FORMAT(method_id)
                             << "addr:" << dst_endpoint.first << "port:" << dst_endpoint.second << "}")
                }
                else
                {
                    someip_validator::log_error(return_status, service_id, method_id, dst_endpoint, is_event);
                }
            }
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Checks whether the specified address is multicast
 *
 * \param addr IPv4 address of the destination endpint
 * \return true if the address is multicast, otherwise false
 */
bool someip_handler::is_multicast(uint32_t addr)
{
    bool is_valid{false};

    // [TPS_MANI_03005]
    // The IPv4 addresses reserved for multicast communication
    // are in the range 224.0.0.0 through 239.255.255.255
    if ((addr >= 0xE0000000) && (addr <= 0xEFFFFFFF))
    {
        is_valid = true;
    }

    return is_valid;
}

/**
 * \brief Retrieves instance id from routing info using message vector and destination endpoints
 * \param[in] msg_vec Message received
 * \param[in] is_reliable True if reliable, otherwise False
 * \param[in] dst Destination endpoint
 * \param[out] Instance ID in instance_id_t format
 * \param[out] major Major version of the service or service instance
 * \return Status of the get_instance_id() function
 */
e_return_code someip_handler::get_instance_id_and_major(ara::core::Vector<uint8_t>& msg_vec,
                                                        bool is_reliable,
                                                        const ip_endpoint_t& dst,
                                                        instance_id_t& instance_id,
                                                        major_version_t& major)
{
    e_return_code return_code_ = e_return_code::E_OK;
    service_id_t service_id    = static_cast<service_id_t>(
        static_cast<service_id_t>(static_cast<service_id_t>(msg_vec[IDX_SERVICE_ID]) << 8U)
        | static_cast<service_id_t>(msg_vec[IDX_SERVICE_ID + 1U]));
    method_id_t method_id = static_cast<method_id_t>(
        static_cast<method_id_t>(static_cast<method_id_t>(msg_vec[IDX_METHOD_ID]) << 8U)
        | static_cast<method_id_t>(msg_vec[IDX_METHOD_ID + 1U]));
    bool is_event = (method_id & 0x8000U) > 0U;
    if (is_event)
    {
        if (is_multicast(someip_utility::convert_ipv4_address_from_string(dst.first)))
        {
            return_code_ = m_someip_map_handler.get_multicast_instance(service_id, method_id, dst, instance_id, major);
        }
        else
        {
            // Retrieve required service using service id and dst endpoint
            std::shared_ptr<service_instance_config_s> required_service = m_cfg_mgr.get_required_service(service_id,
                                                                                                         dst);
            if (nullptr != required_service)
            {
                major = required_service->major_version.value;

                // Check if event is in SUBSCRIBED state already - using service id, instance id, endpoints, and
                // method_id
                auto event_info{m_someip_map_handler
                                    .get_event_info(service_id, required_service->instance_id, major, dst, method_id)};
                if (event_info)
                {
                    instance_id = required_service->instance_id;
                    if (!(e_subscriber_state::SUBSCRIBED == event_info->state))
                    {
                        return_code_ = e_return_code::E_UNKNOWN_EVENT;
                    }
                }
                else
                {
                    return_code_ = e_return_code::E_UNKNOWN_METHOD;
                }
            }
            else
            {
                return_code_ = e_return_code::E_UNKNOWN_SERVICE;
            }
        }
    }
    else
    {
        request_id_t request_id     = someip_utility::get_uint32_value(msg_vec, IDX_REQUEST_ID);
        major                       = static_cast<major_version_t>(msg_vec[IDX_INTERFACE_VER]);
        e_message_type message_type = static_cast<e_message_type>(msg_vec[IDX_MESSAGE_TYPE]);
        switch (message_type)
        {
        case e_message_type::REQUEST:
        case e_message_type::TP_REQUEST:
        case e_message_type::REQUEST_NO_RETURN:
        case e_message_type::TP_REQUEST_NO_RETURN:
        {
            ip_endpoint_sock_s endpoint;
            endpoint.addr                             = dst.first;
            endpoint.port                             = dst.second;
            rx_request_route_ptr_t request_route_info = m_someip_map_handler.get_rx_request_route(endpoint,
                                                                                                  is_reliable,
                                                                                                  service_id,
                                                                                                  major);
            if (nullptr != request_route_info)
            {
                instance_id = request_route_info->instance;
            }
            else
            {
                return_code_ = e_return_code::E_NOT_OK;
            }
            break;
        }
        case e_message_type::RESPONSE:
        case e_message_type::TP_RESPONSE:
        case e_message_type::ERROR:
        case e_message_type::TP_ERROR:
        {
            // Mutex is used to ensure that tx request map is updated before access
            std::lock_guard<std::mutex> lock(m_tx_request_mutex);
            tx_request_info_ptr_t request_info = m_someip_map_handler.get_tx_request(request_id);
            if (nullptr != request_info)
            {
                instance_id = request_info->instance_id;
            }
            else
            {
                return_code_ = e_return_code::E_NOT_OK;
            }

            break;
        }
        default:
            return_code_ = e_return_code::E_WRONG_MESSAGE_TYPE;
            break;
        }
    }
    return return_code_;
}

/**
 * \brief Retrieves serializer type from config
 * \param[in] msg_vec Message received
 * \param[in] dst Destination endpoints
 * \return Serializer type in string format
 */
e_serializer someip_handler::get_serializer(ara::core::Vector<uint8_t>& msg_vec, const ip_endpoint_t& dst)
{
    e_serializer serializer = e_serializer::E_SOMEIP;
    service_id_t service_id = static_cast<service_id_t>(
        static_cast<service_id_t>(static_cast<service_id_t>(msg_vec[IDX_SERVICE_ID]) << 8U)
        | static_cast<service_id_t>(msg_vec[IDX_SERVICE_ID + 1U]));
    method_id_t method_id = static_cast<method_id_t>(
        static_cast<method_id_t>(static_cast<method_id_t>(msg_vec[IDX_METHOD_ID]) << 8U)
        | static_cast<method_id_t>(msg_vec[IDX_METHOD_ID + 1U]));
    bool is_event = (method_id & 0x8000U) > 0U;
    if (is_event)
    {
        std::shared_ptr<service_instance_config_s> req_service_cfg = m_cfg_mgr.get_required_service(service_id, dst);
        if (nullptr != req_service_cfg)
        {
            // Find the event ID in the config
            std::shared_ptr<event_config_s> get_event = m_cfg_mgr.get_event(req_service_cfg, method_id);
            if (nullptr != get_event)
            {
                serializer = get_event->serializer;
            }
        }
    }
    return serializer;
}

/**
 * \brief Checks if message is a magic cookie
 * \param[in] msg_vec Message received
 * \param[in] msg_vec Message received
 * \return True if message is a magic cookie, otherwise False
 */
bool someip_handler::is_magic_cookie_message(ara::core::Vector<uint8_t>& msg_vec, const ip_endpoint_t& src_endpoint)
{
    service_id_t service_id = static_cast<service_id_t>(
        static_cast<service_id_t>(static_cast<service_id_t>(msg_vec[IDX_SERVICE_ID]) << 8U)
        | static_cast<service_id_t>(msg_vec[IDX_SERVICE_ID + 1U]));
    method_id_t method_id = static_cast<method_id_t>(
        static_cast<method_id_t>(static_cast<method_id_t>(msg_vec[IDX_METHOD_ID]) << 8U)
        | static_cast<method_id_t>(msg_vec[IDX_METHOD_ID + 1U]));
    bool is_magic_cookie = false;
    if (((service_id == SOMEIP_SID_MAGIC_COOKIE) && (method_id == SOMEIP_MID_MAGIC_COOKIE_CLIENT))
        || ((service_id == SOMEIP_SID_MAGIC_COOKIE) && (method_id == SOMEIP_MID_MAGIC_COOKIE_SERVER)))
    {
        is_magic_cookie = true;
        LOG_DEBUG("received Magic Cookie message { src_addr:" << src_endpoint.first
                                                              << "src_port:" << src_endpoint.second << "}")
    }
    return is_magic_cookie;
}

/**
 * \brief Helper function for processing received message
 * \param[in] src_endpoint Source endpoints
 * \param[in] dst_endpoint Destination endpoints
 * \param[in] received_msg_vec Message received
 * \param[in] is_reliable True if reliable, otherwise False
 * \param[in] instance_id Instance ID of the service or service instance
 */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
void someip_handler::forward_rx_msg(const ip_endpoint_t& src_endpoint,
                                    const ip_endpoint_t& dst_endpoint,
                                    ara::core::Vector<uint8_t> received_msg_vec,
                                    bool is_reliable,
                                    instance_id_t instance_id)
{
    LOG_TRACE("START")

    e_serializer serializer              = get_serializer(received_msg_vec, dst_endpoint);
    std::shared_ptr<message_impl> rx_msg = std::make_shared<message_impl>(std::move(received_msg_vec), serializer);

    if (nullptr != rx_msg)
    {
        bool is_event = (rx_msg->get_method_id() & 0x8000U) > 0U;
        rx_msg->set_instance_id(instance_id);
        if (is_event)
        {
            process_rx_notification(std::move(rx_msg), serializer);
        }
        else
        {
            switch (rx_msg->get_message_type())
            {
            case e_message_type::REQUEST:
            case e_message_type::REQUEST_NO_RETURN:
                process_rx_request(src_endpoint, dst_endpoint, std::move(rx_msg), is_reliable);
                break;
            case e_message_type::RESPONSE:
            case e_message_type::ERROR:
                process_rx_response(src_endpoint, dst_endpoint, std::move(rx_msg));
                break;
            default:
                break;
            }
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Processes received request
 * \param[in] src_endpoint Source endpoints
 * \param[in] dst_endpoint Destination endpoints
 * \param[out] msg Request message received
 * \param[in] is_reliable True if reliable, otherwise False
 */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void someip_handler::process_rx_request(const ip_endpoint_t& src_endpoint,
                                        const ip_endpoint_t& dst_endpoint,
                                        std::shared_ptr<message_impl> msg,
                                        bool is_reliable) const
{
    LOG_TRACE("START")

    ip_endpoint_sock_s endpoint;
    endpoint.addr = dst_endpoint.first;
    endpoint.port = dst_endpoint.second;

    rx_request_route_ptr_t rx_route = m_someip_map_handler.get_rx_request_route(endpoint,
                                                                                is_reliable,
                                                                                msg->get_service_id(),
                                                                                msg->get_interface_version());

    if (nullptr != rx_route)
    {
        if (rx_route->methods.end()
            != std::find(rx_route->methods.begin(), rx_route->methods.end(), msg->get_method_id()))
        {
            if (msg->get_message_type() == e_message_type::REQUEST)
            {
                rx_request_info_ptr_t request_info = std::make_shared<rx_request_info_s>();
                request_info->is_reliable          = is_reliable;
                request_info->src.addr             = src_endpoint.first;
                request_info->src.port             = src_endpoint.second;
                request_info->dst.addr             = dst_endpoint.first;
                request_info->dst.port             = dst_endpoint.second;
                request_info->message_id           = msg->get_message_id();
                request_info->interface            = msg->get_interface_version();

                m_someip_map_handler.add_rx_request(msg->get_request_id(), request_info);
            }
            /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Enum type used as function parameter can be ignored.", false) */
            m_msg_handler(std::move(msg), e_serializer::E_SOMEIP);
        }
        else
        {
            LOG_WARN("could not process received Request : unrecognized Method ID { service:"
                     << HEX_FORMAT(msg->get_service_id()) << "method:" << HEX_FORMAT(msg->get_method_id()) << "}")
        }
    }
    else
    {
        LOG_WARN("could not process received Request : unrecognized Service ID { service:"
                 << HEX_FORMAT(msg->get_service_id()) << "method:" << HEX_FORMAT(msg->get_method_id()) << "}")
    }
    LOG_TRACE("END")
}

/**
 * \brief Processes received response
 * \param[in] src_endpoint Source endpoints
 * \param[in] dst_endpoint Destination endpoints
 * \param[out] msg Response message received
 */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void someip_handler::process_rx_response(const ip_endpoint_t& src_endpoint,
                                         const ip_endpoint_t& dst_endpoint,
                                         std::shared_ptr<message_impl> msg)
{
    LOG_TRACE("START")

    // Mutex used to ensure that map is updated before processing
    std::unique_lock<std::mutex> lock(m_tx_request_mutex);
    tx_request_info_ptr_t request_info = m_someip_map_handler.get_tx_request(msg->get_request_id());

    if (nullptr != request_info)
    {
        if ((msg->get_message_id() == request_info->message_id)
            && (msg->get_interface_version() == request_info->interface)
            && (0 == src_endpoint.first.compare(request_info->dst.addr))
            && (0 == dst_endpoint.first.compare(request_info->src.addr))
            && (src_endpoint.second == request_info->dst.port) && (dst_endpoint.second == request_info->src.port))
        {
            if (!request_info->timer_thread.expired())
            {
                request_info->timer_thread.lock()->stop_timer();
                m_tmr_thr_pool.release_timer_thread(request_info->timer_thread);
            }

            m_someip_map_handler.del_tx_session(msg->get_session_id());
            m_someip_map_handler.del_tx_request(msg->get_request_id());
            lock.unlock();
            /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Enum type used as function parameter can be ignored.", false) */
            m_msg_handler(std::move(msg), e_serializer::E_SOMEIP);
        }
    }
    else
    {
        LOG_WARN("could not process received Response : unrecognized Request ID { service:"
                 << HEX_FORMAT(msg->get_service_id()) << "method:" << HEX_FORMAT(msg->get_method_id())
                 << "request:" << HEX_FORMAT(msg->get_request_id()) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Processes received notification
 * \param[out] msg Notification message received
 * \param[out] serializer Serializer of the event
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void someip_handler::process_rx_notification(std::shared_ptr<message_impl> msg, e_serializer serializer) const
{
    LOG_TRACE("START")
    /* RULECHECKER_comment(1, 5, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    LOG_DEBUG("received" << ((e_serializer::E_SOMEIP == serializer) ? "someip" : "signal-based")
                         << "serialized message {"
                         << "service:" << HEX_FORMAT(msg->get_service_id()) << "instance:"
                         << HEX_FORMAT(msg->get_instance_id()) << "major:" << HEX_FORMAT(msg->get_interface_version())
                         << "event:" << HEX_FORMAT(msg->get_event_id()) << "}")
    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Enum type used as function parameter can be ignored.", false) */
    m_msg_handler(std::move(msg), serializer);
    LOG_TRACE("END")
}

/**
 * \brief Updates session ID
 * \param[in] session_id Session ID of the service or service instance
 * \return Session ID in uint16_t format
 */
session_id_t someip_handler::update_session_id(session_id_t session_id)
{
    LOG_TRACE("START")
    session_id_t local_session_id = session_id;
    do
    {
        if (local_session_id == MAX_SESSION_ID)
        {
            local_session_id = ZERO_SESSION_ID;
        }
        local_session_id = static_cast<session_id_t>(local_session_id + MIN_SESSION_ID);
    } while (m_someip_map_handler.get_tx_session(local_session_id) == e_session_flag::E_FOUND);
    if (m_someip_map_handler.get_tx_session(local_session_id) == e_session_flag::E_MAX_SIZE)
    {
        local_session_id = ZERO_SESSION_ID;
    }
    else
    {
        m_someip_map_handler.add_tx_session(local_session_id);
    }
    LOG_TRACE("END")
    return local_session_id;
}

/**
 * \brief Deletes request ID and session ID upon expiration
 * \param[in] request_id Request ID of the service or service instance
 */
void someip_handler::on_expiry_tx_request(request_id_t request_id)
{
    // Mutex is used to ensure tx request expiration is handled before map is accessed again
    std::lock_guard<std::mutex> lock(m_tx_request_mutex);
    LOG_DEBUG("request timer has expired { request:" << HEX_FORMAT(request_id) << "}")
    tx_request_info_ptr_t request_info = m_someip_map_handler.get_tx_request(request_id);
    if (request_info != nullptr)
    {
        if (!request_info->timer_thread.expired())
        {
            m_tmr_thr_pool.release_timer_thread(request_info->timer_thread);
            request_info->timer_thread = std::weak_ptr<timer_thread_impl>();
        }
    }
    m_someip_map_handler.del_tx_request();
    m_someip_map_handler.del_tx_session();
}

/**
 * \brief Checks if instance is already launched
 * \param[in] service_instance Service ID, Instance ID and Major Version
 * \param[in] is_reliable True if reliable, otherwise False
 * \param[in] port Source port
 * \param[in] addr Source address
 * \param[in] socket_type Socket type
 * \return Launch flag value
 */
e_launch_flag someip_handler::is_instance_launched(service_instance_t service_instance,
                                                   bool is_reliable,
                                                   int port,
                                                   const ara::core::String& addr,
                                                   e_socket_type socket_type)
{
    LOG_TRACE("START")
    e_launch_flag launch_flag = e_launch_flag::DONT_LAUNCH;
    so_addr_info protocol_key{is_reliable, port, addr, socket_type};
    {
        std::unique_lock<std::mutex> lock(m_instance_mutex);
        auto key_itr = m_instance.find(protocol_key);
        if (key_itr != m_instance.end())
        {
            e_socket_type instance_socket_type{key_itr->first.socket_type};
            if (socket_type == instance_socket_type)
            {
                launch_flag  = e_launch_flag::SHARED_PORT_LAUNCH;
                auto val_itr = key_itr->second.find(service_instance);
                if (val_itr != key_itr->second.end())
                {
                    if (val_itr->second)
                    {
                        lock.unlock();
                        launch_flag = e_launch_flag::PORT_LAUNCHED;
                    }
                    else
                    {
                        // initializes m_instance to check if endpoint deleted during initialization of socket
                        m_instance[protocol_key][service_instance] = false;
                        lock.unlock();
                        launch_flag = e_launch_flag::NEW_PORT_LAUNCH;
                    }
                }
            }
            else
            {
                lock.unlock();
                static ara::core::Map<e_socket_type, ara::core::String> socket_type_str
                    = {{e_socket_type::UDP, "UDP (unicast)"},
                       {e_socket_type::UDP_MULTICAST, "UDP (multicast)"},
                       {e_socket_type::TCP_CLIENT, "TCP Client"},
                       {e_socket_type::TCP_SERVER, "TCP Server"}};
                ara::core::String expected = socket_type_str[socket_type];
                ara::core::String actual   = socket_type_str[instance_socket_type];
                LOG_DEBUG("socket already initialized { addr:" << addr << "port:" << port << "expected:" << expected
                                                               << "actual:" << actual << "}")
            }
        }
        else
        {
            // initializes m_instance to check if endpoint deleted during initialization of socket
            m_instance[protocol_key][service_instance] = false;
            lock.unlock();
            launch_flag = e_launch_flag::NEW_PORT_LAUNCH;
        }
    }
    LOG_TRACE("END")
    return launch_flag;
}

/**
 * \brief Updates the connection instance
 * \param[in] is_reliable True if reliable, otherwise False
 * \param[in] port Source port
 * \param[in] addr Source address
 */
void someip_handler::update_connection_instance(bool is_reliable, int port, const ara::core::String& addr)
{
    std::lock_guard<std::mutex> lock(m_instance_mutex);
    auto key_itr = m_instance.find(so_addr_info{is_reliable, port, addr, e_socket_type::UNKNOWN});
    if (key_itr != m_instance.end())
    {
        static_cast<void>(m_instance.erase(key_itr));
    }
}

/**
 * \brief Inform TCP handler for service instance availability
 * \param[in] src Source endpoints
 * \param[in] service_instance Service ID, Instance ID and Major Version
 */
void someip_handler::stop_service_instance(const ip_endpoint_t& src, const service_instance_t service_instance)
{
    // inform tcp handler of service availability = false
    m_tcp_handler->stop_service_instance(src, service_instance);

    // Update m_instance map of service availability = false
    std::lock_guard<std::mutex> lock(m_instance_mutex);
    auto key_itr = m_instance.find(so_addr_info{true, static_cast<int>(src.second), src.first, e_socket_type::UNKNOWN});
    if (key_itr != m_instance.end())
    {
        auto is_active = key_itr->second.find(service_instance);
        if (is_active->second)
        {
            is_active->second = false;
        }
    }
}

/**
 * \brief Callback function for notifying connection status updates
 * \param[in] server    Server's address and port
 * \param[in] client    Client's address and port
 * \param[in] connected Connection status (true:established, false:closed)
 */
void someip_handler::on_connection_update(const ip_endpoint_t& server, const ip_endpoint_t& client, bool connected)
{
    if (connected)
    {
        add_tcp_client(server, client);
    }
    else
    {
        del_tcp_client(server, client);
    }
}

/**
 * \brief
 * \param[in] is_reliable True if reliable, otherwise False
 * \param[in] src_port Source port
 * \param[in] dst_port Destination port
 * \param[in] src_addr Source address
 * \param[in] dst_addr Destination address
 * \param[in] socket_type Socket type
 * \param[in] service_instance Service ID, Instance ID and Major Version
 * \param[in] launch Launch flag
 * \param[in] is_server True if server, otherwise False
 */
bool someip_handler::process_init(bool is_reliable,
                                  int src_port,
                                  int dst_port,
                                  const ara::core::String& src_addr,
                                  const ara::core::String& dst_addr,
                                  e_socket_type socket_type,
                                  service_instance_t service_instance,
                                  e_launch_flag launch)
{
    LOG_TRACE("START")
    bool success{false};
    if (launch == e_launch_flag::DEFAULT)
    {
        launch = is_instance_launched(service_instance, is_reliable, src_port, src_addr, socket_type);
    }
    ip_endpoint_t src(src_addr, src_port);
    ip_endpoint_t dst(dst_addr, dst_port);

    if (is_reliable)
    {
        if (launch == e_launch_flag::NEW_PORT_LAUNCH)
        {
            success = m_tcp_handler->init_tcp(src, dst, service_instance, socket_type, false);
        }
        else if (launch == e_launch_flag::SHARED_PORT_LAUNCH)
        {
            success = m_tcp_handler->init_tcp(src, dst, service_instance, socket_type, true);
        }
        else if (launch == e_launch_flag::PORT_LAUNCHED)
        {
            success = true;
        }
    }
    else
    {
        if (launch == e_launch_flag::NEW_PORT_LAUNCH)
        {
            success = m_udp_handler->init_udp(src, dst, service_instance, socket_type, ip_endpoint_t("", 0), false);
        }
        else if (launch == e_launch_flag::SHARED_PORT_LAUNCH)
        {
            success = m_udp_handler->init_udp(src, dst, service_instance, socket_type, ip_endpoint_t("", 0), true);
        }
        else if (launch == e_launch_flag::PORT_LAUNCHED)
        {
            success = true;
        }
    }

    if ((success) && (launch != e_launch_flag::PORT_LAUNCHED))
    {
        so_addr_info protocol_key{is_reliable, src_port, src_addr, socket_type};
        // check if connection was closed during init_udp() and init_tcp()
        std::lock_guard<std::mutex> lock(m_instance_mutex);
        auto key_itr = m_instance.find(protocol_key);
        if (key_itr != m_instance.end())
        {
            m_instance[protocol_key][service_instance] = true;
        }
    }
    LOG_TRACE("END")
    return success;
}

/**
 * \brief Adds event route in m_tx_route_event_map if event does not exist
 * else updates payload, client and session id
 * \param[out] tx_msg Event message
 * \param[out] get_event Event related config info
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void someip_handler::add_event_info(std::shared_ptr<message> tx_msg, std::shared_ptr<event_config_s> get_event)
{
    tx_route_event_ptr_t event_route = m_someip_map_handler.get_tx_route_event(tx_msg->get_service_id(),
                                                                               tx_msg->get_instance_id(),
                                                                               tx_msg->get_interface_version(),
                                                                               tx_msg->get_event_id());
    if (nullptr == event_route)
    {
        // processing when event ID does not exist in the route event map
        tx_route_event_ptr_t route_info = std::make_shared<tx_route_event_s>();
        route_info->payload             = tx_msg->get_payload();
        route_info->is_field            = get_event->is_field;
        route_info->serializer          = get_event->serializer;
        route_info->if_version          = tx_msg->get_interface_version();
        if (e_serializer::E_SIGNALBASED != get_event->serializer)
        {
            route_info->client_id  = tx_msg->get_client_id();
            route_info->session_id = tx_msg->get_session_id();
        }
        if (route_info->is_field)
        {
            m_someip_map_handler.add_tx_route_event(tx_msg->get_service_id(),
                                                    tx_msg->get_instance_id(),
                                                    tx_msg->get_interface_version(),
                                                    tx_msg->get_event_id(),
                                                    route_info);
        }
    }
    else
    {
        // update route event map payload value
        event_route->payload = tx_msg->get_payload();
        if (e_serializer::E_SIGNALBASED != get_event->serializer)
        {
            event_route->client_id  = tx_msg->get_client_id();
            event_route->session_id = tx_msg->get_session_id();
        }
    }
}

/**
 * \brief Sets event source endpoints and checks if port is set
 * \param[out] service_cfg Server side config info
 * \param[out] src_addr Source address
 * \param[out] src_port_udp Source port UDP
 * \param[out] src_port_tcp Source port TCP
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void someip_handler::get_event_src_endpoints(std::shared_ptr<service_instance_config_s> service_cfg,
                                             ara::core::String& src_addr,
                                             port_t& src_port_udp,
                                             port_t& src_port_tcp)
{
    if (service_cfg->static_sd_enabled)
    { // Static SD values
        src_addr     = service_cfg->static_sd_config.src_ip_addr.ip_addr;
        src_port_tcp = service_cfg->static_sd_config.src_ip_addr.tcp_port;
        src_port_udp = service_cfg->static_sd_config.src_ip_addr.udp_port;
    }
    else
    { // Dynamic SD values
        src_addr     = service_cfg->src_addresses.front();
        src_port_udp = service_cfg->src_ports.udp_port;
        src_port_tcp = service_cfg->src_ports.tcp_port;
    }
}

/**
 * \brief Initializes TCP/UDP connection for the specified service instance
 * \param[in] service  Service identifier
 * \param[in] instance Instance identifier of service
 * \param[in] major    Major version of the service or service instance
 * \param[in] route    TCP/UDP information
 * \param[in] protocol_type Transport protocol to use
 */
bool someip_handler::init_connection(service_id_t service,
                                     instance_id_t instance,
                                     major_version_t major,
                                     tx_request_route_s& route,
                                     protocol_type transport_protocol)
{
    LOG_TRACE("START")
    bool ret            = false;
    bool is_tcp_enabled = false;
    bool is_udp_enabled = false;
    bool udp_result     = false;
    service_instance_t service_instance{service, instance, major};

    // Open TCP source addr and port
    if (((!route.tcp.src.addr.empty()) && (0U != route.tcp.src.port))
        && ((protocol_type::UDP_TCP == transport_protocol) || (protocol_type::TCP == transport_protocol)))
    {
        is_tcp_enabled = true;
        ret            = init_tcp(service_instance,
                       route.tcp.src.addr,
                       static_cast<int>(route.tcp.src.port),
                       route.tcp.dst.addr,
                       static_cast<int>(route.tcp.dst.port),
                       route.tcp.is_server);
    }

    // Open UDP source addr and port
    if (((!route.udp.src.addr.empty()) && (0U != route.udp.src.port))
        && ((protocol_type::UDP_TCP == transport_protocol) || (protocol_type::UDP == transport_protocol)))
    {
        is_udp_enabled = true;
        udp_result     = init_udp(service_instance, route.udp.src.addr, static_cast<int>(route.udp.src.port));
    }

    if ((is_tcp_enabled) && (is_udp_enabled))
    {
        ret = static_cast<bool>(static_cast<uint8_t>(ret) & static_cast<uint8_t>(udp_result));
    }
    else
    {
        if (is_udp_enabled)
        {
            ret = udp_result;
        }
    }

    LOG_TRACE("END")
    return ret;
}

/**
 * \brief Checks whether TCP client is already connected
 * \param[in] src   Service's source endpoint
 * \param[in] dst   Client's endpoint
 * \return true if TCP client is connected, otherwise false
 */
bool someip_handler::has_tcp_client(const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    bool found = false;

    std::lock_guard<std::mutex> lock(m_tcp_session_mutex);
    if (m_tcp_session.find(src) != m_tcp_session.end())
    {
        auto itr = std::find(m_tcp_session[src].begin(), m_tcp_session[src].end(), dst);
        found    = (itr != m_tcp_session[src].end());
    }

    return found;
}

/**
 * \brief Adds the specified endpoint as TCP client
 * \param[in] src   Service's source endpoint
 * \param[in] dst   Client's endpoint
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
void someip_handler::add_tcp_client(const ip_endpoint_t& src, ip_endpoint_t dst)
{
    std::lock_guard<std::mutex> lock(m_tcp_session_mutex);
    // Allocate memory for new client lists
    if (m_tcp_session.find(src) == m_tcp_session.end())
    {
        try
        {
            m_tcp_session[src].reserve(static_cast<size_t>(TCP_MAX_PEER_CONNECTION));
        }
        catch (std::exception& e)
        {
            LOG_ERROR("exception occurred:" << e.what())
        }
    }

    // Add client if it does not exist
    auto itr = std::find(m_tcp_session[src].begin(), m_tcp_session[src].end(), dst);
    if (itr == m_tcp_session[src].end())
    {
        m_tcp_session[src].emplace_back(std::move(dst));
    }
}

/**
 * \brief Removes the specified endpoint as TCP client
 * \param[in] src   Service's source endpoint
 * \param[in] dst   Client's endpoint
 */
void someip_handler::del_tcp_client(const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    std::lock_guard<std::mutex> lock(m_tcp_session_mutex);
    if (m_tcp_session.find(src) != m_tcp_session.end())
    {
        // Delete client if it exists
        auto itr = std::find(m_tcp_session[src].begin(), m_tcp_session[src].end(), dst);
        if (itr != m_tcp_session[src].end())
        {
            /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
            static_cast<void>(m_tcp_session[src].erase(itr));
        }

        // Delete from map if client list is empty
        if (m_tcp_session[src].empty())
        {
            static_cast<void>(m_tcp_session.erase(src));
        }
    }
}

/**
 * \brief Gets the number of connected client to TCP Server
 * \param[in] src Service's source endpoint
 * \return number of connected clients
 */
int someip_handler::get_client_count(const ip_endpoint_t& src) const
{
    return m_tcp_handler->get_client_count(src);
}

/**
 * \brief Initiates the closing of server
 * \param[in] src Service's source endpoint
 * \return true if server is closed, otherwise false
 */
bool someip_handler::close_server(const ip_endpoint_t& src) const
{
    return m_tcp_handler->close_server(src);
}

/**
 * \brief Processes saved initial event
 * \param[in] service Service ID of the service or service instance
 * \param[in] instance Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] eventgroup Eventgroup ID of the service or service instance
 * \param[in] event Event ID of the received message
 * \return
 */
void someip_handler::process_initial_event_msg(service_id_t service,
                                               instance_id_t instance,
                                               major_version_t major,
                                               eventgroup_id_t eventgroup,
                                               event_id_t event)
{
    // Get tx subs info from map
    auto tx_subs_info{m_someip_map_handler.get_tx_subscribe(service, instance, eventgroup, major)};

    if (tx_subs_info)
    {
        // Get initial event info from tx_subs_info
        auto init_event_ptr{tx_subs_info->rx_event_list.find(event)};
        if ((init_event_ptr != tx_subs_info->rx_event_list.end()) && (init_event_ptr->second))
        {
            bool signal_based{false};
            // validation
            e_return_code is_valid = someip_validator::validate_someip_message(init_event_ptr->second->msg,
                                                                               init_event_ptr->second->is_reliable,
                                                                               tx_subs_info->src_endpoint,
                                                                               init_event_ptr->second->dst_endpoint,
                                                                               instance,
                                                                               major,
                                                                               signal_based);
            // processing
            if (e_return_code::E_OK == is_valid)
            {
                bool forward_msg{true};
                if ((!init_event_ptr->second->is_reliable) && (!signal_based))
                {
                    if ((init_event_ptr->second->msg[SOMEIP_MSG_TYPE_IDX] & TP_FLAG) == TP_FLAG)
                    {
                        forward_msg = false;
                        LOG_DEBUG("processing received TP message")
                        m_tp_handler->process_rx_tp_message(tx_subs_info->src_endpoint,
                                                            init_event_ptr->second->dst_endpoint,
                                                            std::move(init_event_ptr->second->msg),
                                                            instance);
                    }
                }
                if (forward_msg)
                {
                    LOG_DEBUG("processing received non-TP message")
                    forward_rx_msg(tx_subs_info->src_endpoint,
                                   init_event_ptr->second->dst_endpoint,
                                   std::move(init_event_ptr->second->msg),
                                   init_event_ptr->second->is_reliable,
                                   instance);
                }
            }
            else
            {
                if (init_event_ptr->second->is_reliable)
                {
                    // Send magic cookie if message is not valid and TCP is configured
                    static_cast<void>(
                        send_magic_cookie(init_event_ptr->second->dst_endpoint, tx_subs_info->src_endpoint));
                }
            }
        }
    }
}

} // namespace someip
} // namespace com
} // namespace ara
