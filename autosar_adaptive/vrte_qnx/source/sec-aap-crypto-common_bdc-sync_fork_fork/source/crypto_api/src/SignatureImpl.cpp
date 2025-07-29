/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "SignatureImpl.hpp"
#include "AdaptiveCryptoUtils.hpp"
#include "CryptoHandlerCommon.hpp"
#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"
#include "IpcConnectionHelper.hpp"
#include "ObjectAllocator.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "cryobj/crypto_object.h"
#include "mem_region.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
// RULECHECKER_comment(1, 4, check_max_parameters, "Inherited from autosar interface", true);
SignatureImpl::SignatureImpl(CryptoPrimitiveId::AlgId iAlgId,
                             CryptoProvider* cryptoProvider,
                             ipc::Connection::Uptr&& conn,
                             CryptoPrimitiveId::AlgId iHashAlgId) noexcept:
    Signature(),
    m_PrimitiveId{iAlgId},
    m_HashAlgId{iHashAlgId},
    m_handler{std::move(conn)}
{
    static_cast<void>(cryptoProvider); // static_cast added to avoid SCA warnings (unused_parameter)

    m_Coid.mCOType = CryptoObjectType::kSignature;
    m_Coid.mHandleId = 0U;

    m_DependenceCoid.mCOType = CryptoObjectType::kUndefined;
    m_DependenceCoid.mHandleId = 0U;
}

SignatureImpl::~SignatureImpl()
{
    static_cast<void>(m_handler.DecrementRefCount(m_Coid.mHandleId));
}

//----------Inherited member functions
CryptoPrimitiveId::AlgId SignatureImpl::GetHashAlgId() const noexcept
{
    return m_HashAlgId;
}

std::size_t SignatureImpl::GetRequiredHashSize() const noexcept
{
    return 0U;
}

core::Result<core::Vector<core::Byte>>
SignatureImpl::ExportPublicly(FormatId formatId) const noexcept
{
    if (!((formatId == kFormatDefault) || (formatId == kFormatRawValueOnly) ||
          (formatId == kFormatDerEncoded) || (formatId == kFormatPemEncoded)))
    {
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUnknownIdentifier);
    }

    return m_handler.ExportPublicly(m_Coid.mHandleId, formatId);
}

CryptoPrimitiveId::Uptr SignatureImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

bool SignatureImpl::IsSession() const noexcept
{
    return true;
}

bool SignatureImpl::IsExportable() const noexcept
{
    return true;
}

CryptoObject::COIdentifier SignatureImpl::GetObjectId() const noexcept
{
    return m_Coid;
}

CryptoObject::COIdentifier SignatureImpl::HasDependence() const noexcept
{
    return m_DependenceCoid;
}

std::size_t SignatureImpl::GetPayloadSize() const noexcept
{
    return m_ActualKeySize;
}

core::Result<void> SignatureImpl::Save(IOInterface& container) const noexcept
{
    return m_handler.Save(container, m_Coid);
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* SignatureImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoObject(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void SignatureImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoObject(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
