/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PROC_REG_QNX_SERVER_HPP
#define PIPC_PROC_REG_QNX_SERVER_HPP

#include "ScoidMappings.hpp"
#include "pipc/proc_reg/ServerBase.hpp"
#include "pipc/qnx/Channel.hpp"
#include "pipc/utils/Optional.hpp"

#include <thread>
#include <unistd.h>

namespace pipc
{
namespace proc_reg
{
/**
 * @brief QNX-specific implementation of the proc registration server.
 *
 * This class uses a QNX channel internally to implement the daemon's process
 * registration server. It provides an OS-agnostic interface to handle
 * registration requests for the daemon.
 */
class Server : public ServerBase
{
public:
    /** @brief Start the server. */
    void start();

    /** @brief Stop the server. */
    void stop();

private:
    /** @brief Main function to run the server. */
    void run();

    /**
     * @brief Function to receive messages from the QNX channel.
     *
     * Blocks on the channel and forwards messages, if one is received.
     *
     * @return True if a message has been received, false if the socket is closed.
     */
    bool tryReceiveMessage();

    /** @brief The QNX channel, which manages requests. */
    qnx::Channel channel_{PIPC_DAEMON_PATH};
    /** @brief Mappings from scoid to pid. */
    ScoidMappings scoidMappings_;
    /** @brief The thread used to run the server. */
    pipc::utils::Optional<std::thread> thread_;
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROC_REG_QNX_SERVER_HPP
