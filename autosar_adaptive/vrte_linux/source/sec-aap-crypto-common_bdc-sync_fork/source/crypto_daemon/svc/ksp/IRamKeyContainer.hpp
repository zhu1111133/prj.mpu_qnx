#ifndef IRAMKEYCONTAINER_HPP
#define IRAMKEYCONTAINER_HPP

#include <memory>

#include <iomanip>
#include <iostream>

#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/span.h"

#include "ara/crypto/common/crypto_error_domain.h"

#include "IKeyStorageProvider.hpp"
#include "KeyStorageProviderHandles.hpp"
#include "util/CommonConstants.hpp"

namespace svc
{
namespace crypto
{
namespace keystore
{
// TODO: Naming of these types
// TODO: why can't I move them inside the interface class?
using CryptoMaterialContentProps = IKeyStorageProvider::CryptoMaterialContentPropertiesType;
using CryptoMaterialDataType = IKeyStorageProvider::CryptoMaterialDataType;

// This interface is added, just for dependency injection during testing.
// It's not meant to have variants.
class IRamKeyContainer
{
public:
    virtual ~IRamKeyContainer() = default;
    // Insert existing elements
    virtual ara::core::Result<ResourceId> Insert(const CryptoMaterialContentProps& contentProps,
                                                 const std::uint8_t* keyData,
                                                 size_t keyDataSize,
                                                 bool isReadOnly) = 0;
    virtual ara::core::Result<ResourceId> DuplicateElement(ResourceId resourceId,
                                                           bool isReadOnly) = 0;

    // Find key material (Only RO elements) ..
    virtual ara::core::Result<const CryptoMaterialDataType>
    GetData(ResourceId resourceId) const = 0;
    virtual ara::core::Result<ResourceId> FindPublicKey(ResourceId privKeyResourceId) const = 0;

    // Allocate empty RW element ..
    virtual ara::core::Result<ResourceId> AllocateElement(size_t len = 0) = 0;

    // Modify elements (Only RW elements) ..
    virtual ara::core::Result<void>
    SetValue(ResourceId resourceId, const std::uint8_t* v, size_t len) = 0;
    // PopulateFromKeySlot() shall be removed in future and use SetValue() in all cases.
    virtual ara::core::Result<void>
    PopulateFromKeySlot(ResourceId resourceId,
                        KeySlotIdType keySlotId,
                        IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps) = 0;
    virtual ara::core::Result<void> SetContentProps(ResourceId resourceId,
                                                    const CryptoMaterialContentProps& props) = 0;
    virtual ara::core::Result<void> CopyElement(ResourceId destResourceId,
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
    virtual ara::core::Result<CryptoMaterialContentProps>
    GetContentProps(ResourceId resourceId) const = 0;

    // keeping the RAM size related configuration inside RAM Container class.
    // TODO: A pooling mechanism can be thought of to ensure functional safety
    static constexpr size_t MAX_KEY_SIZE{api::utils::kMaxCryptoObjectCapacity};
};

} // namespace keystore
} // namespace crypto
} // namespace svc

#endif
