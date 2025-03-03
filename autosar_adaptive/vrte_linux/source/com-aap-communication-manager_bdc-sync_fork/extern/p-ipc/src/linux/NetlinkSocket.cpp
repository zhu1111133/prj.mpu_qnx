/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/linux/NetlinkSocket.hpp"

#include "pipc/psx/Psx.hpp"

namespace pipc
{
namespace lnx
{
/** @brief Declaration for a linux send msg. */
struct nlcn_send_msg
{
    struct nlmsghdr nl_hdr;
    struct
    {
        struct cn_msg cn_msg;
        enum proc_cn_mcast_op cn_mcast;
    } __attribute__((__packed__));
} __attribute__((aligned(NLMSG_ALIGNTO)));
using NetlinkSendMsg = nlcn_send_msg;

/** @brief Declaration for a linux receive msg. */
struct nlcn_recv_msg
{
    struct nlmsghdr nl_hdr;
    struct
    {
        struct cn_msg cn_msg;
        struct proc_event proc_ev;
    } __attribute__((__packed__));
} __attribute__((aligned(NLMSG_ALIGNTO)));
using NetlinkRecvMsg = nlcn_recv_msg;

bool NetlinkSocket::connect()
{
    m_socketFd = ::socket(PF_NETLINK, SOCK_DGRAM, NETLINK_CONNECTOR);
    if (m_socketFd == -1)
    {
        perror("socket");
        return false;
    }

    struct sockaddr_nl nlSockAddr;
    nlSockAddr.nl_family = static_cast<decltype(nlSockAddr.nl_family)>(AF_NETLINK);
    nlSockAddr.nl_groups = static_cast<decltype(nlSockAddr.nl_groups)>(CN_IDX_PROC);
    nlSockAddr.nl_pid    = static_cast<decltype(nlSockAddr.nl_pid)>(getpid());

    int ret = ::bind(m_socketFd, reinterpret_cast<struct sockaddr*>(&nlSockAddr), sizeof(nlSockAddr));
    if (ret == -1)
    {
        perror("bind");
        close();
        return false;
    }

    return true;
}

bool NetlinkSocket::subscribeToEvents()
{
    struct __attribute__((aligned(NLMSG_ALIGNTO)))
    {
        struct nlmsghdr nl_hdr;
        struct __attribute__((__packed__))
        {
            struct cn_msg cn_msg;
            enum proc_cn_mcast_op cn_mcast;
        };
    } nlcn_msg;

    memset(&nlcn_msg, 0, sizeof(nlcn_msg));
    nlcn_msg.nl_hdr.nlmsg_len  = sizeof(nlcn_msg);
    nlcn_msg.nl_hdr.nlmsg_pid  = static_cast<decltype(nlcn_msg.nl_hdr.nlmsg_pid)>(getpid());
    nlcn_msg.nl_hdr.nlmsg_type = static_cast<decltype(nlcn_msg.nl_hdr.nlmsg_type)>(NLMSG_DONE);

    nlcn_msg.cn_msg.id.idx = static_cast<decltype(nlcn_msg.cn_msg.id.idx)>(CN_IDX_PROC);
    nlcn_msg.cn_msg.id.val = static_cast<decltype(nlcn_msg.cn_msg.id.val)>(CN_VAL_PROC);
    nlcn_msg.cn_msg.len    = sizeof(enum proc_cn_mcast_op);

    nlcn_msg.cn_mcast = PROC_CN_MCAST_LISTEN;

    auto rc = send(m_socketFd, &nlcn_msg, sizeof(nlcn_msg), static_cast<int>(0));
    if (rc == -1)
    {
        perror("netlink send");
        return false;
    }

    return true;
}

} // namespace lnx
} // namespace pipc
