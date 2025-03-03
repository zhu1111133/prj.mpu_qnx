#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOPROVIDERHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOPROVIDERHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"
#include "IOInterfaceImpl.hpp"
#include "ObjectHandles.hpp"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include "ara/core/utility.h"
#include "ara/core/vector.h"
#include "ara/crypto/common/volatile_trusted_container.h"
#include "ara/crypto/cryp/cryobj/crypto_object.h"
#include "ara/crypto/cryp/cryobj/symmetric_key.h"
#include "ara/crypto/cryp/cryobj/private_key.h"
#include "ara/crypto/cryp/cryobj/public_key.h"
#include "ara/crypto/cryp/cryobj/secret_seed.h"
#include "base_id_types.h"
#include "io_interface.h"
#include "serializable.h"
#include <cstdint>

namespace ara
{
namespace crypto
{
namespace cryp
{
class CryptoProviderHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor.
    CryptoProviderHandler(ipc::Connection::Uptr&& conn) noexcept;

    /// @brief Sends request to backend to generate the keys
    /// @param[in] keySize
    /// @param[in] algId
    /// @param[in] allowedUsageFlags
    /// @param[out] privKeyId
    /// @param[out] pubKeyId
    /// @param[out] couid
    /// @param[out] privKeySize
    /// @param[out] pubKeySize
    /// @returns @c True if successful
    core::Result<void> GeneratePrivateKey(std::size_t keySize,
                                          CryptoAlgId algId,
                                          AllowedUsageFlags allowedUsageFlags,
                                          bool isSession,
                                          bool isExportable,
                                          std::uint32_t& privKeyId,
                                          std::uint32_t& pubKeyId,
                                          CryptoObjectUid& couid,
                                          std::size_t& privKeySize,
                                          std::size_t& pubKeySize) const;

    /// @brief Sends request to backend to generate the seed
    /// @param[in] seedSize
    /// @param[in] algId
    /// @param[in] allowedUsageFlags
    /// @param[out] coid
    /// @returns @c True if successful
    core::Result<void> GenerateSeed(std::size_t seedSize,
                                    CryptoAlgId algId,
                                    AllowedUsageFlags allowedUsageFlags,
                                    bool isSession,
                                    bool isExportable,
                                    CryptoObject::COIdentifier& coid) const;

    /// @brief Sends request to backend to generate the symmetric key
    /// @param[in] keySize
    /// @param[in] algId
    /// @param[in] allowedUsageFlags
    /// @param[in] isSession
    /// @param[in] isExportable
    /// @param[out] coid
    /// @returns @c True if successful
    core::Result<void> GenerateSymmetricKey(size_t keySize,
                                            CryptoAlgId algId,
                                            AllowedUsageFlags allowedUsageFlags,
                                            bool isSession,
                                            bool isExportable,
                                            CryptoObject::COIdentifier& coid) const;

    /// @brief Sends request to backend to generate a signature
    /// @param[in] reqId
    /// @param[in] inKeyId
    /// @param[in] in
    /// @param[in] InId_1
    /// @param[in] inId_2
    /// @param[in] outSignId
    /// @returns @c True if successful
    core::Result<void> GenerateSignature(const ipc::ReqID iReqID,
                                         const std::uint32_t inKeyId,
                                         ReadOnlyMemRegion in,
                                         std::uint64_t inId1,
                                         std::uint64_t inId2,
                                         std::uint32_t& outSignId) const;

    /// @brief Sends request to backend to Construct Signature object from
    /// directly provided components of a hash digest
    /// @param[in] hashAlgId
    /// @param[in] value
    /// @param[in] hashId
    /// @param[in] generator
    /// @param[in] version
    /// @param[in] payloadSize
    /// @returns @c True if successful
    core::Result<void> CreateHashDigest(const std::uint64_t hashAlgId,
                                        ReadOnlyMemRegion value,
                                        CryptoObject::COIdentifier& coid) const;

    /// @brief Import publicly serialized object
    /// @param[in] iData
    /// @param[in] targetIoi
    /// @param[in] expectedObject
    core::Result<void> ImportObject(ReadOnlyMemRegion iData,
                                    IOInterfaceImpl& targetIoi,
                                    CryptoObjectType expectedObject) const;

    /// @brief Allocate a Volatile (virtual) Trusted Container according to directly specified
    /// capacity.
    core::Result<VolatileTrustedContainer::Uptr>
    AllocVolatileContainer(ipc::Connection::Uptr&& conn, std::size_t capacity) const noexcept;

    /// @brief Load any crypto object from the IOInterface provided.
    /// @param[in] container  the IOInterface that contains the crypto object for loading
    core::Result<CryptoObject*> LoadObject(const IOInterface& container,
                                           CryptoObjectType expectedType) const noexcept;

    /// @brief Export publicly an object
    /// @param[in] inKeyId
    /// @param[in] formatId
    core::Result<core::Vector<core::Byte>> ExportObject(const IOInterface& container,
                                                        Serializable::FormatId formatId) const;

    /// @brief Export a crypto object in a secure manner.
    /// @param[in] handle
    /// @param[in] version
    /// @param[in] ctxId
    /// @param[in] formatId
    core::Result<core::Vector<core::Byte>>
    ExportSecuredCryptoObject(CryptoObjectHandle handle,
                              TransportCtxId ctxId,
                              Serializable::FormatId formatId) const;

    /// @brief Export a crypto object in a secure manner.
    /// @param[in] handle
    /// @param[in] version
    /// @param[in] ctxId
    /// @param[in] formatId
    core::Result<core::Vector<core::Byte>>
    ExportSecuredIOInterface(IOIHandle handle,
                             IOIVersion version,
                             TransportCtxId ctxId,
                             Serializable::FormatId formatId) const;

    /// @brief Import securely serialized object to the persistent or volatile storage represented
    /// by an IOInterface for following processing.
    /// @param[in] iData
    /// @param[in] targetIoi
    /// @param[in] expectedObject
    /// @param[in] ctxId
    /// @param[in] isExportable
    core::Result<core::Optional<core::Vector<core::Byte>>>
    ImportSecuredObject(ReadOnlyMemRegion iData,
                        IOInterfaceImpl& targetIoi,
                        CryptoObjectType expectedObject,
                        TransportCtxId ctxId,
                        bool isExportable) const;

    core::Result<core::Optional<core::Vector<core::Byte>>>
    SHELoadKey(ReadOnlyMemRegion iData,
               IOInterfaceImpl& targetIoi,
               CryptoObjectType expectedObject,
               TransportCtxId ctxId,
               bool isExportable) const noexcept;

    core::Result<SymmetricKey*> LoadSymmetricKey(const IOInterface& container,
                                                 CryptoObjectType expectedType) const noexcept;

    core::Result<PrivateKey*> LoadPrivateKey(const IOInterface& container,
                                                 CryptoObjectType expectedType) const noexcept;

    core::Result<PublicKey*> LoadPublicKey(const IOInterface& container,
                                                 CryptoObjectType expectedType) const noexcept;

private:
    core::Result<CryptoObject::COIdentifier>
    loadObject(const IOInterfaceImpl& container, CryptoObjectType expectedType) const noexcept;

    core::Result<SymmetricKey*>
    createSymmetricKey(const IOInterfaceImpl& container,
                       const CryptoObject::COIdentifier& objectId) const noexcept;

    core::Result<PrivateKey*>
    createPrivateKey(const IOInterfaceImpl& container,
                       const CryptoObject::COIdentifier& objectId) const noexcept;

    core::Result<PublicKey*>
    createPublicKey(const IOInterfaceImpl& container,
                       const CryptoObject::COIdentifier& objectId) const noexcept;

    core::Result<SecretSeed*>
    createSecretSeed(const IOInterfaceImpl& container,
                       const CryptoObject::COIdentifier& objectId) const noexcept;                   
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
