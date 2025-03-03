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

#include "pipc/proc_reg/linux/Server.hpp"

#include "pipc/logger/Logger.hpp"
#include "pipc/proc_reg/ClientMsg.hpp"
#include "pipc/utils/ErrorHandler.hpp"

namespace pipc
{
namespace proc_reg
{
void Server::start()
{
    auto createSockerResult = clientListener_.createSocket(PIPC_DAEMON_PATH, 0666U);
    if (!createSockerResult)
    {
        utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                           "ProcRegServer: Critical Error when creating Socket.");
    }
    thread_.emplace(&Server::run, this);
}

void Server::stop()
{
    clientListener_.shutdown();
    thread_->join();
}

bool Server::tryReceiveConnectionRequest()
{
    int clientFd = clientListener_.acceptClient();
    if (clientFd == -1)
    {
        return false;
    }

    lnx::UdsConnection* udsConnection = getConnection();

    if (!udsConnection)
    {
        PIPC_LOG_WARN() << "ProcRegServer: Connection registry is full.";
        return true;
    }

    // Object is new, connect will always work
    static_cast<void>(udsConnection->connect(clientFd));

    ClientMsg request;
    if (!udsConnection->recv(request))
    {
        PIPC_LOG_WARN() << "ProcRegServer: Couldn't receive client message.";
        udsConnection->close();
        return true;
    }

    if (request.id != ClientMsg::Id::kRegisterReq)
    {
        PIPC_LOG_WARN() << "ProcRegServer: Ignoring unknown message.";
        udsConnection->close();
        return true;
    }

    ServerMsg reply;
    reply.id = ServerMsg::Id::kRegisterDeny;
    lnx::UdsPeerCredentials credentials{};
    if (udsConnection->getPeerCredentials(credentials) == ReturnCode::kOk)
    {
        ClientInfo clientInfo{request.procIdentifier, credentials.uid, credentials.pid};
        connectionRequestCmd_(clientInfo, reply);
        epoll_.addFd(clientFd, static_cast<uint32_t>(EPOLLRDHUP) | static_cast<uint32_t>(EPOLLPRI));
        static_cast<void>(udsConnection->send(reply));
    }
    else
    {
        PIPC_LOG_ERROR() << "ProcRegServer: Couldn't retrieve peer credentials.";
        static_cast<void>(udsConnection->send(reply));
        udsConnection->close();
    }

    return true;
}

void Server::run()
{
    epoll_.addFd(clientListener_.getFileDescriptor(),
                 static_cast<uint32_t>(EPOLLIN) | static_cast<uint32_t>(EPOLLRDHUP) | static_cast<uint32_t>(EPOLLPRI));
    /* RULECHECKER_comment(4, 1, check_union_object, "SCA warning triggered by standard library implementation.", true) */
    // clang-format off
    // coverity[autosar_cpp14_m3_4_1_violation] The block where this is used is a while loop, moving into the while loop will cause declaration overhead in each iteration.
    // coverity[autosar_cpp14_a18_5_8_violation] Fixing this warning by making events allocated on heap with making it a smart pointer or a member variable triggers other warnings and performance degradation.
    struct epoll_event events[PIPC_MAX_DAEMON_NODES];
    // clang-format on
    bool acceptSuccess = true;
    while (acceptSuccess)
    {
        int nfds = epoll_.waitForEvents(events, static_cast<int>(PIPC_MAX_DAEMON_NODES));

        for (int i = 0; i < nfds; i++)
        {
            if (events[i].data.fd == clientListener_.getFileDescriptor())
            {
                acceptSuccess = tryReceiveConnectionRequest();
                if (!acceptSuccess)
                {
                    break;
                }
            }
            else
            {
                closeConnection(events[i].data.fd);
                // HINT: no need to call epoll_ctl with EPOLL_CTL_DEL because of connection.close()
            }
        }
    }
}

void Server::closeConnection(int fd)
{
    for (auto& connection : clientConnections_)
    {
        if (connection.getFileDescriptor() == fd)
        {
            disconnectNotificationCmd_(connection.getPid());
            connection.close();
            return;
        }
    }
}

lnx::UdsConnection* Server::getConnection()
{
    for (auto& connection : clientConnections_)
    {
        if (connection.getFileDescriptor() == -1)
        {
            return &connection;
        }
    }
    return nullptr;
}

} // namespace proc_reg
} // namespace pipc
