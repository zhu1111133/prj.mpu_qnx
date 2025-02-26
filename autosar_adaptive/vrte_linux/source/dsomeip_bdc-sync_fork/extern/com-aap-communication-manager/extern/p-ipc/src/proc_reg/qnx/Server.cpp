/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/proc_reg/qnx/Server.hpp"

#include "pipc/Logger.hpp"
#include "pipc/proc_reg/ClientMsg.hpp"
#include "pipc/qnx/Message.hpp"
#include "pipc/qnx/Types.hpp"
#include "pipc/utils/ErrorHandler.hpp"

namespace pipc
{
namespace proc_reg
{
using ReplyToken = int;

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
    qnx::Message<ClientMsg> qnxMsg;
    qnx::ClientInfo qnxClientInfo;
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
            PIPC_LOG_WARN() << "ProcRegServer: Ignoring unknown message." << std::endl;
        }
        channel_.reply(reply, replyToken);
    }

    return true;
}

} // namespace proc_reg
} // namespace pipc
