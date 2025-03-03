/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "SecretSeedImpl.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcCommonTypes.hpp"
#include "IpcConnectionHelper.hpp"
#include "ObjectAllocator.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

// RULECHECKER_comment(1, 4, check_max_parameters, "Inherited from autosar interface", true);
SecretSeedImpl::SecretSeedImpl(CryptoPrimitiveId::AlgId iAlgId,
                               Usage iUsage,
                               CryptoProvider* cryptoProvider,
                               ipc::Connection::Uptr&& conn) noexcept:
    SecretSeed(),
    m_Usage(iUsage),
    m_Coid(),
    m_PrimitiveId{iAlgId},
    m_handler(std::move(conn))
{
    m_Coid.mCOType = CryptoObjectType::kSecretSeed;
    static_cast<void>(cryptoProvider); // static_cast added to avoid SCA warnings (unused_parameter)
}

SecretSeedImpl::~SecretSeedImpl()
{
    static_cast<void>(m_handler.DecrementRefCount(m_Coid.mHandleId));
}

core::Result<SecretSeed::Uptr> SecretSeedImpl::Clone(ReadOnlyMemRegion xorDelta) const noexcept
{
    static_cast<void>(xorDelta);

    SecretSeed::Uptr aSeed{};
    return core::Result<SecretSeed::Uptr>::FromValue(std::move(aSeed));
}

core::Result<void> SecretSeedImpl::JumpFrom(const SecretSeed& from, std::int64_t steps) noexcept
{
    static_cast<void>(from);
    static_cast<void>(steps);

    return core::Result<void>::FromValue();
}

SecretSeed& SecretSeedImpl::Next() noexcept
{
    return *this;
}

SecretSeed& SecretSeedImpl::Jump(std::int64_t steps) noexcept
{
    static_cast<void>(steps);
    return *this;
}

// clang-format off
// RULECHECKER_comment(2, 1, check_assignment_operator_return_type, "This is stub and the virtual comes from the interface", false)
// clang-format on
SecretSeed& SecretSeedImpl::operator^=(const SecretSeed& source) noexcept
{
    static_cast<void>(source);
    return *this;
}

// clang-format off
// RULECHECKER_comment(2, 1, check_assignment_operator_return_type, "This is stub and the virtual comes from the interface", false)
// clang-format on
SecretSeed& SecretSeedImpl::operator^=(ReadOnlyMemRegion source) noexcept
{
    static_cast<void>(source);
    return *this;
}

RestrictedUseObject::Usage SecretSeedImpl::GetAllowedUsage() const noexcept
{
    return m_Usage;
}

CryptoPrimitiveId::Uptr SecretSeedImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

bool SecretSeedImpl::IsSession() const noexcept
{
    return m_Session;
}

bool SecretSeedImpl::IsExportable() const noexcept
{
    return m_Exportable;
}

CryptoObject::COIdentifier SecretSeedImpl::GetObjectId() const noexcept
{
    return m_Coid;
}

CryptoObject::COIdentifier SecretSeedImpl::HasDependence() const noexcept
{
    return m_Coid;
}

std::size_t SecretSeedImpl::GetPayloadSize() const noexcept
{
    return m_ActualKeySize;
}

core::Result<void> SecretSeedImpl::Save(IOInterface& container) const noexcept
{
    static_cast<void>(container);
    return core::Result<void>::FromValue();
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* SecretSeedImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoObject(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void SecretSeedImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoObject(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
