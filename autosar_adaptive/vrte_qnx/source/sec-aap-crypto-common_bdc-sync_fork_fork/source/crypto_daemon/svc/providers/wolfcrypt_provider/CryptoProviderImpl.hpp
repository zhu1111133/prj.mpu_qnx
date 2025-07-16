/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_CRYPTOPROVIDERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_CRYPTOPROVIDERIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include "RngImpl.hpp"
#include "providers/CryptoProvider.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

class CryptoProviderImpl : public providers::CryptoProvider
{
public:
    CryptoProviderImpl(ksp::IKeyStorageProvider& ksp);

    ara::crypto::CryptoErrc
    GenerateSymmetricKey(const size_t keySize,
                         const ara::crypto::CryptoAlgId algId,
                         const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                         const bool isSession,
                         const bool isExportable,
                         ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept override;

    ara::crypto::CryptoErrc
    GeneratePrivateKey(const size_t keySize,
                       const ara::crypto::CryptoAlgId algId,
                       const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                       const bool isSession,
                       const bool isExportable,
                       std::uint32_t& privKeyId,
                       std::uint32_t& pubKeyId,
                       ara::crypto::CryptoObjectUid& couid,
                       std::size_t& privKeySize,
                       std::size_t& pubKeySize) noexcept override;

    ara::crypto::CryptoErrc
    GenerateSeed(const size_t size,
                 const ara::crypto::CryptoAlgId algId,
                 const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                 const bool isSession,
                 const bool isExportable,
                 ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept override;

    ara::crypto::CryptoErrc GenerateSignature(const ara::crypto::ReadOnlyMemRegion in,
                                              const ara::crypto::CryptoAlgId signAlg,
                                              std::uint32_t& outId) noexcept override;

    ara::crypto::CryptoErrc
    CreateHashDigest(const ara::crypto::CryptoAlgId algId,
                     const ara::crypto::ReadOnlyMemRegion value,
                     ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept override;

    ara::core::Result<void>
    AllocVolatileContainer(const std::size_t capacity,
                           ara::crypto::IOIHandle& handle,
                           ara::crypto::IOIVersion& version) const noexcept override;

    ara::core::Result<void>
    LoadObject(const ara::crypto::IOIHandle ioiHandle,
               const ara::crypto::IOIVersion ioiVersion,
               const ara::crypto::IOIInstanceHandle coHandle,
               const ara::crypto::CryptoObjectType expectedType,
               bool& isSession,
               bool& isExportable,
               ara::crypto::keys::KeySlotContentProps& contentProps,
               ara::crypto::IOIInstanceHandle& instanceHandle,
               ara::crypto::keys::KeySlotContentProps& pubKeyContentProps,
               bool& hasPublicKey,
               ara::crypto::IOIInstanceHandle& pubKeyInstanceHandle) const noexcept override;

    ara::core::Result<void> ImportSecuredObject(
        ara::crypto::IOIHandle& ioiHandle,
        ara::crypto::IOIVersion& ioiVersion,
        const ara::crypto::CryptoObjectType expectedObject,
        const std::uint64_t symmetricWrapperCtxId,
        const ara::crypto::ReadOnlyMemRegion data,
        bool& isExportable,
        bool& isSession,
        ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept override;

    ara::core::Result<void> ExportSecuredObjectFromIOI(
        const ara::crypto::IOIHandle ioiHandle,
        const ara::crypto::IOIVersion ioiVersion,
        const std::uint64_t symmetricWrapperCtxId,
        std::uint8_t* out,
        std::size_t& outSize,
        const ara::crypto::Serializable::FormatId formatId) const noexcept override;

    ara::core::Result<void> ExportSecuredObjectFromCO(
        const ara::crypto::CryptoObjectHandle coHandle,
        const std::uint64_t symmetricWrapperCtxId,
        std::uint8_t* out,
        std::size_t& outSize,
        const ara::crypto::Serializable::FormatId formatId) const noexcept override;

    ara::core::Result<void> ImportPublicObject(
        ksp::IOInterfaceHandleType& ioi,
        const ara::crypto::CryptoObjectType expectedObject,
        const ara::crypto::ReadOnlyMemRegion data,
        bool& isSession,
        bool& isExportable,
        ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept override;

    ara::core::Result<void> ExportPublicObject(const ksp::IOInterfaceHandleType& ioiHandle,
                                               const ara::crypto::Serializable::FormatId formatId,
                                               std::uint8_t* out,
                                               std::size_t& outSize) const noexcept override;

    ara::core::Result<void> SHELoadKey(ara::crypto::IOIHandle& ioiHandle,
                                       ara::crypto::IOIVersion& ioiVersion,
                                       const std::uint64_t symmetricWrapperCtxId,
                                       bool& isExportable,
                                       bool& isSession,
                                       const ara::crypto::ReadOnlyMemRegion data,
                                       ara::crypto::keys::KeySlotContentProps& contentProps,
                                       std::uint8_t* out,
                                       std::size_t& outSize) const noexcept override;

    ara::core::Result<bool> IsDefaultRngSupported() const noexcept override;

    ara::core::Result<std::size_t>
    GetProviderId(ara::crypto::ReadOnlyMemRegion in,
                  ara::crypto::ReadWriteMemRegion out) const noexcept override;

    ara::core::Result<std::size_t>
    ExportPublicly(std::uint32_t objId,
                   ara::crypto::Serializable::FormatId formatId,
                   ara::crypto::ReadWriteMemRegion out) const noexcept override;

private:
    ara::crypto::CryptoErrc
    aesGenerateSymmetricKey(size_t keySize,
                            ara::crypto::CryptoAlgId algId,
                            ara::crypto::AllowedUsageFlags allowedUsageFlags,
                            bool isSession,
                            bool isExportable,
                            ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept;

    ara::crypto::CryptoErrc
    rsaGeneratePrivateKey(const std::size_t keySizeInBytes,
                          const ara::crypto::CryptoAlgId algId,
                          const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                          const bool isSession,
                          const bool isExportable,
                          std::uint32_t& privKeyId,
                          std::uint32_t& pubKeyId,
                          ara::crypto::CryptoObjectUid& couid,
                          std::size_t& privKeySize,
                          std::size_t& pubKeySize) noexcept;

    ara::crypto::CryptoErrc
    curve25519GenerateKeyPair(const size_t keySize,
                              const ara::crypto::CryptoAlgId algId,
                              const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                              const bool isSession,
                              const bool isExportable,
                              std::uint32_t& privKeyId,
                              std::uint32_t& pubKeyId,
                              ara::crypto::CryptoObjectUid& couid,
                              std::size_t& privKeySize,
                              std::size_t& pubKeySize) noexcept;

    ara::crypto::CryptoErrc
    ed25519GenerateKeyPair(const size_t keySize,
                           const ara::crypto::CryptoAlgId algId,
                           const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                           const bool isSession,
                           const bool isExportable,
                           std::uint32_t& privKeyId,
                           std::uint32_t& pubKeyId,
                           ara::crypto::CryptoObjectUid& couid,
                           std::size_t& privKeySize,
                           std::size_t& pubKeySize) noexcept;

    ara::crypto::CryptoErrc
    ecdsaP256GenerateKeyPair(const size_t keySize,
                             const ara::crypto::CryptoAlgId algId,
                             const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                             const bool isSession,
                             const bool isExportable,
                             std::uint32_t& privKeyId,
                             std::uint32_t& pubKeyId,
                             ara::crypto::CryptoObjectUid& couid,
                             std::size_t& privKeySize,
                             std::size_t& pubKeySize) noexcept;

    ara::core::Result<void>
    loadPublicFromPrivate(ara::crypto::IOIInstanceHandle privKeyId,
                          ara::crypto::keys::KeySlotContentProps& pubKeyContentProps,
                          ara::crypto::IOIInstanceHandle& pubKeyId) const noexcept;

    // Global RNG used for generating key materials
    RngImpl mRng;
    ksp::IKeyStorageProvider& mKsp;
};
} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
