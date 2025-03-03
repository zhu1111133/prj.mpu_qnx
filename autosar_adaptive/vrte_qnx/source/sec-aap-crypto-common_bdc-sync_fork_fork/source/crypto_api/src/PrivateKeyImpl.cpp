/// @copyright 2024 DENSO CORPORATION. All rights reserved.
#include "PrivateKeyImpl.hpp"

#include "IOInterfaceImpl.hpp"
#include "IpcCommonTypes.hpp"
#include "IpcConnectionHelper.hpp"
#include "ObjectAllocator.hpp"
#include "io_interface.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
PrivateKeyImpl::PrivateKeyImpl(CryptoPrimitiveId::AlgId iAlgId,
                               Usage iUsage,
                               std::unique_ptr<PublicKeyImpl> aPubKey,
                               ipc::Connection::Uptr&& conn) noexcept:
    PrivateKey(),
    m_PublicKey(std::move(aPubKey)),
    m_RestrictedUseObject(iAlgId, iUsage, std::move(conn))
{
}

// INHERITED functions from PrivateKey
core::Result<PublicKey::Uptrc> PrivateKeyImpl::GetPublicKey() const noexcept
{
    if (!m_PublicKey)
    {
        LOG_ERROR << "private key doesn't have a associated prublic key";
        return core::Result<PublicKey::Uptrc>::FromError(CryptoErrc::kUnsupported);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject,
                                 m_RestrictedUseObject.m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<PublicKey::Uptrc>::FromError(conn.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto pubKey = std::make_unique<PublicKeyImpl>(
        m_RestrictedUseObject.GetCryptoPrimitiveId()->GetPrimitiveId(),
        m_RestrictedUseObject.GetAllowedUsage(),
        std::move(conn).Value());

    COIdentifier pubId{m_PublicKey->GetObjectId()};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto incrementRefRes = m_RestrictedUseObject.m_handler.IncrementRefCount(pubId.mHandleId);
    if (!incrementRefRes.HasValue())
    {
        LOG_ERROR << "IncrementRefCount failed";
        return core::Result<PublicKey::Uptrc>::FromError(incrementRefRes.Error());
    }

    pubKey->setCOIdentifier(pubId);
    pubKey->setActualKeySize(m_PublicKey->GetPayloadSize());
    pubKey->setExportable(m_PublicKey->IsExportable());

    return PublicKey::Uptrc(std::move(pubKey));
}

// INHERITED functions from RestrictedUseObject
RestrictedUseObject::Usage PrivateKeyImpl::GetAllowedUsage() const noexcept
{
    return m_RestrictedUseObject.GetAllowedUsage();
}

// INHERITED functions from CryptoObject
CryptoPrimitiveId::Uptr PrivateKeyImpl::GetCryptoPrimitiveId() const noexcept
{
    return m_RestrictedUseObject.GetCryptoPrimitiveId();
}

bool PrivateKeyImpl::IsSession() const noexcept
{
    return m_RestrictedUseObject.IsSession();
}

bool PrivateKeyImpl::IsExportable() const noexcept
{
    return m_RestrictedUseObject.IsExportable();
}

CryptoObject::COIdentifier PrivateKeyImpl::GetObjectId() const noexcept
{
    return m_RestrictedUseObject.GetObjectId();
}

CryptoObject::COIdentifier PrivateKeyImpl::HasDependence() const noexcept
{
    return m_RestrictedUseObject.HasDependence();
}

std::size_t PrivateKeyImpl::GetPayloadSize() const noexcept
{
    return m_RestrictedUseObject.GetPayloadSize();
}

core::Result<void> PrivateKeyImpl::Save(IOInterface& container) const noexcept
{
    return m_RestrictedUseObject.Save(container);
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* PrivateKeyImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoObject(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void PrivateKeyImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoObject(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
