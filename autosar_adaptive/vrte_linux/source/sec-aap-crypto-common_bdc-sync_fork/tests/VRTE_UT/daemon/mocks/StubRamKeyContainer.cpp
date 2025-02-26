#include "ksp/RamKeyContainer.hpp"

#include <cstring>

#include "ara/crypto/common/crypto_error_domain.h"

#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace keystore
{
RamKeyContainer::RamKeyContainer(std::shared_ptr<IMemoryManager> pMemoryManager):
    m_pMemoryManager(pMemoryManager),
    m_keyMConfig(config::GetInstance())
{
}

RamKeyContainer::~RamKeyContainer()
{
}

bool RamKeyContainer::init()
{
    return false;
}

ara::core::Result<ResourceId>
RamKeyContainer::Insert(const CryptoMaterialContentProps& contentProps,
                        const std::uint8_t* keyData,
                        size_t keyDataSize,
                        bool isReadOnly)
{
    return 0;
}

ara::core::Result<ResourceId> RamKeyContainer::DuplicateElement(ResourceId resourceId,
                                                                bool isReadOnly)
{
    return 0;
}

ara::core::Result<const CryptoMaterialDataType>
RamKeyContainer::GetData(ResourceId resourceId) const
{
    return ara::core::Result<const CryptoMaterialDataType>::FromValue();
}

ara::core::Result<ResourceId> RamKeyContainer::FindPublicKey(ResourceId privKeyResourceId) const
{
    return ara::core::Result<ResourceId>::FromValue();
}

ara::core::Result<ResourceId> RamKeyContainer::AllocateElement(size_t len)
{
    return ara::core::Result<ResourceId>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
}

auto RamKeyContainer::getNextFreeHandle() -> ResourceId
{
    return 0;
}

ara::core::Result<void>
RamKeyContainer::SetValue(ResourceId resourceId, const std::uint8_t* v, size_t len)
{
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> RamKeyContainer::PopulateFromKeySlot(
    ResourceId resourceId,
    KeySlotIdType keySlotId,
    IKeyStorageProvider::CryptoMaterialContentPropertiesType& propsToBeSet)
{
    return {};
}

ara::core::Result<void> RamKeyContainer::SetContentProps(ResourceId resourceId,
                                                         const CryptoMaterialContentProps& props)
{
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> RamKeyContainer::CopyElement(ResourceId destResourceId,
                                                     ResourceId srcResourceId)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<void> RamKeyContainer::Clear(ResourceId resourceId)
{
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> RamKeyContainer::MarkElementReadOnly(ResourceId resourceId)
{
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<bool> RamKeyContainer::IsElementReadOnly(ResourceId resourceId) const
{
    return false;
}

ara::core::Result<void> RamKeyContainer::IncrementRefCount(ResourceId resourceId)
{
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> RamKeyContainer::DecrementRefCount(ResourceId resourceId)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<std::size_t> RamKeyContainer::GetPayloadCapacity(ResourceId resourceId) const
{
    return ara::core::Result<std::size_t>::FromValue();
}

ara::core::Result<bool> RamKeyContainer::IsElementEmpty(ResourceId resourceId) const
{
    return false;
}

ara::core::Result<CryptoMaterialContentProps>
RamKeyContainer::GetContentProps(ResourceId resourceId) const
{
    return CryptoMaterialContentProps{};
}

} // namespace keystore
} // namespace crypto
} // namespace svc
