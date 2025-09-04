/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PROC_REG_LINUX_SERVER_HPP
#define PIPC_PROC_REG_LINUX_SERVER_HPP

#include "pipc/linux/NetlinkSocket.hpp"
#include "pipc/linux/UdsConnection.hpp"
#include "pipc/linux/UdsListener.hpp"
#include "pipc/proc_reg/ServerBase.hpp"
#include "pipc/utils/Optional.hpp"

#include <iostream>
#include <thread>

namespace pipc
{
namespace proc_reg
{
/**
 * @brief Linux-specific implementation of the proc registration server.
 *
 * @todo
 * We could spare a thread by using epoll.
 */
class Server : public ServerBase
{
public:
    /** @brief Start the server. */
    void start();

    /** @brief Stop the server and close its sockets. */
    void stop();

private:
    /**
     * @brief Function to receive connection requests from the UDS socket.
     *
     * Blocks on the socket and forwards a connection requests,
     * if one is received.
     *
     * @return True if a message has been received, false if the socket is closed.
     */
    bool tryReceiveConnectionRequest();

    /**
     * @brief Function to receive proc events from the netlink socket.
     * 
     * @return True if a message has been received, false if the socket is closed.
     */
    bool tryReceiveProcEvent();

    /**
     * @brief Main function to run the registration server.
     *
     * Blocks on the UDS socket and keeps forwarding connection requests,
     * until a valid request is received or the server is shut down.
     */
    void runUdsListener();

    /**
     * @brief Main function to run the proc event listener.
     *
     * Blocks on the netlink socket and keeps forwarding disconnect notifications,
     * until a valid request is received or the server is shut down.
     */
    void runProcEventListener();

    /** @brief The Listener used to accept clients. */
    lnx::UdsListener clientListener_;
    /** @brief The netlink socket used to receive proc events. */
    lnx::NetlinkSocket netlinkSocket_;
    /** @brief The thread used to run UDS server. */
    pipc::utils::Optional<std::thread> udsThread_;
    /** @brief The thread used to run netlink for getting process shutdown events. */
    pipc::utils::Optional<std::thread> netlinkThread_;
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROC_REG_LINUX_SERVER_HPP
