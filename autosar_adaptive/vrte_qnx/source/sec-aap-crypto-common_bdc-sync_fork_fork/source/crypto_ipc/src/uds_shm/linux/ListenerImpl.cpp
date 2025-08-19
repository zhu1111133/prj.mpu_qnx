/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ListenerImpl.hpp"

#include <sys/stat.h>
#include <sys/un.h>

#include <array>
#include <cerrno>

#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
namespace
{
} // namespace

ListenerImpl::ListenerImpl(const Syscaller& sys, const Acl& acl):
    Listener(),
    mSys{sys},
    mAcceptHandler{sys, acl}
{
}

ListenerImpl::~ListenerImpl()
{
    static_cast<void>(Deinit());
}

void ListenerImpl::Start(const InitHandler& initHandler, const ConnectionHandler& connectionHandler)
{
    std::thread t{
        &AcceptHandler::Run,
        &mAcceptHandler,
        mSocket,
        mAcceptThreadPipeRead,
        initHandler,
        connectionHandler,
    };

    mAcceptThread = std::move(t);
}

void ListenerImpl::Stop()
{
    if (mAcceptThread.joinable())
    {
        constexpr char exitMsg{'s'};
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto rc = mSys.Write(mAcceptThreadPipeWrite, &exitMsg, sizeof(exitMsg));
        if (rc == -1)
        {
            LOG_ERROR << "write:" << strerror(errno);
        }

        mAcceptThread.join();
    }

    LOG_DEBUG << "listener stopped";
}

bool ListenerImpl::Init()
{
    if (!createSocket())
    {
        return false;
    }

    std::array<int, 2> pipeFds{};
    int rc{mSys.Pipe(pipeFds.data())};
    if (rc == -1)
    {
        LOG_ERROR << "pipe:" << strerror(errno);
        return false;
    }

    mAcceptThreadPipeRead = pipeFds[0U];
    mAcceptThreadPipeWrite = pipeFds[1U];

    return true;
}

bool ListenerImpl::Deinit()
{
    static_cast<void>(mSys.Close(mAcceptThreadPipeWrite));
    mAcceptThreadPipeWrite = -1;

    return true;
}

bool ListenerImpl::createSocket()
{
    int socketFd{mSys.Socket(AF_LOCAL, SOCK_STREAM, 0)};
    if (socketFd == -1)
    {
        LOG_ERROR << "socket:" << strerror(errno);
        return false;
    }

    int optval{1};
    if (mSys.Setsockopt(socketFd,
                        SOL_SOCKET,
                        SO_PASSCRED,
                        &optval,
                        static_cast<socklen_t>(sizeof(optval))) == -1)
    {
        static_cast<void>(mSys.Close(socketFd));
        LOG_ERROR << "setsockopt:" << strerror(errno);
        return false;
    }

    struct sockaddr_un addr
    {
    };
    static_cast<void>(memset(&addr, 0, sizeof(addr)));

    addr.sun_family = static_cast<sa_family_t>(AF_UNIX);

    static_assert(sizeof(kCryptoServiceSocket) <= sizeof(addr.sun_path), "socket path is too big");
    static_cast<void>(
        strncpy(&addr.sun_path[0], &kCryptoServiceSocket[0], sizeof(kCryptoServiceSocket)));

    static_cast<void>(mSys.Unlink(&kCryptoServiceSocket[0]));

    // clang-format off
    // RULECHECKER_comment(3, 1, check_reinterpret_cast, "Required because Bind() needs sockaddr*", true)
    // clang-format on
    int rc{mSys.Bind(socketFd,
                     reinterpret_cast<sockaddr*>(&addr),
                     static_cast<socklen_t>(sizeof(addr)))};
    if (rc == -1)
    {
        static_cast<void>(mSys.Close(socketFd));
        LOG_ERROR << "bind:" << strerror(errno);
        return false;
    }

    // disable umask
    const uint oldUmask{umask(0U)};

    // clang-format off
    // RULECHECKER_comment(2, 3, check_bitop_type, "on Linux, S_IRGRP/S_IWGRP/S_IWOTH are macros which use bitops on signed values, see #36457", false)
    // clang-format on
    constexpr uint permissions{static_cast<uint>(S_IRUSR) | static_cast<uint>(S_IWUSR) |
                               static_cast<uint>(S_IRGRP) | static_cast<uint>(S_IWGRP) |
                               static_cast<uint>(S_IROTH) | static_cast<uint>(S_IWOTH)};

    if (mSys.Chmod(&kCryptoServiceSocket[0], static_cast<mode_t>(permissions)) == -1)
    {
        static_cast<void>(umask(oldUmask));
        LOG_ERROR << "chmod:" << strerror(errno);
        return false;
    }

    // restore umask
    static_cast<void>(umask(oldUmask));

    const int kListenBacklog{20};

    rc = mSys.Listen(socketFd, kListenBacklog);
    if (rc == -1)
    {
        LOG_ERROR << "listen:" << strerror(errno);
        static_cast<void>(mSys.Close(socketFd));
        return false;
    }

    mSocket = socketFd;

    return true;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
