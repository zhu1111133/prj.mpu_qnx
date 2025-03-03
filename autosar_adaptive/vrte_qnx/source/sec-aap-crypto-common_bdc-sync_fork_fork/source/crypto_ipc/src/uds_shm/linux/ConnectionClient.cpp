/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ConnectionClient.hpp"
#include "ObjectAllocator.hpp"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ConnectionClient::ConnectionClient(const Syscaller& sys,
                                   const Acl& acl,
                                   CtxID ctxId,
                                   crypto_providers::CryptoProviderId provider,
                                   CryptoAlgId algId,
                                   uint32_t timeout):
    ConnectionImpl{sys, acl},
    mTimeoutMs{timeout}
{
    m_CtxId = ctxId;
    m_ServiceProvider = provider;
    mAlgId = algId;
}

ConnectionClient::~ConnectionClient()
{
    static_cast<void>(Deinit());
}

bool ConnectionClient::createSocket()
{
    int sockFd{mSys.Socket(AF_UNIX, SOCK_STREAM, 0)};
    if (sockFd < 0)
    {
        LOG_ERROR << "socket:" << strerror(errno);
        return false;
    }

    int optval{1};
    if (mSys.Setsockopt(sockFd,
                        SOL_SOCKET,
                        SO_PASSCRED,
                        &optval,
                        static_cast<socklen_t>(sizeof(optval))) == -1)
    {
        static_cast<void>(mSys.Close(sockFd));
        LOG_ERROR << "setsockopt(SO_PASSCRED):" << strerror(errno);
        return false;
    }

    struct sockaddr_un cryptoSockAddr
    {
    };
    static_cast<void>(memset(&cryptoSockAddr, 0, sizeof(cryptoSockAddr)));
    cryptoSockAddr.sun_family = static_cast<sa_family_t>(AF_UNIX);

    static_assert(sizeof(kCryptoServiceSocket) <= sizeof(cryptoSockAddr.sun_path),
                  "socket path is too big");
    static_cast<void>(strncpy(&cryptoSockAddr.sun_path[0],
                              &kCryptoServiceSocket[0],
                              sizeof(kCryptoServiceSocket)));

    // clang-format off
    // RULECHECKER_comment(3, 1, check_reinterpret_cast, "Required because connect() needs sockaddr*", true)
    // clang-format on
    if (mSys.Connect(sockFd,
                     reinterpret_cast<sockaddr*>(&cryptoSockAddr),
                     static_cast<socklen_t>(sizeof(cryptoSockAddr))) < 0)
    {
        static_cast<void>(mSys.Close(sockFd));
        LOG_ERROR << "connect:" << strerror(errno);
        return false;
    }

    m_socketFd = sockFd;

    return true;
}

core::Result<void> ConnectionClient::Init()
{
    if (!createSocket())
    {
        return core::Result<void>::FromError(CryptoErrc::kResourceFault);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto handshakeRes = performHandshake();
    if (!handshakeRes)
    {
        return handshakeRes;
    }

    return {};
}

bool ConnectionClient::Deinit()
{
    static_cast<void>(mSys.Close(m_socketFd));
    m_socketFd = -1;

    if (!shm::Close(mSys, m_shm))
    {
        return false;
    }

    return true;
}

core::Result<void> ConnectionClient::performHandshake()
{
    IPCHandshakeRequest req{m_CtxId, m_ServiceProvider, mAlgId};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto nwrite = mSys.Send(m_socketFd, &req, sizeof(req), MSG_NOSIGNAL);
    if (nwrite == -1)
    {
        LOG_ERROR << "send:" << strerror(errno);
        return core::Result<void>::FromError(CryptoErrc::kResourceFault);
    }

    IPCHandshakeResponse rsp{};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto nread = mSys.Recv(m_socketFd, &rsp, sizeof(rsp), 0);
    if (nread == 0)
    {
        return core::Result<void>::FromError(CryptoErrc::kResourceFault);
    }
    if (nread == -1)
    {
        LOG_ERROR << "recv:" << strerror(errno);
        return core::Result<void>::FromError(CryptoErrc::kResourceFault);
    }

    if (rsp.returnCode != IPCReturnCode::NO_ERROR)
    {
        LOG_ERROR << "ipc handshake failed:" << IPCReturnCodeMessage(rsp.returnCode);
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }
    if (rsp.error != CryptoErrc::kNoError)
    {
        LOG_ERROR << "ipc handshake failed:" << MakeErrorCode(rsp.error, 0).Message();
        return core::Result<void>::FromError(rsp.error);
    }

    bool status{false};
    std::tie(m_shm, status) = shm::Open(mSys, mAcl, rsp.connectionId, sizeof(CryptoDataType));
    if (!status)
    {
        return core::Result<void>::FromError(CryptoErrc::kResourceFault);
    }

    m_ConnectionId = rsp.connectionId;

    return {};
}

bool ConnectionClient::waitForIOEvent()
{
    return true;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* ConnectionClient::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocConnectionClient(count);
}

void ConnectionClient::operator delete(void* ptr) noexcept
{
    GetObjectAllocator().FreeConnectionClient(ptr);
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
