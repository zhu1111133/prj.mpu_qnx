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

#ifndef SOMEIP_UDP_HANDLER_H
#define SOMEIP_UDP_HANDLER_H

#include "config_manager.h"
#include "enumeration_types.h"
#include "log_manager.h"
#include "protocol_handler.h"
#include "thread_pool.h"
#include "udp_communicator.h"

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <map>
#include <memory>
#include <mutex>
#include <thread>

#include <queue>

namespace ara
{
namespace com
{
namespace someip
{
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
using udp_msg_cbk_t = std::function<void(const ip_endpoint_t&, const ip_endpoint_t&, ara::core::Vector<uint8_t>, bool)>;
using delete_instace_cbk_t = std::function<void(bool, int, const ara::core::String&)>;
using sd_link_status_cbk_t = std::function<void(const service_instance_t, e_link_state_type)>;
/**
 * \brief Class used for keeping the information of endpoint and data
 */
class udp_rx_queue_entry_s final
{
public:
    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ip_endpoint_t src;
    ip_endpoint_t dst;
    ara::core::Vector<uint8_t> data;

    udp_rx_queue_entry_s() : src{}, dst{}, data{}
    {
    }
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
    udp_rx_queue_entry_s(ip_endpoint_t src_, ip_endpoint_t dst_, ara::core::Vector<uint8_t> data_)
        : src(std::move(src_)), dst(std::move(dst_)), data(std::move(data_))
    {
    }
};
using udp_rx_queue_entry_ptr_t = std::shared_ptr<udp_rx_queue_entry_s>;
/**
 * \brief Struct used for keeping the information of endpoint and udp info
 */
struct udp_info
{
    /* RULECHECKER_comment(1, 14, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    int socket                = -1;
    e_socket_type socket_type = e_socket_type::UNKNOWN;

    std::queue<udp_rx_queue_entry_ptr_t> msg_queue{};
    std::mutex msg_mutex{};
    std::mutex rcv_mutex{};
    std::condition_variable start_process{};
    std::condition_variable finish_recv{};
    std::atomic<bool> stop_loop{false};
    std::atomic<bool> stop_recv{false};
    std::atomic<bool> stop_poll{false};
    ip_endpoint_t src_endpoint{};
    ip_endpoint_t dst_endpoint{};
    ara::core::Vector<service_instance_t> service_instances{};
};
using UDP_INFO_MAP = ara::core::Map<ip_endpoint_t, udp_info>;
/**
 * \brief Message class used for methods and variables from udp_handler
 */
class udp_handler : public std::enable_shared_from_this<udp_handler>, public protocol_handler
{
public:
    /**
     * \brief Constructor
     */
    udp_handler();
    /**
     * \brief Destructor
     */
    ~udp_handler() override;
    // rule of five
    udp_handler(const udp_handler&) = delete;
    udp_handler(udp_handler&&)      = delete;
    udp_handler& operator=(const udp_handler&) = delete;
    udp_handler& operator=(udp_handler&&) = delete;
    /**
     * \brief Function used to send messages
     * \param[in] tx_message Message to be sent
     * \param[in] src Source endpoints
     * \param[in] dst Destination endpoints
     * \return True if success, otherwise False
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
    bool send_message(ara::core::Vector<uint8_t> tx_message, const ip_endpoint_t& src, const ip_endpoint_t& dst);
    /**
     * \brief Function used for initializing UDP connections
     * \param[in] src Source port and address
     * \param[in] dst Destination port and address
     * \param[in] service_instance Service ID and Instance ID
     * \param[in] socket_type Server or Client socket type
     * \param[in] multicast_addr Multicast address
     * \param[in] share_port True if shared port, otherwise False
     * \param[in] is_sd True if trigger is from SD, otherwise False
     * \return True if success, otherwise False
     */
    bool init_udp(const ip_endpoint_t& src,
                  const ip_endpoint_t& dst,
                  const service_instance_t service_instance,
                  e_socket_type socket_type,
                  const ip_endpoint_t& multicast = ip_endpoint_t("", 0),
                  bool share_port                = false,
                  bool is_sd                     = false);
    /**
     * \brief Sets the callback to be called when a message is received
     * \param[in] handler Function to be called when a message is received
     */
    void set_msg_handler(const udp_msg_cbk_t& handler);
    /**
     * \brief Closes UDP connection
     * \param[in] addr Source address
     * \param[in] src_port Source port
     * \param[in] sd_close True if closing is triggered by SD, otherwise False
     * \param[in] service Service ID of the service or service instance
     * \param[in] instance Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \return True if success, otherwise False
     */
    bool close_connection(const ara::core::String& addr,
                          int src_port,
                          bool sd_close          = false,
                          service_id_t service   = 0U,
                          instance_id_t instance = 0U,
                          major_version_t major  = 0U);
    /**
     * \brief Sets the callback to be called when a socket is closed
     * \param[in] handler Function to be called when socket is closed
     */
    void set_delete_handler(const delete_instace_cbk_t& handler);
    /**
     * \brief Sets the callback to be called when a message is received
     * \param[in] handler Function to be called when a message is received
     */
    void set_link_state_handler(const sd_link_status_cbk_t& handler);
    /**
     * \brief Checks the socket type of a given endpoint
     * \param[in] src Source port and address
     * \return Socket type
     */
    e_socket_type get_socket_type(const ip_endpoint_t& src);
    /**
     * \brief Stops running threads, closes UDP connections, and clears map info
     */
    void stop();

private:
    void start_rx_thread(const ip_endpoint_t& src, const ip_endpoint_t& dst);
    void start_monitor_thread(const ip_endpoint_t& src_endpoint);
    void set_udp_info(int socket,
                      e_socket_type socket_type,
                      const ip_endpoint_t& src,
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
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
    void notify_someip_handler(const ip_endpoint_t& src,
                               const ip_endpoint_t& dst,
                               ara::core::Vector<uint8_t> rx_message) const;
    void sd_close_connection(const ip_endpoint_t& src, const service_instance_t service);
    /* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
    bool process_send_message(UDP_INFO_MAP::iterator& src_itr,
                              e_socket_type sock_type,
                              const ip_endpoint_t& dst_key,
                              ara::core::Vector<uint8_t> tx_message) const;
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
    bool notify_poll_cbk(ara::core::Vector<uint8_t> rx_message, const ip_endpoint_t& src, const ip_endpoint_t& dst);
    bool process_closing(const ip_endpoint_t& src,
                         const service_instance_t service,
                         e_socket_type socket_type,
                         bool sd_close,
                         UDP_INFO_MAP::iterator search);
    void process_rx_msg(const ip_endpoint_t& src, const ip_endpoint_t& dst);
    bool continue_processing(const ip_endpoint_t& src);
    static int manage_socket(const ip_endpoint_t& src, const ara::core::String& interface, e_socket_type socket_type, socket_op_timeout_s bind_timeout);
    int close_udp_connection(const ip_endpoint_t& src);
    void set_udp_socket_options(const ip_endpoint_t& src, int fd, e_socket_type socket_type, bool is_sd);
    void monitor_link_state(const ip_endpoint_t& src_endpoint);

    UDP_INFO_MAP m_udp_info_map{};
    udp_msg_cbk_t m_msg_handler{};
    std::shared_ptr<udp_communicator> m_udp_communicator;
    config_manager& m_cfg_mgr;
    delete_instace_cbk_t m_delete_handler{};
    sd_link_status_cbk_t m_sd_link_state_handler{};
    std::mutex m_udp_map_mutex{};
    std::atomic<bool> m_stopped;

    std::condition_variable m_udp_socket_cv{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
