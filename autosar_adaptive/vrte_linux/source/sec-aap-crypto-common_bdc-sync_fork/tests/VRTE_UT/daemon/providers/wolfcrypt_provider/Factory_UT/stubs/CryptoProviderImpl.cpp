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

CryptoProviderImpl::CryptoProviderImpl(keystore::IKeyStorageProvider& ksp): mKsp{ksp}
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
CryptoProviderImpl::GeneratePrivateKey(size_t keySize,
                                       ara::crypto::CryptoAlgId algId,
                                       ara::crypto::AllowedUsageFlags allowedUsageFlags,
                                       bool isSession,
                                       bool isExportable,
                                       std::uint32_t& outIdPriv,
                                       std::uint32_t& outIdPub,
                                       ara::crypto::Uuid& outGeneratorId,
                                       std::size_t& oKeyActualSz1,
                                       std::size_t& oKeyActualSz2,
                                       std::uint64_t& outVersion) noexcept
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

CryptoErrc CryptoProviderImpl::GenerateSignature(const std::uint8_t* in,
                                                 const size_t inSize,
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
    keystore::IOInterfaceHandleType& ioi,
    const ara::crypto::CryptoObjectType expectedObject,
    const std::uint8_t* data,
    const std::size_t dataSize,
    bool& isSession,
    bool& isExportable,
    ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept
{
    return {};
}

ara::core::Result<void>
CryptoProviderImpl::ExportPublicObject(const keystore::IOInterfaceHandleType& ioiHandle,
                                       const ara::crypto::Serializable::FormatId formatId,
                                       std::uint8_t* out,
                                       std::size_t& outSize) const noexcept
{
    return {};
}

ara::core::Result<void>
CryptoProviderImpl::SHELoadKey(ara::crypto::IOIHandle& ioiHandle,
                               ara::crypto::IOIVersion& ioiVersion,
                               const ara::crypto::CryptoObjectType expectedObject,
                               const std::uint64_t symmetricWrapperCtxId,
                               bool& isExportable,
                               bool& isSession,
                               const std::uint8_t* data,
                               const std::size_t dataSize,
                               ara::crypto::keys::KeySlotContentProps& contentProps,
                               std::uint8_t* out,
                               std::size_t& outSize) const noexcept
{
    return {};
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
