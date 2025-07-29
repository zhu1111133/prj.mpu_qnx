/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "AcceptHandler.hpp"

#include <array>

#include "ConnectionId.hpp"
#include "ConnectionServer.hpp"
#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
AcceptHandler::AcceptHandler(const Syscaller& sys, const Acl& acl): mSys{sys}, mAcl{acl}, mEvents{sys}
{
}

AcceptHandler::~AcceptHandler()
{
    for (auto& it: mHandlers)
    {
        if (it.second.joinable())
        {
            it.second.join();
        }
    }
}

// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
void AcceptHandler::Run(int listenFd,
                        int exitFd,
                        const InitHandler& initHandler,
                        const ConnectionHandler& connectionHandler)
{
    mListenFd = listenFd;
    mExitFd = exitFd;
    mInitHandler = initHandler;
    mConnectionHandler = connectionHandler;

    mEvents.add(exitFd);
    mEvents.add(listenFd);

    while (true)
    {
        LOG_DEBUG << "poll fds:" << mEvents.size();

        int rc{mSys.Poll(mEvents.data(), mEvents.size(), -1)};
        if (rc < 0)
        {
            LOG_INFO << "poll:" << strerror(errno);
            break;
        }

        // IMPORTANT: don't change order of notification handling,
        // exit fd must be checked before any other fd to avoid shutdown problems

        // handle exit requested by main thread

        // clang-format off
        // RULECHECKER_comment(2, 1, check_bitop_type, "on QNX, POLLIN is a macro with value (POLLRDNORM | POLLRDBAND), see #36457", false)
        // clang-format on
        if (mEvents.hasEvent(0U, POLLIN))
        {
            break;
        }

        // handle new client connection

        // clang-format off
        // RULECHECKER_comment(2, 1, check_bitop_type, "on QNX, POLLIN is a macro with value (POLLRDNORM | POLLRDBAND), see #36457", false)
        // clang-format on
        if (mEvents.hasEvent(1U, POLLIN))
        {
            int newClientExitFd{handleConnection()};
            if (newClientExitFd != -1)
            {
                mEvents.add(newClientExitFd);
            }
        }

        // handle notification on client exit
        for (size_t i{2U}; i < mEvents.size(); ++i)
        {
            // clang-format off
            // RULECHECKER_comment(2, 1, check_bitop_type, "on QNX, POLLIN is a macro with value (POLLRDNORM | POLLRDBAND), see #36457", false)
            // clang-format on
            if (mEvents.hasEvent(i, POLLIN))
            {
                int fd{mEvents.fd(i)};

                LOG_INFO << "client" << fd << "is done";

                std::array<char, 32> buf{};
                if (mSys.Recv(fd, buf.data(), buf.size(), 0) == -1)
                {
                    LOG_ERROR << "recv:" << strerror(errno);
                }

                mEvents.remove(i);

                // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
                auto it = mHandlers.find(fd);
                if (it == mHandlers.end())
                {
                    LOG_ERROR << "cannot find handler data for" << fd;
                    continue;
                }

                it->second.join();

                static_cast<void>(mHandlers.erase(it));
            }
        }
    }

    handleExit();
}

int AcceptHandler::handleConnection()
{
    const int clientFd{mSys.Accept(mListenFd, nullptr, nullptr)};
    if (clientFd == -1)
    {
        LOG_ERROR << "accept:" << strerror(errno);
        return -1;
    }

    std::array<int, 2> clientExitFds{};
    int rc{mSys.Socketpair(AF_UNIX, SOCK_STREAM, 0, clientExitFds.data())};
    if (rc == -1)
    {
        LOG_ERROR << "socketpair:" << strerror(errno);
        static_cast<void>(mSys.Close(clientFd));
        return -1;
    }

    const int parentSocket{clientExitFds[0U]};
    const int childSocket{clientExitFds[1U]};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto connectionId = connection_id::Next();
    LOG_INFO << "connectionId =" << connectionId;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = std::make_unique<ConnectionServer>(mSys, mAcl, clientFd, connectionId, childSocket);
    if (!conn->Init())
    {
        LOG_ERROR << "server connection init failed";

        connection_id::Decrement();

        IPCHandshakeResponse rsp{};
        rsp.returnCode = IPCReturnCode::SERVER_CONN_INIT_FAILED;

        static_cast<void>(conn->Send(&rsp, sizeof(rsp)));

        return -1;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto initErr = mInitHandler(*conn);
    if (initErr != CryptoErrc::kNoError)
    {
        LOG_ERROR << "init callback failed:" << MakeErrorCode(initErr, 0).Message();

        connection_id::Decrement();

        IPCHandshakeResponse rsp{};
        rsp.error = initErr;

        static_cast<void>(conn->Send(&rsp, sizeof(rsp)));

        return -1;
    }

    mHandlers[parentSocket] = std::thread{mConnectionHandler, std::move(conn)};

    // send handshake response after thread is started
    IPCHandshakeResponse rsp{};
    rsp.connectionId = connectionId;

    if (mSys.Send(clientFd, &rsp, sizeof(rsp), MSG_NOSIGNAL) == -1)
    {
        LOG_ERROR << "failed to send handshake rsp:" << strerror(errno);

        connection_id::Decrement();
        stopHandler(parentSocket);

        return -1;
    }

    return parentSocket;
}

void AcceptHandler::stopHandler(int clientExitFd)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto it = mHandlers.find(clientExitFd);
    if (it == mHandlers.end())
    {
        LOG_ERROR << "cannot find handler data for" << clientExitFd;
        return;
    }

    constexpr char msg{'s'};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = mSys.Send(clientExitFd, &msg, sizeof(msg), MSG_NOSIGNAL);
    if (rc == -1)
    {
        LOG_ERROR << "send: fd=" << clientExitFd << strerror(errno);
    }

    it->second.join();

    static_cast<void>(mSys.Close(clientExitFd));
}

void AcceptHandler::handleExit()
{
    std::array<char, 32> buf{};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = mSys.Read(mExitFd, buf.data(), buf.size());
    if (rc == -1)
    {
        LOG_ERROR << "read:" << strerror(errno);
    }

    LOG_DEBUG << "events.size =" << mEvents.size();

    for (size_t i{2U}; i < mEvents.size(); ++i)
    {
        stopHandler(mEvents.fd(i));
    }

    static_cast<void>(mSys.Close(mListenFd));
    mListenFd = -1;

    static_cast<void>(mSys.Close(mExitFd));
    mExitFd = -1;

    LOG_DEBUG << "accept thread is done";
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
