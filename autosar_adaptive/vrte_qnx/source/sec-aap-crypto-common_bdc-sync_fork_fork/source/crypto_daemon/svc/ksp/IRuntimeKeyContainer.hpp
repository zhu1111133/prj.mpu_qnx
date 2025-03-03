//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2017-2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef IRUNTIMEKEYCONTAINER_HPP
#define IRUNTIMEKEYCONTAINER_HPP

#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"

#include "ksp/IKeyStorageProvider.hpp"
#include "ksp/KeyStorageProviderHandles.hpp"
#include "util/CommonConstants.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{

// This interface is added, just for dependency injection during testing.
// It's not meant to have variants.
class IRuntimeKeyContainer
{
public:
    using Sptr = std::shared_ptr<IRuntimeKeyContainer>;

    virtual ~IRuntimeKeyContainer() = default;

    // Insert existing elements
    virtual ara::core::Result<ResourceId>
        Insert(const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
           const std::uint8_t* keyData,
           size_t keyDataSize,
           bool isReadOnly) = 0;

    virtual ara::core::Result<ResourceId>
        DuplicateElement(ResourceId resourceId, bool isReadOnly) = 0;

    // Find key material (Only RO elements) ..
    virtual ara::core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>
        GetData(ResourceId resourceId) const = 0;

    virtual ara::core::Result<ResourceId>
        FindPublicKey(ResourceId privKeyResourceId) const = 0;

    // Allocate empty RW element ..
    // materialInfo determines the runtime handler for the resource created
    virtual ara::core::Result<ResourceId>
        AllocateElement(
            const ksp::IKeyStorageProvider::CryptoObjectContainerProps& materialInfo,
            size_t len = 0) = 0;

    // Modify elements (Only RW elements) ..
    virtual ara::core::Result<void>
        SetKeyObjectData(
            ResourceId resourceId,
            const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& props,
            const std::uint8_t* v,
            size_t len) = 0;

    virtual ara::core::Result<void>
        CopyElement(
            ResourceId destResourceId,
            ResourceId srcResourceId) = 0;

    virtual ara::core::Result<void> Clear(ResourceId resourceId) = 0;

    // RW / RO state handling ..
    virtual ara::core::Result<void> MarkElementReadOnly(ResourceId resourceId) = 0;
    virtual ara::core::Result<bool> IsElementReadOnly(ResourceId resourceId) const = 0;

    // Management operations ..
    virtual ara::core::Result<void> IncrementRefCount(ResourceId resourceId) = 0;
    virtual ara::core::Result<void> DecrementRefCount(ResourceId resourceId) = 0;
    virtual ara::core::Result<std::size_t> GetPayloadCapacity(ResourceId resourceId) const = 0;

    // New ..
    virtual ara::core::Result<bool> IsElementEmpty(ResourceId resourceId) const = 0;
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
        GetContentProps(ResourceId resourceId) const = 0;

    // Exports the data in secured way as defined by the runtime handler of the object
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
        GetExportData(ResourceId resourceId) = 0;

    // Exports the plain text data if possible for the crypto object stored
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
        GetPlainTextData(ResourceId resourceId) = 0;

    // Imports the data in the seecured way as defined by the runtimee handler
    virtual ara::core::Result<void>
        ImportData(ResourceId resourceId, ksp::IKeyStorageProvider::CryptoObject importData) = 0;

    // API returns the crypto object type which contains both properties and data stored in
    // container
    virtual ara::core::Result<const ksp::IKeyStorageProvider::CryptoObject>
        GetCryptoObject(ResourceId resourceId) const = 0;

    // keeping the RAM size related configuration inside RAM Container class.
    // TODO: A pooling mechanism can be thought of to ensure functional safety
    static constexpr size_t MAX_KEY_SIZE{api::utils::kMaxCryptoObjectCapacity};
};

} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
