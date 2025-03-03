/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LINUX_MOCK_MOCK_NETLINKSOCKET_HPP
#define PIPC_LINUX_MOCK_MOCK_NETLINKSOCKET_HPP

#include "Mock_Socket.hpp"

#include <linux/cn_proc.h>
#include <linux/connector.h>
#include <linux/netlink.h>

namespace pipc
{
namespace lnx
{
namespace mock
{
class Mock_NetlinkSocket : public Mock_Socket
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

public:
    /** @brief Declaration for a linux send msg. */
    using NetlinkSendMsg = nlcn_send_msg;
    /** @brief Declaration for a linux receive msg. */
    using NetlinkRecvMsg = nlcn_recv_msg;

    MOCK_METHOD0(connect, bool());
    MOCK_METHOD0(subscribeToEvents, bool());
};

} // namespace mock
} // namespace lnx
} // namespace pipc

#endif // PIPC_LINUX_MOCK_MOCK_NETLINKSOCKET_HPP
