#include "RamKeyContainer.hpp"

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
    std::lock_guard<std::recursive_mutex> lock(m_mutex);
    auto id = AllocateElement(keyDataSize);
    if (!id)
    {
        CLOG_ERROR("Allocate failed");
        return id;
    }
    auto res = SetValue(*id, keyData, keyDataSize);
    if (!res)
    {
        CLOG_ERROR("SetValue failed");
        return ara::core::Result<ResourceId>::FromError(res.Error());
    }
    res = SetContentProps(*id, contentProps);
    if (!res)
    {
        CLOG_ERROR("SetContentProps failed");
        return ara::core::Result<ResourceId>::FromError(res.Error());
    }
    if (isReadOnly)
    {
        res = MarkElementReadOnly(*id);
        if (!res)
        {
            CLOG_ERROR("MarkElementReadOnly failed");
            return ara::core::Result<ResourceId>::FromError(res.Error());
        }
    }
    return *id;
}

ara::core::Result<ResourceId> RamKeyContainer::DuplicateElement(ResourceId resourceId,
                                                                bool isReadOnly)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %u", resourceId);
        return ara::core::Result<ResourceId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    return Insert(iter->second.contentProps,
                  static_cast<const std::uint8_t*>(iter->second.data),
                  iter->second.size,
                  isReadOnly);
}

ara::core::Result<const CryptoMaterialDataType>
RamKeyContainer::GetData(ResourceId resourceId) const
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %u", resourceId);
        return ara::core::Result<const CryptoMaterialDataType>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
    auto& resource = iter->second;

    if (!resource.readOnly)
    {
        CLOG_ERROR("Resource is still being written upon. ResourceId: %u", resourceId);
        return ara::core::Result<const CryptoMaterialDataType>::FromError(
            ara::crypto::CryptoErrc::kBusyResource);
    }

    CryptoMaterialDataType ret(static_cast<uint8_t*>(resource.data), resource.size);
    return ara::core::Result<const CryptoMaterialDataType>::FromValue(ret);
}

ara::core::Result<ResourceId> RamKeyContainer::FindPublicKey(ResourceId privKeyResourceId) const
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto iterPrivKey = m_ResourceTable.find(privKeyResourceId);
    if (iterPrivKey == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %u", privKeyResourceId);
        return ara::core::Result<ResourceId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    if (iterPrivKey->second.contentProps.mObjectType != ara::crypto::CryptoObjectType::kPrivateKey)
    {
        CLOG_ERROR("The resource Id do not correspond to a Private key: %u", privKeyResourceId);
        return ara::core::Result<ResourceId>::FromError(ara::crypto::CryptoErrc::kBadObjectType);
    }

    auto it = find_if(m_ResourceTable.begin(), m_ResourceTable.end(), [&](const auto& pair) {
        if (pair.first == privKeyResourceId)
            return false;
        return iterPrivKey->second.contentProps.mObjectUid == pair.second.contentProps.mObjectUid;
    });

    if (it == m_ResourceTable.end())
    {
        return ara::core::Result<ResourceId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    CLOG_INFO("Resource id found: %u", it->first);

    if (it->second.contentProps.mObjectType != ara::crypto::CryptoObjectType::kPublicKey)
    {
        CLOG_ERROR("The resource Id found  do not correspond to a Public Key: %u", it->first);
        return ara::core::Result<ResourceId>::FromError(ara::crypto::CryptoErrc::kBadObjectType);
    }

    CLOG_INFO("mObjectUid of Public Key: %lu %lu %lu",
              it->second.contentProps.mObjectUid.mGeneratorUid.mQwordMs,
              it->second.contentProps.mObjectUid.mGeneratorUid.mQwordMs,
              it->second.contentProps.mObjectUid.mVersionStamp);
    CLOG_INFO("mObjectUid of Private Key: %lu %lu %lu",
              iterPrivKey->second.contentProps.mObjectUid.mGeneratorUid.mQwordMs,
              iterPrivKey->second.contentProps.mObjectUid.mGeneratorUid.mQwordMs,
              iterPrivKey->second.contentProps.mObjectUid.mVersionStamp);

    return ara::core::Result<ResourceId>::FromValue(it->first);
}

ara::core::Result<ResourceId> RamKeyContainer::AllocateElement(size_t len)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    if (len > MAX_KEY_SIZE)
    {
        CLOG_ERROR("Cannot allocate ram container with size: %zu", len);
        return ara::core::Result<ResourceId>::FromError(
            ara::crypto::CryptoErrc::kInsufficientCapacity);
    }

    auto newHandle = getNextFreeHandle();
    if (newHandle != 0)
    {
        CLOG_INFO("Allocating new element with id: %u", newHandle);

        // creating a resource table entry
        ResourceTableRowType row{};
        row.refCount = 1;
        row.readOnly = false;
        row.contentProps = {};

        // allocating buffer for data
        // TODO: When memory pool is implemented, allocation can happen for the given 'len'
        row.data = m_pMemoryManager->allocateMemory(len);
        if (nullptr == row.data)
        {
            CLOG_ERROR("Error in Allocating memory for Crypto Object");
            row.data = nullptr;
            row.size = 0;
            return ara::core::Result<ResourceId>::FromError(
                ara::crypto::CryptoErrc::kInsufficientResource);
        }

        memset(row.data, 0, len);
        row.size = len;
        m_ResourceTable.insert(std::pair<ResourceId, ResourceTableRowType>(newHandle, row));

        return ara::core::Result<ResourceId>::FromValue(newHandle);
    }

    return ara::core::Result<ResourceId>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
}

auto RamKeyContainer::getNextFreeHandle() -> ResourceId
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    if (m_runningResourceIdCounter < MAX_ALLOWED_HANDLEID)
    {
        m_runningResourceIdCounter += 1;
        return m_runningResourceIdCounter;
    }
    else
    {
        // TODO: This theoretically can happen.
        // In that case we need to find an free one. And that will cost time.
        // How realistic is it that this will overflow (uint32_t)?
        CLOG_ERROR("Overflow of ressourceHandle");
        return 0;
    }
}

ara::core::Result<void>
RamKeyContainer::SetValue(ResourceId resourceId, const std::uint8_t* v, size_t len)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);
    // get entry in resource table
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %d\n", resourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    auto& resource = iter->second;

    // FIXME: temp workaround to support DN usecases, real impl needed
    // if( resource.readOnly )
    // {
    //     CLOG_ERROR( "Resource is readonly with id: %d\n", resourceId );
    //     return ara::core::Result<void>::FromError( ara::crypto::CryptoErrc::kUsageViolation );
    // }

    // checking if sufficient memory allocated for key material
    if (resource.data == nullptr || resource.size == 0)
    {
        CLOG_ERROR("No allocated memory for ResourceId: %d\n", resourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    if (len > resource.size)
    {
        CLOG_ERROR("Insufficient allocated memory for ResourceId: %d\n", resourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
    }

    // load the crypto object
    memcpy(resource.data, v, len);
    resource.size = len;

    // return success
    CLOG_INFO("Data is loaded into ram container with ResourceId=%d", resourceId);
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> RamKeyContainer::PopulateFromKeySlot(
    ResourceId resourceId,
    KeySlotIdType keySlotId,
    IKeyStorageProvider::CryptoMaterialContentPropertiesType& propsToBeSet)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    // get entry in resource table
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %d\n", resourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    auto& resource = iter->second;

    // FIXME: temp workaround to support DN usecases, real impl needed
    // if( resource.readOnly )
    // {
    //     CLOG_ERROR( "Resource is readonly with id: %d\n", resourceId );
    //     return ara::core::Result<void>::FromError( ara::crypto::CryptoErrc::kUsageViolation );
    // }

    propsToBeSet.mIsSession = false;

    // TODO: mIsExportable -> May needs to be populate based on both protoProps and content.
    // Exportable will afaik. be added in the AllowedUsageFlags
    // propsToBeSet.mIsExportable = false;

    resource.contentProps = propsToBeSet;

    // checking if sufficient memory allocated for key material
    if (resource.data == nullptr || resource.size == 0)
    {
        CLOG_ERROR("No allocated memory for ResourceId: %d\n", resourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    // load the crypto object
    auto len = resource.size;
    auto loaded = m_keyMConfig.getKeyMaterial(keySlotId, static_cast<uint8_t*>(resource.data), len);
    if (!loaded.HasValue())
    {
        CLOG_ERROR("config getKeyMaterial failed: %s", loaded.Error().Message().data());
        m_pMemoryManager->freeMemory(resource.data);
        resource.data = nullptr;
        resource.size = 0;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    resource.size = len;

    // return success
    CLOG_INFO("Contents from KeySlotId=%d is loaded into ram container with ResourceId=%d",
              keySlotId,
              resourceId);

    return {};
}

ara::core::Result<void> RamKeyContainer::SetContentProps(ResourceId resourceId,
                                                         const CryptoMaterialContentProps& props)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);
    // get entry in resource table
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %u", resourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    auto& resource = iter->second;

    if (!resource.readOnly)
    {
        resource.contentProps = props;
    }
    else
    {
        // FIXME: temp workaround to support DN usecases, real impl needed
        resource.contentProps = props;

        // CLOG_ERROR( "Resource is readonly with id: %u", resourceId );
        // return ara::core::Result<void>::FromError( ara::crypto::CryptoErrc::kUsageViolation );
    }

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> RamKeyContainer::CopyElement(ResourceId destResourceId,
                                                     ResourceId srcResourceId)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto destItr = m_ResourceTable.find(destResourceId);
    if (destItr == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find dest entry in ResourceTable with id: %u", destResourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    auto srcItr = m_ResourceTable.find(srcResourceId);
    if (srcItr == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find src entry in ResourceTable with id: %u", srcResourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    if (srcItr->second.contentProps.mObjectSize > destItr->second.size)
    {
        CLOG_ERROR(
            "Attempt to copyElement to destintation with insufficient capacity. SrcId: %u to "
            "DestId: %u",
            srcResourceId,
            destResourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientCapacity);
    }

    if (destItr->second.readOnly)
    {
        CLOG_ERROR("Attempt to copyElement to readOnly element with DestId: %u", destResourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    memcpy(destItr->second.data, srcItr->second.data, srcItr->second.contentProps.mObjectSize);
    destItr->second.contentProps = srcItr->second.contentProps;

    return {};
}

ara::core::Result<void> RamKeyContainer::Clear(ResourceId resourceId)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %u", resourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    if (iter->second.readOnly)
    {
        CLOG_ERROR("The resource is read only and cannot be cleared: %u", resourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kContentRestrictions);
    }

    CLOG_INFO("Clearing the ram table entry: %u", resourceId);
    memset(iter->second.data, 0, iter->second.size);
    iter->second.contentProps = {};
    iter->second.contentProps.mObjectSize = 0;
    iter->second.contentProps.mObjectType = ara::crypto::CryptoObjectType::kUndefined;

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> RamKeyContainer::MarkElementReadOnly(ResourceId resourceId)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %u", resourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    iter->second.readOnly = true;

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<bool> RamKeyContainer::IsElementReadOnly(ResourceId resourceId) const
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto IsReadOnlyRet = ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %u", resourceId);
        IsReadOnlyRet.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    else
    {
        IsReadOnlyRet.EmplaceValue(iter->second.readOnly);
    }

    return IsReadOnlyRet;
}

ara::core::Result<void> RamKeyContainer::IncrementRefCount(ResourceId resourceId)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %u", resourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    else
    {
        CLOG_INFO("IncrementRefCount called on id: %u", resourceId);
        auto& refCount = iter->second.refCount;
        refCount = refCount + 1;
        return ara::core::Result<void>::FromValue();
    }
}

ara::core::Result<void> RamKeyContainer::DecrementRefCount(ResourceId resourceId)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto ret = ara::core::Result<void>::FromValue();

    CLOG_INFO("DecremmentRefCount called on id: %u", resourceId);

    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %u", resourceId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    auto& refCount = iter->second.refCount;

    if (refCount > 0)
    {
        refCount--;
        if (refCount == 0)
        {
            CLOG_INFO("Deleting entry from ram table id: %u", resourceId);
            memset(iter->second.data, 0, iter->second.size);
            m_pMemoryManager->freeMemory(iter->second.data);
            m_ResourceTable.erase(iter);
        }
    }
    else
    {
        CLOG_ERROR("Invalid reference to RamKeyContainer");
        ret = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
    }

    CLOG_INFO("DecrementRefCount called. Num of elements still remaining: %zu",
              m_ResourceTable.size());

    return ret;
}

ara::core::Result<std::size_t> RamKeyContainer::GetPayloadCapacity(ResourceId resourceId) const
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %u", resourceId);
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }
    auto& resource = iter->second;

    if (resource.data == nullptr)
    {
        return ara::core::Result<std::size_t>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    return ara::core::Result<std::size_t>::FromValue(resource.size);
}

ara::core::Result<bool> RamKeyContainer::IsElementEmpty(ResourceId resourceId) const
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto IsEmptyElementRet =
        ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %u", resourceId);
        IsEmptyElementRet.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    else
    {
        auto& resource = iter->second;
        // checking if  key material is empty
        if (resource.data == nullptr || resource.size == 0 ||
            resource.contentProps.mObjectSize == 0)
        {
            CLOG_INFO("Key Material is empty for ResourceId: %d\n", resourceId);
            IsEmptyElementRet.EmplaceValue(true);
        }
        else
        {
            IsEmptyElementRet.EmplaceValue(false);
        }
    }

    return IsEmptyElementRet;
}

ara::core::Result<CryptoMaterialContentProps>
RamKeyContainer::GetContentProps(ResourceId resourceId) const
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        CLOG_ERROR("Unable to find entry in ResourceTable with id: %u", resourceId);
        return ara::core::Result<CryptoMaterialContentProps>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    return iter->second.contentProps;
}

} // namespace keystore
} // namespace crypto
} // namespace svc
