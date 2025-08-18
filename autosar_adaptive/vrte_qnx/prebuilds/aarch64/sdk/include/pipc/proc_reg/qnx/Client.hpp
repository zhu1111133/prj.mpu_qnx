//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
