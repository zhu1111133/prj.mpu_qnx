/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "ConnectionImpl.hpp"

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

CryptoDataType shmPtr;

}

ConnectionImpl::ConnectionImpl(const Syscaller& sys, const Acl& acl): Connection(), mSys{sys}, mAcl{acl}
{
    m_shm.Addr = &shmPtr;
    m_shm.Size = sizeof(shmPtr);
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
    if (m_CtxId == CtxID::Invalid)
    {
        return nullptr;
    }
    return static_cast<CryptoDataType*>(m_shm.Addr);
}

bool ConnectionImpl::GetPeerCredentials(PeerCredentials& credentials) const
{
    return true;
}

CryptoAlgId ConnectionImpl::GetAlgId() const
{
    return mAlgId;
}

bool ConnectionImpl::Send(const void* buf, size_t bufSize)
{
    return true;
}

bool ConnectionImpl::Recv(void* buf, size_t& bufSize)
{
    return true;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
