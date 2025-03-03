/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "gtest/gtest.h"

#include <sys/mman.h>

#include "ConnectionFactory.hpp"
#include "CryptoLog.hpp"
#include "MockAcl.hpp"

#ifdef QNX
    #include "MockSyscallerQnx.hpp"
    #include "uds_shm/qnx/ListenerImpl.hpp"
#else
    #include "MockSyscallerLinux.hpp"
    #include "uds_shm/linux/ListenerImpl.hpp"
#endif

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace sct
{

using namespace ::testing;

namespace
{

class Server
{
public:
    Server(InitHandler initHandler,
           ConnectionHandler connHandler,
           std::function<void(udsshm::ut::MockSyscaller&)> sysSetup):
        mListener{mSys, mAcl}
    {
        sysSetup(mSys);

        LOG_INFO << "listen";

        LOG_INFO << "listener init";
        if (!mListener.Init())
        {
            LOG_ERROR << "listener init failed";
            return;
        }

        LOG_INFO << "listener start";
        mListener.Start(initHandler, connHandler);

        // wait for it to start
        std::this_thread::sleep_for(std::chrono::milliseconds{200});
        LOG_INFO << "listener started";
    }

    ~Server()
    {
        LOG_INFO << "listener stop";
        mListener.Stop();
        LOG_INFO << "listener stopped";
    }

    NiceMock<udsshm::ut::MockSyscaller> mSys;
    NiceMock<udsshm::ut::MockAcl> mAcl;
    udsshm::ListenerImpl mListener;
};

auto HappyInitHandler(const Connection& conn) -> CryptoErrc
{
    return CryptoErrc::kNoError;
}

auto BasicConnHandler(Connection::Uptr conn)
{
    LOG_INFO << "BasicConnHandler start";
    while (true)
    {
        IPCRequest req;
        size_t reqSize = sizeof(req);
        if (!conn->Recv(&req, reqSize))
        {
            break;
        }

        IPCResponse rsp{IPCReturnCode::NO_ERROR};
        conn->Send(&rsp, sizeof(rsp));
    }
    LOG_INFO << "BasicConnHandler stop";
}

auto SysSetupForInit(udsshm::ut::MockSyscaller& sys)
{
    ON_CALL(sys, Socket).WillByDefault(Invoke([](int domain, int type, int protocol) {
        return ::socket(domain, type, protocol);
    }));

    ON_CALL(sys, Bind).WillByDefault(Invoke(
        [](int fd, const struct sockaddr* addr, socklen_t len) { return ::bind(fd, addr, len); }));

    ON_CALL(sys, Listen).WillByDefault(Invoke([](int fd, int n) { return ::listen(fd, n); }));

    ON_CALL(sys, Unlink).WillByDefault(Invoke([](const char* name) { return ::unlink(name); }));

    ON_CALL(sys, Close).WillByDefault(Invoke([](int fd) { return ::close(fd); }));
}

auto SysSetupForAccept(udsshm::ut::MockSyscaller& sys)
{
    SysSetupForInit(sys);

    ON_CALL(sys, Pipe).WillByDefault(Invoke([](int pipedes[2]) { return ::pipe(pipedes); }));

    ON_CALL(sys, Read).WillByDefault(
        Invoke([](int fd, void* buf, size_t count) { return ::read(fd, buf, count); }));

    ON_CALL(sys, Write).WillByDefault(Invoke([](int fd, const void* buf, size_t n) {
        return ::write(fd, buf, n);
    }));

    ON_CALL(sys, Poll).WillByDefault(Invoke(
        [](struct pollfd* fds, nfds_t nfds, int timeout) { return ::poll(fds, nfds, timeout); }));

    ON_CALL(sys, Accept)
        .WillByDefault(Invoke([](int sockfd, struct sockaddr* addr, socklen_t* addrlen) {
            return ::accept(sockfd, addr, addrlen);
        }));
}

auto SysSetupForHandleConnection(udsshm::ut::MockSyscaller& sys)
{
    SysSetupForAccept(sys);

    ON_CALL(sys, Socketpair)
        .WillByDefault(Invoke([](int domain, int type, int protocol, int fds[2]) {
            return ::socketpair(domain, type, protocol, fds);
        }));

    ON_CALL(sys, ShmOpen).WillByDefault(Invoke([](const char* name, int oflag, mode_t mode) {
        return ::shm_open(name, oflag, mode);
    }));

    ON_CALL(sys, ShmUnlink).WillByDefault(Invoke([](const char* name) {
        return ::shm_unlink(name);
    }));

    ON_CALL(sys, Ftruncate).WillByDefault(Invoke([](int fd, off_t length) {
        return ::ftruncate(fd, length);
    }));

    ON_CALL(sys, Mmap).WillByDefault(
        Invoke([](void* addr, size_t length, int prot, int flags, int fd, off_t offset) {
            return ::mmap(addr, length, prot, flags, fd, offset);
        }));

    ON_CALL(sys, Munmap).WillByDefault(Invoke([](void* addr, size_t length) {
        return ::munmap(addr, length);
    }));

    ON_CALL(sys, Recv).WillByDefault(Invoke([](int sockfd, void* buf, size_t len, int flags) {
        return ::recv(sockfd, buf, len, flags);
    }));

    ON_CALL(sys, Send).WillByDefault(
        Invoke([](int sockfd, const void* buf, size_t len, int flags) -> ssize_t {
            return ::send(sockfd, buf, len, flags);
        }));
}

} // namespace

TEST(IpcUdsShmFailureSCT, ErrorDuringInit)
{
    const auto sysSetup = [](udsshm::ut::MockSyscaller& sys) {
        ON_CALL(sys, Socket).WillByDefault(Return(-1));
    };

    Server s{HappyInitHandler, BasicConnHandler, sysSetup};

    const auto c = ipc::Connect(CtxID::CryptoProvider, crypto_providers::PROVIDER_NOT_DEFINED);
    ASSERT_FALSE(c);
}

TEST(IpcUdsShmFailureSCT, ErrorDuringAcceptThreadStartup)
{
    const auto sysSetup = [](udsshm::ut::MockSyscaller& sys) {
        SysSetupForInit(sys);
        ON_CALL(sys, Poll).WillByDefault(Return(-1));
    };

    Server s{HappyInitHandler, BasicConnHandler, sysSetup};

    const auto c = ipc::Connect(CtxID::CryptoProvider, crypto_providers::PROVIDER_NOT_DEFINED);
    ASSERT_FALSE(c);
}

TEST(IpcUdsShmFailureSCT, ErrorDuringHandleConnection_ShmCreateFails)
{
    const auto sysSetup = [](udsshm::ut::MockSyscaller& sys) {
        SysSetupForAccept(sys);

        ON_CALL(sys, Socketpair)
            .WillByDefault(Invoke([](int domain, int type, int protocol, int fds[2]) {
                return ::socketpair(domain, type, protocol, fds);
            }));

        ON_CALL(sys, Send).WillByDefault(
            Invoke([](int sockfd, const void* buf, size_t len, int flags) {
                return ::send(sockfd, buf, len, flags);
            }));

        ON_CALL(sys, Recv).WillByDefault(Invoke([](int sockfd, void* buf, size_t len, int flags) {
            return ::recv(sockfd, buf, len, flags);
        }));

        ON_CALL(sys, ShmOpen).WillByDefault(Return(-1));
    };

    Server s{HappyInitHandler, BasicConnHandler, sysSetup};

    const auto c = ipc::Connect(CtxID::CryptoProvider, crypto_providers::PROVIDER_NOT_DEFINED);
    ASSERT_FALSE(c);
}

TEST(IpcUdsShmFailureSCT, ErrorDuringHandleConnection_FailToSendHandshakeRsp)
{
    int newClientFd{-1};

    const auto sysSetup = [&newClientFd](udsshm::ut::MockSyscaller& sys) {
        SysSetupForHandleConnection(sys);

        ON_CALL(sys, Accept)
            .WillByDefault(
                Invoke([&newClientFd](int sockfd, struct sockaddr* addr, socklen_t* addrlen) {
                    LOG_INFO << "accept";
                    auto rc = ::accept(sockfd, addr, addrlen);
                    if (rc == -1)
                    {
                        return rc;
                    }
                    // save fd to use later on in send()
                    newClientFd = rc;
                    return rc;
                }));

        ON_CALL(sys, Send).WillByDefault(
            Invoke([&newClientFd](int sockfd, const void* buf, size_t len, int flags) -> ssize_t {
                if (sockfd == newClientFd)
                {
                    // fail if fd is the one returned by accept
                    return -1;
                }
                return ::send(sockfd, buf, len, flags);
            }));
    };

    Server s{HappyInitHandler, BasicConnHandler, sysSetup};

    const auto c = ipc::Connect(CtxID::CryptoProvider, crypto_providers::PROVIDER_NOT_DEFINED);
    ASSERT_FALSE(c);
}

} // namespace sct
} // namespace ipc
} // namespace crypto
} // namespace ara
