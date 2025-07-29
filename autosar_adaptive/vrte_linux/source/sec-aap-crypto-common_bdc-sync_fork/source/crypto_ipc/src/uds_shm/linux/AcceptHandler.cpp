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

AcceptHandler::AcceptHandler(const Syscaller& sys): mSys{sys}, mEvents{sys}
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

void AcceptHandler::Run(int listenFd, int exitFd, const ConnectionHandler& connHandler)
{
    mListenFd = listenFd;
    mExitFd = exitFd;
    mConnHandler = connHandler;

    mEvents.add(exitFd);
    mEvents.add(listenFd);

    while (true)
    {
        CLOG_INFO("poll fds: %u", static_cast<uint>(mEvents.size()));

        int rc = mSys.Poll(mEvents.data(), mEvents.size(), -1);
        if (rc < 0)
        {
            CLOG_INFO("poll: %s", strerror(errno));
            break;
        }

        // IMPORTANT: don't change order of notification handling,
        // exit fd must be checked before any other fd to avoid shutdown problems

        // handle exit requested by main thread

        // clang-format off
        // RULECHECKER_comment(2, 1, check_bitop_type, "on QNX, POLLIN is a macro with value (POLLRDNORM | POLLRDBAND)", false)
        // clang-format on
        if (mEvents.hasEvent(0U, POLLIN))
        {
            break;
        }

        // handle new client connection

        // clang-format off
        // RULECHECKER_comment(2, 1, check_bitop_type, "on QNX, POLLIN is a macro with value (POLLRDNORM | POLLRDBAND)", false)
        // clang-format on
        if (mEvents.hasEvent(1U, POLLIN))
        {
            int newClientExitFd = handleConnection();
            if (newClientExitFd != -1)
            {
                mEvents.add(newClientExitFd);
            }
        }

        // handle notification on client exit
        for (size_t i = 2U; i < mEvents.size(); ++i)
        {
            // clang-format off
            // RULECHECKER_comment(2, 1, check_bitop_type, "on QNX, POLLIN is a macro with value (POLLRDNORM | POLLRDBAND)", false)
            // clang-format on
            if (mEvents.hasEvent(i, POLLIN))
            {
                int fd = mEvents.fd(i);

                CLOG_INFO("client %d is done", fd);

                std::array<char, 32> buf{};
                if (mSys.Recv(fd, buf.data(), buf.size(), 0) == -1)
                {
                    CLOG_ERROR("recv: %s", strerror(errno));
                }

                mEvents.remove(i);

                auto it = mHandlers.find(fd);
                if (it == mHandlers.end())
                {
                    CLOG_ERROR("cannot find handler data for %d", fd);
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
    int clientFd = mSys.Accept(mListenFd, nullptr, nullptr);
    if (clientFd == -1)
    {
        CLOG_ERROR("accept: %s", strerror(errno));
        return -1;
    }

    std::array<int, 2> clientExitFds{};
    int rc = mSys.Socketpair(AF_UNIX, SOCK_STREAM, 0, clientExitFds.data());
    if (rc == -1)
    {
        static_cast<void>(mSys.Close(clientFd));
        return -1;
    }

    int parentSocket = clientExitFds[0U];
    int childSocket = clientExitFds[1U];

    const auto connectionId = connection_id::Next();
    CLOG_INFO("connectionId = %lu", connectionId);

    auto conn = std::make_unique<ConnectionServer>(mSys, clientFd, connectionId, childSocket);
    if (!conn->Init())
    {
        IPCHandshakeResponse rsp{
            .returnCode = IPCReturnCode::DAEMON_INIT_FAILED,
        };
        static_cast<void>(conn->Send(&rsp, sizeof(rsp)));
        static_cast<void>(mSys.Close(clientFd));
        return -1;
    }

    std::thread t{mConnHandler, std::move(conn)};

    mHandlers[parentSocket] = std::move(t);

    // send handshake response after thread is started
    IPCHandshakeResponse rsp{
        .connectionId = connectionId,
    };
    auto nwrite = mSys.Send(clientFd, &rsp, sizeof(rsp), MSG_NOSIGNAL);
    if (nwrite == -1)
    {
        CLOG_ERROR("send: %s", strerror(errno));

        stopHandler(parentSocket);
        static_cast<void>(mSys.Close(clientFd));

        return -1;
    }

    return parentSocket;
}

void AcceptHandler::stopHandler(int clientExitFd)
{
    auto it = mHandlers.find(clientExitFd);
    if (it == mHandlers.end())
    {
        CLOG_ERROR("cannot find handler data for %d", clientExitFd);
        return;
    }

    constexpr char msg = 's';
    auto rc = mSys.Send(clientExitFd, &msg, sizeof(msg), MSG_NOSIGNAL);
    if (rc == -1)
    {
        CLOG_ERROR("send: fd=%d %s", clientExitFd, strerror(errno));
    }

    it->second.join();

    static_cast<void>(mSys.Close(clientExitFd));
}

void AcceptHandler::handleExit()
{
    std::array<char, 32> buf{};
    auto rc = mSys.Read(mExitFd, buf.data(), buf.size());
    if (rc == -1)
    {
        CLOG_ERROR("read: %s", strerror(errno));
    }

    CLOG_INFO("events.size = %u", static_cast<uint>(mEvents.size()));

    for (size_t i = 2U; i < mEvents.size(); ++i)
    {
        stopHandler(mEvents.fd(i));
    }

    CLOG_INFO("accept thread is done");
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
