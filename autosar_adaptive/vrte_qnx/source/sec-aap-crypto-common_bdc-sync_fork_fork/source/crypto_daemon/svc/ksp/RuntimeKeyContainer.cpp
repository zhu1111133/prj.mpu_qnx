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

#include "RuntimeKeyContainer.hpp"
#include "util/CryptoLog.hpp"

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

RuntimeKeyContainer::~RuntimeKeyContainer() = default;
ara::core::Result<ResourceId>
RuntimeKeyContainer::Insert(const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                            const std::uint8_t* keyData,
                            size_t keyDataSize,
                            bool isReadOnly)
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto id = AllocateElement(contentProps.ContainerProps, keyDataSize);
    if (!id)
    {
        LOG_ERROR << "Allocate failed";
        return id;
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto res = SetKeyObjectData(*id, contentProps, keyData, keyDataSize);
    if (!res)
    {
        DecrementRefCount(*id);
        LOG_ERROR << "SetKeyObjectData failed";
        return ara::core::Result<ResourceId>::FromError(res.Error());
    }

    if (isReadOnly)
    {
        res = MarkElementReadOnly(*id);
        if (!res)
        {
            DecrementRefCount(*id);
            LOG_ERROR << "MarkElementReadOnly failed";
            return ara::core::Result<ResourceId>::FromError(res.Error());
        }
    }
    return id;
}

ara::core::Result<ResourceId> RuntimeKeyContainer::DuplicateElement(ResourceId resourceId,
                                                                    bool isReadOnly)
{
    if (resourceId == 0U)
    {
        LOG_INFO << "resourceId" << resourceId << "is not valid";
        return ara::core::Result<ResourceId>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id:" << resourceId;
        return ara::core::Result<ResourceId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    if (iter->second.dataHandler == nullptr)
    {
        return ara::core::Result<ResourceId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto newHandle = getNextFreeHandle();
    if (newHandle != 0)
    {
        LOG_INFO << "Allocating new element with id: " << newHandle;

        // creating a resource table entry
        ResourceTableRowType row{};
        row.refCount = 1;
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto duplicateHandler = iter->second.dataHandler->DuplicateRuntimeHandle();
        if (!duplicateHandler.HasValue())
        {
            LOG_ERROR << "Error in duplicating Crypto Object";
            return ara::core::Result<ResourceId>::FromError(duplicateHandler.Error());
        }
        row.dataHandler = duplicateHandler.Value();
        row.readOnly = isReadOnly;
        row.contentProps = iter->second.contentProps;

        LOG_INFO << "HandlePointer = " << row.dataHandler.get();
        m_ResourceTable.insert(std::pair<ResourceId, ResourceTableRowType>(newHandle, row));

        return ara::core::Result<ResourceId>::FromValue(newHandle);
    }

    return ara::core::Result<ResourceId>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
}

ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>
RuntimeKeyContainer::GetData(ResourceId resourceId) const
{
    if (resourceId == 0U)
    {
        LOG_INFO << "resourceId" << resourceId << "is not valid";
        return ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            ara::crypto::CryptoErrc::kInvalidArgument);
    }

    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id:" << resourceId;
        return ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
    
    const svc::crypto::ksp::RuntimeKeyContainer::ResourceTableRowType &resource{iter->second};

    if (!resource.readOnly)
    {
        LOG_ERROR << "Resource is still being written upon. ResourceId:" << resourceId;
        return ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            ara::crypto::CryptoErrc::kBusyResource);
    }

    if (resource.dataHandler == nullptr)
    {
        return ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto rtdata = resource.dataHandler->GetDataFromRuntimeHandle();
    if (!rtdata.HasValue())
    {
        LOG_ERROR << "Cannot obtain the data from the resource. ResourceId: " << resourceId;
        return ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(rtdata.Error());
    }

    LOG_INFO << "RuntimeDataSize = " << rtdata.Value().size();
    // std::cout << "rtdata.front() = " << (int)rtdata.front() << " << rtdata.back() = " <<
    // (int)rtdata.back() << std::endl;
    return ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(rtdata.Value());
}

ara::core::Result<ResourceId> RuntimeKeyContainer::FindPublicKey(ResourceId privKeyResourceId) const
{
    if (privKeyResourceId == 0U)
    {
        LOG_INFO << "resourceId" << privKeyResourceId << "is not valid";
        return ara::core::Result<ResourceId>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iterPrivKey = m_ResourceTable.find(privKeyResourceId);
    if (iterPrivKey == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id:" << privKeyResourceId;
        return ara::core::Result<ResourceId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    if (iterPrivKey->second.contentProps.mObjectType != ara::crypto::CryptoObjectType::kPrivateKey)
    {
        LOG_ERROR << "The resource Id do not correspond to a Private key:" << privKeyResourceId;
        return ara::core::Result<ResourceId>::FromError(ara::crypto::CryptoErrc::kBadObjectType);
    }

    // coverity[autosar_cpp14_a7_1_5_violation] return type for parameters of a generic lambda expression is auto
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
     auto it = find_if(m_ResourceTable.begin(), m_ResourceTable.end(), [&](const auto& pair) {
        if (pair.first == privKeyResourceId)
        {
            return false;
        }
        return iterPrivKey->second.contentProps.mObjectUid == pair.second.contentProps.mObjectUid;
    });

    if (it == m_ResourceTable.end())
    {
        return ara::core::Result<ResourceId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    LOG_DEBUG << "Resource id found:" << it->first;

    if (it->second.contentProps.mObjectType != ara::crypto::CryptoObjectType::kPublicKey)
    {
        LOG_ERROR << "The resource Id found does not correspond to a Public Key:" << it->first;
        return ara::core::Result<ResourceId>::FromError(ara::crypto::CryptoErrc::kBadObjectType);
    }

    LOG_DEBUG << "mObjectUid of Public Key:"
              << it->second.contentProps.mObjectUid.mGeneratorUid.mQwordMs
              << it->second.contentProps.mObjectUid.mGeneratorUid.mQwordMs
              << it->second.contentProps.mObjectUid.mVersionStamp;
    LOG_DEBUG << "mObjectUid of Private Key:"
              << iterPrivKey->second.contentProps.mObjectUid.mGeneratorUid.mQwordMs
              << iterPrivKey->second.contentProps.mObjectUid.mGeneratorUid.mQwordMs
              << iterPrivKey->second.contentProps.mObjectUid.mVersionStamp;

    return ara::core::Result<ResourceId>::FromValue(it->first);
}

ara::core::Result<ResourceId> RuntimeKeyContainer::AllocateElement(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& materialInfo,
    size_t len)
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};

    if (len > MAX_KEY_SIZE)
    {
        LOG_ERROR << "Cannot allocate runtime container with size:" << len;
        return ara::core::Result<ResourceId>::FromError(
            ara::crypto::CryptoErrc::kInsufficientCapacity);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto newHandle = getNextFreeHandle();
    if (newHandle != 0U)
    {
        LOG_INFO << "Allocating new element with id:" << newHandle;

        // creating a resource table entry
        ResourceTableRowType row{};
        row.refCount = 1U;
        row.readOnly = false;
        row.contentProps = {};

        // allocating buffer for data
        // TODO: When memory pool is implemented, allocation can happen for the given 'len'
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto rt_keyManager = m_pDeploymentManager->GetRuntimeKeyDeploymentManager(materialInfo);
        if (!rt_keyManager.HasValue())
        {
            LOG_ERROR << "Error in getting Runtime Key Storage Manager";
            return ara::core::Result<ResourceId>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource);
        }
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto allocateRes = rt_keyManager.Value()->AllocateRuntimeHandle(materialInfo, len);
        if (!allocateRes.HasValue())
        {
            LOG_ERROR << "Error in Allocating memory for Crypto Object";
            return ara::core::Result<ResourceId>::FromError(allocateRes.Error());
        }

        row.contentProps.ContainerProps = materialInfo;
        row.dataHandler = rt_keyManager.Value();
        LOG_INFO << "HandlePointer = " << row.dataHandler.get();
        m_ResourceTable.insert(std::pair<ResourceId, ResourceTableRowType>(newHandle, row));

        return ara::core::Result<ResourceId>::FromValue(newHandle);
    }

    return ara::core::Result<ResourceId>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
}

ResourceId RuntimeKeyContainer::getNextFreeHandle()
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};

    if (!m_freedResourceIds.empty())
    {
        // Get the first freed ID
        ResourceId freeId{m_freedResourceIds.front()};
        // Remove it from the m_freedResourceIds list
        m_freedResourceIds.pop();
        return freeId;
    }

    if (m_runningResourceIdCounter >= MAX_ALLOWED_HANDLEID)
    {
        LOG_ERROR << "Overflow of resource Handle";
        return 0U;
    }
    m_runningResourceIdCounter += 1U;

    return m_runningResourceIdCounter;
}

ara::core::Result<void>
RuntimeKeyContainer::SetKeyObjectData(
    ResourceId resourceId,
    const IKeyStorageProvider::CryptoMaterialContentPropertiesType& props,
    const std::uint8_t* v, std::size_t len)
{
    if (resourceId == 0U)
    {
        LOG_INFO << "resourceId" << resourceId << "is not valid";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    std::lock_guard<std::recursive_mutex> lock{m_mutex};

    // get entry in resource table
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id:" << resourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    svc::crypto::ksp::RuntimeKeyContainer::ResourceTableRowType &resource {iter->second};

    if (resource.readOnly)
    {
        LOG_ERROR << "Resource is readonly with id:" << resourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUsageViolation);
    }

    // The reminder of SetContentProps
    resource.contentProps = props;
    
    // checking if sufficient memory allocated for key material
    if (resource.dataHandler == nullptr)
    {
        LOG_ERROR << "No allocated memory for ResourceId:" << resourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto containerInfo = resource.dataHandler->GetContainerInfo();
    if (!containerInfo.HasValue())
    {
        LOG_ERROR << "Error getting the container info from data handler";
        return ara::core::Result<void>::FromError(containerInfo.Error());
    }

    ksp::IKeyStorageProvider::CryptoObjectContainerProps targetProps{
             containerInfo.Value()};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto isContentCompatible = m_pDeploymentManager->CheckCryptoDeploymentCompatibility(
        resource.contentProps.ContainerProps,
        targetProps);

    if (!isContentCompatible.HasValue())
    {
        LOG_ERROR << "Error getting the compatibility info for Resource";
        return ara::core::Result<void>::FromError(isContentCompatible.Error());
    }

    if (!isContentCompatible.Value())
    {
        LOG_ERROR << "Content incompatible for the given Resource container: " << resourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
    }

    deployment::IRuntimeObject::RuntimeObjectType rtdata{};
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive - cannot avoid pointer arithmetic
   // rtdata.Data.assign(v, v + len);
	rtdata.Data.insert(rtdata.Data.end(), v, v + len); //SEM: Changed from assign()
    rtdata.Props = resource.contentProps;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto setDataRes = resource.dataHandler->SetDataInRuntimeHandle(rtdata);
    if (!setDataRes.HasValue())
    {
        LOG_ERROR << "Failed to set data in ResourceId: " << resourceId << "\n";
        return ara::core::Result<void>::FromError(setDataRes.Error());
    }

    // return success
    LOG_DEBUG << "Data is loaded into runtime container with ResourceId =" << resourceId;

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> RuntimeKeyContainer::CopyElement(ResourceId destResourceId,
                                                         ResourceId srcResourceId)
{
    if (destResourceId == 0U)
    {
        LOG_INFO << "destResourceId" << destResourceId << "is not valid";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }
    if (srcResourceId == 0U)
    {
        LOG_INFO << "srcResourceId" << srcResourceId << "is not valid";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto destItr = m_ResourceTable.find(destResourceId);
    if (destItr == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find dest entry in ResourceTable with id:" << destResourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto srcItr = m_ResourceTable.find(srcResourceId);
    if (srcItr == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find src entry in ResourceTable with id:" << srcResourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    if (destItr->second.readOnly)
    {
        LOG_ERROR << "Attempt to copyElement to readOnly element with DestId:" << destResourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    if ((srcItr->second.dataHandler == nullptr) || (destItr->second.dataHandler == nullptr))
    {
        LOG_ERROR << "Source or destination element is unreserved element";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    ksp::IKeyStorageProvider::CryptoObjectContainerProps fromProps{}, toProps{};

    fromProps = srcItr->second.contentProps.ContainerProps;
    toProps = destItr->second.dataHandler->GetContainerInfo().Value();
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto isContentCompatible =
        m_pDeploymentManager->CheckCryptoDeploymentCompatibility(fromProps, toProps);
    if (!isContentCompatible.HasValue())
    {
        LOG_ERROR << "Error getting the compatibility info for Resource";
        return ara::core::Result<void>::FromError(isContentCompatible.Error());
    }

    if (!isContentCompatible.Value())
    {
        LOG_ERROR << "Content incompatible for the given Resource container: " << destResourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUsageViolation);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto copyRes = destItr->second.dataHandler->CopyFromRuntimeHandle(srcItr->second.dataHandler,
                                                                      srcItr->second.contentProps);
    if (!copyRes.HasValue())
    {
        LOG_ERROR << "Container cannot be copied to the destination container: " << destResourceId;
        return ara::core::Result<void>::FromError(copyRes.Error());
    }

    destItr->second.contentProps = srcItr->second.contentProps;
    LOG_INFO << "Source HandlePointer = " << srcItr->second.dataHandler.get();
    LOG_INFO << "Destination HandlePointer = " << destItr->second.dataHandler.get();
    return {};
}

ara::core::Result<void> RuntimeKeyContainer::Clear(ResourceId resourceId)
{
    if (resourceId == 0U)
    {
        LOG_INFO << "resourceId" << resourceId << "is not valid";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id:" << resourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    if (iter->second.readOnly)
    {
        LOG_ERROR << "The resource is read only and cannot be cleared:" << resourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kContentRestrictions);
    }

    LOG_INFO << "Clearing the runtime container table entry:" << resourceId;
    if (iter->second.dataHandler != nullptr)
        iter->second.dataHandler->ClearRuntimeHandle();

    iter->second.contentProps = {};
    iter->second.contentProps.mObjectSize = 0U;
    iter->second.contentProps.mObjectType = ara::crypto::CryptoObjectType::kUndefined;

    return {};
}

ara::core::Result<void> RuntimeKeyContainer::MarkElementReadOnly(ResourceId resourceId)
{
    if (resourceId == 0U)
    {
        LOG_INFO << "resourceId" << resourceId << "is not valid";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id:" << resourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    iter->second.readOnly = true;

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<bool> RuntimeKeyContainer::IsElementReadOnly(ResourceId resourceId) const
{
    if (resourceId == 0U)
    {
        LOG_INFO << "resourceId" << resourceId << "is not valid";
        return ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto isReadOnlyRet = ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id:" << resourceId;
        isReadOnlyRet.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    else
    {
        isReadOnlyRet.EmplaceValue(iter->second.readOnly);
    }

    return isReadOnlyRet;
}

ara::core::Result<void> RuntimeKeyContainer::IncrementRefCount(ResourceId resourceId)
{
    if (resourceId == 0U)
    {
        LOG_INFO << "resourceId" << resourceId << "is not valid";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    const auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id:" << resourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    LOG_DEBUG << "IncrementRefCount called on id:" << resourceId;
    
    std::uint32_t &refCount{iter->second.refCount};
    // coverity[autosar_cpp14_a4_7_1_violation] refCount never stores a value larger than uint32
    refCount = refCount + 1U;

    return {};
}

ara::core::Result<void> RuntimeKeyContainer::DecrementRefCount(ResourceId resourceId)
{
    if (resourceId == 0U)
    {
        LOG_INFO << "resourceId" << resourceId << "is not valid";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ret = ara::core::Result<void>::FromValue();

    LOG_DEBUG << "DecrementRefCount called on id:" << resourceId;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id:" << resourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    
    std::uint32_t &refCount{iter->second.refCount};

    if (refCount > 0U)
    {
        refCount--;
        if (refCount == 0U)
        {
            LOG_INFO << "Deleting entry from runtime container table id:" << resourceId;
            LOG_INFO << "HandlePointer = " << iter->second.dataHandler.get();
            if (iter->second.dataHandler != nullptr)
                iter->second.dataHandler->ClearRuntimeHandle();
            m_ResourceTable.erase(iter);
            // Mark this ResourceId as a free one to be used in further allocation
            m_freedResourceIds.push(resourceId);
        }
    }
    else
    {
        LOG_ERROR << "Invalid reference to RuntimeKeyContainer";
        ret = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
    }

    LOG_DEBUG << "DecrementRefCount called, elem left:" << m_ResourceTable.size();

    return ret;
}

ara::core::Result<std::size_t> RuntimeKeyContainer::GetPayloadCapacity(ResourceId resourceId) const
{
    if (resourceId == 0U)
    {
        LOG_INFO << "resourceId" << resourceId << "is not valid";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id:" << resourceId;
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }
    
    const svc::crypto::ksp::RuntimeKeyContainer::ResourceTableRowType &resource{iter->second};

    if (resource.dataHandler == nullptr)
    {
        return ara::core::Result<std::size_t>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    return ara::core::Result<std::size_t>::FromValue(
        resource.dataHandler->GetCapacityOfRuntimeHandle().Value());
}

ara::core::Result<bool> RuntimeKeyContainer::IsElementEmpty(ResourceId resourceId) const
{
    if (resourceId == 0U)
    {
        LOG_INFO << "resourceId" << resourceId << "is not valid";
        return ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto isEmptyElementRet =
        ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id:" << resourceId;
        isEmptyElementRet.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    else
    {
        
        const svc::crypto::ksp::RuntimeKeyContainer::ResourceTableRowType &resource{iter->second};
        // checking if  key material is empty
        if (resource.dataHandler == nullptr ||
            resource.dataHandler->GetCapacityOfRuntimeHandle().Value() == 0U ||
            resource.contentProps.mObjectSize == 0U)
        {
            LOG_INFO << "Key Material is empty for ResourceId:" << resourceId;
            isEmptyElementRet.EmplaceValue(true);
        }
        else
        {
            isEmptyElementRet.EmplaceValue(false);
        }
    }

    return isEmptyElementRet;
}

ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>
RuntimeKeyContainer::GetContentProps(ResourceId resourceId) const
{
    if (resourceId == 0U)
    {
        LOG_INFO << "resourceId" << resourceId << "is not valid";
        return ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
            ara::crypto::CryptoErrc::kInvalidArgument);
    }

    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id:" << resourceId;
        return ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
    if (iter->second.dataHandler == nullptr)
    {
        return iter->second.contentProps;
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto rtDataInfo = iter->second.dataHandler->GetDataInfo();
    if (!rtDataInfo.HasValue())
    {
        LOG_ERROR << "Cannot obtain the data info from the resource. ResourceId: " << resourceId;
        return iter->second.contentProps;
    }
    else
    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{iter->second.contentProps};
        contentProps.ContainerProps = rtDataInfo.Value();
        return contentProps;
    }
}

ara::core::Result<const IKeyStorageProvider::CryptoObject>
RuntimeKeyContainer::GetCryptoObject(ResourceId resourceId) const
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id: " << resourceId;
        return ara::core::Result<const IKeyStorageProvider::CryptoObject>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
    
    const svc::crypto::ksp::RuntimeKeyContainer::ResourceTableRowType &resource{iter->second};

    if (!resource.readOnly)
    {
        LOG_ERROR << "Resource is still being written upon. ResourceId: " << resourceId;
        return ara::core::Result<const IKeyStorageProvider::CryptoObject>::FromError(
            ara::crypto::CryptoErrc::kBusyResource);
    }

    if (resource.dataHandler == nullptr)
    {
        LOG_ERROR << "No allocated memory for ResourceId: " << resourceId << "\n";
        return ara::core::Result<const IKeyStorageProvider::CryptoObject>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto rtdata = resource.dataHandler->GetDataFromRuntimeHandle();
    if (!rtdata.HasValue())
    {
        LOG_ERROR << "Cannot obtain the data from the resource. ResourceId: " << resourceId;
        return ara::core::Result<const IKeyStorageProvider::CryptoObject>::FromError(
            rtdata.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto rtDataInfo = resource.dataHandler->GetDataInfo();
    if (!rtDataInfo.HasValue())
    {
        LOG_ERROR << "Cannot obtain the data info from the resource. ResourceId: " << resourceId;
        return ara::core::Result<const IKeyStorageProvider::CryptoObject>::FromError(
            rtDataInfo.Error());
    }

    IKeyStorageProvider::CryptoObject retData{};
    retData.Props = resource.contentProps;
    retData.Props.ContainerProps = rtDataInfo.Value();
    retData.Data.assign(rtdata.Value().begin(), rtdata.Value().end());

    return ara::core::Result<const IKeyStorageProvider::CryptoObject>::FromValue(retData);
}

ara::core::Result<void>
RuntimeKeyContainer::ImportData(ResourceId resourceId,
                                IKeyStorageProvider::CryptoObject importData)
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // get entry in resource table
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id: " << resourceId << "\n";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    
    svc::crypto::ksp::RuntimeKeyContainer::ResourceTableRowType &resource{iter->second};

    // This is the reminder of the previous seperate SetContentProps called in the return statement
    if (!resource.readOnly)
    {
        resource.contentProps = importData.Props;
    }
    else
    {
        LOG_ERROR << "Resource is readonly with id: " << resourceId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUsageViolation);
    }

    if (resource.dataHandler == nullptr)
    {
        LOG_ERROR << "No allocated memory for ResourceId: " << resourceId << "\n";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ret = resource.dataHandler->ImportToRuntimeHandle(importData);
    if (!ret.HasValue())
    {
        LOG_ERROR << "Import failed to ResourceId: " << resourceId << "\n";
        return ara::core::Result<void>::FromError(ret.Error());
    }

    return {};
}

ara::core::Result<IKeyStorageProvider::CryptoObject>
RuntimeKeyContainer::GetExportData(ResourceId resourceId)
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id: " << resourceId;
        return ara::core::Result<IKeyStorageProvider::CryptoObject>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
    
    svc::crypto::ksp::RuntimeKeyContainer::ResourceTableRowType &resource{iter->second};

    if (!resource.readOnly)
    {
        LOG_ERROR << "Resource is still being written upon. ResourceId: " << resourceId;
        return ara::core::Result<IKeyStorageProvider::CryptoObject>::FromError(
            ara::crypto::CryptoErrc::kBusyResource);
    }

    if (resource.dataHandler == nullptr)
    {
        LOG_ERROR << "No data handler for ResourceId: " << resourceId << "\n";
        return ara::core::Result<IKeyStorageProvider::CryptoObject>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    IKeyStorageProvider::CryptoObject export_data{};
    export_data.Props = resource.contentProps;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ret = resource.dataHandler->GetExportDataFromRuntimeHandle(export_data);
    if (!ret.HasValue())
    {
        LOG_ERROR << "Export failed to ResourceId: " << resourceId << "\n";
        return ara::core::Result<IKeyStorageProvider::CryptoObject>::FromError(ret.Error());
    }

    return ara::core::Result<IKeyStorageProvider::CryptoObject>::FromValue(export_data);
}

ara::core::Result<IKeyStorageProvider::CryptoObject>
RuntimeKeyContainer::GetPlainTextData(ResourceId resourceId)
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = m_ResourceTable.find(resourceId);
    if (iter == m_ResourceTable.end())
    {
        LOG_ERROR << "Unable to find entry in ResourceTable with id: " << resourceId;
        return ara::core::Result<IKeyStorageProvider::CryptoObject>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
    
    svc::crypto::ksp::RuntimeKeyContainer::ResourceTableRowType &resource{iter->second};

    if (!resource.readOnly)
    {
        LOG_ERROR << "Resource is still being written upon. ResourceId: " << resourceId;
        return ara::core::Result<IKeyStorageProvider::CryptoObject>::FromError(
            ara::crypto::CryptoErrc::kBusyResource);
    }

    if (resource.dataHandler == nullptr)
    {
        LOG_ERROR << "No data handler for ResourceId: " << resourceId << "\n";
        return ara::core::Result<IKeyStorageProvider::CryptoObject>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    IKeyStorageProvider::CryptoObject plaintext_data{};
    plaintext_data.Props = resource.contentProps;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ret = resource.dataHandler->GetPlainTextDataFromRuntimeHandle(plaintext_data);
    if (!ret.HasValue())
    {
        LOG_ERROR << "Export failed to ResourceId: " << resourceId << "\n";
        return ara::core::Result<IKeyStorageProvider::CryptoObject>::FromError(ret.Error());
    }

    return ara::core::Result<IKeyStorageProvider::CryptoObject>::FromValue(plaintext_data);
}

} // namespace ksp
} // namespace crypto
} // namespace svc
