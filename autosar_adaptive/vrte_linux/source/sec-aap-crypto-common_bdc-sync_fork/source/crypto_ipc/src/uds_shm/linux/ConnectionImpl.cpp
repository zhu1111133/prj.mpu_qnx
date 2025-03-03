/*
 * ConnectionImpl.cpp
 *
 *  Created on: Jan 27, 2021
 *      Author: silvi
 */

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/un.h>
#include <unistd.h>

#include "ConnectionImpl.hpp"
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

ConnectionImpl::ConnectionImpl(const Syscaller& sys): Connection(), mSys{sys}
{
}

CtxID ConnectionImpl::GetCtxId() const
{
    return m_CtxId;
}

crypto_providers::CryptoProviderId ConnectionImpl::GetServiceProvider() const
{
    return m_ServiceProvider;
}

std::uint64_t ConnectionImpl::GetConnectionID() const
{
    return m_ConnectionId;
}

CryptoDataType* ConnectionImpl::GetTargetMem() const
{
    return static_cast<CryptoDataType*>(m_shm.Addr);
}

bool ConnectionImpl::GetPeerCredentials(PeerCredentials& credentials) const
{
    static_cast<void>(credentials);
    return true;
}

CryptoAlgId ConnectionImpl::GetAlgId() const
{
    return mAlgId;
}

bool ConnectionImpl::Send(const void* buf, size_t bufSize)
{
    auto nwrite = mSys.Send(m_socketFd, buf, bufSize, MSG_NOSIGNAL);
    if (nwrite == -1)
    {
        CLOG_ERROR("send: %s", strerror(errno));
        return false;
    }
    return true;
}

bool ConnectionImpl::Recv(void* buf, size_t& bufSize)
{
    if (!waitForIOEvent())
    {
        return false;
    }

    auto nread = mSys.Recv(m_socketFd, buf, bufSize, 0);
    if (nread == 0)
    {
        CLOG_INFO("connection was closed");
        return false;
    }
    if (nread == -1)
    {
        CLOG_ERROR("recv: %s", strerror(errno));
        return false;
    }
    bufSize = static_cast<size_t>(nread);
    return true;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
