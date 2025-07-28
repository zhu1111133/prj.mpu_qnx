/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LINUX_NETLINKSOCKET_HPP
#define PIPC_LINUX_NETLINKSOCKET_HPP

#include "Socket.hpp"

#include <cstdio>
#include <cstring>
#include <linux/cn_proc.h>
#include <linux/connector.h>
#include <linux/netlink.h>

namespace pipc
{
namespace lnx
{
class NetlinkSocket : public Socket
{
public:
    /**
     * @brief Connect the netlink socket.
     * 
     * @return True if success, false if not.
     */
    bool connect();

    /**
     * @brief Subscribe to proc events.
     * 
     * @return True if success, false if not.
     */
    bool subscribeToEvents();
};

} // namespace lnx
} // namespace pipc

#endif // PIPC_LINUX_NETLINKSOCKET_HPP
