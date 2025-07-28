//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "pipc/proc_reg/qnx/Server.hpp"

#include "pipc/logger/Logger.hpp"
#include "pipc/proc_reg/ClientMsg.hpp"
#include "pipc/qnx/Message.hpp"
#include "pipc/qnx/Types.hpp"
#include "pipc/utils/ErrorHandler.hpp"

namespace pipc
{
namespace proc_reg
{
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a local using declaration, should be kept here for better readability and maintenance.
using ReplyToken = int;
// clang-format on

void Server::start()
{
    channel_.create();
    thread_.emplace(&Server::run, this);
}

void Server::stop()
{
    channel_.close();
    thread_->join();
}

void Server::run()
{
    bool success;
    do
    {
        success = tryReceiveMessage();
    } while (success);
}

bool Server::tryReceiveMessage()
{
    /* RULECHECKER_comment(1, 1, check_union_object, "SCA warning triggered by struct _pulse in qnx::Message.", true) */
    qnx::Message<ClientMsg> qnxMsg;
    qnx::MsgInfo qnxMsgInfo;
    ReplyToken replyToken;
    bool running;
    running = channel_.receive(qnxMsg, qnxMsgInfo, replyToken);

    // Channel closed
    if (!running)
    {
        return false;
    }
    // Disconnect pulse
    if (replyToken <= 0)
    {
        auto entry = scoidMappings_.find(qnxMsg.pulse.scoid);
        if (entry)
        {
            disconnectNotificationCmd_(entry->pid);
            entry->scoid = -1;
            entry->pid   = -1;
        }
    }
    // Incoming message
    else
    {
        ServerMsg reply;
        reply.id = ServerMsg::Id::kRegisterDeny;
        if (qnxMsg.payload.id == ClientMsg::Id::kRegisterReq)
        {
            qnx::ClientInfo qnxClientInfo;
            static_cast<void>(ConnectClientInfo_r(qnxMsgInfo.scoid, &qnxClientInfo, 0));
            ClientInfo clientInfo{qnxMsg.payload.procIdentifier, qnxClientInfo.cred.euid, qnxMsgInfo.pid};
            connectionRequestCmd_(clientInfo, reply);
            if (reply.id == ServerMsg::Id::kRegisterAck)
            {
                auto ret = scoidMappings_.add(qnxMsgInfo.scoid, qnxMsgInfo.pid);
                // HINT:
                // An error could only be returned in case the Daemon has an internal error
                if (ret != ReturnCode::kOk)
                {
                    utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral, "Internal error.", ret);
                }
            }
        }
        else
        {
            PIPC_LOG_WARN() << "ProcRegServer: Ignoring unknown message.";
        }
        channel_.reply(reply, replyToken);
    }

    return true;
}

} // namespace proc_reg
} // namespace pipc
