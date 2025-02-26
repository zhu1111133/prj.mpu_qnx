//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PROC_REG_LINUX_SERVER_HPP
#define PIPC_PROC_REG_LINUX_SERVER_HPP

#include "pipc/linux/Epoll.hpp"
#include "pipc/linux/UdsConnection.hpp"
#include "pipc/linux/UdsListener.hpp"
#include "pipc/proc_reg/ServerBase.hpp"
#include "pipc/utils/Optional.hpp"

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
     * @brief Main function to run the epoll syscalls.
     *
     * Blocks on the epoll syscall until atleast one event occurred.
     */
    void run();

    /**
     * @brief Close the client connection and send a disconnect notification.
     */
    void closeConnection(int fd);

    /**
     * @brief Get a free Uds connection.
     */
    lnx::UdsConnection* getConnection();

    /** @brief File descriptor event poll. */
    lnx::Epoll epoll_{};
    /** @brief The Listener used to accept clients. */
    lnx::UdsListener clientListener_{};
    /** @brief Client connection list. */
    std::array<lnx::UdsConnection, PIPC_MAX_DAEMON_NODES> clientConnections_{};
    /** @brief The thread used to run epoll syscalls. */
    pipc::utils::Optional<std::thread> thread_{};
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROC_REG_LINUX_SERVER_HPP
