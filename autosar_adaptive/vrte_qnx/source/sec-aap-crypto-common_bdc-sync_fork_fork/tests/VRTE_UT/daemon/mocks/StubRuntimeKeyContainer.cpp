#include "ksp/RuntimeKeyContainer.hpp"

#include <cstring>

#include "ara/crypto/common/crypto_error_domain.h"

#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
RuntimeKeyContainer::RuntimeKeyContainer(IDeploymentManager::Sptr deploymentManager):
    m_pDeploymentManager(deploymentManager)
{
}

RuntimeKeyContainer::~RuntimeKeyContainer()
{
}

ara::core::Result<ResourceId>
RuntimeKeyContainer::Insert(const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                            const std::uint8_t* keyData,
                            size_t keyDataSize,
                            bool isReadOnly)
{
    return 0;
}

ara::core::Result<ResourceId> RuntimeKeyContainer::DuplicateElement(ResourceId resourceId,
                                                                    bool isReadOnly)
{
    return 0;
}

ara::core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>
RuntimeKeyContainer::GetData(ResourceId resourceId) const
{
    return ara::core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromValue();
}

ara::core::Result<ResourceId> RuntimeKeyContainer::FindPublicKey(ResourceId privKeyResourceId) const
{
    return ara::core::Result<ResourceId>::FromValue();
}

ara::core::Result<ResourceId>
RuntimeKeyContainer::AllocateElement(const IKeyStorageProvider::CryptoObjectContainerProps& props,
                                     size_t len)
{
    return ara::core::Result<ResourceId>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
}

auto RuntimeKeyContainer::getNextFreeHandle() -> ResourceId
{
    return 0;
}

ara::core::Result<void>
RuntimeKeyContainer::SetKeyObjectData(ResourceId resourceId,
    const IKeyStorageProvider::CryptoMaterialContentPropertiesType& props,
    const std::uint8_t* v, size_t len)
{
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> RuntimeKeyContainer::CopyElement(ResourceId destResourceId,
                                                         ResourceId srcResourceId)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<void> RuntimeKeyContainer::Clear(ResourceId resourceId)
{
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> RuntimeKeyContainer::MarkElementReadOnly(ResourceId resourceId)
{
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<bool> RuntimeKeyContainer::IsElementReadOnly(ResourceId resourceId) const
{
    return false;
}

ara::core::Result<void> RuntimeKeyContainer::IncrementRefCount(ResourceId resourceId)
{
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> RuntimeKeyContainer::DecrementRefCount(ResourceId resourceId)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<std::size_t> RuntimeKeyContainer::GetPayloadCapacity(ResourceId resourceId) const
{
    return ara::core::Result<std::size_t>::FromValue();
}

ara::core::Result<bool> RuntimeKeyContainer::IsElementEmpty(ResourceId resourceId) const
{
    return false;
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
RuntimeKeyContainer::GetContentProps(ResourceId resourceId) const
{
    return ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType{};
}

ara::core::Result<const ksp::IKeyStorageProvider::CryptoObject>
RuntimeKeyContainer::GetCryptoObject(ResourceId resourceId) const
{
    return ara::core::Result<const ksp::IKeyStorageProvider::CryptoObject>::FromValue();
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
RuntimeKeyContainer::GetExportData(ResourceId resourceId)
{
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue();
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
RuntimeKeyContainer::GetPlainTextData(ResourceId resourceId)
{
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue();
}

ara::core::Result<void>
RuntimeKeyContainer::ImportData(ResourceId resourceId,
                                ksp::IKeyStorageProvider::CryptoObject importData)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

} // namespace ksp
} // namespace crypto
} // namespace svc
