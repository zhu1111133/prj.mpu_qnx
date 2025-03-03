//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "HardwareKeyStoreManager.hpp"

#include "CryptoLog.hpp"
#include "DeploymentUtil.hpp"
#include "providers/CryptoProviderRegistryFactory.hpp"
#include "providers/Factory.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
using namespace ara::crypto;

HardwareKeyStoreManager::HardwareKeyStoreManager(
    std::unique_ptr<config::IDeploymentConfigFileManager>&& deploymentConfigFileManager):
    mConfigFileManager(std::move(deploymentConfigFileManager)),
    mKeyMConfig(config::GetInstance())
{
}

ara::core::Result<void>
HardwareKeyStoreManager::UpdateKeySlot(ksp::KeySlotId keyslotId,
                                       ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                       ksp::CryptoObjectHandleType& keyHandle,
                                       bool isExportable,
                                       std::uint32_t updateCounter)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto updateKeySlotReturn =
        ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto keyHandleResourceData = runtimeKeyContainer->GetCryptoObject(keyHandle);
    if (!keyHandleResourceData.HasValue())
    {
        updateKeySlotReturn.EmplaceError(keyHandleResourceData.Error());
        return updateKeySlotReturn;
    }
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{
        keyHandleResourceData.Value().Props};

    if (isPlainTextEncodingFormats(contentProps.ContainerProps) ||
        (isHardwareCustomEncodingFormat(contentProps.ContainerProps)))
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        auto updateRes = doPersistantKeyModification(
            keyslotId,
            runtimeKeyContainer,
            keyHandle,
            keyHandleResourceData.Value(),
            isExportable,
            updateCounter,
            (contentProps.ContainerProps.Format != ksp::CryptoMaterialEncodingFormat::CUSTOM),
            std::mem_fn(&providers::PersistentKeyStorage::UpdateKeySlot));
        if (!updateRes.HasValue())
        {
            LOG_ERROR << "Error updating keyslot";
            updateKeySlotReturn.EmplaceError(updateRes.Error());
            return updateKeySlotReturn;
        }
        updateKeySlotReturn.EmplaceValue();
    }
    else
    {
        LOG_ERROR << "Unsupported Data Format for update :  "
                  << static_cast<unsigned int>(contentProps.ContainerProps.Format);
    }

    return updateKeySlotReturn;
}

ara::core::Result<void>
HardwareKeyStoreManager::CopyToKeySlot(ksp::KeySlotId keyslotId,
                                       ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                       ksp::CryptoObjectHandleType& copyHandle,
                                       bool isExportable,
                                       std::uint32_t updateCounter)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto copyKeySlotReturn =
        ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto copyHandleResourceData = runtimeKeyContainer->GetCryptoObject(copyHandle);
    if (!copyHandleResourceData.HasValue())
    {
        copyKeySlotReturn.EmplaceError(copyHandleResourceData.Error());
        return copyKeySlotReturn;
    }
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{
        copyHandleResourceData.Value().Props};

    // TODO: Checks for supported Format will be removed after deployment checker
    //  and deployment converter is implemented
    if (isPlainTextEncodingFormats(contentProps.ContainerProps))
    {
        return UpdateKeySlot(keyslotId,
                             runtimeKeyContainer,
                             copyHandle,
                             isExportable,
                             updateCounter);
    }
    else if (isHardwareCustomEncodingFormat(contentProps.ContainerProps))
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        auto copyRes = doPersistantKeyModification(
            keyslotId,
            runtimeKeyContainer,
            copyHandle,
            copyHandleResourceData.Value(),
            isExportable,
            updateCounter,
            true,
            std::mem_fn(&providers::PersistentKeyStorage::CopyToKeySlot));
        if (!copyRes.HasValue())
        {
            LOG_ERROR << "Error copying to keyslot";
            copyKeySlotReturn.EmplaceError(copyRes.Error());
            return copyKeySlotReturn;
        }
        copyKeySlotReturn.EmplaceValue();
    }
    else
    {
        LOG_ERROR << "Unsupported Data Format for update :  "
                  << static_cast<unsigned int>(contentProps.ContainerProps.Format);
    }
    return copyKeySlotReturn;
}

ara::core::Result<void>
HardwareKeyStoreManager::ImportKey(ksp::KeySlotId keyslotId,
                                   ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                   ksp::CryptoObjectHandleType& importHandle,
                                   bool isExportable,
                                   std::uint32_t updateCounter)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto importKeyReturn = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto importHandleResourceData = runtimeKeyContainer->GetCryptoObject(importHandle);
    if (!importHandleResourceData.HasValue())
    {
        importKeyReturn.EmplaceError(importHandleResourceData.Error());
        return importKeyReturn;
    }

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{
        importHandleResourceData.Value().Props};

    if (isHardwareCustomEncodingFormat(contentProps.ContainerProps))
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        auto importRes = doPersistantKeyModification(
            keyslotId,
            runtimeKeyContainer,
            importHandle,
            importHandleResourceData.Value(),
            isExportable,
            updateCounter,
            true,
            std::mem_fn(&providers::PersistentKeyStorage::ImportToKeySlot));
        if (!importRes.HasValue())
        {
            LOG_ERROR << "Error importing to keyslot";
            importKeyReturn.EmplaceError(importRes.Error());
            return importKeyReturn;
        }
        importKeyReturn.EmplaceValue();
    }
    else
    {
        LOG_ERROR << "Unsupported Data Format for Import :  "
                  << static_cast<unsigned int>(contentProps.ContainerProps.Format);
    }
    return importKeyReturn;
}

template<typename T>
ara::core::Result<void> HardwareKeyStoreManager::doPersistantKeyModification(
    ksp::KeySlotId keyslotId,
    ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
    ksp::CryptoObjectHandleType& sourceHandle,
    ksp::IKeyStorageProvider::CryptoObject sourceInfo,
    bool isExportable,
    std::uint32_t updateCounter,
    bool doContainerUpdate,
    T func)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto ret = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{
        sourceInfo.Props};
    contentProps.mIsExportable = isExportable;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto associatedProvider = mKeyMConfig.getAssociatedProviderHandle(keyslotId);
    if (!associatedProvider.HasValue())
    {
        LOG_ERROR << "No Associated provider found for keyslot";
        ret.EmplaceError(ara::crypto::CryptoErrc::kIncompatibleArguments);
        return ret;
    }

    // Checking provider match between the keyslot and object to be imported
    if (contentProps.ContainerProps.TargetProvider != associatedProvider.Value())
    {
        LOG_ERROR << "Associated provider of keyslot doesnot match with contentprops";
        ret.EmplaceError(ara::crypto::CryptoErrc::kIncompatibleObject);
        return ret;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #51870: Object "keyManager" DOES outlive the function.
    auto keyManager = getKeyManagerProvider(associatedProvider.Value());
    if (keyManager == nullptr)
    {
        LOG_ERROR << "Cannot get the KeyManager Implementation for the provider";
        ret.EmplaceError(ara::crypto::CryptoErrc::kRuntimeFault);
        return ret;
    }

    ksp::IKeyStorageProvider::CryptoObject sourceSlotInfo{sourceInfo};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto dSlotInfo = createSlotInfo(keyslotId);
    if (!dSlotInfo.HasValue())
    {
        LOG_ERROR << "Creating DestinationSlotData Failed";
        ret.EmplaceError(dSlotInfo.Error());
        return ret;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto destinationInfo = dSlotInfo.Value();

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto providerResult = func(keyManager, destinationInfo, sourceSlotInfo, updateCounter);
    if (!providerResult.HasValue())
    {
        ret.EmplaceError(providerResult.Error());
        return ret;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto destinationSlot = providerResult.Value();

    if (doContainerUpdate)
    {
        // If content is not keymetadata, update the keyHandle with the new
        // metadata created with the key
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        auto resourceId = runtimeKeyContainer->Insert(destinationSlot.Props,
                                                      destinationSlot.Data.data(),
                                                      destinationSlot.Data.size(),
                                                      true);
        if (resourceId.HasValue())
        {
            // Update the keyslot bin file with the new keyslot data
            // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
            auto updateRet =
                mConfigFileManager->UpdateDeploymentFileConfig(keyslotId,
                                                              destinationSlot.Props,
                                                              destinationSlot.Data.data(),
                                                              destinationSlot.Data.size(),
                                                              updateCounter);
            if (updateRet.HasValue())
            {
                sourceHandle = *resourceId;
                ret.EmplaceValue();
            }
            else
            {
                // the newly imported keymetadata is deleted as it is not
                // able to store this information in the keyslot bin file
                // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
                auto res = keyManager->Clear(destinationSlot);
                if (!res.HasValue())
                {
                    LOG_ERROR << "Failed to delete the created key";
                }
                runtimeKeyContainer->DecrementRefCount(*resourceId);
                ret.EmplaceError(updateRet.Error());
            }
        }
        else
        {
            // the newly copied keymetadata is deleted as it is not
            // able to insert this information in the runtimeKeyContainer
            // container
            // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
            auto res = keyManager->Clear(destinationSlot);
            if (!res.HasValue())
            {
                LOG_ERROR << "Failed to delete the created key";
            }
            ret.EmplaceError(resourceId.Error());
        }
    }
    else
    {
        // Update the keyslot bin file with the new keyslot data
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        auto updateRet = mConfigFileManager->UpdateDeploymentFileConfig(keyslotId,
                                                                       destinationSlot.Props,
                                                                       destinationSlot.Data.data(),
                                                                       destinationSlot.Data.size(),
                                                                       updateCounter);
        if (updateRet.HasValue())
        {
            ret.EmplaceValue();
        }
        else
        {
            // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
            auto res = keyManager->Clear(destinationSlot);
            if (!res.HasValue())
            {
                LOG_ERROR << "Failed to delete the created key";
            }
            ret.EmplaceError(updateRet.Error());
        }
    }

    return ret;
}

ara::core::Result<bool>
HardwareKeyStoreManager::IsKeySlotEmpty(ksp::KeySlotId keyslotId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto isEmpty = mConfigFileManager->IsPayloadEmpty(keyslotId);

    if (isEmpty.HasValue() && !isEmpty.Value())
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        auto slotInfo = getSlotInfo(keyslotId);
        if (!slotInfo.HasValue())
        {
            isEmpty.EmplaceError(slotInfo.Error());
        }
        else
        {
            // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
            // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #51870: Object "keyManager" DOES outlive the function.
            auto keyManager =
                getKeyManagerProvider(slotInfo.Value().Props.ContainerProps.TargetProvider);
            if (keyManager != nullptr)
            {
                // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
                auto ret = keyManager->IsKeySlotEmpty(slotInfo.Value());
                if (ret.HasValue())
                {
                    isEmpty.EmplaceValue(ret.Value());
                }
                else
                {
                    isEmpty.EmplaceError(ret.Error());
                }
            }
            else
            {
                isEmpty.EmplaceError(ara::crypto::CryptoErrc::kRuntimeFault);
            }
        }
    }

    return isEmpty;
}

ara::core::Result<void> HardwareKeyStoreManager::Clear(ksp::KeySlotId keySlotId)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto clearedData = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto isEmpty = mConfigFileManager->IsPayloadEmpty(keySlotId);

    if (isEmpty.HasValue())
    {
        if (!isEmpty.Value())
        {
            // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
            auto slotInfo = getSlotInfo(keySlotId);
            if (!slotInfo.HasValue())
            {
                clearedData.EmplaceError(slotInfo.Error());
            }
            else
            {
                // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
                // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #51870: Object "keyManager" DOES outlive the function.
                auto keyManager =
                    getKeyManagerProvider(slotInfo.Value().Props.ContainerProps.TargetProvider);
                if (keyManager != nullptr)
                {
                    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
                    auto res = keyManager->Clear(slotInfo.Value());
                    if (res.HasValue())
                    {
                        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
                        auto clearRet = mConfigFileManager->Clear(keySlotId);
                        if (clearRet.HasValue())
                        {
                            clearedData.EmplaceValue();
                        }
                        else
                        {
                            clearedData.EmplaceError(clearRet.Error());
                        }
                    }
                }
            }
        }
        else
        {
            // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
            auto clearRet = mConfigFileManager->Clear(keySlotId);
            if (clearRet.HasValue())
            {
                clearedData.EmplaceValue();
            }
            else
            {
                clearedData.EmplaceError(clearRet.Error());
            }
        }
    }
    else
    {
        clearedData.EmplaceError(isEmpty.Error());
    }
    return clearedData;
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
HardwareKeyStoreManager::GetContentProps(ksp::KeySlotId keyslotId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto keyslotpropsRet =
        ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
            FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto slotInfo = getSlotInfo(keyslotId);
    if (!slotInfo.HasValue())
    {
        keyslotpropsRet.EmplaceError(slotInfo.Error());
        return keyslotpropsRet;
    }

    ksp::IKeyStorageProvider::CryptoObject destinationSlotInfo{slotInfo.Value()};
    ara::crypto::ipc::crypto_providers::CryptoProviderId providerId{
        destinationSlotInfo.Props.ContainerProps.TargetProvider};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #51870: Object "keyManager" DOES outlive the function.
    auto keyManager = getKeyManagerProvider(providerId);
    if (keyManager != nullptr)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        auto ret = keyManager->GetContentProps(destinationSlotInfo);
        if (ret.HasValue())
        {
            keyslotpropsRet.EmplaceValue(ret.Value());
        }
        else
        {
            LOG_ERROR << "Failed to obtain Content Props from Key Manager Provider";
            keyslotpropsRet.EmplaceError(ret.Error());
        }
    }

    return keyslotpropsRet;
}

ara::core::Result<void>
HardwareKeyStoreManager::GetCryptoMaterial(ksp::KeySlotId keyslotId,
                                           std::uint8_t* buffer,
                                           std::size_t bufferSize) const
{
    return mConfigFileManager->GetPayloadData(keyslotId, buffer, bufferSize);
}

ara::core::Result<void> HardwareKeyStoreManager::GetPlainTextKey(
    ksp::KeySlotId keyslotId,
    ksp::IKeyStorageProvider::CryptoObject& plainTextObject) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto plainTextKeyRet = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto slotInfo = getSlotInfo(keyslotId);
    if (!slotInfo.HasValue())
    {
        plainTextKeyRet.EmplaceError(slotInfo.Error());
    }
    else
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #51870: Object "keyManager" DOES outlive the function.
        auto keyManager =
            getKeyManagerProvider(slotInfo.Value().Props.ContainerProps.TargetProvider);
        if (keyManager != nullptr)
        {
            ksp::IKeyStorageProvider::CryptoObject plainTextData{};
            // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
            auto getPlainTextKeyRet = keyManager->GetPlainTextKey(slotInfo.Value());
            if (getPlainTextKeyRet.HasValue())
            {
                plainTextObject = getPlainTextKeyRet.Value();
                plainTextKeyRet.EmplaceValue();
            }
            else
            {
                plainTextKeyRet.EmplaceError(plainTextKeyRet.Error());
            }
        }
    }
    return plainTextKeyRet;
}

ara::core::Result<void>
HardwareKeyStoreManager::ExportKey(ksp::KeySlotId keyslotId,
                                   ksp::IKeyStorageProvider::CryptoObject& exportObject) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto exportKeyRet = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto slotInfo = getSlotInfo(keyslotId);
    if (!slotInfo.HasValue())
    {
        exportKeyRet.EmplaceError(slotInfo.Error());
    }
    else
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #51870: Object "keyManager" DOES outlive the function.
        auto keyManager =
            getKeyManagerProvider(slotInfo.Value().Props.ContainerProps.TargetProvider);
        if (keyManager != nullptr)
        {
            ksp::IKeyStorageProvider::CryptoObject exportData{};
            // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
            auto getExportKeyRet = keyManager->ExportKey(slotInfo.Value());
            if (getExportKeyRet.HasValue())
            {
                exportObject = getExportKeyRet.Value();
                exportKeyRet.EmplaceValue();
            }
        }
    }
    return exportKeyRet;
}

ara::core::Result<const std::uint32_t>
HardwareKeyStoreManager::GetUpdateCounter(const ksp::KeySlotId keyslotId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto keySlotUpdateCounter =
        ara::core::Result<const std::uint32_t>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto isEmpty = mConfigFileManager->IsPayloadEmpty(keyslotId);

    if (isEmpty.HasValue())
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        auto updateRet = mConfigFileManager->GetUpdateCounter(keyslotId);
        if (!updateRet.HasValue())
        {
            keySlotUpdateCounter.EmplaceError(updateRet.Error());
        }
        else
        {
            std::uint32_t updateCounter{updateRet.Value()};
            if (!isEmpty.Value())
            {
                // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
                auto slotInfo = getSlotInfo(keyslotId);
                if (!slotInfo.HasValue())
                {
                    keySlotUpdateCounter.EmplaceError(slotInfo.Error());
                }
                else
                {
                    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
                    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #51870: Object "keyManager" DOES outlive the function.
                    auto keyManager =
                        getKeyManagerProvider(slotInfo.Value().Props.ContainerProps.TargetProvider);
                    if (keyManager != nullptr)
                    {
                        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
                        auto res = keyManager->GetUpdateCounter(slotInfo.Value());
                        if (res.HasValue())
                        {
                            keySlotUpdateCounter.EmplaceValue(res.Value());
                        }
                    }
                }
            }
            else
            {
                keySlotUpdateCounter.EmplaceValue(updateCounter);
            }
        }
    }
    else
    {
        keySlotUpdateCounter.EmplaceError(isEmpty.Error());
    }
    return keySlotUpdateCounter;
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
HardwareKeyStoreManager::getSlotInfo(ksp::KeySlotId keyslotId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto getSlotInfoRet =
        ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(
            ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto result = mConfigFileManager->GetContentProps(keyslotId);
    if (!result.HasValue())
    {
        getSlotInfoRet.EmplaceError(result.Error());
        return getSlotInfoRet;
    }

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType keyslotprops{result.Value()};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: Initialize a vector by specifying the size and value
    ksp::IKeyStorageProvider::CryptoObjectData data(keyslotprops.PayLoadSize, 0U);
    if (keyslotprops.PayLoadSize > 0)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        auto payloadresult =
            mConfigFileManager->GetPayloadData(keyslotId, data.data(), keyslotprops.PayLoadSize);
        if (!payloadresult.HasValue())
        {
            getSlotInfoRet.EmplaceError(payloadresult.Error());
        }
        else
        {
            ksp::IKeyStorageProvider::CryptoObject slotData{keyslotprops, data};
            getSlotInfoRet.EmplaceValue(slotData);
        }
    }
    else
    {
        ksp::IKeyStorageProvider::CryptoObject slotData{keyslotprops, data};
        getSlotInfoRet.EmplaceValue(slotData);
    }

    return getSlotInfoRet;
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
HardwareKeyStoreManager::createSlotInfo(ksp::KeySlotId keyslotId)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto createSlotInfoRet =
        ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(
            ara::crypto::CryptoErrc::kLogicFault);

    // Checking if the keyslot is empty of keymetadata
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto slotEmptyStatus = mConfigFileManager->IsPayloadEmpty(keyslotId);
    if (slotEmptyStatus.HasValue())
    {
        if (!slotEmptyStatus.Value())
        {
            // Create a slot info structure for the existing keyslot data
            return getSlotInfo(keyslotId);
        }
        else
        {
            ksp::IKeyStorageProvider::CryptoObject slotInfo{};
            createSlotInfoRet.EmplaceValue(slotInfo);
        }
    }
    else
    {
        LOG_ERROR << "Getting slot empty status failed";
        createSlotInfoRet.EmplaceError(slotEmptyStatus.Error());
    }

    return createSlotInfoRet;
}

providers::PersistentKeyStorage::Uptr HardwareKeyStoreManager::getKeyManagerProvider(
    ara::crypto::ipc::crypto_providers::CryptoProviderId provider) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto* factory = providers::CryptoProviderRegistryFactory::GetInstance().GetFactory(provider);
    if (factory == nullptr)
    {
        LOG_ERROR << "No provider factory found for provider:  " << static_cast<unsigned int>(provider);
        return nullptr;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto keyManager = factory->CreatePersistentKeyStorage();
    if (keyManager == nullptr)
    {
        LOG_ERROR << "No Key Manager found for HW provider:  " << static_cast<unsigned int>(provider);
    }
    return keyManager;
}

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
