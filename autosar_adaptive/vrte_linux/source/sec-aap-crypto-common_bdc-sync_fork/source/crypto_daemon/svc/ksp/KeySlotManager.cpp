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
namespace keystore
{
KeySlotManager::KeySlotManager(std::shared_ptr<IMemoryManager> memManager,
                               std::shared_ptr<IRamKeyContainer> ramContainer):
    m_pMemoryManager(memManager),
    m_ramKeyContainer(ramContainer),
    m_keyMConfig(config::GetInstance())
{
}

auto KeySlotManager::loadKeySlot(const keystore::KeySlotIdType keySlotId)
    -> ara::core::Result<KeySlotIdType>
{
    // local variables
    auto ret = ara::core::Result<KeySlotIdType>::FromError(CryptoErrc::kLogicFault);
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto foundKeySlotInTable = m_keySlotTable.find(keySlotId);
    if (foundKeySlotInTable == m_keySlotTable.end())
    {
        // no entry found in key slot table
        auto insertedElement = m_keySlotTable.insert({keySlotId,
                                                      {
                                                          0,     // Version
                                                          1,     // RefCount
                                                          0,     // cachedRHandle
                                                          false, // isEmpty
                                                          false, // busy
                                                          0,     // asscoiatedTransactionId
                                                          0,     // updateCounter
                                                      }});
        foundKeySlotInTable = insertedElement.first;
    }
    else
    {
        // entry found in key slot table
        incrementRefCount(foundKeySlotInTable->first);
    }

    auto isKeySlotEmpty = m_keyMConfig.isKeySlotEmpty(foundKeySlotInTable->first);
    if (isKeySlotEmpty.HasValue() && !isKeySlotEmpty.Value() &&
        foundKeySlotInTable->second.cachedRHandle == 0)
    {
        auto cachedKeySlot = loadKeyMaterialToRam(keySlotId);
        if (cachedKeySlot.HasValue())
        {
            foundKeySlotInTable->second.cachedRHandle = cachedKeySlot.Value();

            auto UpdateCountRet = m_keyMConfig.getUpdateCounter(keySlotId);
            if (UpdateCountRet.HasValue())
            {
                foundKeySlotInTable->second.updateCounter = UpdateCountRet.Value();
            }

            CLOG_INFO("Cached keyslot content");
        }
    }

    ret.EmplaceValue(keySlotId);

    return ret;
}

auto KeySlotManager::loadKeySlot(const ara::core::InstanceSpecifier& instanceSpec, uid_t peerUid)
    -> ara::core::Result<KeySlotIdType>
{
    CLOG_INFO("Loading KeySlot with specifier: %s", instanceSpec.ToString().data());
    // local variables
    auto ret = ara::core::Result<KeySlotIdType>::FromError(CryptoErrc::kLogicFault);
    auto keySlotId = m_keyMConfig.getKeySlotId(instanceSpec, peerUid);

    if (keySlotId.HasValue())
    {
        return loadKeySlot(keySlotId.Value());
    }
    else
    {
        CLOG_ERROR("Instance specifier not found in config: %s", instanceSpec.ToString().data());
        ret.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return ret;
}

void KeySlotManager::incrementRefCount(KeySlotIdType keySlotId)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);
    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        foundEntry->second.refCount += 1;
    }
    else
    {
        CLOG_ERROR("No entry found for keyslot with id: %u", keySlotId);
    }
}

void KeySlotManager::decrementRefCount(KeySlotIdType keySlotId)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);
    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        foundEntry->second.refCount -= 1;
        if (foundEntry->second.refCount <= 0)
        {
            if (foundEntry->second.cachedRHandle != 0)
            {
                m_ramKeyContainer->DecrementRefCount(foundEntry->second.cachedRHandle);
            }

            m_keySlotTable.erase(foundEntry);
        }
    }
    else
    {
        CLOG_ERROR("No entry found for keyslot with id: %u", keySlotId);
    }
}

ara::core::Result<void> KeySlotManager::Clear(KeySlotIdType keySlotId)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry == m_keySlotTable.end())
    {
        CLOG_ERROR("Unable to find entry in KeySlotTable with id: %u", keySlotId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    if (foundEntry->second.busy)
    {
        CLOG_ERROR("Attempt to clear a keySlot which was already marked busy : %d\n", keySlotId);
        return ara::core::Result<void>::FromError(CryptoErrc::kBusyResource);
    }

    auto isFileCleared = m_keyMConfig.Clear(keySlotId);
    if (isFileCleared.HasValue())
    {
        m_ramKeyContainer->DecrementRefCount(foundEntry->second.cachedRHandle);
    }
    else
    {
        CLOG_ERROR("Could not clear the content from file for keySlotId : %d\n", keySlotId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    CLOG_INFO("Clearing entry from KeySlot Table : %u", keySlotId);
    foundEntry->second.cachedRHandle = 0;
    foundEntry->second.isEmpty = true;
    foundEntry->second.version += 1;

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<CryptoObjectHandleType>
KeySlotManager::loadKeyMaterialToRam(KeySlotIdType keySlotId)
{
    auto loadedCryptoMaterialHandle =
        ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);

    do
    {
        auto contentProps = m_keyMConfig.getContentProps(keySlotId);
        if (!contentProps.HasValue())
        {
            CLOG_ERROR("Could not read content props for KeySlotId: %d\n", keySlotId);
            return ara::core::Result<CryptoObjectHandleType>::FromError(
                ara::crypto::CryptoErrc::kUsageViolation);
        }

        // TODO: In error cases, we need to dealloc this
        auto targetResourceContainer =
            m_ramKeyContainer->AllocateElement(contentProps.Value().mObjectSize);
        if (!targetResourceContainer.HasValue())
        {
            break;
        }

        IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsVal =
            contentProps.Value();
        auto contentSetted = m_ramKeyContainer->PopulateFromKeySlot(targetResourceContainer.Value(),
                                                                    keySlotId,
                                                                    contentPropsVal);
        if (!contentSetted.HasValue())
        {
            // In error cases a clear would be sufficient since it is first time allocate,
            // DecrementRefCount also handles a clearing when ref count is 1
            m_ramKeyContainer->DecrementRefCount(targetResourceContainer.Value());
            break;
        }

        auto markedReadOnly =
            m_ramKeyContainer->MarkElementReadOnly(targetResourceContainer.Value());
        if (!markedReadOnly.HasValue())
        {
            m_ramKeyContainer->DecrementRefCount(targetResourceContainer.Value());
            break;
        }

        loadedCryptoMaterialHandle.EmplaceValue(targetResourceContainer.Value());
    } while (false);

    return loadedCryptoMaterialHandle;
}

ara::core::Result<void> KeySlotManager::openKeySlot(KeySlotIdType keySlotId, bool rwAccess)
{
    auto openSuccessful = ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);

    CLOG_INFO("Opening keySlot: %u", keySlotId);

    std::lock_guard<std::recursive_mutex> lock(m_mutex);
    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        if (rwAccess && foundEntry->second.busy)
        {
            openSuccessful.EmplaceError(CryptoErrc::kBusyResource);
            CLOG_ERROR("Trying to RW open a busy keyslot: %u", keySlotId);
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
        CLOG_ERROR("No enty for handle: %u", keySlotId);
        openSuccessful.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return openSuccessful;
}

void KeySlotManager::closeKeySlot(KeySlotIdType keySlotId, bool rwHandle)
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);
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
        CLOG_ERROR("No enty for handle: %u", keySlotId);
    }
}

ara::core::Result<CryptoObjectHandleType> KeySlotManager::loadKey(KeySlotIdType keySlotId)
{
    auto keyHandle = ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    CLOG_INFO("Loading key from keyslot id: %u", keySlotId);

    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        auto isKeySlotEmpty = m_keyMConfig.isKeySlotEmpty(foundEntry->first);
        if (!isKeySlotEmpty.HasValue())
        {
            CLOG_ERROR("Could not get empty status for keyslot with id: %u", keySlotId);
            keyHandle.EmplaceError(CryptoErrc::kRuntimeFault);
        }
        else if (!isKeySlotEmpty.Value())
        {
            if (0 != foundEntry->second.cachedRHandle)
            {
                m_ramKeyContainer->IncrementRefCount(foundEntry->second.cachedRHandle);
                keyHandle.EmplaceValue(foundEntry->second.cachedRHandle);
            }
            else
            {
                auto cachedKeySlot = loadKeyMaterialToRam(foundEntry->first);
                if (!cachedKeySlot.HasValue())
                {
                    keyHandle.EmplaceError(cachedKeySlot.Error());
                }
                else
                {
                    foundEntry->second.cachedRHandle = cachedKeySlot.Value();
                    m_ramKeyContainer->IncrementRefCount(foundEntry->second.cachedRHandle);

                    auto UpdateCountRet = m_keyMConfig.getUpdateCounter(keySlotId);
                    if (UpdateCountRet.HasValue())
                    {
                        foundEntry->second.updateCounter = UpdateCountRet.Value();
                    }

                    keyHandle.EmplaceValue(cachedKeySlot.Value());
                }
            }
        }
        else
        {
            CLOG_ERROR("Attempting to load from an empty keyslot with id: %u", keySlotId);
            keyHandle.EmplaceError(CryptoErrc::kEmptyContainer);
        }
    }
    else
    {
        CLOG_ERROR("No entry found for keyslot with id: %u", keySlotId);
        keyHandle.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return keyHandle;
}

auto KeySlotManager::getRuntimeVersionOfKeySlot(KeySlotIdType keySlotId) const
    -> ara::core::Result<KeySlotVersionType>
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);
    auto keySlotVersion = ara::core::Result<KeySlotVersionType>::FromError(CryptoErrc::kLogicFault);

    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        keySlotVersion.EmplaceValue(foundEntry->second.version);
    }
    else
    {
        CLOG_ERROR("No entry found for keyslot with id: %u", keySlotId);
        keySlotVersion.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return keySlotVersion;
}

ara::core::Result<void>
KeySlotManager::importToKeySlot(KeySlotIdType keySlotId,
                                CryptoObjectHandleType cachedCryptoObjectHandle)
{
    auto result = ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    CLOG_INFO("Import to keyslot with handle: %u ", keySlotId);

    do
    {
        auto foundEntry = m_keySlotTable.find(keySlotId);
        if (foundEntry == m_keySlotTable.end())
        {
            CLOG_ERROR("No entry found for keyslot with handle: %u ", keySlotId);
            break;
        }

        if (!foundEntry->second.busy)
        {
            CLOG_ERROR("Key slot not opened writeable handle:  %u ", keySlotId);
            result.EmplaceError(CryptoErrc::kUnreservedResource);
            break;
        }

        const auto& protoProps = m_keyMConfig.getPrototypeProps(keySlotId);
        //  const auto& deployment = m_keyMConfig.getDeployment(keySlotId);
        auto contentProps = m_ramKeyContainer->GetContentProps(cachedCryptoObjectHandle);

        // auto contentProps =
        // m_pContainer->getCryptoMaterialProperties(cachedCryptoMaterialHandleType);
        if (!protoProps.HasValue() || !contentProps.HasValue()) //! deployment.HasValue()
        {
            CLOG_ERROR(
                "Error getting the prototypeprops or deployment info of key slot: %u or the "
                "properties of the containter to be imported from: %u",
                keySlotId,
                cachedCryptoObjectHandle);
            break;
        }

        auto contentPropsValue = CryptoMaterialContentProps{};
        contentPropsValue = contentProps.Value();

        if (protoProps.Value().mSlotCapacity < contentProps.Value().mObjectSize)
        {
            CLOG_ERROR("Keyslot too small for import");
            result.EmplaceError(CryptoErrc::kInsufficientCapacity);
            break;
        }

        if ((protoProps.Value().mMaxUpdateAllowed == 0) ||
            ((protoProps.Value().mMaxUpdateAllowed > 0) &&
             (foundEntry->second.updateCounter >=
              static_cast<std::uint32_t>(protoProps.Value().mMaxUpdateAllowed))))
        {
            CLOG_ERROR("mMaxUpdateAllowed exceeded");
            result.EmplaceError(CryptoErrc::kContentRestrictions);
            break;
        }

        if (contentProps.Value().mIsSession)
        {
            CLOG_ERROR("Attempt to store a session object in a keystore");
            result.EmplaceError(CryptoErrc::kIncompatibleObject);
            break;
        }

        if (!protoProps.Value().mAllowContentTypeChange)
        {
            if (protoProps.Value().mObjectType != ara::crypto::CryptoObjectType::kUndefined &&
                protoProps.Value().mObjectType != contentProps.Value().mObjectType)
            {
                CLOG_ERROR("Import to keyslot: mObjectType not matching");
                result.EmplaceError(CryptoErrc::kContentRestrictions);
                break;
            }
        }

        if (!protoProps.Value().mExportAllowed)
        {
            contentPropsValue.mIsExportable = false;
        }

        // if( deployment.Value()->deploymentType != "SWKeyFile" )
        // {
        //     PRINT_CPP_FAILURE_DEBUG("Attempt to import to a keyslot but keyslot is deployed as a
        //     SWKeyFile"); break;
        // }

        std::uint32_t updateCounterTarget = foundEntry->second.updateCounter + 1;

        auto keyMaterial = m_ramKeyContainer->GetData(cachedCryptoObjectHandle);
        if (!keyMaterial)
        {
            result.EmplaceError(keyMaterial.Error());
            break;
        }

        auto savingToKeyFileResult = m_keyMConfig.update(keySlotId,
                                                         contentPropsValue,
                                                         keyMaterial->data(),
                                                         keyMaterial->size(),
                                                         updateCounterTarget);

        //  auto savingToKeyFileResult =
        //  m_pKeyManager->saveToFile(deployment.Value()->deploymentDetails,
        //  cachedCryptoMaterialHandleType, updateCounterTarget);

        if (!savingToKeyFileResult.HasValue())
        {
            result.EmplaceError(savingToKeyFileResult.Error());
            CLOG_ERROR("Error saving to keyFile");
            break;
        }

        if (foundEntry->second.cachedRHandle != cachedCryptoObjectHandle)
        {
            m_ramKeyContainer->IncrementRefCount(cachedCryptoObjectHandle);
            if (0 != foundEntry->second.cachedRHandle)
            {
                m_ramKeyContainer->DecrementRefCount(foundEntry->second.cachedRHandle);
            }
        }

        foundEntry->second.cachedRHandle = cachedCryptoObjectHandle;
        foundEntry->second.version += 1;
        foundEntry->second.updateCounter = updateCounterTarget;
        foundEntry->second.isEmpty = false;

        result.EmplaceValue();
    } while (false);

    return result;
}

ara::core::Result<CryptoObjectHandleType>
KeySlotManager::getResourceId(KeySlotIdType keySlotId) const
{
    std::lock_guard<std::recursive_mutex> lock(m_mutex);

    auto foundEntry = m_keySlotTable.find(keySlotId);
    if (foundEntry != m_keySlotTable.end())
    {
        return ara::core::Result<CryptoObjectHandleType>::FromValue(
            foundEntry->second.cachedRHandle);
    }
    else
    {
        CLOG_ERROR("No entry found for keyslot with id: %u", keySlotId);
        return ara::core::Result<CryptoObjectHandleType>::FromError(
            CryptoErrc::kUnreservedResource);
    }
}

} // namespace keystore
} // namespace crypto
} // namespace svc
