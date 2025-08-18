//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PROG_REG_SERVERBASE_HPP
#define PIPC_PROG_REG_SERVERBASE_HPP

#include "ClientInfo.hpp"
#include "ServerMsg.hpp"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Placeholder.hpp"

namespace pipc
{
namespace proc_reg
{
class ServerBase
{
public:
    using ConnectionRequestCmd      = utils::Command<void(utils::Placeholder&, ClientInfo, ServerMsg&)>;
    using DisconnectNotificationCmd = utils::Command<void(utils::Placeholder&, pid_t)>;

    /**
     * @brief Register a command to be invoked on a connection request.
     *
     * @param cmd The command to be invoked upon a connection request.
     */
    void registerConnectionRequestCmd(ConnectionRequestCmd cmd)
    {
        connectionRequestCmd_ = cmd;
    }

    /**
     * @brief Register a command to be invoked on a disconnect.
     *
     * @param cmd The command to be invoked upon a connection request.
     */
    void registerDisconnectNotificationCmd(DisconnectNotificationCmd cmd)
    {
        disconnectNotificationCmd_ = cmd;
    }

protected:
    /** @brief The command to be invoked upon connection requests. */
    ConnectionRequestCmd connectionRequestCmd_{};
    /** @brief The command to be invoked upon disconnect notifications. */
    DisconnectNotificationCmd disconnectNotificationCmd_{};
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROG_REG_SERVERBASE_HPP
