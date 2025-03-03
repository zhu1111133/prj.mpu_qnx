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
#include "udp_communicator.h"

#include "ara/log/sync.h"

namespace ara
{
namespace com
{
namespace someip
{
udp_communicator::udp_communicator() : m_stopped(false)
{
}

udp_communicator::~udp_communicator()
{
    if (!m_interface_map.empty())
    {
        m_interface_map.clear();
    }
}

void udp_communicator::stop()
{
    m_stopped.store(true, std::memory_order_release);
}

/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
bool udp_communicator::send_message(ara::core::Vector<uint8_t> tx_msg,
                                    const ara::core::String& addr,
                                    port_t port,
                                    int socket) const
{
    LOG_TRACE("START")
    ssize_t success   = -1;
    bool return_value = false;
    struct sockaddr_in addr_info;
    static_cast<void>(memset(&addr_info, EMPTY, sizeof(addr_info)));
    addr_info.sin_family      = static_cast<sa_family_t>(AF_INET);
    addr_info.sin_addr.s_addr = inet_addr(addr.c_str());
    /* RULECHECKER_comment(3, 1, check_underlying_signedness_conversion, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
    /* RULECHECKER_comment(2, 1, check_bitop_recast, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
    /* RULECHECKER_comment(1, 1, check_bitop_type, "External library is bit operations with signed constant.", true) */
    addr_info.sin_port = htons(port);
    /* RULECHECKER_comment(5, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
    success = sendto(socket,
                     tx_msg.data(),
                     tx_msg.size(),
                     NO_FLAG,
                     reinterpret_cast<const struct sockaddr*>(&addr_info),
                     static_cast<socklen_t>(sizeof(addr_info)));
    if (success == -1)
    {
        int retry_count = 1;
        while ((!m_stopped.load(std::memory_order_acquire)) && (success == -1))
        {
            if (retry_count > MAX_RETRY_COUNT)
            {
                break;
            }
            if ((errno == EWOULDBLOCK) || (errno == EAGAIN) || (errno == EIO))
            {
                STRERROR_R_COMPILER(
                    LOG_WARN,
                    "could not send message using UDP :" << error_msg.data() << ", retrying transmission { fd:"
                                                         << socket << "dst_addr:" << addr << "dst_port:" << port << "}",
                    "could not send message using UDP :" << ret_error << ", retrying transmission { fd:" << socket
                                                         << "dst_addr:" << addr << "dst_port:" << port << "}",
                    "This is an unreachable case. The only cases of error could be the following and none of them"
                        << "are valid: if the value of errno isn't a valid error number (it does not apply because it's"
                        << "verified above that errno is EWOULDBLOCK || EAGAIN || EIO) and other case is if the buffer"
                        << "is too small to hold the generated message string (also not applicable")
                /* RULECHECKER_comment(5, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
                success = sendto(socket,
                                 tx_msg.data(),
                                 tx_msg.size(),
                                 NO_FLAG,
                                 reinterpret_cast<const struct sockaddr*>(&addr_info),
                                 static_cast<socklen_t>(sizeof(addr_info)));
                retry_count++;
            }
            else
            {
                STRERROR_R_COMPILER(LOG_ERROR,
                                    "could not send message using UDP :" << error_msg.data() << "{ fd:" << socket
                                                                         << "dst_addr:" << addr << "dst_port:" << port
                                                                         << "}",
                                    "could not send message using UDP :" << ret_error << "{ fd:" << socket
                                                                         << "dst_addr:" << addr << "dst_port:" << port
                                                                         << "}",
                                    "could not send message using UDP :"
                                        << "{ fd:" << socket << "dst_addr:" << addr << "dst_port:" << port << "}")
                break;
            }
        }
    }
    if (success != -1)
    {
        LOG_DEBUG("sent message using UDP { fd:" << socket << "dst_addr:" << addr << "dst_port:" << port
                                                 << "length:" << success << "}")
        return_value = true;
    }
    LOG_TRACE("END")
    return return_value;
}

void udp_communicator::receive_message(ara::core::Vector<uint8_t>& p_vector,
                                       int socket,
                                       ip_endpoint_t& ip_endpoint) const
{
    LOG_TRACE("START")
    if (!m_stopped.load(std::memory_order_acquire))
    {
        ssize_t msg_len{-1};
        struct sockaddr_in addr_info;
        static_cast<void>(memset(&addr_info, EMPTY, sizeof(addr_info)));
        socklen_t length{static_cast<socklen_t>(sizeof(addr_info))};
        ara::core::Array<char, INET_ADDRSTRLEN> buf_addr;

        do
        {
            /* RULECHECKER_comment(5, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
            msg_len = recvfrom(socket,
                               p_vector.data(),
                               UDP_MTU,
                               NO_FLAG,
                               reinterpret_cast<struct sockaddr*>(&addr_info),
                               &length);
        } while ((!m_stopped.load(std::memory_order_acquire)) && (msg_len == -1)
                 && ((errno == EWOULDBLOCK) || ((errno == EAGAIN) || (errno == EIO))));

        if (msg_len > 0)
        {
            try
            {
                p_vector.resize(static_cast<size_t>(msg_len));
            }
            catch (std::exception& e)
            {
                LOG_ERROR("exception occurred :" << e.what())
                ara::log::Sync();
                throw;
            }
            /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
            ip_endpoint.first = std::move(inet_ntop(AF_INET,
                                                    &((reinterpret_cast<struct sockaddr_in*>(&addr_info))->sin_addr),
                                                    buf_addr.data(),
                                                    static_cast<socklen_t>(buf_addr.size())));
            /* RULECHECKER_comment(3, 1, check_underlying_signedness_conversion, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
            /* RULECHECKER_comment(2, 1, check_bitop_recast, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
            /* RULECHECKER_comment(1, 1, check_bitop_type, "External library is bit operations with signed constant.", true) */
            ip_endpoint.second = ntohs(addr_info.sin_port);
        }
        else
        {
            p_vector.clear();
        }
    }
    LOG_TRACE("END")
}

bool udp_communicator::add_interface_name(int fd, const ara::core::String& addr)
{
    LOG_TRACE("START")
    bool result{false};
    struct ifaddrs* interfaces            = nullptr;
    struct ifaddrs* interface_linked_list = nullptr;

    auto success = getifaddrs(&interfaces);
    if (success == 0)
    {
        ara::core::String interface_name;
        interface_linked_list = interfaces;
        while (!m_stopped.load(std::memory_order_acquire) && interface_linked_list)
        {
            if (nullptr != interface_linked_list->ifa_addr)
            {
                /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
                ara::core::String ip_addr = inet_ntoa(
                    (reinterpret_cast<struct sockaddr_in*>(interface_linked_list->ifa_addr))->sin_addr);
                if ((interface_linked_list->ifa_addr->sa_family == static_cast<sa_family_t>(AF_INET))
                    && (ip_addr == addr))
                {
                    m_interface_map[interface_linked_list->ifa_name].emplace_back(fd);
                    interface_name = interface_linked_list->ifa_name;
                    result         = true;
                    break;
                }
            }
            else
            {
                LOG_DEBUG("Interface with empty IP address skipped")
            }
            interface_linked_list = interface_linked_list->ifa_next;
        }
        if (result)
        {
            LOG_DEBUG("successfully retrieved interface name { fd:" << fd << "addr:" << addr
                                                                    << "interface:" << interface_name << "}")
        }
        else
        {
            LOG_ERROR("could not retrieve interface name : interface for " << addr << "not found")
        }
    }
    else
    {
        STRERROR_R_COMPILER(LOG_ERROR,
                            "could not retrieve interface name :" << error_msg.data(),
                            "could not retrieve interface name :" << ret_error,
                            "could not retrieve interface name")
    }
    freeifaddrs(interfaces);
    LOG_TRACE("END")
    return result;
}

ara::core::String udp_communicator::get_interface_name(int fd)
{
    ara::core::String interface_name = "";
    for (const auto& interface : m_interface_map)
    {
        if (std::find(interface.second.begin(), interface.second.end(), fd) != interface.second.end())
        {
            interface_name = interface.first;
            break;
        }
    }
    return interface_name;
}

void udp_communicator::delete_interface_name(int fd)
{
    // check if fd has an interface record in map
    auto interface_name = get_interface_name(fd);
    if (!interface_name.empty())
    {
        // get position of fd in map
        auto it = std::find(m_interface_map[interface_name].cbegin(), m_interface_map[interface_name].cend(), fd);
        if (it != m_interface_map[interface_name].end())
        {
            // remove fd from map
            static_cast<void>(m_interface_map[interface_name].erase(it));
            // if vectors of fd is empty, delete whole interface name
            if (m_interface_map[interface_name].empty())
            {
                static_cast<void>(m_interface_map.erase(interface_name));
            }
        }
    }
}

e_link_state_type udp_communicator::get_link_state(const ara::core::String& interface_name, int fd)
{
    LOG_TRACE("START")
    e_link_state_type link_state{e_link_state_type::E_LINK_UNKNOWN};
    if (!interface_name.empty())
    {
        struct ifreq if_req;
        static_cast<void>(strncpy(if_req.ifr_name, interface_name.c_str(), sizeof(if_req.ifr_name)));
        if_req.ifr_name[sizeof(if_req.ifr_name) - 1U] = '\0';
#ifdef _QNX_
        /* RULECHECKER_comment(3, 1, check_underlying_narrowing_conversion, "SDK preprocessor macros implicitly convert types to smaller types.", true) */
        /* RULECHECKER_comment(2, 1, check_bitop_recast, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
        /* RULECHECKER_comment(1, 1, check_bitop_type, "SDK preprocessor macro is bit operations with signed constant.", true) */
        auto success = ioctl(fd, SIOCGIFFLAGS, &if_req);
#else
        auto success = ioctl(fd, static_cast<uint64_t>(SIOCGIFFLAGS), &if_req);
#endif
        if (success < 0)
        {
            STRERROR_R_COMPILER(LOG_ERROR,
                                "could not get link state :" << error_msg.data(),
                                "could not get link state :" << ret_error,
                                "could not get link state")
        }
        else
        {
            auto link_up = ((static_cast<uint16_t>(if_req.ifr_flags) & static_cast<uint16_t>(IFF_UP))
                            && (static_cast<uint16_t>(if_req.ifr_flags) & static_cast<uint16_t>(IFF_RUNNING)));
            if (link_up)
            {
                link_state = e_link_state_type::E_LINK_UP;
            }
            else
            {
                link_state = e_link_state_type::E_LINK_DOWN;
                LOG_DEBUG(
                    "link state is down { interface name:"
                    << interface_name << "socket:" << fd << "IFF_UP flag:"
                    << static_cast<uint16_t>(static_cast<uint16_t>(if_req.ifr_flags) & static_cast<uint16_t>(IFF_UP))
                    << "IFF_RUNNING flag:"
                    << static_cast<uint16_t>(static_cast<uint16_t>(if_req.ifr_flags)
                                             & static_cast<uint16_t>(IFF_RUNNING))
                    << "}")
            }
        }
    }
    else
    {
        LOG_ERROR("could not get link state : interface name not found")
    }

    LOG_TRACE("END")
    return link_state;
}

} // namespace someip
} // namespace com
} // namespace ara
