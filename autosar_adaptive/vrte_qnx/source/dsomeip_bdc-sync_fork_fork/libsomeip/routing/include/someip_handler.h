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

#define REQUEST_TIMEOUT_SECONDS (600)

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
/**
 * \brief Class used for creating/sending someip messages and connection handling
 */
class someip_handler : public std::enable_shared_from_this<someip_handler>
{
public:
    /**
     * \brief Constructor
     */
    someip_handler();
    /**
     * \brief Destructor
     */
    ~someip_handler();
    // rule of five
    /**
     * \brief This function is deleted
     */
    someip_handler(const someip_handler&) = delete;
    /**
     * \brief This function is deleted
     */
    someip_handler(someip_handler&&) = delete;
    /**
     * \brief This function is deleted
     */
    someip_handler& operator=(const someip_handler&) = delete;
    /**
     * \brief This function is deleted
     */
    someip_handler& operator=(someip_handler&&) = delete;
    /**
     * \brief Sets message handler
     * \param[in] handler Function which processes received message
     */
    void set_message_handler(const msg_cbk_t& handler);
    /**
     * \brief Initializes someip_handler
     */
    void init();
    /**
     * \brief Stops connection and releases existing request timers
     * \return True if successfully stopped, otherwise False
     */
    bool stop();
    /**
     * \brief Sends magic cookie in case of disconnection
     * \param[in] src Source endpoints
     * \param[in] dst Destination endpoints
     * \return True if successfully sent, otherwise False
     */
    bool send_magic_cookie(const ip_endpoint_t& src, const ip_endpoint_t& dst) const;
    /**
     * \brief Sends the SOME/IP message
     * \param[out] tx_msg Shared pointer of message to send
     * \return True if successfully sent, otherwise False
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool send_someip_msg(std::shared_ptr<message> tx_msg);
    /**
     * \brief Sends initial event
     * \param[out] tx_msg Shared pointer of message to send
     * \param[in] endpoints Endpoints to where the initial event should be sent
     * \return True if successfully sent, otherwise False
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool send_initial_event(std::shared_ptr<message> tx_msg, const event_endpoint_s& endpoints);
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
    bool init_tcp(service_instance_t service_instance,
                  const ara::core::String& src_addr,
                  int src_port,
                  const ara::core::String& dst_addr,
                  int dst_port,
                  bool server);
    /**
     * \brief Initializes UDP connection
     * \param[in] service_instance Service ID, Instance Id and Major Version
     * \param[in] src_addr Source address
     * \param[in] src_port Source port
     * \return True if successfully initialized, otherwise False
     */
    bool init_udp(service_instance_t service_instance, const ara::core::String& src_addr, int src_port);
    /**
     * \brief Initializes multicast
     * \param[in] service Service ID of the service or service instance
     * \param[in] instance Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] src_addr Source address
     * \param[in] src_port Source port
     * \param[in] multicast_addr Multicast address
     * \param[in] multicast_port Multicast port
     * \return True if successfully initialized, otherwise False
     */
    bool init_multicast(service_id_t service,
                        instance_id_t instance,
                        major_version_t major,
                        const ara::core::String& src_addr,
                        int src_port,
                        const ara::core::String& multicast_addr,
                        int multicast_port);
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
    bool close_connection(bool is_reliable,
                          const ara::core::String& addr,
                          int port,
                          service_id_t service_id,
                          instance_id_t instance_id,
                          major_version_t major) const;
    /**
     * \brief Updates the connection instance
     * \param[in] is_reliable True if reliable, otherwise False
     * \param[in] port Source port
     * \param[in] addr Source address
     */
    void update_connection_instance(bool is_reliable, int port, const ara::core::String& addr);
    /**
     * \brief Initializes TCP/UDP connection for the specified service instance
     * \param[in] service  Service identifier
     * \param[in] instance Instance identifier of service
     * \param[in] major    Major version of the service or service instance
     * \param[in] route    TCP/UDP information
     * \param[in] transport_protocol Transport protocol to use
     * \return true if the connection has been established, otherwise false
     */
    bool init_connection(service_id_t service,
                         instance_id_t instance,
                         major_version_t major,
                         tx_request_route_s& route,
                         protocol_type transport_protocol);
    /**
     * \brief Checks whether TCP client is already connected
     * \param[in] src   Service's source endpoint
     * \param[in] dst   Client's endpoint
     * \return true if TCP client is connected, otherwise false
     * \note This is used for subscribe validation
     */
    bool has_tcp_client(const ip_endpoint_t& src, const ip_endpoint_t& dst);
    /**
     * \brief Adds the specified endpoint as TCP client
     * \param[in] src   Service's source endpoint
     * \param[in] dst   Client's endpoint
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
    void add_tcp_client(const ip_endpoint_t& src, ip_endpoint_t dst);
    /**
     * \brief Removes the specified endpoint as TCP client
     * \param[in] src   Service's source endpoint
     * \param[in] dst   Client's endpoint
     */
    void del_tcp_client(const ip_endpoint_t& src, const ip_endpoint_t& dst);
    /**
     * \brief Inform TCP handler for service instance availability
     * \param[in] src Source endpoints
     * \param[in] service_instance Service ID, Instance ID and Major Version
     */
    void stop_service_instance(const ip_endpoint_t& src, const service_instance_t service_instance);
    /**
     * \brief Gets the number of connected client to TCP Server
     * \param[in] src Service's source endpoint
     * \return number of connected clients
     * \note TCP Connection
     */
    int get_client_count(const ip_endpoint_t& src) const;
    /**
     * \brief Initiates the closing of server
     * \param[in] src Service's source endpoint
     * \return true if server is closed, otherwise false
     */
    bool close_server(const ip_endpoint_t& src) const;
    /**
     * \brief Processes saved initial event
     * \param[in] service Service ID of the service or service instance
     * \param[in] instance Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] eventgroup Eventgroup ID of the service or service instance
     * \param[in] event Event ID of the received message
     * \note For initial event
     */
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
    bool m_stopped;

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

    std::condition_variable m_tcp_client_connected_cv{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
