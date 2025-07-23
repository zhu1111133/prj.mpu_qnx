/*
 * ListenerImpl.cpp
 *
 *  Created on: Jan 29, 2021
 *      Author: silvi
 */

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

const int kListenBacklog{20};

} // namespace

ListenerImpl::ListenerImpl(const Syscaller& sys): Listener(), mSys{sys}, mAcceptHandler{sys}
{
}

ListenerImpl::~ListenerImpl()
{
    static_cast<void>(Deinit());
}

void ListenerImpl::Start(const ConnectionHandler& handler)
{
    std::thread t{
        &AcceptHandler::Run,
        &mAcceptHandler,
        mSocket,
        mAcceptThreadPipeRead,
        handler,
    };

    mAcceptThread = std::move(t);
}

void ListenerImpl::Stop()
{
    constexpr char exitMsg = 's';
    auto rc = mSys.Write(mAcceptThreadPipeWrite, &exitMsg, sizeof(exitMsg));
    if (rc == -1)
    {
        CLOG_ERROR("write: %s", strerror(errno));
    }

    mAcceptThread.join();

    CLOG_INFO("Service stopped\n");
}

bool ListenerImpl::Init()
{
    if (!createSocket())
    {
        return false;
    }

    std::array<int, 2> pipeFds{};
    int rc = mSys.Pipe(pipeFds.data());
    if (rc == -1)
    {
        CLOG_ERROR("pipe: %s", strerror(errno));
        return false;
    }

    mAcceptThreadPipeRead = pipeFds[0U];
    mAcceptThreadPipeWrite = pipeFds[1U];

    return true;
}

bool ListenerImpl::Deinit()
{
    if (mSocket == -1)
    {
        return true;
    }
    static_cast<void>(mSys.Close(mSocket));
    mSocket = -1;

    if (mAcceptThreadPipeWrite == -1)
    {
        return true;
    }
    static_cast<void>(mSys.Close(mAcceptThreadPipeWrite));
    mAcceptThreadPipeWrite = -1;

    if (mAcceptThreadPipeRead == -1)
    {
        return true;
    }
    static_cast<void>(mSys.Close(mAcceptThreadPipeRead));
    mAcceptThreadPipeRead = -1;

    return true;
}

bool ListenerImpl::createSocket()
{
    int socketFd = mSys.Socket(AF_LOCAL, SOCK_STREAM, 0);
    if (socketFd == -1)
    {
        CLOG_ERROR("socket: %s", strerror(errno));
        return false;
    }

#ifndef QNX
    int optval = 1;
    if (mSys.Setsockopt(socketFd,
                        SOL_SOCKET,
                        SO_PASSCRED,
                        &optval,
                        static_cast<socklen_t>(sizeof(optval))) == -1)
    {
        static_cast<void>(mSys.Close(socketFd));
        CLOG_ERROR("setsockopt: %s", strerror(errno));
        return false;
    }
#endif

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
    int rc = mSys.Bind(socketFd,
                       reinterpret_cast<sockaddr*>(&addr),
                       static_cast<socklen_t>(sizeof(addr)));
    if (rc == -1)
    {
        static_cast<void>(mSys.Close(socketFd));
        CLOG_ERROR("bind: %s", strerror(errno));
        return false;
    }

    // disable umask
    const auto oldUmask = umask(0U);

    // clang-format off
    // RULECHECKER_comment(2, 3, check_bitop_type, "on Linux, S_IRGRP/S_IWGRP/S_IWOTH are macros which use bitops on singed values", false)
    // clang-format on
    constexpr auto permissions = static_cast<uint>(S_IRUSR) | static_cast<uint>(S_IWUSR) |
                                 static_cast<uint>(S_IRGRP) | static_cast<uint>(S_IWGRP) |
                                 static_cast<uint>(S_IROTH) | static_cast<uint>(S_IWOTH);

    if (mSys.Chmod(&kCryptoServiceSocket[0], static_cast<mode_t>(permissions)) == -1)
    {
        static_cast<void>(umask(oldUmask));
        CLOG_ERROR("chmod: %s", strerror(errno));
        return false;
    }

    // restore umask
    static_cast<void>(umask(oldUmask));

    rc = mSys.Listen(socketFd, kListenBacklog);
    if (rc == -1)
    {
        CLOG_ERROR("listen: %s", strerror(errno));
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
