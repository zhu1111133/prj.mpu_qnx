//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "KeySlotManager.hpp"

#include "ara/crypto/common/crypto_error_domain.h"

#include "IKeyStorageProvider.hpp"

#include "CryptoLog.hpp"
#include "util/CryptoLog.hpp"

using ara::crypto::CryptoErrc;

namespace svc
{
namespace crypto
{
namespace ksp
{
KeySlotManager::KeySlotManager(IDeploymentManager::Sptr deploymentManager,
                               IRuntimeKeyContainer::Sptr runtimeContainer):
    m_pDeploymentManager(deploymentManager),
    m_runtimeKeyContainer(runtimeContainer),
    m_keyMConfig(svc::crypto::config::GetInstance())
{
}

// coverity[autosar_cpp14_a7_1_5_violation] A variable of auto return type with trailing return type is auto
auto KeySlotManager::loadKeySlot(const KeySlotId keySlotId)
    -> ara::core::Result<KeySlotId>
{
    // local variables
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ret = ara::core::Result<KeySlotId>::FromError(CryptoErrc::kLogicFault);
    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundKeySlotInTable = m_keySlotTable.find(keySlotId);

    if (foundKeySlotInTable == m_keySlotTable.end())
    {
        // no entry found in key slot table
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto keyHandler = m_pDeploymentManager->GetPersistentKeyDeploymentManager(keySlotId);
        if (!keyHandler.HasValue())
        {
            LOG_ERROR << "Persistent KeyHandler cannot be obtained";
            ret.EmplaceError(keyHandler.Error());
            return ret;
        }

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto insertedElement =
            m_keySlotTable.insert({keySlotId,
                                   {
                                       0U,                 // Version
                                       1U,                 // RefCount
                                       0U,                 // cachedRHandle
                                       false,              // isEmpty
                                       false,              // busy
                                       0U,                 // asscoiatedTransactionId
                                       0U,                 // updateCounter
                                       keyHandler.Value(), // Persistent key handler
                                   }});
        foundKeySlotInTable = insertedElement.first;
    }
    else
    {
        // entry found in key slot table
        incrementRefCount(foundKeySlotInTable->first);
    }
    
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto isKeySlotEmpty =
        foundKeySlotInTable->second.keyHandler->IsKeySlotEmpty(foundKeySlotInTable->first);

    if (isKeySlotEmpty.HasValue() && !isKeySlotEmpty.Value() &&
        foundKeySlotInTable->second.cachedRHandle == 0U)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto cachedKeySlot =
            loadKeyMaterialToRam(keySlotId, foundKeySlotInTable->second.keyHandler);
        if (cachedKeySlot.HasValue())
        {
            foundKeySlotInTable->second.cachedRHandle = cachedKeySlot.Value();
            // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
            auto UpdateCountRet =
                foundKeySlotInTable->second.keyHandler->GetUpdateCounter(keySlotId);
            if (UpdateCountRet.HasValue())
            {
                foundKeySlotInTable->second.updateCounter = UpdateCountRet.Value();
            }
            LOG_INFO << "Cached keyslot content";
        }
    }

    ret.EmplaceValue(keySlotId);

    return ret;
}

// coverity[autosar_cpp14_a7_1_5_violation] A variable of auto return type with trailing return type is auto
auto KeySlotManager::loadKeySlot(const ara::core::InstanceSpecifier& instanceSpec, uid_t peerUid)
    -> ara::core::Result<KeySlotId>
{
    LOG_INFO << "Loading KeySlot with specifier: " << instanceSpec.ToString().data();
    // local variables
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ret = ara::core::Result<KeySlotId>::FromError(CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotId = m_keyMConfig.getKeySlotId(instanceSpec, peerUid);

    if (keySlotId.HasValue())
    {
        return loadKeySlot(keySlotId.Value());
    }
    else
    {
        
        LOG_ERROR << "Instance specifier not found in config: " << instanceSpec.ToString().data();
        ret.EmplaceError(keySlotId.Error());
    }

    return ret;
}

void KeySlotManager::incrementRefCount(KeySlotId keySlotId)
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        foundEntry->second.refCount += 1;
    }
    else
    {
        LOG_ERROR << "No entry found for keyslot with id: " << keySlotId;
    }
}

void KeySlotManager::decrementRefCount(KeySlotId keySlotId)
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        foundEntry->second.refCount -= 1U;
        if (foundEntry->second.refCount <= 0U)
        {
            if (foundEntry->second.cachedRHandle != 0U)
            {
                m_runtimeKeyContainer->DecrementRefCount(foundEntry->second.cachedRHandle);
            }

            m_keySlotTable.erase(foundEntry);
        }
    }
    else
    {
        LOG_ERROR << "No entry found for keyslot with id: " << keySlotId;
    }
}

ara::core::Result<void> KeySlotManager::Clear(KeySlotId keySlotId)
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry == m_keySlotTable.end())
    {
        LOG_ERROR << "Unable to find entry in KeySlotTable with id: " << keySlotId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    if (foundEntry->second.busy)
    {
        LOG_ERROR << "Attempt to clear a keySlot which was already marked busy : " << keySlotId
                  << "\n";
        return ara::core::Result<void>::FromError(CryptoErrc::kBusyResource);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto isFileCleared = foundEntry->second.keyHandler->Clear(keySlotId);
    if (isFileCleared.HasValue())
    {
        m_runtimeKeyContainer->DecrementRefCount(foundEntry->second.cachedRHandle);
    }
    else
    {
        LOG_ERROR << "Could not clear the content from file for keySlotId : " << keySlotId << "\n";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    LOG_INFO << "Clearing entry from KeySlot Table : " << keySlotId;
    foundEntry->second.cachedRHandle = 0U;
    foundEntry->second.isEmpty = true;
    foundEntry->second.version += 1U;

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<CryptoObjectHandleType>
    KeySlotManager::loadKeyMaterialToRam(
        KeySlotId keySlotId,
        deployment::IPersistantKeyManager::Sptr keyHandler)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto loadedHandle = ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto contentProps = keyHandler->GetContentProps(keySlotId);
    if (!contentProps.HasValue())
    {
        LOG_ERROR << "Could not read content props for KeySlotId: " << keySlotId;
        loadedHandle.EmplaceError(ara::crypto::CryptoErrc::kUsageViolation);
        return loadedHandle;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto targetResource =
        m_runtimeKeyContainer->AllocateElement(contentProps.Value().ContainerProps,
                                               contentProps.Value().PayLoadSize);
    if (!targetResource.HasValue())
    {
        loadedHandle.EmplaceError(targetResource.Error());
        return loadedHandle;
    }

    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsVal{contentProps.Value()};
    contentPropsVal.mIsSession = false;

    std::vector<uint8_t> slotData{};
    slotData.resize(contentPropsVal.PayLoadSize);

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto loaded = keyHandler->GetCryptoMaterial(keySlotId, slotData.data(), contentPropsVal.PayLoadSize);
    if (!loaded.HasValue())
    {
        LOG_ERROR << "PersistantKeyHandler GetCryptoMaterial failed: "
                  << loaded.Error().Message().data();
        m_runtimeKeyContainer->DecrementRefCount(targetResource.Value());
        loadedHandle.EmplaceError(loaded.Error());
        return loadedHandle;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto setRes = m_runtimeKeyContainer->SetKeyObjectData(
            targetResource.Value(),
            contentPropsVal,
            slotData.data(),
            contentPropsVal.PayLoadSize);

    if (!setRes.HasValue())
    {
        m_runtimeKeyContainer->DecrementRefCount(targetResource.Value());
        loadedHandle.EmplaceError(setRes.Error());
        return loadedHandle;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto markedReadOnly =
        m_runtimeKeyContainer->MarkElementReadOnly(targetResource.Value());
    if (!markedReadOnly.HasValue())
    {
        m_runtimeKeyContainer->DecrementRefCount(targetResource.Value());
        return loadedHandle;
    }

    loadedHandle.EmplaceValue(targetResource.Value());
    return loadedHandle;
}

ara::core::Result<void> KeySlotManager::openKeySlot(KeySlotId keySlotId, bool rwAccess)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto openSuccessful = ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);

    LOG_INFO << "Opening keySlot: " << keySlotId;

    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        if (rwAccess && foundEntry->second.busy)
        {
            openSuccessful.EmplaceError(CryptoErrc::kBusyResource);
            LOG_ERROR << "Trying to RW open a busy keyslot: " << keySlotId;
        }
        else
        {
            foundEntry->second.busy = rwAccess;
            incrementRefCount(keySlotId);
            openSuccessful.EmplaceValue();
        }
    }
    else
    {
        LOG_ERROR << "No enty for handle: " << keySlotId;
        openSuccessful.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return openSuccessful;
}

void KeySlotManager::closeKeySlot(KeySlotId keySlotId, bool rwHandle)
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        if (rwHandle)
        {
            foundEntry->second.busy = false;
        }

        decrementRefCount(keySlotId);
    }
    else
    {
        LOG_ERROR << "No enty for handle: " << keySlotId;
    }
}

ara::core::Result<CryptoObjectHandleType>
KeySlotManager::loadKey(KeySlotId keySlotId, ara::crypto::CryptoObjectType expectedType)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keyHandle = ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);
    std::lock_guard<std::recursive_mutex> lock{m_mutex};

    LOG_INFO << "Loading key from keyslot id: " << keySlotId;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto isKeySlotEmpty = foundEntry->second.keyHandler->IsKeySlotEmpty(foundEntry->first);
        if (!isKeySlotEmpty.HasValue())
        {
            LOG_ERROR << "Could not get empty status for keyslot with id: " << keySlotId;
            keyHandle.EmplaceError(CryptoErrc::kRuntimeFault);
        }
        else if (!isKeySlotEmpty.Value())
        {
            if (0 != foundEntry->second.cachedRHandle)
            {
                // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
                auto contentProps =
                    m_runtimeKeyContainer->GetContentProps(foundEntry->second.cachedRHandle);
                if (!contentProps.HasValue())
                {
                    LOG_ERROR << "Could not get contentProps of KeySlot with IOI Id: " << keySlotId;
                    return ara::core::Result<CryptoObjectHandleType>::FromError(
                        contentProps.Error());
                }

                if (expectedType == ara::crypto::CryptoObjectType::kUndefined ||
                    expectedType == contentProps.Value().mObjectType)
                {
                    m_runtimeKeyContainer->IncrementRefCount(foundEntry->second.cachedRHandle);
                    keyHandle.EmplaceValue(foundEntry->second.cachedRHandle);
                }
                else
                {
                    LOG_INFO << "Attempt to load an object with an unexpected type";
                    keyHandle.EmplaceError(CryptoErrc::kIncompatibleObject);
                }
            }
            else
            {
                // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
                auto contentProps = foundEntry->second.keyHandler->GetContentProps(keySlotId);
                if (!contentProps.HasValue())
                {
                    LOG_ERROR << "Could not get contentProps of KeySlot with IOI Id: " << keySlotId;
                    return ara::core::Result<CryptoObjectHandleType>::FromError(
                        contentProps.Error());
                }

                if (expectedType == ara::crypto::CryptoObjectType::kUndefined ||
                    expectedType == contentProps.Value().mObjectType)
                {   
                    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
                    auto cachedKeySlot =
                        loadKeyMaterialToRam(foundEntry->first, foundEntry->second.keyHandler);
                    if (!cachedKeySlot.HasValue())
                    {
                        keyHandle.EmplaceError(cachedKeySlot.Error());
                    }
                    else
                    {
                        foundEntry->second.cachedRHandle = cachedKeySlot.Value();
                        m_runtimeKeyContainer->IncrementRefCount(foundEntry->second.cachedRHandle);
                        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
                        auto UpdateCountRet =
                            foundEntry->second.keyHandler->GetUpdateCounter(keySlotId);
                        if (UpdateCountRet.HasValue())
                        {
                            foundEntry->second.updateCounter = UpdateCountRet.Value();
                        }

                        keyHandle.EmplaceValue(cachedKeySlot.Value());
                    }
                }
                else
                {
                    LOG_INFO << "Attempt to load an object with an unexpected type";
                    keyHandle.EmplaceError(CryptoErrc::kIncompatibleObject);
                }
            }
        }
        else
        {
            LOG_ERROR << "Attempting to load from an empty keyslot with id: " << keySlotId;
            keyHandle.EmplaceError(CryptoErrc::kEmptyContainer);
        }
    }
    else
    {
        LOG_ERROR << "No entry found for keyslot with id: " << keySlotId;
        keyHandle.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return keyHandle;
}

// coverity[autosar_cpp14_a7_1_5_violation] A variable of auto return type with trailing return type is auto
auto KeySlotManager::getRuntimeVersionOfKeySlot(KeySlotId keySlotId) const
    -> ara::core::Result<KeySlotVersionType>
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotVersion = ara::core::Result<KeySlotVersionType>::FromError(CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        keySlotVersion.EmplaceValue(foundEntry->second.version);
    }
    else
    {
        LOG_ERROR << "No entry found for keyslot with id: " << keySlotId;
        keySlotVersion.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return keySlotVersion;
}

ara::core::Result<void>
KeySlotManager::copyToKeySlot(KeySlotId keySlotId,
                              CryptoObjectHandleType cachedCryptoObjectHandle)
{
    LOG_INFO << "Import to keyslot with handle:  " << keySlotId;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto copyData = doKeySlotUpdate(keySlotId,
                                    cachedCryptoObjectHandle,
                                    std::mem_fn(&deployment::IPersistantKeyManager::CopyToKeySlot));
    if (!copyData.HasValue())
    {
        LOG_ERROR << "Error Copying to Keyslot";
    }
    return copyData;
}

ara::core::Result<void>
KeySlotManager::saveToKeySlot(KeySlotId keySlotId,
                              CryptoObjectHandleType cachedCryptoObjectHandle)
{
    LOG_INFO << "Save to keyslot with handle:  " << keySlotId;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto saveData = doKeySlotUpdate(keySlotId,
                                    cachedCryptoObjectHandle,
                                    std::mem_fn(&deployment::IPersistantKeyManager::UpdateKeySlot));
    if (!saveData.HasValue())
    {
        LOG_ERROR << "Error save to keyslot";
    }
    return saveData;
}

ara::core::Result<void>
KeySlotManager::importToKeySlot(KeySlotId keySlotId,
                                CryptoObjectHandleType cachedCryptoObjectHandle)
{
    LOG_INFO << "Import to keyslot with handle:  " << keySlotId;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto importData = doKeySlotUpdate(keySlotId,
                                      cachedCryptoObjectHandle,
                                      std::mem_fn(&deployment::IPersistantKeyManager::ImportKey));
    if (!importData.HasValue())
    {
        LOG_ERROR << "Error import to keyslot";
    }
    return importData;
}

template<typename T>
ara::core::Result<void> KeySlotManager::doKeySlotUpdate(KeySlotId keySlotId,
                                                        CryptoObjectHandleType sourceHandle,
                                                        T updateFunc)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto result = ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);

    LOG_INFO << "Import to keyslot with handle:  " << keySlotId;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry == m_keySlotTable.end())
    {
        LOG_ERROR << "No entry found for keyslot with handle:  " << keySlotId;
        return result;
    }

    if (!foundEntry->second.busy)
    {
        LOG_ERROR << "Key slot not opened writeable handle:   " << keySlotId;
        result.EmplaceError(CryptoErrc::kUnreservedResource);
        return result;
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    const auto& protoProps = m_keyMConfig.getPrototypeProps(keySlotId);
    if (!protoProps.HasValue())
    {
        LOG_ERROR << "Error getting the prototypepropsof key slot: " << keySlotId;
        result.EmplaceError(protoProps.Error());
        return result;
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto contentProps = m_runtimeKeyContainer->GetContentProps(sourceHandle);
    if (!contentProps.HasValue())
    {
        LOG_ERROR << "Error getting the properties of the containter to be imported from: "
                  << sourceHandle;
        result.EmplaceError(contentProps.Error());
        return result;
    }
    
    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceContentProps{};
    sourceContentProps = contentProps.Value();
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto isContentCompatible =
        m_pDeploymentManager->CheckCryptoDeploymentCompatibility(sourceContentProps.ContainerProps,
                                                                 keySlotId);
    if (!isContentCompatible.HasValue())
    {
        LOG_ERROR << "Error getting the compatibility info of key slot: " << keySlotId;
        result.EmplaceError(isContentCompatible.Error());
        return result;
    }

    if (!isContentCompatible.Value())
    {
        LOG_ERROR << "Content incompatible for the given key slot: " << keySlotId;
        return result;
    }

    if (protoProps.Value().mSlotCapacity < sourceContentProps.mObjectSize)
    {
        LOG_ERROR << "Keyslot too small for import";
        result.EmplaceError(CryptoErrc::kInsufficientCapacity);
        return result;
    }

    if ((protoProps.Value().mMaxUpdateAllowed == 0) ||
        ((protoProps.Value().mMaxUpdateAllowed > 0) &&
         (foundEntry->second.updateCounter >=
          static_cast<std::uint32_t>(protoProps.Value().mMaxUpdateAllowed))))
    {
        LOG_ERROR << "mMaxUpdateAllowed exceeded";
        result.EmplaceError(CryptoErrc::kContentRestrictions);
        return result;
    }

    if (sourceContentProps.mIsSession)
    {
        LOG_ERROR << "Attempt to store a session object in a keystore";
        result.EmplaceError(CryptoErrc::kIncompatibleObject);
        return result;
    }

    if (!protoProps.Value().mAllowContentTypeChange)
    {
        if (protoProps.Value().mObjectType != ara::crypto::CryptoObjectType::kUndefined &&
            protoProps.Value().mObjectType != sourceContentProps.mObjectType)
        {
            LOG_ERROR << "Import to keyslot: mObjectType not matching";
            result.EmplaceError(CryptoErrc::kContentRestrictions);
            return result;
        }
    }

    if (!protoProps.Value().mExportAllowed)
    {
        sourceContentProps.mIsExportable = false;
    }

    std::uint32_t updateCounterTarget{foundEntry->second.updateCounter + 1U};

    std::uint32_t updateHandle{sourceHandle};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto updateRet = updateFunc(foundEntry->second.keyHandler,
                                keySlotId,
                                m_runtimeKeyContainer,
                                updateHandle,
                                sourceContentProps.mIsExportable,
                                updateCounterTarget);
    if (!updateRet.HasValue())
    {
        result.EmplaceError(updateRet.Error());
        LOG_ERROR << "Error Updating Keyslot";
        return result;
    }
    if (foundEntry->second.cachedRHandle != updateHandle)
    {
        if (0U != foundEntry->second.cachedRHandle)
        {
            m_runtimeKeyContainer->DecrementRefCount(foundEntry->second.cachedRHandle);
        }

        // Checking if a new handle is created during save
        if (updateHandle == sourceHandle)
        {
            m_runtimeKeyContainer->IncrementRefCount(sourceHandle);
        }
    }

    foundEntry->second.cachedRHandle = updateHandle;
    foundEntry->second.version += 1U;
    foundEntry->second.updateCounter = updateCounterTarget;
    foundEntry->second.isEmpty = false;

    result.EmplaceValue();
    return result;
}

ara::core::Result<CryptoObjectHandleType>
KeySlotManager::getResourceId(KeySlotId keySlotId) const
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        return ara::core::Result<CryptoObjectHandleType>::FromValue(
            foundEntry->second.cachedRHandle);
    }
    else
    {
        LOG_ERROR << "No entry found for keyslot with id: " << keySlotId;
        return ara::core::Result<CryptoObjectHandleType>::FromError(
            CryptoErrc::kUnreservedResource);
    }
}

ara::core::Result<bool> KeySlotManager::isKeySlotEmpty(KeySlotId keySlotId) const
{
    std::lock_guard<std::recursive_mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        return foundEntry->second.keyHandler->IsKeySlotEmpty(keySlotId);
    }
    else
    {
        LOG_ERROR << "No entry found for keyslot with id: " << keySlotId;
        return ara::core::Result<bool>::FromError(CryptoErrc::kUnreservedResource);
    }
}

} // namespace ksp
} // namespace crypto
} // namespace svc
