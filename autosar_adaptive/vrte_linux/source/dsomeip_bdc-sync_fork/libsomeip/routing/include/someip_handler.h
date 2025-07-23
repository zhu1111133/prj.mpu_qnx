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

#ifndef SOMEIP_SOMEIP_HANDLER_H
#define SOMEIP_SOMEIP_HANDLER_H

#include "accumulation_handler.h"
#include "config_manager.h"
#include "defines.h"
#include "enumeration_types.h"
#include "message_impl.h"
#include "primitive_types.h"
#include "someip_map_handler.h"
#include "someip_utility.h"
#include "tcp_handler.h"
#include "timer_thread_pool.h"
#include "tp_handler.h"
#include "udp_handler.h"

#include <functional>
#include <memory>

#define REQUEST_TIMEOUT_SECONDS (1500) //increased timeout value to support large delay in methods

namespace ara
{
namespace com
{
namespace someip
{
using instance_val_t = ara::core::Map<service_instance_t, bool>;
using instance_map_t = ara::core::Map<so_addr_info, instance_val_t>;
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
using msg_cbk_t         = std::function<void(std::shared_ptr<message_impl>, e_serializer serializer)>;
using tcp_session_map_t = ara::core::Map<ip_endpoint_t, ara::core::Vector<ip_endpoint_t>>;

class someip_handler : public std::enable_shared_from_this<someip_handler>
{
public:
    someip_handler();
    ~someip_handler();
    // rule of five
    someip_handler(const someip_handler&)            = delete;
    someip_handler(someip_handler&&)                 = delete;
    someip_handler& operator=(const someip_handler&) = delete;
    someip_handler& operator=(someip_handler&&)      = delete;
    void set_message_handler(const msg_cbk_t& handler);
    void init();
    bool stop();
    bool send_magic_cookie(const ip_endpoint_t& src, const ip_endpoint_t& dst) const;
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool send_someip_msg(std::shared_ptr<message> tx_msg);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool send_initial_event(std::shared_ptr<message> tx_msg, const event_endpoint_s& endpoints);
    bool init_tcp(service_instance_t service_instance,
                  const ara::core::String& src_addr,
                  int src_port,
                  const ara::core::String& dst_addr,
                  int dst_port,
                  bool server);
    bool init_udp(service_instance_t service_instance, const ara::core::String& src_addr, int src_port);
    bool init_multicast(service_id_t service,
                        instance_id_t instance,
                        major_version_t major,
                        const ara::core::String& src_addr,
                        int src_port,
                        const ara::core::String& multicast_addr,
                        int multicast_port);
    bool close_connection(bool is_reliable,
                          const ara::core::String& addr,
                          int port,
                          service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major) const;
    void update_connection_instance(bool is_reliable, int port, const ara::core::String& addr);
    bool init_connection(service_id_t service,
                         instance_id_t instance,
                         major_version_t major,
                         tx_request_route_s& route,
                         protocol_type transport_protocol);
    // For Subscribe validation
    bool has_tcp_client(const ip_endpoint_t& src, const ip_endpoint_t& dst);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
    void add_tcp_client(const ip_endpoint_t& src, ip_endpoint_t dst);
    void del_tcp_client(const ip_endpoint_t& src, const ip_endpoint_t& dst);
    void stop_service_instance(const ip_endpoint_t& src, const service_instance_t service_instance);
    // TCP connection
    int get_client_count(const ip_endpoint_t& src) const;
    bool close_server(const ip_endpoint_t& src) const;

    // For initial event
    void process_initial_event_msg(service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major,
                                   eventgroup_id_t eventgroup,
                                   event_id_t event);

private:
    void on_expiry_tx_request(request_id_t request_id);

    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    void process_rx_msg(const ip_endpoint_t& src_endpoint,
                        const ip_endpoint_t& dst_endpoint,
                        ara::core::Vector<uint8_t> received_msg_vec,
                        bool is_reliable);
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    void forward_rx_msg(const ip_endpoint_t& src_endpoint,
                        const ip_endpoint_t& dst_endpoint,
                        ara::core::Vector<uint8_t> received_msg_vec,
                        bool is_reliable,
                        instance_id_t instance_id);
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void process_rx_request(const ip_endpoint_t& src_endpoint,
                            const ip_endpoint_t& dst_endpoint,
                            std::shared_ptr<message_impl> msg,
                            bool is_reliable) const;
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void process_rx_response(const ip_endpoint_t& src_endpoint,
                             const ip_endpoint_t& dst_endpoint,
                             std::shared_ptr<message_impl> msg);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void process_rx_notification(std::shared_ptr<message_impl> msg, e_serializer serializer) const;
    void on_connection_update(const ip_endpoint_t& server, const ip_endpoint_t& client, bool connected);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool process_request(std::shared_ptr<message> message);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool process_response(std::shared_ptr<message> message);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool process_notification(std::shared_ptr<message> tx_msg);
    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool send_events(const ip_endpoint_t& tcp_src,
                     const ip_endpoint_t& udp_src,
                     const event_endpoint_s& endpoint,
                     ara::core::Vector<ip_endpoint_t>& sent_events,
                     std::shared_ptr<message_impl> message,
                     e_transport_protocol tx_protocol,
                     e_serializer serializer);
    bool process_init(bool is_reliable,
                      int src_port,
                      int dst_port,
                      const ara::core::String& src_addr,
                      const ara::core::String& dst_addr,
                      e_socket_type socket_type,
                      service_instance_t service_instance,
                      e_launch_flag launch = e_launch_flag::DEFAULT);
    static session_id_t update_session_id(session_id_t session_id);
    static bool is_event_sent(ara::core::Vector<ip_endpoint_t>& sent_events, const ip_endpoint_t& endpoint);
    static bool is_port_set(bool is_reliable, port_t src, port_t dst);
    bool check_protocol_launch(bool is_reliable,
                               bool is_server,
                               const service_instance_t service_instance,
                               const ip_endpoint_t& src,
                               const ip_endpoint_t& dst);
    static e_transport_protocol get_event_transport_protocol(const std::pair<port_t, port_t>& src,
                                                             const std::pair<port_t, port_t>& dst,
                                                             const std::pair<int, int>& multicast_info,
                                                             bool is_reliable);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    bool process_udp_message(ara::core::Vector<uint8_t> tx_message,
                             const ip_endpoint_t& src,
                             const ip_endpoint_t& dst,
                             e_send_trigger trigger,
                             const service_instance_t instance);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void get_event_src_endpoints(std::shared_ptr<service_instance_config_s> service_cfg,
                                        ara::core::String& src_addr,
                                        port_t& src_port_udp,
                                        port_t& src_port_tcp);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void add_event_info(std::shared_ptr<message> tx_msg, std::shared_ptr<event_config_s> get_event);
    e_launch_flag is_instance_launched(service_instance_t service_instance,
                                       bool is_reliable,
                                       int port,
                                       const ara::core::String& addr,
                                       e_socket_type socket_type);
    e_return_code get_instance_id_and_major(ara::core::Vector<uint8_t>& msg_vec,
                                            bool is_reliable,
                                            const ip_endpoint_t& dst,
                                            instance_id_t& instance_id,
                                            major_version_t& major);
    e_serializer get_serializer(ara::core::Vector<uint8_t>& msg_vec, const ip_endpoint_t& dst);
    static bool is_magic_cookie_message(ara::core::Vector<uint8_t>& msg_vec, const ip_endpoint_t& src_endpoint);
    static bool is_multicast(uint32_t addr);

    session_id_t m_session_id_request;
    config_manager& m_cfg_mgr;

    std::shared_ptr<udp_handler> m_udp_handler;
    std::shared_ptr<tcp_handler> m_tcp_handler;

    std::mutex m_instance_mutex{};
    instance_map_t m_instance{};

    msg_cbk_t m_msg_handler{};
    std::shared_ptr<tp_handler> m_tp_handler;
    std::shared_ptr<accumulation_handler> m_accu_handler;

    tcp_session_map_t m_tcp_session{};
    std::mutex m_tcp_session_mutex{};
    std::mutex m_tx_request_mutex{};
    std::mutex m_process_init_mutex{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
