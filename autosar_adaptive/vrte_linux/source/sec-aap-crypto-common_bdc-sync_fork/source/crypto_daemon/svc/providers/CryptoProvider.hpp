#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_CRYPTOPROVIDER_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_CRYPTOPROVIDER_HPP_

#include <cstdint>
#include <memory>

#include "ObjectHandles.hpp"
#include "ara/core/result.h"
#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/serializable.h"
#include "ara/crypto/common/uuid.h"
#include "ara/crypto/cryp/cryobj/crypto_object.h"
#include "ara/crypto/keys/key_slot_content_props.h"
#include "ksp/IKeyStorageProvider.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
class CryptoProvider
{
public:
    using Uptr = std::unique_ptr<CryptoProvider>;

public:
    CryptoProvider() = default;

    virtual ~CryptoProvider() = default;

    virtual ara::crypto::CryptoErrc
    GenerateSymmetricKey(size_t keySize,
                         ara::crypto::CryptoAlgId algId,
                         ara::crypto::AllowedUsageFlags allowedUsageFlags,
                         bool isSession,
                         bool isExportable,
                         ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept = 0;

    virtual ara::crypto::CryptoErrc
    GeneratePrivateKey(size_t keySize,
                       ara::crypto::CryptoAlgId iAlgId,
                       ara::crypto::AllowedUsageFlags iAllowedUsageFlags,
                       bool isSession,
                       bool isExportable,
                       std::uint32_t& outIdPriv,
                       std::uint32_t& outIdPub,
                       ara::crypto::Uuid& outGeneratorId,
                       std::size_t& oKeyActualSz1,
                       std::size_t& oKeyActualSz2,
                       std::uint64_t& outVersion) noexcept = 0;

    virtual ara::crypto::CryptoErrc
    GenerateSeed(size_t iSize,
                 ara::crypto::CryptoAlgId iAlgId,
                 ara::crypto::AllowedUsageFlags iAllowedUsageFlags,
                 bool isSession,
                 bool isExportable,
                 ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept = 0;

    virtual ara::crypto::CryptoErrc GenerateSignature(const std::uint8_t* in,
                                                      const size_t inSize,
                                                      std::uint64_t iSignAlg,
                                                      std::uint32_t& outId) noexcept = 0;

    virtual ara::crypto::CryptoErrc
    CreateHashDigest(const std::uint64_t algId,
                     ara::crypto::ReadOnlyMemRegion value,
                     ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept = 0;

    virtual ara::core::Result<void>
    AllocVolatileContainer(const std::size_t capacity,
                           ara::crypto::IOIHandle& handle,
                           ara::crypto::IOIVersion& version) const noexcept = 0;

    virtual ara::core::Result<void>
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
               ara::crypto::IOIInstanceHandle& pubKeyInstanceHandle) const noexcept = 0;

    virtual ara::core::Result<void>
    ImportSecuredObject(ara::crypto::IOIHandle& ioiHandle,
                        ara::crypto::IOIVersion& ioiVersion,
                        const ara::crypto::CryptoObjectType expectedObject,
                        const std::uint64_t symmetricWrapperCtxId,
                        ara::crypto::ReadOnlyMemRegion data,
                        bool& isExportable,
                        bool& isSession,
                        ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept = 0;

    virtual ara::core::Result<void>
    ExportSecuredObjectFromIOI(const ara::crypto::IOIHandle ioiHandle,
                               const ara::crypto::IOIVersion ioiVersion,
                               const std::uint64_t symmetricWrapperCtxId,
                               std::uint8_t* out,
                               std::size_t& outSize,
                               ara::crypto::Serializable::FormatId formatId) const noexcept = 0;

    virtual ara::core::Result<void>
    ExportSecuredObjectFromCO(const ara::crypto::CryptoObjectHandle coHandle,
                              const std::uint64_t symmetricWrapperCtxId,
                              std::uint8_t* out,
                              std::size_t& outSize,
                              ara::crypto::Serializable::FormatId formatId) const noexcept = 0;

    virtual ara::core::Result<void>
    ImportPublicObject(keystore::IOInterfaceHandleType& ioi,
                       const ara::crypto::CryptoObjectType expectedObject,
                       const std::uint8_t* data,
                       const std::size_t dataSize,
                       bool& isSession,
                       bool& isExportable,
                       ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept = 0;

    virtual ara::core::Result<void>
    ExportPublicObject(const keystore::IOInterfaceHandleType& ioiHandle,
                       const ara::crypto::Serializable::FormatId formatId,
                       std::uint8_t* out,
                       std::size_t& outSize) const noexcept = 0;

    virtual ara::core::Result<void> SHELoadKey(ara::crypto::IOIHandle& ioiHandle,
                                               ara::crypto::IOIVersion& ioiVersion,
                                               const ara::crypto::CryptoObjectType expectedObject,
                                               const std::uint64_t symmetricWrapperCtxId,
                                               bool& isExportable,
                                               bool& isSession,
                                               const std::uint8_t* data,
                                               const std::size_t dataSize,
                                               ara::crypto::keys::KeySlotContentProps& contentProps,
                                               std::uint8_t* out,
                                               std::size_t& outSize) const noexcept = 0;

protected:
    CryptoProvider(const CryptoProvider&) = default;
    CryptoProvider& operator=(const CryptoProvider&) = default;
    CryptoProvider(CryptoProvider&&) = default;
    CryptoProvider& operator=(CryptoProvider&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
