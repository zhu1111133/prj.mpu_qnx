/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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
/// Crypto Provider interface
class CryptoProvider
{
public:
    using Uptr = std::unique_ptr<CryptoProvider>;

    virtual ~CryptoProvider() = default;

    /// Create a new symmetric key and fill it with a new randomly generated value
    /// @param[in] keySize  the size of the key to be generated(in bytes)
    /// @param[in] algId  the identifier of target symmetric crypto algorithm
    /// @param[in] allowedUsageFlags  the flags that define a list of allowed transformations types
    /// in which the target key can be used
    /// @param[in] isSession  the "session" attribute of the target key
    /// @param[in] isExportable  the exportability attribute of the target key
    /// @param[out] coid  the unique identifier of the key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    GenerateSymmetricKey(const size_t keySize,
                         const ara::crypto::CryptoAlgId algId,
                         const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                         const bool isSession,
                         const bool isExportable,
                         ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept = 0;

    /// Create a new private key and fill it with a new randomly generated value
    /// @param[in] keySize  the size of the key to be generated(in bytes)
    /// @param[in] algId  the identifier of target symmetric crypto algorithm
    /// @param[in] allowedUsageFlags  the flags that define a list of allowed transformations types
    /// in which the target key can be used
    /// @param[in] isSession  the "session" attribute of the target key
    /// @param[in] isExportable  the exportability attribute of the target key
    /// @param[out] privKeyId  the ID of the private key
    /// @param[out] pubKeyId  the ID of the public key
    /// @param[out] couid  the COUID of the private and public key
    /// @param[out] privKeySize  the actual size of the private key
    /// @param[out] pubKeySize  the actual size of the public key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    GeneratePrivateKey(const size_t keySize,
                       const ara::crypto::CryptoAlgId algId,
                       const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                       const bool isSession,
                       const bool isExportable,
                       std::uint32_t& privKeyId,
                       std::uint32_t& pubKeyId,
                       ara::crypto::CryptoObjectUid& couid,
                       std::size_t& privKeySize,
                       std::size_t& pubKeySize) noexcept = 0;

    /// Generate a random Secret Seed object of requested algorithm
    /// @param[in] size  the size of the seed to be generated(in bytes)
    /// @param[in] algId  the identifier of target crypto algorithm
    /// @param[in] allowedUsageFlags  the flags that define a list of allowed transformations types
    /// in which the target seed can be used
    /// @param[in] isSession  the "session" attribute of the target key
    /// @param[in] isExportable  the exportability attribute of the target key
    /// @param[out] coid  the unique identifier of the key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    GenerateSeed(const size_t size,
                 const ara::crypto::CryptoAlgId algId,
                 const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                 const bool isSession,
                 const bool isExportable,
                 ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept = 0;

    /// Construct a Signature object from the provided provided components of a digital
    /// signature/MAC or authenticated encryption (AE/AEAD)
    /// @param[in] in  the signature value
    /// @param[in] signAlg  the algorithm ID of the signature
    /// @param[out] outId  the ID of the signature object
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc GenerateSignature(const ara::crypto::ReadOnlyMemRegion in,
                                                      const ara::crypto::CryptoAlgId signAlg,
                                                      std::uint32_t& outId) noexcept = 0;

    /// Construct a Signature object from the provided components of a hash digest
    /// @param[in] algId  the hash algorithm ID
    /// @param[in] value  the hash value
    /// @param[out] coid  the unique identifier of the created Signature object
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    CreateHashDigest(const ara::crypto::CryptoAlgId algId,
                     const ara::crypto::ReadOnlyMemRegion value,
                     ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept = 0;

    /// Allocate a Volatile Trusted Container
    /// @param[in] capacity  capacity of the created container
    /// @param[out] handle  the IOInterface handle
    /// @param[out] version  the IOInterface version
    /// @returns a Result which contains an error if the operation failed or an empty value on
    /// success
    virtual ara::core::Result<void>
    AllocVolatileContainer(const std::size_t capacity,
                           ara::crypto::IOIHandle& handle,
                           ara::crypto::IOIVersion& version) const noexcept = 0;

    /// Load any crypto object from the IOInterface provided
    /// @param[in] handle  the IOInterface handle
    /// @param[in] version  the IOInterface version
    /// @param[in] coHandle  the cached CryptoObject handle of the IOInterface
    /// @param[in] expectedType  the expected CryptoObjectType of the object
    /// @param[out] isSession  the "session" attribute of the object
    /// @param[out] isExportable  the exportability attribute of the object
    /// @param[out] contentProps  the KeySlotContentProps of the object
    /// @param[out] instanceHandle  the cached IOInterface handle
    /// @param[out] pubKeyContentProps  the KeySlotContentProps of the public key, if the loaded
    /// object is a private key
    /// @param[out] hasPublicKey  indicates that the loaded object has a public key
    /// @param[out] pubKeyInstanceHandle  the cached IOInterface handle of the public key
    /// @returns a Result which contains an error if the operation failed or an empty value on
    /// success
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

    /// Import securely serialized object to the given IOInterface
    /// @param[in, out] ioiHandle  the IOInterface handle
    /// @param[in, out] ioiVersion  the IOInterface version
    /// @param[in] expectedType  the expected CryptoObjectType of the object
    /// @param[in] symmetricWrapperCtxId  the unique ID of the SymmetricKeyWrapperCtx
    /// @param[in] data  the buffer which contains the securely serialized object
    /// @param[out] isSession  the "session" attribute of the object
    /// @param[out] isExportable  the exportability attribute of the object
    /// @param[out] contentProps  the KeySlotContentProps of the object
    /// @returns a Result which contains an error if the operation failed or an empty value on
    /// success
    virtual ara::core::Result<void>
    ImportSecuredObject(ara::crypto::IOIHandle& ioiHandle,
                        ara::crypto::IOIVersion& ioiVersion,
                        const ara::crypto::CryptoObjectType expectedObject,
                        const std::uint64_t symmetricWrapperCtxId,
                        const ara::crypto::ReadOnlyMemRegion data,
                        bool& isExportable,
                        bool& isSession,
                        ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept = 0;

    /// Export securely an object directly from an IOInterface (i.e. without an intermediate
    /// creation of a crypto object)
    /// @param[in] ioiHandle  the IOInterface handle
    /// @param[in] ioiVersion  the IOInterface version
    /// @param[in] symmetricWrapperCtxId  the unique ID of the SymmetricKeyWrapperCtx
    /// @param[out] out  the buffer where to store the securely serialized object
    /// @param[in, out] outSize  the size of the output buffer
    /// @param[in] formatId  the format used for serialization of the object
    /// @returns a Result which contains an error if the operation failed or an empty value on
    /// success
    virtual ara::core::Result<void> ExportSecuredObjectFromIOI(
        const ara::crypto::IOIHandle ioiHandle,
        const ara::crypto::IOIVersion ioiVersion,
        const std::uint64_t symmetricWrapperCtxId,
        std::uint8_t* out,
        std::size_t& outSize,
        const ara::crypto::Serializable::FormatId formatId) const noexcept = 0;

    /// Export a crypto object in a secure manner
    /// @param[in] coHandle  the CryptoObject handle
    /// @param[in] symmetricWrapperCtxId  the unique ID of the SymmetricKeyWrapperCtx
    /// @param[out] out  the buffer where to store the securely serialized object
    /// @param[in, out] outSize  the size of the output buffer
    /// @param[in] formatId  the format used for serialization of the object
    /// @returns a Result which contains an error if the operation failed or an empty value on
    /// success
    virtual ara::core::Result<void> ExportSecuredObjectFromCO(
        const ara::crypto::CryptoObjectHandle coHandle,
        const std::uint64_t symmetricWrapperCtxId,
        std::uint8_t* out,
        std::size_t& outSize,
        const ara::crypto::Serializable::FormatId formatId) const noexcept = 0;

    /// Import publicly serialized object to a storage location pointed to by the given IOInterface
    /// @param[in, out] ioi  the IOInterface handle
    /// @param[in] expectedObject  the expected CryptoObjectType of the object
    /// @param[in] data  the buffer which contains the securely serialized object
    /// @param[out] isSession  the "session" attribute of the object
    /// @param[out] isExportable  the exportability attribute of the object
    /// @param[out] contentProps  the KeySlotContentProps of the object
    /// @returns a Result which contains an error if the operation failed or an empty value on
    /// success
    virtual ara::core::Result<void>
    ImportPublicObject(ksp::IOInterfaceHandleType& ioi,
                       const ara::crypto::CryptoObjectType expectedObject,
                       const ara::crypto::ReadOnlyMemRegion data,
                       bool& isSession,
                       bool& isExportable,
                       ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept = 0;

    /// Export publicly an object from a IOInterface
    /// @param[in] ioiHandle  the IOInterface handle
    /// @param[in] formatId  the format used for serialization of the object
    /// @param[out] out  the buffer where to store the securely serialized object
    /// @param[in, out] outSize  the size of the output buffer
    /// @returns a Result which contains an error if the operation failed or an empty value on
    /// success
    virtual ara::core::Result<void>
    ExportPublicObject(const ksp::IOInterfaceHandleType& ioiHandle,
                       const ara::crypto::Serializable::FormatId formatId,
                       std::uint8_t* out,
                       std::size_t& outSize) const noexcept = 0;

    /// Perform the SHE secure key update
    /// @param[in, out] ioiHandle  the IOInterface handle
    /// @param[in, out] ioiVersion  the IOInterface version
    /// @param[in] symmetricWrapperCtxId  the unique ID of the SymmetricKeyWrapperCtx
    /// @param[out] isSession  the "session" attribute of the object
    /// @param[out] isExportable  the exportability attribute of the object
    /// @param[in] data  the buffer which contains M1|M2|M3
    /// @param[out] contentProps  the KeySlotContentProps of the object
    /// @param[in] out  the buffer where to store M4|M5
    /// @param[in, out] outSize  the size of the out buffer
    /// @returns a Result which contains an error if the operation failed or an empty value on
    /// success
    virtual ara::core::Result<void> SHELoadKey(ara::crypto::IOIHandle& ioiHandle,
                                               ara::crypto::IOIVersion& ioiVersion,
                                               const std::uint64_t symmetricWrapperCtxId,
                                               bool& isExportable,
                                               bool& isSession,
                                               const ara::crypto::ReadOnlyMemRegion data,
                                               ara::crypto::keys::KeySlotContentProps& contentProps,
                                               std::uint8_t* out,
                                               std::size_t& outSize) const noexcept = 0;

    /// @brief check if the instantiated Crypto Provider supports a default RNG or not for
    /// kAlgIdDefault.
    /// @returns @c True if successful
    virtual ara::core::Result<bool> IsDefaultRngSupported() const noexcept = 0;

    /// @brief Retrieve the hardware ID
    /// @param in Input needed by the provider to perform the operation
    /// @param out Output parameter to retrieve the information
    virtual ara::core::Result<std::size_t>
    GetProviderId(ara::crypto::ReadOnlyMemRegion in,
                  ara::crypto::ReadWriteMemRegion out) const noexcept = 0;

    /// @brief Exports the required information in the expected format
    /// @param objId The Id of the requested object
    /// @param formatId The expected format
    /// @param out Output parameter to retrieve the information
    virtual ara::core::Result<std::size_t>
    ExportPublicly(std::uint32_t objId,
                   ara::crypto::Serializable::FormatId formatId,
                   ara::crypto::ReadWriteMemRegion out) const noexcept = 0;
};
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
