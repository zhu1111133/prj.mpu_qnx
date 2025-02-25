/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PROC_REG_LINUX_CLIENT_HPP
#define PIPC_PROC_REG_LINUX_CLIENT_HPP

#include "pipc/linux/UdsConnection.hpp"
#include "pipc/proc_reg/ClientMsg.hpp"
#include "pipc/proc_reg/ServerMsg.hpp"

namespace pipc
{
namespace proc_reg
{
/**
 * @brief Linux-specific implementation of the proc registration client.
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
    lnx::UdsConnection udsConnection_;
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROC_REG_LINUX_CLIENT_HPP
