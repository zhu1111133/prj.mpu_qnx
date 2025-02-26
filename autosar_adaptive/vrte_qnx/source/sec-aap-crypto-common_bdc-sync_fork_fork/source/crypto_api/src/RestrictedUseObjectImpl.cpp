/// @copyright 2024 DENSO CORPORATION. All rights reserved.
#include "RestrictedUseObjectImpl.hpp"

#include "IOInterfaceImpl.hpp"
#include "IpcCommonTypes.hpp"
#include "IpcConnectionHelper.hpp"
#include "io_interface.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
RestrictedUseObjectImpl::RestrictedUseObjectImpl(CryptoPrimitiveId::AlgId iAlgId,
                               Usage iUsage,
                               ipc::Connection::Uptr&& conn) noexcept:
    RestrictedUseObject(),                           
    m_handler(std::move(conn)), 
    m_Usage(iUsage),
    m_COUid(),
    m_ActualKeySize(0),
    m_Exportable(false),
    m_Session(false),
    m_PrimitiveId(iAlgId)
{
}

RestrictedUseObjectImpl::~RestrictedUseObjectImpl()
{
    static_cast<void>(m_handler.DecrementRefCount(m_COUid.mHandleId));
}

RestrictedUseObject::Usage RestrictedUseObjectImpl::GetAllowedUsage() const noexcept
{
    return m_Usage;
}

CryptoPrimitiveId::Uptr RestrictedUseObjectImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

bool RestrictedUseObjectImpl::IsSession() const noexcept
{
    return m_Session;
}

bool RestrictedUseObjectImpl::IsExportable() const noexcept
{
    return m_Exportable;
}

CryptoObject::COIdentifier RestrictedUseObjectImpl::GetObjectId() const noexcept
{
    return m_COUid;
}

CryptoObject::COIdentifier RestrictedUseObjectImpl::HasDependence() const noexcept
{
    return COIdentifier{CryptoObjectType::kUndefined, CryptoObjectUid{}, 0U};
}

std::size_t RestrictedUseObjectImpl::GetPayloadSize() const noexcept
{
    return m_ActualKeySize;
}

core::Result<void> RestrictedUseObjectImpl::Save(IOInterface& container) const noexcept
{
    return m_handler.Save(container, m_COUid);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
