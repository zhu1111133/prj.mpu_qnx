/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "ConnectionImpl.hpp"

#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

ConnectionImpl::ConnectionImpl(const Syscaller& sys, const Acl& acl): Connection(), mSys{sys}, mAcl{acl}
{
}

CtxID ConnectionImpl::GetCtxId() const
{
    return mCtxId;
}

crypto_providers::CryptoProviderId ConnectionImpl::GetServiceProvider() const
{
    return mServiceProvider;
}

std::uint64_t ConnectionImpl::GetConnectionID() const
{
    return mConnectionId;
}

CryptoDataType* ConnectionImpl::GetTargetMem() const
{
    return static_cast<CryptoDataType*>(mShm.Addr);
}

CryptoAlgId ConnectionImpl::GetAlgId() const
{
    return mAlgId;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
