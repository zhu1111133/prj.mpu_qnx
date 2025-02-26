/// @copyright 2024 DENSO CORPORATION. All rights reserved.
#include "SymmetricKeyImpl.hpp"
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
SymmetricKeyImpl::SymmetricKeyImpl(CryptoPrimitiveId::AlgId iAlgId,
                                   Usage iUsage,
                                   ipc::Connection::Uptr&& conn) noexcept:
    SymmetricKey(),
    m_RestrictedUseObject(iAlgId, iUsage, std::move(conn))
{
}

// INHERITED functions from RestrictedUseObject
RestrictedUseObject::Usage SymmetricKeyImpl::GetAllowedUsage() const noexcept
{
    return m_RestrictedUseObject.GetAllowedUsage();
}

// INHERITED functions from CryptoObject
CryptoPrimitiveId::Uptr SymmetricKeyImpl::GetCryptoPrimitiveId() const noexcept
{
    return m_RestrictedUseObject.GetCryptoPrimitiveId();
}

bool SymmetricKeyImpl::IsSession() const noexcept
{
    return m_RestrictedUseObject.IsSession();
}

bool SymmetricKeyImpl::IsExportable() const noexcept
{
    return m_RestrictedUseObject.IsExportable();
}

CryptoObject::COIdentifier SymmetricKeyImpl::GetObjectId() const noexcept
{
    return m_RestrictedUseObject.GetObjectId();
}

CryptoObject::COIdentifier SymmetricKeyImpl::HasDependence() const noexcept
{
    return m_RestrictedUseObject.HasDependence();
}

std::size_t SymmetricKeyImpl::GetPayloadSize() const noexcept
{
    return m_RestrictedUseObject.GetPayloadSize();
}

core::Result<void> SymmetricKeyImpl::Save(IOInterface& container) const noexcept
{
    return m_RestrictedUseObject.Save(container);
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* SymmetricKeyImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoObject(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void SymmetricKeyImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoObject(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
