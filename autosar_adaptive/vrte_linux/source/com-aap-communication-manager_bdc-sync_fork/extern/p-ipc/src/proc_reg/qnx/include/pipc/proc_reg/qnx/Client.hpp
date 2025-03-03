/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PROC_REG_QNX_CLIENT_HPP
#define PIPC_PROC_REG_QNX_CLIENT_HPP

#include "pipc/ReturnCode.hpp"
#include "pipc/proc_reg/ClientMsg.hpp"
#include "pipc/proc_reg/ServerMsg.hpp"
#include "pipc/qnx/Connection.hpp"

namespace pipc
{
namespace proc_reg
{
/**
 * @brief QNX-specific implementation of the proc registration client.
 *
 * This class uses a QNX connection internally to implement the process
 * registration client. It provides an OS-agnostic interface to handle
 * registration requests towards the daemon.
 */
class Client
{
public:
    /** @brief Receive a request for a proc registration.
     *
     * Blocks on the channel until a valid response is received or the server is
     * shut down.
     *
     * @return
     * True if a valid request is sent, false if the server is shut down.
     */
    ReturnCode sendRequest(const ClientMsg& reqMsg, ServerMsg& repMsg);

private:
    qnx::Connection connection_{PIPC_DAEMON_PATH};
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROC_REG_QNX_CLIENT_HPP
