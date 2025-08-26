/// @copyright 2024 DENSO CORPORATION. All rights reserved.
#include "PublicKeyImpl.hpp"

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

PublicKeyImpl::PublicKeyImpl(CryptoPrimitiveId::AlgId iAlgId,
                             Usage iUsage,
                             ipc::Connection::Uptr&& conn) noexcept:
    PublicKey(),
    m_RestrictedUseObject(iAlgId, iUsage, std::move(conn))
{
}

// INHERITED functions from PublicKey
bool PublicKeyImpl::CheckKey(bool strongCheck) const noexcept
{
    static_cast<void>(strongCheck); // static_cast added to avoid SCA warnings (unused_parameter)
    return true;
}

core::Result<core::Vector<core::Byte>>
PublicKeyImpl::HashPublicKey(HashFunctionCtx& hashFunc) const noexcept
{
    static_cast<void>(hashFunc); // static_cast added to avoid SCA warnings (unused_parameter)

    return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrorDomain::Errc::kUnsupported);
}

// INHERITED functions from RestrictedUseObject
RestrictedUseObject::Usage PublicKeyImpl::GetAllowedUsage() const noexcept
{
    return m_RestrictedUseObject.GetAllowedUsage();
}

// INHERITED functions from CryptoObject
CryptoPrimitiveId::Uptr PublicKeyImpl::GetCryptoPrimitiveId() const noexcept
{
    return m_RestrictedUseObject.GetCryptoPrimitiveId();
}

bool PublicKeyImpl::IsSession() const noexcept
{
    return m_RestrictedUseObject.IsSession();
}

bool PublicKeyImpl::IsExportable() const noexcept
{
    return m_RestrictedUseObject.IsExportable();
}

CryptoObject::COIdentifier PublicKeyImpl::GetObjectId() const noexcept
{
    return m_RestrictedUseObject.GetObjectId();
}

CryptoObject::COIdentifier PublicKeyImpl::HasDependence() const noexcept
{
    return m_RestrictedUseObject.HasDependence();
}

std::size_t PublicKeyImpl::GetPayloadSize() const noexcept
{
    return m_RestrictedUseObject.GetPayloadSize();
}

core::Result<void> PublicKeyImpl::Save(IOInterface& container) const noexcept
{
    return m_RestrictedUseObject.Save(container);
}

core::Result<core::Vector<core::Byte>>
PublicKeyImpl::ExportPublicly(FormatId formatId) const noexcept
{
    return m_RestrictedUseObject.m_handler.ExportPublicly(
        m_RestrictedUseObject.getCOIdentifier().mHandleId,
        formatId);
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* PublicKeyImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoObject(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void PublicKeyImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoObject(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
