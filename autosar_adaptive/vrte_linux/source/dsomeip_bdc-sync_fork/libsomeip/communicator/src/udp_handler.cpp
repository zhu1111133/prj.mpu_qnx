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

#include "udp_handler.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
udp_handler::udp_handler()
    : m_udp_communicator(std::make_shared<udp_communicator>()),
      m_cfg_mgr(config_manager::get_instance()),
      m_stopped(false)
{
}

/**
 * \brief Destructor
 */
udp_handler::~udp_handler()
{
    // clear UDP map info
    std::unique_lock<std::mutex> map_info_lock(m_udp_map_mutex);
    if (!m_udp_info_map.empty())
    {
        m_udp_info_map.clear();
        map_info_lock.unlock();
    }
}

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
bool udp_handler::init_udp(const ip_endpoint_t& src,
                           const ip_endpoint_t& dst,
                           const service_instance_t service_instance,
                           e_socket_type socket_type,
                           const ip_endpoint_t& multicast,
                           bool share_port,
                           bool is_sd)
{
    LOG_TRACE("START")
    bool return_value            = false;
    bool is_interface_name_added = false;

    ip_endpoint_t key = src;
    if (socket_type == e_socket_type::UDP_MULTICAST)
    {
        key = multicast;
    }

    if (share_port)
    {
        set_udp_info(m_udp_info_map[key].socket,
                     m_udp_info_map[key].socket_type,
                     m_udp_info_map[key].src_endpoint,
                     m_udp_info_map[key].dst_endpoint,
                     service_instance);
        return true;
    }
    else
    {
        // Check if socket type is not multicast to allow multiple src address to be
        // binded to a multicast socket
        if (socket_type == e_socket_type::UDP)
        {
            // Check if socket exists in the map already and waits for socket info to be
            // deleted properly before creating a new socket
            std::unique_lock<std::mutex> lock(m_udp_map_mutex);
            auto weak_ptr_self = std::weak_ptr<udp_handler>(shared_from_this());
            while (!m_stopped && !m_udp_socket_cv.wait_for(lock, std::chrono::milliseconds(100), [weak_ptr_self, key]() {
                auto weak_ptr_self_copy = weak_ptr_self.lock();
                bool ret                = true;
                static bool is_printed  = false;
                if (weak_ptr_self_copy)
                {
                    ret = (weak_ptr_self_copy->m_udp_info_map.count(key) == 0U);
                    if ((!ret) && (!is_printed))
                    {
                        LOG_DEBUG("could not create socket : waiting for socket to be closed { endpoint:"
                                  << key.first << ":" << key.second << "}")
                        is_printed = true;
                    }
                }
                return ret;
            }))
            {
            }
            lock.unlock();
        }
        int socket = UNINITIALIZED_SOCKET;

        if ((socket_type == e_socket_type::UDP) || (socket_type == e_socket_type::UDP_MULTICAST))
        {
            socket       = manage_socket(key, src.first, socket_type);
            return_value = ((socket != UNINITIALIZED_SOCKET) ? true : false);
            if (return_value)
            {
                set_udp_info(socket, socket_type, key, dst, service_instance);
                set_udp_socket_options(src, socket, socket_type, is_sd);

                if (is_sd)
                {
                    // add network interface name in interface map
                    is_interface_name_added = m_udp_communicator->add_interface_name(socket, src.first);
                }
            }
        }

        if (return_value)
        {
            ip_endpoint_t init_dst("", 0);
            start_rx_thread(key, init_dst);
            if (is_sd)
            {
                if (is_interface_name_added)
                {
                    start_monitor_thread(src);
                }
                else
                {
                    LOG_ERROR("monitoring thread not started : could not retrieve interface name"
                              << "{ fd:" << socket << "src_addr:" << src.first << "src_port:" << src.second << "}")
                }
            }
        }
    }

    LOG_TRACE("END")
    return return_value;
}

/**
 * \brief Stops running threads, closes UDP connections, and clears map info
 */
void udp_handler::stop()
{
    UDP_INFO_MAP::iterator udp_info;
    m_stopped = true;
    for (udp_info = m_udp_info_map.begin(); udp_info != m_udp_info_map.end(); ++udp_info)
    {
        if (!udp_info->second.stop_loop.load(std::memory_order_acquire))
        {
            std::lock_guard<std::mutex> msg_lock(udp_info->second.msg_mutex);
            udp_info->second.stop_loop.store(true, std::memory_order_release);
        }
        udp_info->second.start_process.notify_all();

        if (!udp_info->second.stop_recv.load(std::memory_order_acquire))
        {
            std::lock_guard<std::mutex> rcv_lock(udp_info->second.rcv_mutex);
            udp_info->second.stop_recv.store(true, std::memory_order_release);
        }

        if (!udp_info->second.stop_poll.load(std::memory_order_acquire))
        {
            std::lock_guard<std::mutex> rcv_lock(udp_info->second.rcv_mutex);
            udp_info->second.stop_poll.store(true, std::memory_order_release);
        }
        udp_info->second.finish_recv.notify_all();

        // close connection and clear maps
        for (auto& service_instance : udp_info->second.service_instances)
        {
            static_cast<void>(close_connection(udp_info->first.first,
                                               static_cast<int>(udp_info->first.second),
                                               true,
                                               service_instance.service_id,
                                               service_instance.instance_id,
                                               service_instance.major_ver));
        }
    }

    // stop sending and receiving of UDP messages
    m_udp_communicator->stop();
}

/**
 * \brief Sets the callback to be called when a message is received
 * \param[in] handler Function to be called when a message is received
 */
void udp_handler::set_link_state_handler(const sd_link_status_cbk_t& handler)
{
    m_sd_link_state_handler = handler;
}

/**
 * \brief Checks the socket type of a given endpoint
 * \param[in] src Source port and address
 * \return Socket type
 */
e_socket_type udp_handler::get_socket_type(const ip_endpoint_t& src)
{
    LOG_TRACE("START")
    e_socket_type ret = e_socket_type::UNKNOWN;
    auto src_itr      = m_udp_info_map.find(src);
    if (src_itr != m_udp_info_map.end())
    {
        ret = src_itr->second.socket_type;
    }
    LOG_TRACE("END")
    return ret;
}

/**
 * \brief Function used to send messages
 * \param[in] tx_message Message to be sent
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \return True if success, otherwise False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
bool udp_handler::send_message(ara::core::Vector<uint8_t> tx_message, const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    LOG_TRACE("START")
    bool return_value = false;

    auto src_itr = m_udp_info_map.find(src);
    if (src_itr != m_udp_info_map.end())
    {
        // regular message/processed tp message/accumulated message
        return_value = process_send_message(src_itr, src_itr->second.socket_type, dst, std::move(tx_message));
    }
    else
    {
        LOG_ERROR("could not send message : socket not yet initialized"
                  << "{ addr:" << src.first << "port:" << src.second << "}")
    }
    LOG_TRACE("END")
    return return_value;
}

/**
 * \brief Helper function for sending messages
 * \param[in] src_itr m_udp_info_map iterator
 * \param[in] sock_type Socket type
 * \param[in] dst_key Destination endpoints
 * \param[in] tx_message Message to be sent
 * \return True if success, otherwise False
 */
/* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
bool udp_handler::process_send_message(UDP_INFO_MAP::iterator& src_itr,
                                       e_socket_type sock_type,
                                       const ip_endpoint_t& dst_key,
                                       ara::core::Vector<uint8_t> tx_message) const
{
    bool return_value(false);

    if ((sock_type == e_socket_type::UDP) || (sock_type == e_socket_type::UDP_MULTICAST))
    {
        return_value = m_udp_communicator->send_message(std::move(tx_message),
                                                        dst_key.first,
                                                        dst_key.second,
                                                        src_itr->second.socket);
    }

    return return_value;
}

/**
 * \brief Callback function for received messages
 * \param[in] src_addr Source address
 * \param[in] src_port Source port
 * \param[in] dst_addr Destination address
 * \param[in] dst_port Destination port
 */
void udp_handler::receive_cbk(const ara::core::String& src_addr,
                              int src_port,
                              const ara::core::String& dst_addr,
                              int dst_port)
{
    ip_endpoint_t info_key(src_addr, src_port);
    ip_endpoint_t dst(dst_addr, dst_port);
    auto search = m_udp_info_map.find(info_key);
    if (search != m_udp_info_map.end())
    {
        // Prepare buffer, allocate enough memory in advance
        ara::core::Vector<uint8_t> rx_message;
        try
        {
            rx_message.reserve(UDP_MTU);
        }
        catch (std::exception& e)
        {
            LOG_ERROR("exception occurred :" << e.what())
        }

        if ((search->second.socket_type == e_socket_type::UDP)
            || (search->second.socket_type == e_socket_type::UDP_MULTICAST))
        {
            while (!m_stopped && (m_udp_info_map.find(info_key) != m_udp_info_map.end()))
            {
                if (m_udp_info_map[info_key].stop_loop.load(std::memory_order_acquire))
                {
                    break;
                }
                m_udp_communicator->receive_message(rx_message, m_udp_info_map[info_key].socket, dst);
                bool stop_loop = notify_poll_cbk(std::move(rx_message), info_key, dst);
                if (stop_loop)
                {
                    auto search_key = m_udp_info_map.find(info_key);
                    if (search_key != m_udp_info_map.end())
                    {
                        if (!m_udp_info_map[info_key].stop_loop.load(std::memory_order_acquire))
                        {
                            {
                                std::lock_guard<std::mutex> rcv_lock(m_udp_info_map[info_key].rcv_mutex);
                                m_udp_info_map[info_key].stop_recv.store(true, std::memory_order_release);
                            }
                            m_udp_info_map[info_key].finish_recv.notify_all();
                            static_cast<void>(close_connection(src_addr, src_port));
                        }
                        break;
                    }
                }
            }
        }
    }
    if (m_udp_info_map.find(info_key) != m_udp_info_map.end())
    {
        {
            std::lock_guard<std::mutex> rcv_lock(m_udp_info_map[info_key].rcv_mutex);
            m_udp_info_map[info_key].stop_recv.store(true, std::memory_order_release);
        }
        m_udp_info_map[info_key].finish_recv.notify_all();
    }
}

/**
 * \brief Callback function for polling received messages
 * \param[in] src_addr Source address
 * \param[in] src_port Source port
 * \param[in] dst_addr Destination address
 * \param[in] dst_port Destination port
 */
void udp_handler::poll_cbk(const ara::core::String& src_addr,
                           int src_port,
                           const ara::core::String& dst_addr,
                           int dst_port)
{
    ip_endpoint_t info_key(src_addr, src_port);
    ip_endpoint_t dst(dst_addr, dst_port);

    auto search = m_udp_info_map.find(info_key);
    if (search != m_udp_info_map.end())
    {
        while (!m_stopped && continue_processing(info_key))
        {
            process_rx_msg(info_key, dst);
            search = m_udp_info_map.find(info_key);
            if (search == m_udp_info_map.end())
            {
                break;
            }
        }
    }
    if (m_udp_info_map.find(info_key) != m_udp_info_map.end())
    {
        {
            std::lock_guard<std::mutex> rcv_lock(m_udp_info_map[info_key].rcv_mutex);
            m_udp_info_map[info_key].stop_poll.store(true, std::memory_order_release);
        }
        m_udp_info_map[info_key].finish_recv.notify_all();
    }
}

/**
 * \brief Helper function to check if server should stop polling
 * \param[in] src Source endpoints
 * \return
 */
bool udp_handler::continue_processing(const ip_endpoint_t& src)
{
    bool is_socket_active = false;
    auto search_key       = m_udp_info_map.find(src);
    if (search_key != m_udp_info_map.end())
    {
        if (!search_key->second.stop_loop.load(std::memory_order_acquire))
        {
            is_socket_active = true;
        }
    }
    return is_socket_active;
}

/**
 * \brief Helper function for processing received message
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \return
 */
void udp_handler::process_rx_msg(const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    auto search = m_udp_info_map.find(src);
    if (search != m_udp_info_map.end())
    {
        std::unique_lock<std::mutex> lock(m_udp_info_map[src].msg_mutex);
        m_udp_info_map[src].start_process.wait(lock, [this, src, dst]() {
            bool ret = (m_stopped || (!m_udp_info_map[src].msg_queue.empty()) || (!continue_processing(src)));
            return ret;
        });

        if ((!m_stopped && !m_udp_info_map[src].msg_queue.empty()) && (continue_processing(src)))
        {
            auto rx_entry = std::move(m_udp_info_map[src].msg_queue.front());
            m_udp_info_map[src].msg_queue.pop();
            lock.unlock();
            notify_someip_handler(rx_entry->src, rx_entry->dst, std::move(rx_entry->data));
        }
    }
}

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
bool udp_handler::close_connection(const ara::core::String& addr,
                                   int src_port,
                                   bool sd_close,
                                   service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major)
{
    bool success = false;
    ip_endpoint_t info_key(addr, src_port);
    service_instance_t service_instance{service, instance, major};

    std::unique_lock<std::mutex> map_info_lock(m_udp_map_mutex);
    UDP_INFO_MAP::iterator search = m_udp_info_map.find(info_key);
    if (search != m_udp_info_map.end())
    {
        success = process_closing(info_key, service_instance, m_udp_info_map[info_key].socket_type, sd_close);
        map_info_lock.unlock();
        m_udp_socket_cv.notify_all();
    } else {
        map_info_lock.unlock();
    }

    return success;
}

/**
 * \brief helper function to set udp socket options
 * \param[in] src endpoint
 * \param[in] fd socket value to set socket option
 * \param[in] socket_type Socket type
 * \param[in] is_sd True if trigger is from SD, otherwise False
 */
void udp_handler::set_udp_socket_options(const ip_endpoint_t& src, int fd, e_socket_type socket_type, bool is_sd)
{
    LOG_TRACE("START")

    set_socket_timeout(fd);

    so_addr_info key{false, static_cast<int>(src.second), src.first, e_socket_type::UNKNOWN};
    auto& config = is_sd ? m_cfg_mgr.m_sd_config : m_cfg_mgr.m_aa_config;
    auto itr     = config->m_so_config.find(key);
    if (config->m_so_config.end() != itr)
    {
        if (0U != itr->second.rcv_buffer)
        {
            set_socket_rx_buffer_size(fd, static_cast<int>(itr->second.rcv_buffer));
        }

        if ((e_socket_type::UDP == socket_type) && (itr->second.ipv4_ttl.is_set))
        {
            // Set ipv4_ttl for both unicast and multicast
            set_socket_ipv4_ttl(fd, static_cast<int>(itr->second.ipv4_ttl.value));
            set_socket_ipv4_multicast_ttl(fd, static_cast<unsigned char>(itr->second.ipv4_ttl.value));
        }

        if ((e_socket_type::UDP == socket_type) && (itr->second.priority.is_set))
        {
#ifdef _QNX_
            set_socket_vlan_priority(fd, static_cast<unsigned char>(itr->second.priority.value));
#else
            set_socket_vlan_priority(fd, static_cast<int>(itr->second.priority.value));
#endif
        }
    }

    if (e_socket_type::UDP == socket_type)
    {
        set_socket_multicast_if(fd, src.first);
    }

    LOG_TRACE("END")
}

/**
 * \brief Starts receiving and polling threads
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 */
void udp_handler::start_rx_thread(const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    LOG_TRACE("START")
    std::weak_ptr<thread_impl> receive_thread_ptr{m_thr_pool.get_thread()};
    if (!receive_thread_ptr.expired())
    {
        auto weak_ptr_self = std::weak_ptr<udp_handler>(shared_from_this());
        receive_thread_ptr.lock()->run([weak_ptr_self, src, dst]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                weak_ptr_self_copy->receive_cbk(src.first,
                                                static_cast<int>(src.second),
                                                dst.first,
                                                static_cast<int>(dst.second));
            }
            else
            {
                LOG_ERROR("could not proceed UDP Rx thread : udp_handler object already expired")
            }
        });
    }
    else
    {
        LOG_ERROR("could not start UDP Rx thread : no available thread"
                  << "{ src_addr:" << src.first << "src_port:" << src.second << "dst_addr:" << dst.first
                  << "dst_port:" << dst.second << "}")
    }

    std::weak_ptr<thread_impl> poll_thread_ptr{m_thr_pool.get_thread()};
    if (!poll_thread_ptr.expired())
    {
        auto weak_ptr_self = std::weak_ptr<udp_handler>(shared_from_this());
        poll_thread_ptr.lock()->run([weak_ptr_self, src, dst]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                weak_ptr_self_copy->poll_cbk(src.first,
                                             static_cast<int>(src.second),
                                             dst.first,
                                             static_cast<int>(dst.second));
            }
            else
            {
                LOG_ERROR("could not proceed UDP poll thread : udp_handler object already expired")
            }
        });
    }
    else
    {
        LOG_ERROR("could not start UDP poll thread : no available thread"
                  << "{ src_addr:" << src.first << "src_port:" << src.second << "dst_addr:" << dst.first
                  << "dst_port:" << dst.second << "}")
    }
    LOG_TRACE("END")
}

/**
 * \brief Helper function for checking if received message is not empty
 * \param[in] rx_message Received message
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \return
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
bool udp_handler::notify_poll_cbk(ara::core::Vector<uint8_t> rx_message,
                                  const ip_endpoint_t& src,
                                  const ip_endpoint_t& dst)
{
    bool stop_flag = true;
    if (rx_message.size() > 0U)
    {
        auto rx_entry  = std::make_shared<udp_rx_queue_entry_s>();
        rx_entry->data = std::move(rx_message);
        rx_entry->src  = dst;
        rx_entry->dst  = src;
        bool was_empty = true;
        {
            std::lock_guard<std::mutex> lock(m_udp_info_map[src].msg_mutex);
            was_empty = {m_udp_info_map[src].msg_queue.empty()};
            m_udp_info_map[src].msg_queue.push(std::move(rx_entry));
        }

        if (was_empty)
        {
            m_udp_info_map[src].start_process.notify_all();
        }

        stop_flag = false;
    }
    else
    {
        LOG_DEBUG("received 0 bytes UDP data"
                  << "{ src_addr:" << src.first << "src_port:" << src.second << "dst_addr:" << dst.first
                  << "dst_port:" << dst.second << "}")
    }

    return stop_flag;
}

/**
 * \brief Starts monitor network link state thread
 * \param[in] src_endpoint Source endpoints
 */
void udp_handler::start_monitor_thread(const ip_endpoint_t& src_endpoint)
{
    LOG_TRACE("START")
    std::weak_ptr<thread_impl> monitor_thread_ptr{m_thr_pool.get_thread()};
    if (!monitor_thread_ptr.expired())
    {
        auto weak_ptr_self = std::weak_ptr<udp_handler>(shared_from_this());
        monitor_thread_ptr.lock()->run([weak_ptr_self, src_endpoint]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                weak_ptr_self_copy->monitor_link_state(src_endpoint);
            }
            else
            {
                LOG_ERROR("could not start link state monitoring thread : udp_handler object already expired")
            }
        });
    }
    else
    {
        LOG_ERROR("could not start link state monitoring thread : no available thread"
                  << "{ src_addr:" << src_endpoint.first << "src_port:"
                  << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Monitors the link state and invokes the link state callback function
 * \param[in] src_endpoint Source endpoints
 */
void udp_handler::monitor_link_state(const ip_endpoint_t& src_endpoint)
{
    e_link_state_type link_state{e_link_state_type::E_LINK_UNKNOWN};
    e_link_state_type prev_link_state{e_link_state_type::E_LINK_UNKNOWN};
    bool initial_monitoring{true};
    ara::core::String interface_name;

    // Get interface name
    auto src_itr = m_udp_info_map.find(src_endpoint);
    if (src_itr != m_udp_info_map.end())
    {
        interface_name = m_udp_communicator->get_interface_name(src_itr->second.socket);
    }

    // start monitoring thread while interface name is found in map and source is found in map
    while (!m_stopped && (!interface_name.empty())
           && ((src_itr = m_udp_info_map.find(src_endpoint)) != m_udp_info_map.end()))
    {
        if (src_itr->second.stop_loop.load(std::memory_order_acquire))
        {
            break;
        }

        link_state = m_udp_communicator->get_link_state(interface_name, src_itr->second.socket);

        if (initial_monitoring)
        {
            prev_link_state    = link_state;
            initial_monitoring = false;
        }
        else
        {
            if ((link_state != e_link_state_type::E_LINK_UNKNOWN) && (link_state != prev_link_state))
            {
                prev_link_state = link_state;
                for (const auto& service_instance : src_itr->second.service_instances)
                {
                    if (m_sd_link_state_handler)
                    {
                        /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Enum type used as function parameter can be ignored.", false) */
                        m_sd_link_state_handler(service_instance, link_state);
                    }
                    else
                    {
                        LOG_ERROR("could not invoke link state handler : link state handler not set")
                    }
                }
            }

            std::unique_lock<std::mutex> lock(m_udp_map_mutex);
            auto weak_ptr_self = std::weak_ptr<udp_handler>(shared_from_this());
            static_cast<void>(
                m_udp_socket_cv
                    .wait_for(lock, std::chrono::seconds(TIME_TIMEWAIT_ONE_SECOND), [weak_ptr_self, src_endpoint]() {
                        bool ret                = true;
                        auto weak_ptr_self_copy = weak_ptr_self.lock();
                        if (weak_ptr_self_copy)
                        {
                            if (weak_ptr_self_copy->m_udp_info_map.count(src_endpoint) > 0U)
                            {
                                ret = (weak_ptr_self_copy->m_udp_info_map[src_endpoint].stop_loop.load(
                                    std::memory_order_acquire));
                            }
                        }
                        return ret;
                    }));
            lock.unlock();
        }
    }
}

/**
 * \brief Cleanup services when reception thread triggers closing of socket
 * \param[in] src Source endpoints
 * \param[in] search m_udp_info_map iterator
 * \return
 */
int udp_handler::close_udp_connection(const ip_endpoint_t& src)
{
    int ret = 0;

    if (m_delete_handler)
    {
        m_delete_handler(false, static_cast<int>(src.second), src.first);
    }
    m_udp_info_map[src].service_instances.clear();
    m_udp_info_map[src].service_instances.shrink_to_fit();
    return ret;
}

/**
 * \brief Helper function for closing socket triggered by SD
 * \param[in] src Source endpoints
 * \param[in] service Service ID and Instance ID
 */
void udp_handler::sd_close_connection(const ip_endpoint_t& src, const service_instance_t service)
{
    if (m_delete_handler)
    {
        m_delete_handler(false, static_cast<int>(src.second), src.first);
    }
    auto instance_itr = std::find(m_udp_info_map[src].service_instances.cbegin(),
                                  m_udp_info_map[src].service_instances.cend(),
                                  service);
    if (instance_itr != m_udp_info_map[src].service_instances.end())
    {
        static_cast<void>(m_udp_info_map[src].service_instances.erase(instance_itr));
        m_udp_info_map[src].service_instances.shrink_to_fit();
    }
}

/**
 * \brief Helper function for closing socket
 * \param[in] src Source endpoints
 * \param[in] service Service ID and Instance ID
 * \param[in] socket_type Socket type
 * \param[in] sd_close True if closing is triggered by SD, otherwise False
 * \return True if success, otherwise False
 */
bool udp_handler::process_closing(const ip_endpoint_t& src,
                                  const service_instance_t service,
                                  e_socket_type socket_type,
                                  bool sd_close)
{
    int ret      = 0;
    bool success = false;
    if (sd_close)
    {
        sd_close_connection(src, service);
    }
    else
    {
        ret = close_udp_connection(src);
    }
	if ((socket_type == e_socket_type::UDP) || (socket_type == e_socket_type::UDP_MULTICAST))
	{
		auto search_key = m_udp_info_map.find(src);
		if (search_key != m_udp_info_map.end())
		{
			{
				std::lock_guard<std::mutex> msg_lock(m_udp_info_map[src].msg_mutex);
				m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);
			}
			m_udp_info_map[src].start_process.notify_all();
			m_udp_socket_cv.notify_all();
			// If there is no shutdown(), it takes 5 seconds to return from recvfrom() after close().
			// This reason is that timeout is set to 5 seconds by setsockopt() with SO_RCVTIMEO.
			// We use shutdown() to return from recvfrom() immediately after close().
			// shutdown() becomes error (ENOTCONN), but we need to use shutdown().
			static_cast<void>(shutdown_socket(m_udp_info_map[src].socket));
			ret = close_socket(m_udp_info_map[src].socket);

			// remove socket from interface map if existing
			m_udp_communicator->delete_interface_name(m_udp_info_map[src].socket);

			std::unique_lock<std::mutex> lock(search_key->second.rcv_mutex);
			auto weak_ptr_self = std::weak_ptr<udp_handler>(shared_from_this());
			while (
				!search_key->second.finish_recv.wait_for(lock, std::chrono::milliseconds(1), [weak_ptr_self, src]() {
					bool ret                = true;
					auto weak_ptr_self_copy = weak_ptr_self.lock();
					if (weak_ptr_self_copy)
					{
						if (weak_ptr_self_copy->m_udp_info_map.count(src) > 0U)
						{
							ret = ((weak_ptr_self_copy->m_udp_info_map[src].stop_recv.load(
									   std::memory_order_acquire))
								   && (weak_ptr_self_copy->m_udp_info_map[src].stop_poll.load(
									   std::memory_order_acquire)));
						}
					}
					return ret;
				}))
			{
			}
			lock.unlock();
			if (!m_stopped)
			{
				if ((weak_ptr_self.lock()) && (search_key != m_udp_info_map.end()))
				{
					static_cast<void>(m_udp_info_map.erase(search_key));
				}
			}
		}
	}
	else
	{
		ret = -1;
    }
    if (ret == 0)
    {
        success = true;
    }
    return success;
}

/**
 * \brief Helper function for initializing UDP
 * \param[in] src Source endpoints
 * \param[out] interface Interface address for multicast transmission
 * \param[in] socket_type Socket type
 * \return Positive number if success, otherwise False
 */
int udp_handler::manage_socket(const ip_endpoint_t& src, const ara::core::String& interface, e_socket_type socket_type)
{
    int socket  = UNINITIALIZED_SOCKET;
    int success = FAIL_VALUE;
    socket      = create_socket(src.first, static_cast<int>(src.second), false);
    if (socket >= 0)
    {
        bool multicast = false;
        if (socket_type == e_socket_type::UDP_MULTICAST)
        {
            multicast = true;
        }
        success = bind_socket(socket, src.first, src.second, multicast, interface);
    }
    if (success == 0)
    {
        LOG_DEBUG("initialized UDP socket { addr:" << src.first << "port:" << src.second << "}")
    }
    else
    {
        static_cast<void>(close_socket(socket));
        socket = UNINITIALIZED_SOCKET;

        LOG_ERROR("could not initialize UDP socket { addr:" << src.first << "port:" << src.second << "}")
    }
    return socket;
}

/**
 * \brief Sets the callback to be called when a message is received
 * \param[in] handler Function to be called when a message is received
 */
void udp_handler::set_msg_handler(const udp_msg_cbk_t& handler)
{
    m_msg_handler = handler;
}

/**
 * \brief Sets the callback to be called when a socket is closed
 * \param[in] handler Function to be called when socket is closed
 */
void udp_handler::set_delete_handler(const delete_instace_cbk_t& handler)
{
    m_delete_handler = handler;
}

/**
 * \brief Sets m_udp_info_map struct values when a new socket is created
 * \param[in] socket Socket used for communication
 * \param[in] socket_type Socket type
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \param[in] service_instance Service ID and Instance ID
 */
void udp_handler::set_udp_info(int socket,
                               e_socket_type socket_type,
                               const ip_endpoint_t& src,
                               const ip_endpoint_t& dst,
                               const service_instance_t service_instance)
{
    {
        std::lock_guard<std::mutex> msg_lock(m_udp_info_map[src].msg_mutex);
        m_udp_info_map[src].stop_loop.store(false, std::memory_order_release);
    }
    {
        std::lock_guard<std::mutex> rcv_lock(m_udp_info_map[src].rcv_mutex);
        m_udp_info_map[src].stop_recv.store(false, std::memory_order_release);
        m_udp_info_map[src].stop_poll.store(false, std::memory_order_release);
    }
    m_udp_info_map[src].socket       = socket;
    m_udp_info_map[src].socket_type  = socket_type;
    m_udp_info_map[src].src_endpoint = src;
    m_udp_info_map[src].dst_endpoint = dst;

    auto instance_itr = std::find(m_udp_info_map[src].service_instances.begin(),
                                  m_udp_info_map[src].service_instances.end(),
                                  service_instance);
    if (instance_itr == m_udp_info_map[src].service_instances.end())
    {
        m_udp_info_map[src].service_instances.emplace_back(service_instance);
    }
}

/**
 * \brief Notifies callback when a message is received
 * \param[in] src Source port and address
 * \param[in] dst Destination port and address
 * \param[in] rx_message Received message
 */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
void udp_handler::notify_someip_handler(const ip_endpoint_t& src,
                                        const ip_endpoint_t& dst,
                                        ara::core::Vector<uint8_t> rx_message) const
{
    LOG_TRACE("START")
    if (m_msg_handler)
    {
        m_msg_handler(src, dst, std::move(rx_message), false);
    }
    LOG_TRACE("END")
}

} // namespace someip
} // namespace com
} // namespace ara
