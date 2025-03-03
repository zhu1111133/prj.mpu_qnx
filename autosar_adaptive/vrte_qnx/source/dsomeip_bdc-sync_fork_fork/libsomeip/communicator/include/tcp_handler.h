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

#ifndef SOMEIP_TCP_HANDLER_H
#define SOMEIP_TCP_HANDLER_H

#include "config_manager.h"
#include "defines.h"
#include "enumeration_types.h"
#include "log_manager.h"
#include "message_impl.h"
#include "protocol_handler.h"
#include "tcp_communicator.h"
#include "thread_pool.h"

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <map>
#include <memory>
#include <mutex>

#include <queue>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Struct used for keeping information of endpoint and data
 */
struct tcp_rx_queue_entry_s
{
    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ip_endpoint_t src{};
    ip_endpoint_t dst{};
    ara::core::Vector<uint8_t> data{};
};

using fd_value_t  = std::pair<int, std::atomic<bool>>;
using msg_queue_t = std::pair<ara::core::Vector<uint8_t>, ip_endpoint_t>;
/* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
using vector_msg_cbk_t
    = std::function<void(const ip_endpoint_t&, const ip_endpoint_t&, ara::core::Vector<uint8_t>, bool)>;
using tcp_instace_cbk_t        = std::function<void(bool, int, const ara::core::String&)>;
using conn_update_cb_t         = std::function<void(const ip_endpoint_t&, const ip_endpoint_t&, bool)>;
using tcp_rx_queue_entry_ptr_t = std::shared_ptr<tcp_rx_queue_entry_s>;
using dst_ip_endpoint_t        = ip_endpoint_t;
using src_ip_endpoint_t        = ip_endpoint_t;
using segmented_value_t        = std::pair<tcp_rx_queue_entry_ptr_t, length_t>;
using tcp_instance_val_t       = std::pair<service_instance_t, bool>;

/**
 * \brief Struct used for keeping information of the information needs for tcp
 */
struct tcp_info
{
    tcp_info() : socket(-1), socket_type(e_socket_type::UNKNOWN)
    {
    }

    tcp_info(int s_socket, e_socket_type s_socket_type) : socket(s_socket), socket_type(s_socket_type)
    {
    }

    /* RULECHECKER_comment(1, 15, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    int socket;
    e_socket_type socket_type;
    ara::core::Map<dst_ip_endpoint_t, std::queue<tcp_rx_queue_entry_ptr_t>> msg_queue{};
    ara::core::Map<dst_ip_endpoint_t, std::mutex> msg_mutex{};
    ara::core::Map<dst_ip_endpoint_t, std::mutex> rcv_mutex{};
    ara::core::Map<dst_ip_endpoint_t, std::condition_variable> start_process{};
    ara::core::Map<dst_ip_endpoint_t, std::condition_variable> finish_recv{};
    std::atomic<bool> stop_loop{false};
    std::atomic<bool> stop_recv{false};
    std::atomic<bool> stop_poll{false};
    src_ip_endpoint_t src_endpoint{};
    dst_ip_endpoint_t dst_endpoint{};
    ara::core::Map<src_ip_endpoint_t, fd_value_t> fds{};
    ara::core::Vector<tcp_instance_val_t> service_instances{};
    ara::core::Map<src_ip_endpoint_t, segmented_value_t> segmented_val{};
};
using TCP_INFO_MAP = ara::core::Map<ip_endpoint_t, tcp_info>;
/**
 * \brief Message class used for methods and variables from tcp_handler
 */
class tcp_handler : public std::enable_shared_from_this<tcp_handler>, public protocol_handler
{
public:
    /**
     * \brief Constructor
     */
    tcp_handler();
    /**
     * \brief Destructor
     */
    ~tcp_handler() override;
    // rule of five
    tcp_handler(const tcp_handler&) = delete;
    tcp_handler(tcp_handler&&)      = delete;
    tcp_handler& operator=(const tcp_handler&) = delete;
    tcp_handler& operator=(tcp_handler&&) = delete;
    /**
     * \brief Function used to send messages
     * \param[in] tx_message Message to be sent
     * \param[in] src_addr Source address
     * \param[in] dest_addr Destination address
     * \param[in] src_port Source port
     * \param[in] dest_port Destination port
     * \return True if success, otherwise False
     */
    bool send_message(ara::core::Vector<uint8_t>&& tx_message, const ip_endpoint_t& src, const ip_endpoint_t& dst);
    /**
     * \brief Function used for sending magic cookie messages
     * \param[in] src Source endpoints
     * \param[in] dst Destination endpoints
     */
    bool send_magic_cookie(const ip_endpoint_t& src, const ip_endpoint_t& dst);
    /**
     * \brief Closes server listen socket
     * \param[in] src Source endpoints
     * \param[out] dst Destination endpoint
     * \return True if success, otherwise False
     */
    bool close_listen_socket(const ip_endpoint_t& src, const ip_endpoint_t& dst);
    /**
     * \brief Closes TCP connection
     * \param[in] addr Source address
     * \param[in] src_port Source port
     * \param[in] dst Destination endpoints
     * \param[in] sd_close True if closing is triggered by SD, otherwise False
     * \param[in] service Service ID of the service or service instance
     * \param[in] instance Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \return True if success, otherwise False
     */
    bool close_connection(const ara::core::String& addr,
                          int src_port,
                          const ip_endpoint_t& dst = ip_endpoint_t("", 0),
                          bool sd_close            = false,
                          service_id_t service     = 0U,
                          instance_id_t instance   = 0U,
                          major_version_t major    = 0U);
    /**
     * \brief Function used for initializing TCP connections
     * \param[in] src Source port and address
     * \param[in] dst Destination port and address
     * \param[in] service_instance Service ID and Instance ID
     * \param[in] socket_type Server or Client socket type
     * \param[in] share_port True if shared port, otherwise False
     * \return True if success, otherwise False
     */
    bool init_tcp(const ip_endpoint_t& src,
                  const ip_endpoint_t& dst,
                  const service_instance_t service_instance,
                  e_socket_type socket_type,
                  bool share_port = false);
    /**
     * \brief Sets the callback to be called when a message is received
     * \param[in] handler Function to be called when a message is received
     */
    void set_msg_handler(const vector_msg_cbk_t& handler);
    /**
     * \brief Sets the callback to be called when a socket is closed
     * \param[in] handler Function to be called when socket is closed
     */
    void set_delete_handler(const tcp_instace_cbk_t& handler);
    /**
     * \brief Notifies callback when a new peer connected
     * \param[in] handler Function to be called when a new endpoint is received
     */
    void set_connection_update_handler(const conn_update_cb_t& handler);
    /**
     * \brief Helper function for creating magic cookie messages
     * \param[out] message SOME/IP message information
     * \param[in] method_id Method ID of the service or service instance
     * \param[in] msg_type Message type
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void create_magic_cookie(std::shared_ptr<message_impl> message,
                                    method_id_t method_id,
                                    e_message_type msg_type);
    /**
     * \brief Helper function for setting service instance availability to false
     *  triggered by stop offer in server side
     * \param[in] src Source endpoints
     * \param[in] service Service ID and Instance ID
     */
    void stop_service_instance(const ip_endpoint_t& src, const service_instance_t service_instance);
    /**
     * \brief Function used for getting the number of connected clients
     * \param[in] src Source endpoints
     * \return int client_count as number of connected clients
     */
    int get_client_count(const ip_endpoint_t& src);
    /**
     * \brief Function used for shutting & closing server
     * \param[in] src Source endpoints
     * \return is_server_closed bool: true, if successfully closed otherwise, false
     */
    bool close_server(const ip_endpoint_t& src);
    /**
     * \brief Stops running threads, closes TCP connections, and clears map info
     */
    void stop();

private:
    void start_rx_thread(const ip_endpoint_t& src, const ip_endpoint_t& dst);
    void set_tcp_info(int socket,
                      e_socket_type socket_type,
                      const ip_endpoint_t& src,
                      const ip_endpoint_t& dst,
                      const service_instance_t service_instance);
    void accept_cbk(const ara::core::String& addr,
                    int src_port,
                    const ip_endpoint_t& dst,
                    const service_instance_t service_instance);
    void receive_cbk(const ara::core::String& src_addr,
                     int src_port,
                     const ara::core::String& dst_addr = "",
                     int dst_port                      = 0);
    void poll_cbk(const ara::core::String& src_addr,
                  int src_port,
                  const ara::core::String& dst_addr = "",
                  int dst_port                      = 0);
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    void notify_someip_handler(const ip_endpoint_t& src,
                               const ip_endpoint_t& dst,
                               ara::core::Vector<uint8_t> rx_message) const;
    void sd_close_connection(const ip_endpoint_t& src, const service_instance_t service);
    void process_rx_msg(const ip_endpoint_t& src, const ip_endpoint_t& dst);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    bool notify_poll_cbk(ara::core::Vector<uint8_t> rx_message,
                         const ip_endpoint_t& src,
                         const ip_endpoint_t& rx_entry_dst,
                         const ip_endpoint_t& map_dst);
    bool process_closing(const ip_endpoint_t& src,
                         const ip_endpoint_t& dst,
                         const service_instance_t service,
                         e_socket_type socket_type,
                         bool sd_close,
                         TCP_INFO_MAP::iterator search);
    bool continue_processing(const ip_endpoint_t& src, const ip_endpoint_t& dst, e_socket_type socket_type);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool process_segmented_packet(const ip_endpoint_t& src, const ip_endpoint_t& dst, tcp_rx_queue_entry_ptr_t rx_entry);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool process_multiple_packet(const ip_endpoint_t& src, const ip_endpoint_t& dst, tcp_rx_queue_entry_ptr_t rx_entry);
    void prepend_partial_header(const ip_endpoint_t& src, const ip_endpoint_t& dst, tcp_rx_queue_entry_ptr_t rx_entry);
    void store_partial_message(const ip_endpoint_t& src,
                               const ip_endpoint_t& dst,
                               ara::core::Vector<uint8_t> partial,
                               size_t start_index,
                               size_t end_index);
    int manage_socket(const ip_endpoint_t& src, const ip_endpoint_t& dst, e_socket_type socket_type);
    int connect_client_socket(const ip_endpoint_t& src,
                              const ip_endpoint_t& dst,
                              int& socket,
                              socket_op_poll_t timeout_bind_polling);
    int close_peer_connection(const ip_endpoint_t& src, const ip_endpoint_t& dst, TCP_INFO_MAP::iterator search);
    void set_tcp_socket_options(const ip_endpoint_t& src, int fd) const;
    void set_tcp_socket_keep_alive(int fd, const service_instance_t instance) const;

    TCP_INFO_MAP m_tcp_info_map{};
    vector_msg_cbk_t m_msg_handler{};
    std::shared_ptr<tcp_communicator> m_tcp_communicator;
    config_manager& m_cfg_mgr;
    tcp_instace_cbk_t m_delete_handler{};
    conn_update_cb_t m_conn_update_handler{};
    std::mutex m_tcp_map_mutex{};
    bool m_stopped;

    std::condition_variable m_tcp_socket_cv{};
    ara::core::Map<std::pair<ip_endpoint_t, ip_endpoint_t>, ara::core::Vector<uint8_t>> m_incomplete_rx_headers;
    std::mutex m_mutex_incomplete_rx_headers;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
