#include "IOInterfaceImpl.hpp"

#include "ObjectHandles.hpp"
#include "util/CommonConstants.hpp"

namespace ara
{
namespace crypto
{
IOInterfaceImpl::IOInterfaceImpl(ipc::Connection::Uptr&& conn,
                                 IOIHandle ioiHandle,
                                 IOIVersion ioiVersion):
    IOInterface(),
    m_coid{CryptoObjectType::kUndefined, CryptoObjectUid(), 0U},
    m_capacity{api::utils::kMaxCryptoObjectCapacity},
    m_typeRestriction{CryptoObjectType::kUndefined},
    m_allowedUsage{kAllowPrototypedOnly},
    m_primitiveId{kAlgIdAny},
    m_payloadSize{0U},
    m_isVolatile{false},
    m_isWriteable{false},
    m_isExportable{false},
    m_isSession{false},
    m_ioiHandleId{ioiHandle},
    m_ioiVersion{ioiVersion},
    m_IOIhandler(std::move(conn))
{
}

IOInterfaceImpl::~IOInterfaceImpl() noexcept
{
    m_IOIhandler.DecrementRefCount(m_ioiHandleId, m_coid.mHandleId, m_isWriteable);
}

CryptoObjectUid IOInterfaceImpl::GetObjectId() const noexcept
{
    return m_coid.mCouid;
}

CryptoObjectType IOInterfaceImpl::GetCryptoObjectType() const noexcept
{
    return m_coid.mCOType;
}

std::size_t IOInterfaceImpl::GetCapacity() const noexcept
{
    return m_capacity;
}

bool IOInterfaceImpl::IsVolatile() const noexcept
{
    return m_isVolatile;
}

bool IOInterfaceImpl::IsObjectSession() const noexcept
{
    return m_isSession;
}

bool IOInterfaceImpl::IsObjectExportable() const noexcept
{
    return m_isExportable;
}

std::size_t IOInterfaceImpl::GetPayloadSize() const noexcept
{
    return m_payloadSize;
}

CryptoObjectType IOInterfaceImpl::GetTypeRestriction() const noexcept
{
    return m_typeRestriction;
}

AllowedUsageFlags IOInterfaceImpl::GetAllowedUsage() const noexcept
{
    return m_allowedUsage;
}

bool IOInterfaceImpl::IsWritable() const noexcept
{
    return m_isWriteable;
}

CryptoAlgId IOInterfaceImpl::GetPrimitiveId() const noexcept
{
    return m_primitiveId;
}

bool IOInterfaceImpl::IsValid() const noexcept
{
    return m_IOIhandler.IsValid(m_ioiHandleId, m_ioiVersion);
}

void IOInterfaceImpl::UpdateVersion(IOIVersion version) const noexcept
{
    m_ioiVersion = version;
}

void IOInterfaceImpl::UpdateCOIdentifier(
    const cryp::CryptoObject::COIdentifier& coid) const noexcept
{
    m_coid = coid;
}

} // namespace crypto
} // namespace ara
