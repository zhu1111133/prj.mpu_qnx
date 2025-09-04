/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PROG_REG_SERVERBASE_HPP
#define PIPC_PROG_REG_SERVERBASE_HPP

#include "ClientInfo.hpp"
#include "ServerMsg.hpp"
#include "pipc/utils/Command.hpp"

namespace pipc
{
namespace proc_reg
{
class ServerBase
{
public:
    using ConnectionRequestCmd      = utils::Command<void*, void(void*, const ClientInfo&, ServerMsg&)>;
    using DisconnectNotificationCmd = utils::Command<void*, void(void*, pid_t)>;

    /**
     * @brief Register a command to be invoked on a connection request.
     *
     * @param cmd The command to be invoked upon a connection request.
     */
    void registerConnectionRequestCmd(const ConnectionRequestCmd& cmd)
    {
        connectionRequestCmd_ = cmd;
    }

    /**
     * @brief Register a command to be invoked on a disconnect.
     *
     * @param cmd The command to be invoked upon a connection request.
     */
    void registerDisconnectNotificationCmd(const DisconnectNotificationCmd& cmd)
    {
        disconnectNotificationCmd_ = cmd;
    }

protected:
    /** @brief The command to be invoked upon connection requests. */
    ConnectionRequestCmd connectionRequestCmd_;
    /** @brief The command to be invoked upon disconnect notifications. */
    DisconnectNotificationCmd disconnectNotificationCmd_;
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROG_REG_SERVERBASE_HPP
