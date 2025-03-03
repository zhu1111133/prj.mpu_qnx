//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2023 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#include "tcp_handler.h"

#include "ara/log/sync.h"
#include "someip_utility.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
tcp_handler::tcp_handler()
    : m_tcp_communicator(std::make_shared<tcp_communicator>()),
      m_cfg_mgr(config_manager::get_instance()),
      m_stopped(false),
      m_incomplete_rx_headers()
{
}

tcp_handler::~tcp_handler()
{
    // clear TCP map info
    std::unique_lock<std::mutex> map_info_lock(m_tcp_map_mutex);
    if (!m_tcp_info_map.empty())
    {
        m_tcp_info_map.clear();
        map_info_lock.unlock();
    }
}

bool tcp_handler::init_tcp(const ip_endpoint_t& src,
                           const ip_endpoint_t& dst,
                           const service_instance_t service_instance,
                           e_socket_type socket_type,
                           bool share_port)
{
    LOG_TRACE("START")
    bool return_value = false;

    if (share_port)
    {
        set_tcp_info(m_tcp_info_map[src].socket,
                     m_tcp_info_map[src].socket_type,
                     m_tcp_info_map[src].src_endpoint,
                     m_tcp_info_map[src].dst_endpoint,
                     service_instance);
        return true;
    }
    else
    {
        // Check if socket exists in the map already and waits for socket info to be
        // deleted properly before creating a new socket
        std::unique_lock<std::mutex> lock(m_tcp_map_mutex);
        auto weak_ptr_self = std::weak_ptr<tcp_handler>(shared_from_this());
        while (!m_tcp_socket_cv.wait_for(lock, std::chrono::milliseconds(100), [weak_ptr_self, src]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            bool ret                = true;
            static bool is_printed  = false;
            if (weak_ptr_self_copy)
            {
                ret = (weak_ptr_self_copy->m_tcp_info_map.count(src) == 0U);
                if ((!ret) && (!is_printed))
                {
                    LOG_DEBUG("could not create socket : waiting for socket to be closed { endpoint:"
                              << src.first << ":" << src.second << "}")
                    is_printed = true;
                }
            }
            return ret;
        }))
        {
        }
        lock.unlock();

        int socket = UNINITIALIZED_SOCKET;
        if ((socket_type == e_socket_type::TCP_SERVER) || (socket_type == e_socket_type::TCP_CLIENT))
        {
            socket       = manage_socket(src, dst, socket_type);
            return_value = ((socket != UNINITIALIZED_SOCKET) ? true : false);
            if (return_value)
            {
                set_tcp_info(socket, socket_type, src, dst, service_instance);
            }
        }

        if (return_value)
        {
            if (socket_type == e_socket_type::TCP_SERVER)
            {
                std::weak_ptr<thread_impl> tcp_accept_ptr{m_thr_pool.get_thread()};
                if (!tcp_accept_ptr.expired())
                {
                    auto weak_ptr_self = std::weak_ptr<tcp_handler>(shared_from_this());
                    tcp_accept_ptr.lock()->run([weak_ptr_self, src, dst, service_instance]() {
                        auto weak_ptr_self_copy = weak_ptr_self.lock();
                        if (weak_ptr_self_copy)
                        {
                            weak_ptr_self_copy->accept_cbk(src.first,
                                                           static_cast<int>(src.second),
                                                           dst,
                                                           service_instance);
                        }
                        else
                        {
                            LOG_ERROR("could not proceed TCP accept thread : tcp_handler object already expired")
                        }
                    });
                }
                else
                {
                    LOG_ERROR("could not start TCP accept thread : no available thread"
                              << "{ src_addr:" << src.first << "src_port:" << src.second << "dst_addr:" << dst.first
                              << "dst_port:" << dst.second << "}")
                }
            }
            else
            {
                set_tcp_socket_options(src, socket);
                ip_endpoint_t init_dst("", 0);
                start_rx_thread(src, init_dst);
            }
        }
    }
    LOG_TRACE("END")
    return return_value;
}

void tcp_handler::stop()
{
    LOG_TRACE("START")
    TCP_INFO_MAP::iterator tcp_info;
    m_stopped = true;
    for (tcp_info = m_tcp_info_map.begin(); tcp_info != m_tcp_info_map.end(); ++tcp_info)
    {
        for (auto fds_entry = tcp_info->second.fds.begin(); fds_entry != tcp_info->second.fds.end(); ++fds_entry)
        {
            std::lock_guard<std::mutex> msg_lock(tcp_info->second.msg_mutex[fds_entry->first]);
            fds_entry->second.second.store(true, std::memory_order_release);
        }

        for (auto msg_mutex_entry = tcp_info->second.msg_mutex.begin();
             msg_mutex_entry != tcp_info->second.msg_mutex.end();
             ++msg_mutex_entry)
        {
            if (!tcp_info->second.stop_loop.load(std::memory_order_acquire))
            {
                std::lock_guard<std::mutex> msg_lock(tcp_info->second.msg_mutex[msg_mutex_entry->first]);
                tcp_info->second.stop_loop.store(true, std::memory_order_release);
            }
            tcp_info->second.start_process[msg_mutex_entry->first].notify_all();
        }

        for (auto rcv_mutex_entry = tcp_info->second.rcv_mutex.begin();
             rcv_mutex_entry != tcp_info->second.rcv_mutex.end();
             ++rcv_mutex_entry)
        {
            if (!tcp_info->second.stop_recv.load(std::memory_order_acquire))
            {
                std::lock_guard<std::mutex> rcv_lock(tcp_info->second.rcv_mutex[rcv_mutex_entry->first]);
                tcp_info->second.stop_recv.store(true, std::memory_order_release);
            }

            if (!tcp_info->second.stop_poll.load(std::memory_order_acquire))
            {
                std::lock_guard<std::mutex> rcv_lock(tcp_info->second.rcv_mutex[rcv_mutex_entry->first]);
                tcp_info->second.stop_poll.store(true, std::memory_order_release);
            }
            tcp_info->second.finish_recv[rcv_mutex_entry->first].notify_all();
        }

        // close connection and clear maps
        ip_endpoint_t dst("", 0);
        for (auto& service_instance : tcp_info->second.service_instances)
        {
            static_cast<void>(close_connection(tcp_info->first.first,
                                               static_cast<int>(tcp_info->first.second),
                                               dst,
                                               true,
                                               service_instance.first.service_id,
                                               service_instance.first.instance_id,
                                               service_instance.first.major_ver));
        }

        // after all TCP connections are closed, close TCP server listen socket
        ip_endpoint_t src(tcp_info->first.first, tcp_info->first.second);
        {
            std::lock_guard<std::mutex> map_info_lock(m_tcp_map_mutex);
            static_cast<void>(close_listen_socket(src, dst));
        }
    }

    // stop sending and receiving of TCP messages
    m_tcp_communicator->stop();
    LOG_TRACE("STOP")
}

bool tcp_handler::send_message(ara::core::Vector<uint8_t>&& tx_message,
                               const ip_endpoint_t& src,
                               const ip_endpoint_t& dst)
{
    LOG_TRACE("START")
    bool return_value = false;
    auto search       = m_tcp_info_map.find(src);
    if (search != m_tcp_info_map.end())
    {
        if (search->second.socket_type == e_socket_type::TCP_SERVER)
        {
            auto dst_itr = search->second.fds.find(dst);
            if (dst_itr != search->second.fds.end())
            {
                return_value = m_tcp_communicator->send_message(std::forward<ara::core::Vector<uint8_t>>(tx_message),
                                                                dst.first,
                                                                dst.second,
                                                                dst_itr->second.first);
            }
        }
        else if (search->second.socket_type == e_socket_type::TCP_CLIENT)
        {
            return_value = m_tcp_communicator->send_message(std::forward<ara::core::Vector<uint8_t>>(tx_message),
                                                            dst.first,
                                                            dst.second,
                                                            m_tcp_info_map[src].socket);
        }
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
 * \brief Active thread for accepting peer connections
 * \param[in] addr Source address
 * \param[in] src_port Source port
 * \param[in] dst Destination endpoints
 * \param[in] service_instance Service ID and Instance ID
 */
void tcp_handler::accept_cbk(const ara::core::String& addr,
                             int src_port,
                             const ip_endpoint_t& dst,
                             const service_instance_t service_instance)
{
    LOG_TRACE("START")

    ip_endpoint_t host(addr, src_port);
    TCP_INFO_MAP::iterator search;
    LOG_DEBUG("accepting new clients { addr:" << addr << "port:" << src_port << "}")

    while ((search = m_tcp_info_map.find(host)) != m_tcp_info_map.end())
    {
        int fd = UNINITIALIZED_SOCKET;
        struct sockaddr_in client_addr;
        static_cast<void>(memset(&client_addr, 0, sizeof(client_addr)));

        if ((search->second.stop_loop.load(std::memory_order_acquire))
            || ((search = m_tcp_info_map.find(host)) == m_tcp_info_map.end()))
        {
            break;
        }
        fd = accept_socket(search->second.socket, client_addr);

        if (fd == -1)
        {
            std::unique_lock<std::mutex> map_info_lock(m_tcp_map_mutex);
            if ((search = m_tcp_info_map.find(host)) == m_tcp_info_map.end())
            {
                break;
            }
            {
                auto mtx = search->second.rcv_mutex.find(dst);
                if (mtx != search->second.rcv_mutex.end())
                {
                    std::lock_guard<std::mutex> rcv_lock(search->second.rcv_mutex[dst]);
                    search->second.stop_recv.store(true, std::memory_order_release);
                    search->second.stop_poll.store(true, std::memory_order_release);
                }
            }
            auto cond_v = search->second.finish_recv.find(dst);
            if (cond_v != search->second.finish_recv.end())
            {
                cond_v->second.notify_all();
            }
            map_info_lock.unlock();
            static_cast<void>(close_connection(addr, src_port));
        }
        else
        {
            ara::core::Array<char, INET_ADDRSTRLEN> c_client_addr;
            static_cast<void>(inet_ntop(AF_INET,
                                        &client_addr.sin_addr,
                                        c_client_addr.data(),
                                        static_cast<socklen_t>(c_client_addr.size())));
            ara::core::String s_client_addr(c_client_addr.data());
            /* RULECHECKER_comment(3, 1, check_underlying_signedness_conversion, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
            /* RULECHECKER_comment(2, 1, check_bitop_recast, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
            /* RULECHECKER_comment(1, 1, check_bitop_type, "External library is bit operations with signed constant.", true) */
            int client_port = static_cast<int>(ntohs(client_addr.sin_port));

            LOG_DEBUG("accepted new client"
                      << "{ fd:" << fd << "addr:" << s_client_addr << "port:" << client_port << "}")

            ip_endpoint_t client(s_client_addr, client_port);
            if ((search = m_tcp_info_map.find(host)) == m_tcp_info_map.end())
            {
                LOG_ERROR("could not add new client : source endpoints does not exist in the map"
                          << "{ src_addr:" << addr << "src_port:" << src_port << "}")
                static_cast<void>(close_socket(fd));
                break;
            }
            search->second.fds[client] = std::make_pair(fd, false);

            m_conn_update_handler(host, client, true);
            set_tcp_socket_options(host, fd);
            set_tcp_socket_keep_alive(fd, service_instance);
            start_rx_thread(host, client);
        }
    }
    LOG_TRACE("END")
}

/**
 * \brief Callback function for received messages
 * \param[in] src_addr Source address
 * \param[in] src_port Source port
 * \param[in] dst_addr Destination address
 * \param[in] dst_port Destination port
 */
void tcp_handler::receive_cbk(const ara::core::String& src_addr,
                              int src_port,
                              const ara::core::String& dst_addr,
                              int dst_port)
{
    ip_endpoint_t info_key(src_addr, src_port);
    ip_endpoint_t dst(dst_addr, dst_port);
    auto search = m_tcp_info_map.find(info_key);
    if (search != m_tcp_info_map.end())
    {
        if (search->second.socket_type == e_socket_type::TCP_CLIENT)
        {
            dst_ip_endpoint_t dst_dummy("", 0);
            while ((search = m_tcp_info_map.find(info_key)) != m_tcp_info_map.end())
            {
                if (search->second.stop_loop.load(std::memory_order_acquire))
                {
                    break;
                }

                try
                {
                    ara::core::Vector<uint8_t> rx_message(MAX_BUFFER_LEN);

                    m_tcp_communicator->receive_message(rx_message, search->second.socket, dst);
                    bool stop_loop = notify_poll_cbk(std::move(rx_message), info_key, dst, dst_dummy);
                    if (stop_loop)
                    {
                        if ((search = m_tcp_info_map.find(info_key)) != m_tcp_info_map.end())
                        {
                            if (!search->second.stop_loop.load(std::memory_order_acquire))
                            {
                                {
                                    std::lock_guard<std::mutex> rcv_lock(search->second.rcv_mutex[dst]);
                                    m_tcp_info_map[info_key].stop_recv.store(true, std::memory_order_release);
                                }
                                search->second.finish_recv[dst].notify_all();
                                static_cast<void>(close_connection(src_addr, src_port, dst));
                            }
                            break;
                        }
                    }
                }
                catch (std::bad_alloc& e)
                {
                    LOG_ERROR("bad_alloc exception occurred :" << e.what())
                    ara::log::Sync();
                    throw;
                }
            }
        }
        else if (search->second.socket_type == e_socket_type::TCP_SERVER)
        {
            while ((search = m_tcp_info_map.find(info_key)) != m_tcp_info_map.end())
            {
                auto dst_itr = search->second.fds.find(dst);
                if ((dst_itr == search->second.fds.end()) || dst_itr->second.second.load(std::memory_order_acquire))
                {
                    break;
                }

                try
                {
                    ara::core::Vector<uint8_t> rx_message(MAX_BUFFER_LEN);

                    m_tcp_communicator->receive_message(rx_message, dst_itr->second.first, dst);
                    bool stop_loop = notify_poll_cbk(std::move(rx_message), info_key, dst_itr->first, dst_itr->first);
                    if (stop_loop)
                    {
                        if ((search = m_tcp_info_map.find(info_key)) != m_tcp_info_map.end())
                        {
                            if (!dst_itr->second.second.load(std::memory_order_acquire))
                            {
                                {
                                    std::lock_guard<std::mutex> rcv_lock(search->second.rcv_mutex[dst]);
                                    search->second.stop_recv.store(true, std::memory_order_release);
                                }
                                search->second.finish_recv[dst].notify_all();
                                static_cast<void>(close_connection(src_addr, src_port, dst_itr->first));
                            }

                            break;
                        }
                    }
                }
                catch (std::bad_alloc& e)
                {
                    LOG_ERROR("bad_alloc exception occurred :" << e.what())
                    ara::log::Sync();
                    throw;
                }
            }
        }
    }
    if (m_tcp_info_map.find(info_key) != m_tcp_info_map.end())
    {
        {
            std::lock_guard<std::mutex> rcv_lock(m_tcp_info_map[info_key].rcv_mutex[dst]);
            m_tcp_info_map[info_key].stop_recv.store(true, std::memory_order_release);
        }
        m_tcp_info_map[info_key].finish_recv[dst].notify_all();
    }
}

/**
 * \brief Callback function for polling received messages
 * \param[in] src_addr Source address
 * \param[in] src_port Source port
 * \param[in] dst_addr Destination address
 * \param[in] dst_port Destination port
 */
void tcp_handler::poll_cbk(const ara::core::String& src_addr,
                           int src_port,
                           const ara::core::String& dst_addr,
                           int dst_port)
{
    ip_endpoint_t info_key(src_addr, src_port);
    ip_endpoint_t dst(dst_addr, dst_port);

    auto search = m_tcp_info_map.find(info_key);
    if (search != m_tcp_info_map.end())
    {
        while (continue_processing(info_key, dst, search->second.socket_type))
        {
            process_rx_msg(info_key, dst);
        }
    }
    if ((search = m_tcp_info_map.find(info_key)) != m_tcp_info_map.end())
    {
        {
            std::lock_guard<std::mutex> rcv_lock(search->second.rcv_mutex[dst]);
            search->second.stop_poll.store(true, std::memory_order_release);
        }
        search->second.finish_recv[dst].notify_all();
    }
}

bool tcp_handler::close_connection(const ara::core::String& addr,
                                   int src_port,
                                   const ip_endpoint_t& dst,
                                   bool sd_close,
                                   service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major)
{
    LOG_TRACE("START")
    bool success = false;
    ip_endpoint_t info_key(addr, src_port);
    service_instance_t service_instance{service, instance, major};

    std::unique_lock<std::mutex> map_info_lock(m_tcp_map_mutex);
    TCP_INFO_MAP::iterator search = m_tcp_info_map.find(info_key);
    if (search != m_tcp_info_map.end())
    {
        if (search->second.socket_type == e_socket_type::TCP_CLIENT)
        {
            success = process_closing(info_key, dst, service_instance, search->second.socket_type, sd_close, search);
        }
        else if (search->second.socket_type == e_socket_type::TCP_SERVER)
        {
            auto dst_itr = search->second.fds.find(dst);
            if (dst_itr != search->second.fds.end())
            {
                success = process_closing(info_key, dst, service_instance, search->second.socket_type, false, search);
            }
        }
        map_info_lock.unlock();
        m_tcp_socket_cv.notify_all();
    }
    else
    {
        map_info_lock.unlock();
    }
    LOG_TRACE("STOP")
    return success;
}

bool tcp_handler::close_listen_socket(const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    int ret      = FAIL_VALUE;
    bool success = false;
    auto search  = m_tcp_info_map.find(src);
    if (search != m_tcp_info_map.end())
    {
        {
            std::lock_guard<std::mutex> msg_lock(m_tcp_info_map[src].msg_mutex[dst]);
            m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
        }
        m_tcp_info_map[src].start_process[dst].notify_all();
        static_cast<void>(shutdown_socket(m_tcp_info_map[src].socket));
        ret = close_socket(m_tcp_info_map[src].socket);
        std::unique_lock<std::mutex> lock(search->second.rcv_mutex[dst]);
        auto weak_ptr_self = std::weak_ptr<tcp_handler>(shared_from_this());
        while (
            !m_tcp_info_map[src].finish_recv[dst].wait_for(lock, std::chrono::milliseconds(100), [weak_ptr_self, src]() {
                bool ret                = true;
                auto weak_ptr_self_copy = weak_ptr_self.lock();
                if (weak_ptr_self_copy)
                {
                    if (weak_ptr_self_copy->m_tcp_info_map.count(src) > 0U)
                    {
                        ret = ((weak_ptr_self_copy->m_tcp_info_map[src].stop_recv.load(std::memory_order_acquire))
                               && (weak_ptr_self_copy->m_tcp_info_map[src].stop_poll.load(std::memory_order_acquire)));
                    }
                }
                return ret;
            }))
        {
        }
        lock.unlock();
        success = ((ret == 0) ? true : false);
        if (!m_stopped)
        {
            if (search != m_tcp_info_map.end())
            {
                static_cast<void>(m_tcp_info_map.erase(search));
            }
        }
    }
    return success;
}

/**
 * \brief Starts receiving and polling threads
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 */
void tcp_handler::start_rx_thread(const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    std::weak_ptr<thread_impl> receive_tcp_ptr{m_thr_pool.get_thread()};
    if (!receive_tcp_ptr.expired())
    {
        auto weak_ptr_self = std::weak_ptr<tcp_handler>(shared_from_this());
        receive_tcp_ptr.lock()->run([weak_ptr_self, src, dst]() {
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
                LOG_ERROR("could not proceed TCP Rx thread : tcp_handler object already expired")
            }
        });
    }
    else
    {
        LOG_ERROR("could not start TCP Rx thread : no available thread"
                  << "{ src_addr:" << src.first << "src_port:" << src.second << "dst_addr:" << dst.first
                  << "dst_port:" << dst.second << "}")
    }

    std::weak_ptr<thread_impl> poll_tcp_ptr{m_thr_pool.get_thread()};
    if (!poll_tcp_ptr.expired())
    {
        auto weak_ptr_self = std::weak_ptr<tcp_handler>(shared_from_this());
        poll_tcp_ptr.lock()->run([weak_ptr_self, src, dst]() {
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
                LOG_ERROR("could not proceed TCP poll thread : tcp_handler object already expired")
            }
        });
    }
    else
    {
        LOG_ERROR("could not start TCP poll thread : no available thread"
                  << "{ src_addr:" << src.first << "src_port:" << src.second << "dst_addr:" << dst.first
                  << "dst_port:" << dst.second << "}")
    }
}

/**
 * \brief Set keep alive socket option
 * \param[in] fd Socket used for communication
 * \param[in] instance Service ID and Instance ID
 */
void tcp_handler::set_tcp_socket_keep_alive(int fd, const service_instance_t instance) const
{
    int sockopt          = 1;
    socklen_t sockoptlen = static_cast<socklen_t>(sizeof(sockopt));

    std::shared_ptr<service_instance_config_s> service_cfg = m_cfg_mgr.get_service(e_config_app::AA,
                                                                                   instance.service_id,
                                                                                   instance.instance_id,
                                                                                   instance.major_ver);
    if ((nullptr != service_cfg) && (service_cfg->vlans[0U].keep_alive.enable))
    {
        if (setsockopt(fd, SOL_SOCKET, SO_KEEPALIVE, &sockopt, sockoptlen) < 0)
        {
            STRERROR_R_COMPILER(LOG_WARN,
                                "could not set SO_KEEPALIVE :" << error_msg.data() << "{ fd:" << fd << "}",
                                "could not set SO_KEEPALIVE :" << ret_error << "{ fd:" << fd << "}",
                                "could not set SO_KEEPALIVE :{ fd:" << fd << "}")
        }
        else
        {
            LOG_DEBUG("SO_KEEPALIVE set { fd:" << fd << "}")
        }
    }
}

/**
 * \brief Set TCP socket options
 * \param[in] src Source endpoints
 * \param[in] fd socket value
 */
void tcp_handler::set_tcp_socket_options(const ip_endpoint_t& src, int fd) const
{
    LOG_TRACE("START")

    set_socket_timeout(fd);

    so_addr_info key{true, static_cast<int>(src.second), src.first, e_socket_type::UNKNOWN};
    auto so_config_it = m_cfg_mgr.m_aa_config->m_so_config.find(key);
    if (m_cfg_mgr.m_aa_config->m_so_config.end() != so_config_it)
    {
        if (0U != so_config_it->second.rcv_buffer)
        {
            set_socket_rx_buffer_size(fd, static_cast<int>(so_config_it->second.rcv_buffer));
        }

        if (so_config_it->second.ipv4_ttl.is_set)
        {
            set_socket_ipv4_ttl(fd, static_cast<int>(so_config_it->second.ipv4_ttl.value));
        }

        if (so_config_it->second.priority.is_set)
        {
#ifdef _QNX_
            set_socket_vlan_priority(fd, static_cast<unsigned char>(so_config_it->second.priority.value));
#else
            set_socket_vlan_priority(fd, static_cast<int>(so_config_it->second.priority.value));
#endif
        }
    }

    LOG_TRACE("END")
}

bool tcp_handler::send_magic_cookie(const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    LOG_TRACE("START")
    bool success = false;
    if (m_tcp_info_map.find(src) != m_tcp_info_map.end())
    {
        std::shared_ptr<message_impl> cookie_message = std::make_shared<message_impl>(16);
        if (m_tcp_info_map[src].socket_type == e_socket_type::TCP_CLIENT)
        {
            create_magic_cookie(cookie_message, SOMEIP_MID_MAGIC_COOKIE_CLIENT, e_message_type::REQUEST_NO_RETURN);
            success = send_message(std::move(cookie_message->get_message()), src, dst);
            if (!success)
            {
                LOG_ERROR("could not send Magic Cookie : client lost TCP connection , trying to restart"
                          << "{ addr:" << src.first << "port:" << src.second << "}")
                static_cast<void>(reset_socket(m_tcp_info_map[src].socket));
            }
        }
        else if (m_tcp_info_map[src].socket_type == e_socket_type::TCP_SERVER)
        {
            create_magic_cookie(cookie_message, SOMEIP_MID_MAGIC_COOKIE_SERVER, e_message_type::NOTIFICATION);
            success = send_message(std::move(cookie_message->get_message()), src, dst);
            if (!success)
            {
                LOG_ERROR("could not send Magic Cookie : server lost TCP connection"
                          << "{ addr:" << src.first << "port:" << src.second << "}")
            }
        }
    }
    LOG_TRACE("END")
    return success;
}

/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void tcp_handler::create_magic_cookie(std::shared_ptr<message_impl> message,
                                      method_id_t method_id,
                                      e_message_type msg_type)
{
    LOG_TRACE("START")
    message->set_service_id(SOMEIP_SID_MAGIC_COOKIE);
    if (msg_type == e_message_type::NOTIFICATION)
    {
        message->set_event_id(method_id);
    }
    else
    {
        message->set_method_id(method_id);
    }
    message->set_length(SOMEIP_LEN_MAGIC_COOKIE);
    message->set_client_id(SOMEIP_CID_MAGIC_COOKIE);
    message->set_session_id(SOMEIP_SES_ID_MAGIC_COOKIE);
    message->set_protocol_version(SOMEIP_PVER_MAGIC_COOKIE);
    message->set_interface_version(SOMEIP_IVER_MAGIC_COOKIE);
    message->set_message_type(msg_type);
    message->set_return_code(e_return_code::E_OK);
    LOG_TRACE("END")
}

/**
 * \brief Helper function to check if server should stop polling
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \param[in] socket_type Socket type
 * \return
 */
bool tcp_handler::continue_processing(const ip_endpoint_t& src, const ip_endpoint_t& dst, e_socket_type socket_type)
{
    bool is_socket_active = false;
    auto search_key       = m_tcp_info_map.find(src);
    if (search_key != m_tcp_info_map.end())
    {
        if (socket_type == e_socket_type::TCP_SERVER)
        {
            auto dst_itr = search_key->second.fds.find(dst);
            if (dst_itr != search_key->second.fds.end())
            {
                if (!dst_itr->second.second.load(std::memory_order_acquire))
                {
                    is_socket_active = true;
                }
            }
        }
        else if (socket_type == e_socket_type::TCP_CLIENT)
        {
            if (!search_key->second.stop_loop.load(std::memory_order_acquire))
            {
                is_socket_active = true;
            }
        }
    }
    return is_socket_active;
}

/**
 * \brief Helper function for checking if received message is not empty
 * \param[in] rx_message Received message
 * \param[in] src Source endpoints
 * \param[in] rx_entry_dst Destination endpoints for rx_entry
 * \param[in] map_dst Destination endpoints for TCP map
 * \return
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
bool tcp_handler::notify_poll_cbk(ara::core::Vector<uint8_t> rx_message,
                                  const ip_endpoint_t& src,
                                  const ip_endpoint_t& rx_entry_dst,
                                  const ip_endpoint_t& map_dst)
{
    bool stop_flag = true;
    if (rx_message.size() > 0U)
    {
        auto rx_entry  = std::make_shared<tcp_rx_queue_entry_s>();
        rx_entry->data = std::move(rx_message);
        rx_entry->src  = rx_entry_dst;
        rx_entry->dst  = src;
        bool was_empty = true;
        {
            std::lock_guard<std::mutex> lock(m_tcp_info_map[src].msg_mutex[map_dst]);
            was_empty = {m_tcp_info_map[src].msg_queue[map_dst].empty()};
            m_tcp_info_map[src].msg_queue[map_dst].push(std::move(rx_entry));
        }

        if (was_empty)
        {
            m_tcp_info_map[src].start_process[map_dst].notify_one();
        }

        stop_flag = false;
    }
    else
    {
        LOG_DEBUG("received 0 bytes TCP data"
                  << "{ src_addr:" << src.first << "src_port:" << src.second << "dst_addr:" << rx_entry_dst.first
                  << "dst_port:" << rx_entry_dst.second << "}")
    }

    return stop_flag;
}

/**
 * \brief Helper function for processing received message
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \param[in] search search m_tcp_info_map iterator
 * \param[in] new_packet True if received message is a new message, otherwise False
 * \return
 */
void tcp_handler::process_rx_msg(const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    bool empty_queue = true;
    bool continue_rx = false;
    auto key_itr     = m_tcp_info_map.find(src);

    if (key_itr != m_tcp_info_map.end())
    {
        std::unique_lock<std::mutex> lock(key_itr->second.msg_mutex[dst]);
        key_itr->second.start_process[dst].wait(lock, [this, src, dst]() {
            bool ret        = true;
            auto cv_key_itr = m_tcp_info_map.find(src);
            if (cv_key_itr != m_tcp_info_map.end())
            {
                ret = ((!cv_key_itr->second.msg_queue[dst].empty())
                       || (!continue_processing(src, dst, cv_key_itr->second.socket_type)));
            }
            return ret;
        });

        // update key_itr once start_process cv exits the wait processing
        key_itr = m_tcp_info_map.find(src);
    }

    if (key_itr != m_tcp_info_map.end())
    {
        std::unique_lock<std::mutex> lock(key_itr->second.msg_mutex[dst]);
        empty_queue = key_itr->second.msg_queue[dst].empty();
        continue_rx = continue_processing(src, dst, key_itr->second.socket_type);
    }

    if ((!empty_queue) && (continue_rx))
    {
        std::unique_lock<std::mutex> lock(key_itr->second.msg_mutex[dst]);
        auto rx_entry = std::move(key_itr->second.msg_queue[dst].front());
        key_itr->second.msg_queue[dst].pop();
        lock.unlock();

        prepend_partial_header(src, dst, rx_entry);

        if (rx_entry->data.size() >= 8U)
        {
            if (key_itr->second.segmented_val.find(dst) == key_itr->second.segmented_val.end())
            {
                length_t someip_length = (static_cast<length_t>(rx_entry->data[4U]) << 24U)
                                         | (static_cast<length_t>(rx_entry->data[5U]) << 16U)
                                         | (static_cast<length_t>(rx_entry->data[6U]) << 8U)
                                         | static_cast<length_t>(rx_entry->data[7U]);
                someip_length += 8U;
                length_t rx_msg_length = static_cast<length_t>(rx_entry->data.size());
                if (rx_msg_length == someip_length)
                {
                    notify_someip_handler(rx_entry->src, rx_entry->dst, std::move(rx_entry->data));
                }
                else if (someip_length > rx_msg_length)
                {
                    key_itr->second.segmented_val[dst] = std::make_pair(rx_entry, someip_length - rx_msg_length);
                }
                else
                {
                    static_cast<void>(process_multiple_packet(src, dst, rx_entry));
                }
            }
            else
            {
                if (process_segmented_packet(src, dst, rx_entry))
                {
                    if (!process_multiple_packet(src, dst, key_itr->second.segmented_val[dst].first))
                    {
                        static_cast<void>(key_itr->second.segmented_val.erase(dst));
                    }
                }
            }
        }
        else
        {
            store_partial_message(src, dst, rx_entry->data, 0, rx_entry->data.size());
        }
    }
}

void tcp_handler::sd_close_connection(const ip_endpoint_t& src, const service_instance_t service)
{
    if (m_delete_handler)
    {
        m_delete_handler(true, static_cast<int>(src.second), src.first);
    }

    auto key_itr = m_tcp_info_map.find(src);
    if (key_itr != m_tcp_info_map.end())
    {
        auto instance_itr = std::find(key_itr->second.service_instances.cbegin(),
                                      key_itr->second.service_instances.cend(),
                                      std::make_pair(service, true));
        if (instance_itr != key_itr->second.service_instances.cend())
        {
            static_cast<void>(key_itr->second.service_instances.erase(instance_itr));
        }
    }
}

void tcp_handler::stop_service_instance(const ip_endpoint_t& src, const service_instance_t service_instance)
{
    LOG_TRACE("START")
    auto key_itr = m_tcp_info_map.find(src);
    if (key_itr != m_tcp_info_map.end())
    {
        auto instance_itr = std::find(key_itr->second.service_instances.begin(),
                                      key_itr->second.service_instances.end(),
                                      std::make_pair(service_instance, true));
        if (instance_itr != key_itr->second.service_instances.end())
        {
            *instance_itr = std::make_pair(service_instance, false);
        }
    }
    LOG_TRACE("STOP")
}

/**
 * \brief Closes accept socket for a peer endpoint
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \param[in] search m_tcp_info_map iterator
 * \return
 */
int tcp_handler::close_peer_connection(const ip_endpoint_t& src, const ip_endpoint_t& dst, TCP_INFO_MAP::iterator search)
{
    int ret = 0;
    if (search != m_tcp_info_map.end())
    {
        auto dst_itr = search->second.fds.find(dst);
        if (dst_itr != search->second.fds.end())
        {
            static_cast<void>(shutdown_socket(dst_itr->second.first));
            ret = close_socket(dst_itr->second.first);
            {
                std::lock_guard<std::mutex> lock(search->second.msg_mutex[dst]);
                search->second.fds[dst].second.store(true, std::memory_order_release);
            }
            search->second.start_process[dst].notify_one();
            static_cast<void>(search->second.fds.erase(dst));
            static_cast<void>(search->second.msg_queue.erase(dst));
            static_cast<void>(search->second.segmented_val.erase(dst));
            m_conn_update_handler(src, dst, false);
            for (auto instance = search->second.service_instances.begin();
                 instance != search->second.service_instances.end();)
            {
                // if service instance is not available, delete the instance
                if (!instance->second)
                {
                    if (m_delete_handler)
                    {
                        m_delete_handler(true, static_cast<int>(src.second), src.first);
                    }
                    instance = search->second.service_instances.erase(
                        static_cast<ara::core::Vector<tcp_instance_val_t>::const_iterator>(instance));
                }
                else
                {
                    ++instance;
                }
            }
        }
    }

    return ret;
}

/**
 * \brief Helper function for closing socket
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \param[in] service Service ID and Instance ID
 * \param[in] socket_type Socket type
 * \param[in] sd_close True if closing is triggered by SD, otherwise False
 * \param[in] search m_tcp_info_map iterator
 * \return True if success, otherwise False
 */
bool tcp_handler::process_closing(const ip_endpoint_t& src,
                                  const ip_endpoint_t& dst,
                                  const service_instance_t service,
                                  e_socket_type socket_type,
                                  bool sd_close,
                                  TCP_INFO_MAP::iterator search)
{
    LOG_TRACE("START")
    int ret      = 0;
    bool success = false;
    if (sd_close)
    {
        // Triggered by receiving Stop Offer or stopping the application
        sd_close_connection(src, service);
    }
    else
    {
        // Triggered by socket receiving 0 bytes (peer socket was closed)
        if (socket_type == e_socket_type::TCP_CLIENT)
        {
            for (auto& service_instance : search->second.service_instances)
            {
                sd_close_connection(src, service_instance.first);
            }
        }
        else if (socket_type == e_socket_type::TCP_SERVER)
        {
            ret = close_peer_connection(src, dst, search);
        }
    }

    // Close socket if it is not used anymore
    if (search->second.service_instances.size() == 0U)
    {
        if (socket_type == e_socket_type::TCP_CLIENT)
        {
            {
                std::lock_guard<std::mutex> lock(search->second.msg_mutex[dst]);
                search->second.stop_loop.store(true, std::memory_order_release);
            }
            search->second.start_process[dst].notify_one();

            // Additional notification needed for empty dst endpoint (ip="", port=0) in start_process map,
            // as this is introduced by init_tcp call to start_rx_thread.
            auto& start_process_map = search->second.start_process;
            const ip_endpoint_t EMPTY_ENDPOINT{"", 0};
            auto empty_iter = start_process_map.find(EMPTY_ENDPOINT);
            if (empty_iter != start_process_map.end())
            {
                empty_iter->second.notify_one();
            }

            static_cast<void>(shutdown_socket(search->second.socket));
            ret = close_socket(search->second.socket);

            std::unique_lock<std::mutex> lock(search->second.rcv_mutex[dst]);
            auto weak_ptr_self = std::weak_ptr<tcp_handler>(shared_from_this());
            while (!search->second.finish_recv[dst]
                        .wait_for(lock, std::chrono::milliseconds(100), [weak_ptr_self, src, search]() {
                            bool ret                = true;
                            auto weak_ptr_self_copy = weak_ptr_self.lock();
                            if (weak_ptr_self_copy)
                            {
                                if (weak_ptr_self_copy->m_tcp_info_map.count(src) > 0U)
                                {
                                    ret = ((search->second.stop_recv.load(std::memory_order_acquire))
                                           && (search->second.stop_poll.load(std::memory_order_acquire)));
                                }
                            }
                            return ret;
                        }))
            {
            }
            lock.unlock();
            if (!m_stopped)
            {
                if (search != m_tcp_info_map.end())
                {
                    static_cast<void>(m_tcp_info_map.erase(search));
                }
            }
        }
        else if (socket_type == e_socket_type::TCP_SERVER)
        {
            if (search->second.fds.empty())
            {
                static_cast<void>(close_listen_socket(src, dst));
                ret = 0;
            }
        }
        else
        {
            ret = -1;
        }
    }
    if (ret == 0)
    {
        success = true;
    }
    LOG_TRACE("STOP")
    return success;
}

/**
 * \brief Helper function for initializing TCP
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \param[in] socket_type Socket type
 * \return Positive number if success, otherwise False
 */
int tcp_handler::connect_client_socket(const ip_endpoint_t& src,
                                       const ip_endpoint_t& dst,
                                       int& socket,
                                       socket_op_poll_t timeout_bind_polling)
{
    socket_op_timeout_s timeout_polling_s{std::chrono::milliseconds(0), std::chrono::milliseconds(10)};
    socket_op_poll_t timeout_polling = static_cast<socket_op_poll_t>(timeout_polling_s);
    int success                      = FAIL_VALUE;

    socket = create_socket(src.first, static_cast<int>(src.second), true);
    if (socket >= 0)
    {
        success = bind_socket(socket, src.first, src.second, timeout_bind_polling, false);
    }
    if (success == 0)
    {
        success = -1;
        success = connect_socket(socket, dst.first, dst.second, timeout_polling);
    }
    if (success != 0)
    {
        static_cast<void>(close_socket(socket));
        socket = UNINITIALIZED_SOCKET;
    }
    return success;
}

/**
 * \brief Helper function for initializing TCP
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \param[in] socket_type Socket type
 * \return Positive number if success, otherwise False
 */
int tcp_handler::manage_socket(const ip_endpoint_t& src, const ip_endpoint_t& dst, e_socket_type socket_type)
{
    socket_op_poll_t timeout_polling = static_cast<socket_op_poll_t>(m_cfg_mgr.get_someip_sock_polling_timeout());
    int socket                       = UNINITIALIZED_SOCKET;
    int success                      = FAIL_VALUE;

    if (socket_type == e_socket_type::TCP_CLIENT)
    {
        success = retry_sock_fn([this,
                                 src,
                                 dst,
                                 &socket,
                                 timeout_polling]() { return connect_client_socket(src, dst, socket, timeout_polling); },
                                timeout_polling.end,
                                timeout_polling.poll_period);
    }
    else
    {
        socket = create_socket(src.first, static_cast<int>(src.second), true);
        if (socket >= 0)
        {
            success = bind_socket(socket, src.first, src.second, timeout_polling, false);
        }
        if (success == 0)
        {
            success = -1;
            success = listento_socket(socket);
        }
    }
    if (success == 0)
    {
        /* RULECHECKER_comment(1, 2, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        LOG_DEBUG("initialized TCP" << ((socket_type == e_socket_type::TCP_SERVER) ? "server" : "client")
                                    << "socket { addr:" << src.first << "port:" << src.second << "}")
    }
    else
    {
        static_cast<void>(close_socket(socket));
        socket = UNINITIALIZED_SOCKET;
        /* RULECHECKER_comment(1, 2, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        LOG_ERROR("could not initialize TCP" << ((socket_type == e_socket_type::TCP_SERVER) ? "server" : "client")
                                             << "socket { addr:" << src.first << "port:" << src.second << "}")
    }

    return socket;
}

/**
 * \brief Sets m_tcp_info_map struct values when a new socket is created
 * \param[in] socket Socket used for communication
 * \param[in] socket_type Socket type
 * \param[in] src Source endpoints
 * \param[in] dst Destination endpoints
 * \param[in] service_instance Service ID and Instance ID
 */
void tcp_handler::set_tcp_info(int socket,
                               e_socket_type socket_type,
                               const ip_endpoint_t& src,
                               const ip_endpoint_t& dst,
                               const service_instance_t service_instance)
{
    auto key_itr = m_tcp_info_map.find(src);
    if (key_itr != m_tcp_info_map.end())
    {
        {
            std::lock_guard<std::mutex> msg_lock(key_itr->second.msg_mutex[dst]);
            key_itr->second.stop_loop.store(false, std::memory_order_release);
        }
        {
            std::lock_guard<std::mutex> rcv_lock(key_itr->second.rcv_mutex[dst]);
            key_itr->second.stop_recv.store(false, std::memory_order_release);
            key_itr->second.stop_poll.store(false, std::memory_order_release);
        }
    }
    else
    {
        // update map info
        std::unique_lock<std::mutex> map_info_lock(m_tcp_map_mutex);
        auto map_itr = m_tcp_info_map.emplace(std::piecewise_construct,
                                              std::make_tuple(src),
                                              std::make_tuple(socket, socket_type));
        if (map_itr.second)
        {
            map_itr.first->second.src_endpoint = src;
            map_itr.first->second.dst_endpoint = dst;
            key_itr                            = map_itr.first;
        }
    }
    if (key_itr != m_tcp_info_map.end())
    {
        tcp_instance_val_t service_instance_pair = std::make_pair(service_instance, true);
        auto instance_itr                        = std::find(key_itr->second.service_instances.begin(),
                                      key_itr->second.service_instances.end(),
                                      service_instance_pair);
        if (instance_itr == key_itr->second.service_instances.end())
        {
            key_itr->second.service_instances.emplace_back(service_instance_pair);
        }
    }
}

void tcp_handler::set_msg_handler(const vector_msg_cbk_t& handler)
{
    m_msg_handler = handler;
}

void tcp_handler::set_delete_handler(const tcp_instace_cbk_t& handler)
{
    m_delete_handler = handler;
}

void tcp_handler::set_connection_update_handler(const conn_update_cb_t& handler)
{
    m_conn_update_handler = handler;
}

/**
 * \brief Notifies callback when a message is received
 * \param[in] src Source port and address
 * \param[in] dst Destination port and address
 * \param[in] rx_message Received message
 */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
void tcp_handler::notify_someip_handler(const ip_endpoint_t& src,
                                        const ip_endpoint_t& dst,
                                        ara::core::Vector<uint8_t> rx_message) const
{
    if (m_msg_handler)
    {
        m_msg_handler(src, dst, std::move(rx_message), true);
    }
}

void tcp_handler::prepend_partial_header(const ip_endpoint_t& src,
                                         const ip_endpoint_t& dst,
                                         tcp_rx_queue_entry_ptr_t rx_entry)
{
    std::lock_guard<std::mutex> lock_incomplete_rx_headers(m_mutex_incomplete_rx_headers);
    auto incomplete_header_itr = m_incomplete_rx_headers.find(std::make_pair(src, dst));
    if (incomplete_header_itr != m_incomplete_rx_headers.end())
    {
        // We have stored partial SOMEIP header which needs to
        // be prepended to received data.
        rx_entry->data.insert(rx_entry->data.begin(),
                              incomplete_header_itr->second.begin(),
                              incomplete_header_itr->second.end());
        m_incomplete_rx_headers.erase(incomplete_header_itr);
    }
}

void tcp_handler::store_partial_message(const ip_endpoint_t& src,
                                        const ip_endpoint_t& dst,
                                        ara::core::Vector<uint8_t> partial,
                                        size_t start_index,
                                        size_t end_index)
{
    std::lock_guard<std::mutex> lock_incomplete_rx_headers(m_mutex_incomplete_rx_headers);
    // Not enough data to read the SOMEIP length from the header,
    // so we store partial header to be processed in the next call.
    auto src_dst       = std::make_pair(src, dst);
    auto partial_start = std::next(partial.begin(), start_index);
    auto partial_end   = std::next(partial.begin(), end_index);
    // Try to insert as new entry.
    auto inserted = m_incomplete_rx_headers.emplace(std::piecewise_construct,
                                                    std::forward_as_tuple(src_dst),
                                                    std::forward_as_tuple(partial_start, partial_end));
    if (!inserted.second)
    {
        // Map entry existing, so extend existing vector.
        std::copy(inserted.first->second.end(), partial_start, partial_end);
    }
}

/**
 * \brief Processes accumulated SOMEIP messages
 * \param[in] src Source port and address
 * \param[in] dst Destination port and address
 * \param[in] rx_entry Received accumulated message
 */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool tcp_handler::process_multiple_packet(const ip_endpoint_t& src,
                                          const ip_endpoint_t& dst,
                                          tcp_rx_queue_entry_ptr_t rx_entry)
{
    uint32_t start_index     = 0U;
    uint32_t end_index       = 0U;
    bool is_lacking_packets  = false;
    size_t actual_size       = rx_entry->data.size();
    length_t expected_length = 0U;

    while (start_index < actual_size)
    {
        size_t available_size = actual_size - start_index;
        if (available_size < 8U)
        {
            // Not enough data to read the SOMEIP length from the header,
            // so we store partial header to be processed in the next call.
            store_partial_message(src, dst, rx_entry->data, start_index, actual_size);
            break;
        }
        expected_length = (static_cast<length_t>(rx_entry->data[static_cast<size_t>(start_index) + 4U]) << 24U)
                          | (static_cast<length_t>(rx_entry->data[static_cast<size_t>(start_index) + 5U]) << 16U)
                          | (static_cast<length_t>(rx_entry->data[static_cast<size_t>(start_index) + 6U]) << 8U)
                          | static_cast<length_t>(rx_entry->data[static_cast<size_t>(start_index) + 7U]);
        expected_length += 8U;
        end_index = start_index + expected_length;
        // check if the part of the packet exceeds the actual size of the received msg
        // this means that additional packets will be contained in the next message
        if (end_index > actual_size)
        {
            ara::core::Vector<uint8_t> rx_holder(std::next(rx_entry->data.begin(), static_cast<int64_t>(start_index)),
                                                 std::next(rx_entry->data.begin(), static_cast<int64_t>(actual_size)));
            rx_entry->data                         = std::move(rx_holder);
            m_tcp_info_map[src].segmented_val[dst] = std::make_pair(rx_entry, expected_length - rx_entry->data.size());
            is_lacking_packets                     = true;
            break;
        }
        else
        {
            // part of the packet is already complete, invoke the handler
            ara::core::Vector<uint8_t> rx_holder(std::next(rx_entry->data.begin(), static_cast<int64_t>(start_index)),
                                                 std::next(rx_entry->data.begin(), static_cast<int64_t>(end_index)));
            notify_someip_handler(rx_entry->src, rx_entry->dst, std::move(rx_holder));
        }

        start_index += expected_length;
    }
    return is_lacking_packets;
}

/**
 * \brief Processes big SOMEIP messages
 * \param[in] src Source port and address
 * \param[in] dst Destination port and address
 * \param[in] rx_entry Received segment of the big SOMEIP message
 */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool tcp_handler::process_segmented_packet(const ip_endpoint_t& src,
                                           const ip_endpoint_t& dst,
                                           tcp_rx_queue_entry_ptr_t rx_entry)
{
    bool is_multiple_packets = false;
    auto dst_itr             = m_tcp_info_map[src].segmented_val.find(dst);
    if (dst_itr != m_tcp_info_map[src].segmented_val.end())
    {
        if (dst_itr->second.first != nullptr)
        {
            static_cast<void>(dst_itr->second.first->data.insert(dst_itr->second.first->data.cend(),
                                                                 rx_entry->data.begin(),
                                                                 rx_entry->data.end()));
            // check if the segmented packet size is equal to the remaining packet size
            if (rx_entry->data.size() == dst_itr->second.second)
            {
                notify_someip_handler(rx_entry->src, rx_entry->dst, std::move(dst_itr->second.first->data));
                static_cast<void>(m_tcp_info_map[src].segmented_val.erase(dst));
            }
            // check if the segmented packet size is less than the remaining packet size
            else if (rx_entry->data.size() < dst_itr->second.second)
            {
                // if less than the remaining packet size, update the remaining packet size by deducting the newly
                // received packet
                dst_itr->second.second = static_cast<length_t>(dst_itr->second.second - rx_entry->data.size());
            }
            else
            {
                // the newly received packet size is greater than the remaining packet size
                // this means additional packet is contained in this segment, a call to process_multiple_packet() is necessary
                is_multiple_packets = true;
            }
        }
    }
    return is_multiple_packets;
}

int tcp_handler::get_client_count(const ip_endpoint_t& src)
{
    LOG_TRACE("START")
    int client_count = 0;

    auto search = m_tcp_info_map.find(src);
    if (search != m_tcp_info_map.end())
    {
        client_count = static_cast<int>(search->second.fds.size());
    }

    LOG_TRACE("END")
    return client_count;
}

bool tcp_handler::close_server(const ip_endpoint_t& src)
{
    LOG_TRACE("START")
    bool is_server_closed = false;
    auto search           = m_tcp_info_map.find(src);
    if (search != m_tcp_info_map.end())
    {
        if (e_socket_type::TCP_SERVER == search->second.socket_type)
        {
            LOG_DEBUG("closing"
                      << "TCP server { socket:" << search->second.socket << "endpoint:" << src.first << ":"
                      << src.second << "}")

            m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);

            static_cast<void>(shutdown_socket(search->second.socket));
            is_server_closed = (((close_socket(search->second.socket)) == 0) ? true : false);
        }

        if (is_server_closed)
        {
            if (!m_stopped)
            {
                std::unique_lock<std::mutex> map_info_lock(m_tcp_map_mutex);
                static_cast<void>(m_tcp_info_map.erase(search));
                map_info_lock.unlock();
                m_tcp_socket_cv.notify_all();
                LOG_DEBUG("deleted socket from m_tcp_info_map { endpoint:" << src.first << ":" << src.second << "}")
            }
        }
    }
    LOG_TRACE("END")
    return is_server_closed;
}

} // namespace someip
} // namespace com
} // namespace ara
