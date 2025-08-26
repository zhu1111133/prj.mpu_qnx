/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/proc_reg/linux/Server.hpp"

#include "pipc/Logger.hpp"
#include "pipc/proc_reg/ClientMsg.hpp"
#include "pipc/utils/ErrorHandler.hpp"

namespace pipc
{
namespace lnx
{
/** @brief Declaration for a linux receive msg. */
struct nlcn_recv_msg
{
    struct nlmsghdr nl_hdr;
    struct
    {
        struct cn_msg cn_msg;
        struct proc_event proc_ev;
    } __attribute__((__packed__));
} __attribute__((aligned(NLMSG_ALIGNTO)));
using NetlinkRecvMsg = nlcn_recv_msg;
} // namespace lnx

namespace proc_reg
{
void Server::start()
{
    clientListener_.createSocket(PIPC_DAEMON_PATH, 0666);
    netlinkSocket_.connect();
    netlinkSocket_.subscribeToEvents();

    udsThread_.emplace(&Server::runUdsListener, this);
    netlinkThread_.emplace(&Server::runProcEventListener, this);
}

void Server::stop()
{
    clientListener_.close();
    udsThread_->join();
    netlinkSocket_.close();
    netlinkThread_->join();
}

bool Server::tryReceiveConnectionRequest()
{
    int clientFd = clientListener_.acceptClient();
    if (clientFd == -1)
    {
        return false;
    }

    lnx::UdsConnection udsConnection;
    // Object is new, connect will always work
    static_cast<void>(udsConnection.connect(clientFd));
    ClientMsg request;
    if (!udsConnection.recv(request))
    {
        PIPC_LOG_WARN() << "ProcRegServer: Couldn't receive client message." << std::endl;
        return true;
    }

    if (request.id != ClientMsg::Id::kRegisterReq)
    {
        PIPC_LOG_WARN() << "ProcRegServer: Ignoring unknown message." << std::endl;
        return true;
    }

    ServerMsg reply;
    reply.id = ServerMsg::Id::kRegisterDeny;
    lnx::UdsPeerCredentials credentials;
    if (udsConnection.getPeerCredentials(credentials) == ReturnCode::kOk)
    {
        ClientInfo clientInfo{request.procIdentifier, credentials.uid, credentials.pid};
        connectionRequestCmd_(clientInfo, reply);
    }
    else
    {
        PIPC_LOG_ERROR() << "ProcRegServer: Couldn't retrieve peer credentials." << std::endl;
    }
    udsConnection.send(reply);

    return true;
}

bool Server::tryReceiveProcEvent()
{
    lnx::NetlinkRecvMsg msg;
    auto running = netlinkSocket_.recv(msg);
    if (running)
    {
        if (msg.proc_ev.what == proc_event::PROC_EVENT_EXIT)
        {
            auto pid = msg.proc_ev.event_data.exit.process_pid;
            disconnectNotificationCmd_(pid);
        }
    }
    return running;
}

void Server::runUdsListener()
{
    bool running;
    do
    {
        running = tryReceiveConnectionRequest();
    } while (running);
}

void Server::runProcEventListener()
{
    bool success;
    do
    {
        success = tryReceiveProcEvent();
    } while (success);
}

} // namespace proc_reg
} // namespace pipc
