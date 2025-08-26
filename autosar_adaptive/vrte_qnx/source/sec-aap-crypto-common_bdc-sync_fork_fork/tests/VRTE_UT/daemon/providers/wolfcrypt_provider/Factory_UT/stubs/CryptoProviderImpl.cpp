#include "providers/wolfcrypt_provider/CryptoProviderImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
using namespace ara::crypto;

CryptoProviderImpl::CryptoProviderImpl(ksp::IKeyStorageProvider& ksp):
    mRng{CtxAlgId::RNG_GLOBAL},
    mKsp{ksp}
{
}

ara::crypto::CryptoErrc CryptoProviderImpl::GenerateSymmetricKey(
    size_t keySize,
    ara::crypto::CryptoAlgId algId,
    ara::crypto::AllowedUsageFlags allowedUsageFlags,
    bool isSession,
    bool isExportable,
    ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
CryptoProviderImpl::GeneratePrivateKey(const size_t keySize,
                                       const ara::crypto::CryptoAlgId algId,
                                       const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                                       const bool isSession,
                                       const bool isExportable,
                                       std::uint32_t& privKeyId,
                                       std::uint32_t& pubKeyId,
                                       ara::crypto::CryptoObjectUid& couid,
                                       std::size_t& privKeySize,
                                       std::size_t& pubKeySize) noexcept
{
    return CryptoErrc::kNoError;
}

CryptoErrc
CryptoProviderImpl::GenerateSeed(size_t iSize,
                                 ara::crypto::CryptoAlgId iAlgId,
                                 ara::crypto::AllowedUsageFlags iAllowedUsageFlags,
                                 bool isSession,
                                 bool isExportable,
                                 ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept
{
    return CryptoErrc::kNoError;
}

CryptoErrc CryptoProviderImpl::GenerateSignature(const ara::crypto::ReadOnlyMemRegion in,
                                                 std::uint64_t iSignAlg,
                                                 std::uint32_t& outId) noexcept
{
    return CryptoErrc::kNoError;
}

CryptoErrc
CryptoProviderImpl::CreateHashDigest(const std::uint64_t algId,
                                     ara::crypto::ReadOnlyMemRegion value,
                                     ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept
{
    return CryptoErrc::kNoError;
}

ara::core::Result<void>
CryptoProviderImpl::AllocVolatileContainer(const std::size_t capacity,
                                           ara::crypto::IOIHandle& handle,
                                           ara::crypto::IOIVersion& version) const noexcept
{
    return {};
}

ara::core::Result<void>
CryptoProviderImpl::LoadObject(const ara::crypto::IOIHandle ioiHandle,
                               const ara::crypto::IOIVersion ioiVersion,
                               const ara::crypto::IOIInstanceHandle coHandle,
                               const ara::crypto::CryptoObjectType expectedType,
                               bool& isSession,
                               bool& isExportable,
                               ara::crypto::keys::KeySlotContentProps& contentProps,
                               ara::crypto::IOIInstanceHandle& instanceHandle,
                               ara::crypto::keys::KeySlotContentProps& pubKeyContentProps,
                               bool& hasPublicKey,
                               ara::crypto::IOIInstanceHandle& pubKeyInstanceHandle) const noexcept
{
    return {};
}

ara::core::Result<void> CryptoProviderImpl::ImportSecuredObject(
    ara::crypto::IOIHandle& ioiHandle,
    ara::crypto::IOIVersion& ioiVersion,
    const ara::crypto::CryptoObjectType expectedObject,
    const std::uint64_t symmetricWrapperCtxId,
    ara::crypto::ReadOnlyMemRegion data,
    bool& isExportable,
    bool& isSession,
    ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept
{
    return {};
}

ara::core::Result<void>
CryptoProviderImpl::ExportSecuredObjectFromIOI(const ara::crypto::IOIHandle ioiHandle,
                                               const ara::crypto::IOIVersion ioiVersion,
                                               const std::uint64_t symmetricWrapperCtxId,
                                               std::uint8_t* out,
                                               std::size_t& outSize,
                                               Serializable::FormatId formatId) const noexcept
{
    return {};
}

ara::core::Result<void>
CryptoProviderImpl::ExportSecuredObjectFromCO(const ara::crypto::CryptoObjectHandle coHandle,
                                              const std::uint64_t symmetricWrapperCtxId,
                                              std::uint8_t* out,
                                              std::size_t& outSize,
                                              Serializable::FormatId formatId) const noexcept
{
    return {};
}

ara::core::Result<void> CryptoProviderImpl::ImportPublicObject(
    ksp::IOInterfaceHandleType& ioi,
    const ara::crypto::CryptoObjectType expectedObject,
    const ara::crypto::ReadOnlyMemRegion data,
    bool& isSession,
    bool& isExportable,
    ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept
{
    return {};
}

ara::core::Result<void>
CryptoProviderImpl::ExportPublicObject(const ksp::IOInterfaceHandleType& ioiHandle,
                                       const ara::crypto::Serializable::FormatId formatId,
                                       std::uint8_t* out,
                                       std::size_t& outSize) const noexcept
{
    return {};
}

ara::core::Result<void>
CryptoProviderImpl::SHELoadKey(ara::crypto::IOIHandle& ioiHandle,
                               ara::crypto::IOIVersion& ioiVersion,
                               const std::uint64_t symmetricWrapperCtxId,
                               bool& isExportable,
                               bool& isSession,
                               const ara::crypto::ReadOnlyMemRegion data,
                               ara::crypto::keys::KeySlotContentProps& contentProps,
                               std::uint8_t* out,
                               std::size_t& outSize) const noexcept
{
    return {};
}

ara::core::Result<bool> CryptoProviderImpl::IsDefaultRngSupported() const noexcept
{
    return {};
}

ara::core::Result<std::size_t>
CryptoProviderImpl::GetProviderId(ara::crypto::ReadOnlyMemRegion in,
                                  ara::crypto::ReadWriteMemRegion out) const noexcept
{
    return {sizeof("wolfssl")};
}

ara::core::Result<std::size_t>
CryptoProviderImpl::ExportPublicly(std::uint32_t objId,
                                   ara::crypto::Serializable::FormatId formatId,
                                   ara::crypto::ReadWriteMemRegion out) const noexcept
{
    static_cast<void>(objId);
    static_cast<void>(formatId);
    static_cast<void>(out);
    return {};
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
