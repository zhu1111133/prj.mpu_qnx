#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_CRYPTOPROVIDERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_CRYPTOPROVIDERIMPL_HPP_

// For WolfSSL headers keep <option.h> as first include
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
    CryptoProviderImpl(keystore::IKeyStorageProvider& ksp);

    ara::crypto::CryptoErrc
    GenerateSymmetricKey(size_t keySize,
                         ara::crypto::CryptoAlgId algId,
                         ara::crypto::AllowedUsageFlags allowedUsageFlags,
                         bool isSession,
                         bool isExportable,
                         ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept override;

    ara::crypto::CryptoErrc GeneratePrivateKey(size_t keySize,
                                               ara::crypto::CryptoAlgId iAlgId,
                                               ara::crypto::AllowedUsageFlags iAllowedUsageFlags,
                                               bool isSession,
                                               bool isExportable,
                                               std::uint32_t& outIdPriv,
                                               std::uint32_t& outIdPub,
                                               ara::crypto::Uuid& outGeneratorId,
                                               std::size_t& oKeyActualSz1,
                                               std::size_t& oKeyActualSz2,
                                               std::uint64_t& outVersion) noexcept override;

    ara::crypto::CryptoErrc
    GenerateSeed(size_t iSize,
                 ara::crypto::CryptoAlgId iAlgId,
                 ara::crypto::AllowedUsageFlags iAllowedUsageFlags,
                 bool isSession,
                 bool isExportable,
                 ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept override;

    ara::crypto::CryptoErrc GenerateSignature(const std::uint8_t* in,
                                              const size_t inSize,
                                              std::uint64_t iSignAlg,
                                              std::uint32_t& outId) noexcept override;

    ara::crypto::CryptoErrc
    CreateHashDigest(const std::uint64_t algId,
                     ara::crypto::ReadOnlyMemRegion value,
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
        ara::crypto::ReadOnlyMemRegion data,
        bool& isExportable,
        bool& isSession,
        ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept override;

    ara::core::Result<void> ExportSecuredObjectFromIOI(
        const ara::crypto::IOIHandle ioiHandle,
        const ara::crypto::IOIVersion ioiVersion,
        const std::uint64_t symmetricWrapperCtxId,
        std::uint8_t* out,
        std::size_t& outSize,
        ara::crypto::Serializable::FormatId formatId) const noexcept override;

    ara::core::Result<void>
    ExportSecuredObjectFromCO(const ara::crypto::CryptoObjectHandle coHandle,
                              const std::uint64_t symmetricWrapperCtxId,
                              std::uint8_t* out,
                              std::size_t& outSize,
                              ara::crypto::Serializable::FormatId formatId) const noexcept override;

    ara::core::Result<void> ImportPublicObject(
        keystore::IOInterfaceHandleType& ioi,
        const ara::crypto::CryptoObjectType expectedObject,
        const std::uint8_t* data,
        const std::size_t dataSize,
        bool& isSession,
        bool& isExportable,
        ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept override;

    ara::core::Result<void> ExportPublicObject(const keystore::IOInterfaceHandleType& ioiHandle,
                                               const ara::crypto::Serializable::FormatId formatId,
                                               std::uint8_t* out,
                                               std::size_t& outSize) const noexcept override;

    ara::core::Result<void> SHELoadKey(ara::crypto::IOIHandle& ioiHandle,
                                       ara::crypto::IOIVersion& ioiVersion,
                                       const ara::crypto::CryptoObjectType expectedObject,
                                       const std::uint64_t symmetricWrapperCtxId,
                                       bool& isExportable,
                                       bool& isSession,
                                       const std::uint8_t* data,
                                       const std::size_t dataSize,
                                       ara::crypto::keys::KeySlotContentProps& contentProps,
                                       std::uint8_t* out,
                                       std::size_t& outSize) const noexcept override;

private:
    ara::crypto::CryptoErrc
    aesGenerateSymmetricKey(size_t keySize,
                            ara::crypto::CryptoAlgId algId,
                            ara::crypto::AllowedUsageFlags allowedUsageFlags,
                            bool isSession,
                            bool isExportable,
                            ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept;

    ara::crypto::CryptoErrc rsaGeneratePrivateKey(const std::size_t keySizeInBytes,
                                                  const std::uint64_t iAlgId,
                                                  const std::uint32_t iAllowedUsageFlags,
                                                  bool isSession,
                                                  bool isExportable,
                                                  std::uint32_t& outIdPriv,
                                                  std::uint32_t& outIdPub,
                                                  ara::crypto::Uuid& outGeneratorId,
                                                  std::size_t& oKeyActualSz1,
                                                  std::size_t& oKeyActualSz2,
                                                  std::uint64_t& outVersion) noexcept;

    ara::crypto::CryptoErrc curve25519GenerateKeyPair(const std::size_t iSize,
                                                      const std::uint64_t iAlgId,
                                                      const std::uint32_t iAllowedUsageFlags,
                                                      bool isSession,
                                                      bool isExportable,
                                                      std::uint32_t& outIdPriv,
                                                      std::uint32_t& outIdPub,
                                                      ara::crypto::Uuid& outGeneratorId,
                                                      std::size_t& oKeyActualSz1,
                                                      std::size_t& oKeyActualSz2,
                                                      std::uint64_t& outVersion) noexcept;

    ara::crypto::CryptoErrc ed25519GenerateKeyPair(const std::size_t iSize,
                                                   const std::uint64_t iAlgId,
                                                   const std::uint32_t iAllowedUsageFlags,
                                                   bool isSession,
                                                   bool isExportable,
                                                   std::uint32_t& outIdPriv,
                                                   std::uint32_t& outIdPub,
                                                   ara::crypto::Uuid& outGeneratorId,
                                                   std::size_t& oKeyActualSz1,
                                                   std::size_t& oKeyActualSz2,
                                                   std::uint64_t& outVersion) noexcept;

    ara::crypto::CryptoErrc ecdsaP256GenerateKeyPair(const std::size_t keySize,
                                                     const std::uint64_t algId,
                                                     const std::uint32_t allowedUsageFlags,
                                                     bool isSession,
                                                     bool isExportable,
                                                     std::uint32_t& privKeyId,
                                                     std::uint32_t& pubKeyId,
                                                     ara::crypto::Uuid& outGeneratorId,
                                                     std::size_t& privKeySize,
                                                     std::size_t& pubKeySize,
                                                     std::uint64_t& outVersion) noexcept;

    ara::core::Result<void>
    loadPublicFromPrivate(ara::crypto::IOIInstanceHandle privKeyId,
                          ara::crypto::keys::KeySlotContentProps& pubKeyContentProps,
                          ara::crypto::IOIInstanceHandle& pubKeyId) const noexcept;

    // Global RNG used for generating key materials
    RngImpl mRng;
    keystore::IKeyStorageProvider& mKsp;
};
} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
