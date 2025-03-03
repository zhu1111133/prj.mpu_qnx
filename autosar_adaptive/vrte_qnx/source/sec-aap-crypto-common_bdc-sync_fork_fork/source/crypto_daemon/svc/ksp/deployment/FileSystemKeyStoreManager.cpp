//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "FileSystemKeyStoreManager.hpp"

#include "CryptoLog.hpp"
#include "DeploymentUtil.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
FileSystemKeyStoreManager::FileSystemKeyStoreManager(
    std::unique_ptr<config::IDeploymentConfigFileManager>&& deploymentConfigFileManager):
    mConfigFileManager(std::move(deploymentConfigFileManager))
{
}

ara::core::Result<void>
FileSystemKeyStoreManager::UpdateKeySlot(ksp::KeySlotId keyslotId,
                                         ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                         ksp::CryptoObjectHandleType& keyHandle,
                                         bool isExportable,
                                         std::uint32_t updateCounter)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto updateKeySlotReturn =
        ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keyHandleResourceData = runtimeKeyContainer->GetCryptoObject(keyHandle);
    if (keyHandleResourceData.HasValue())
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto contentProps = keyHandleResourceData.Value().Props;
        contentProps.mIsExportable = isExportable;

        if (isFileSystemSupportedEncodingFormats(contentProps.ContainerProps))
        {
            return mConfigFileManager->UpdateDeploymentFileConfig(
                keyslotId,
                contentProps,
                keyHandleResourceData.Value().Data.data(),
                keyHandleResourceData.Value().Data.size(),
                updateCounter);
        }

        LOG_ERROR "Unsupported Data Format:  "
            << static_cast<unsigned int>(contentProps.ContainerProps.Format);
    }
    else
    {
        updateKeySlotReturn.EmplaceError(keyHandleResourceData.Error());
    }
    return updateKeySlotReturn;
}

ara::core::Result<void>
FileSystemKeyStoreManager::CopyToKeySlot(ksp::KeySlotId keyslotId,
                                         ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                         ksp::CryptoObjectHandleType& copyHandle,
                                         bool isExportable,
                                         std::uint32_t updateCounter)
{
    // Same as Update in Filesystem deployment
    return UpdateKeySlot(keyslotId, runtimeKeyContainer, copyHandle, isExportable, updateCounter);
}

ara::core::Result<void>
FileSystemKeyStoreManager::ImportKey(ksp::KeySlotId keyslotId,
                                     ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                     ksp::CryptoObjectHandleType& importHandle,
                                     bool isExportable,
                                     std::uint32_t updateCounter)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto importKeyReturn = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto importHandleResourceData = runtimeKeyContainer->GetCryptoObject(importHandle);
    if (importHandleResourceData.HasValue())
    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps {
            importHandleResourceData.Value().Props};
        contentProps.mIsExportable = isExportable;

        if ((contentProps.ContainerProps.DeploymentType ==
             ksp::KeyDeploymentType::FILESYSTEM) &&
            isFileSystemSupportedEncodingFormats(contentProps.ContainerProps))
        {
            return mConfigFileManager->UpdateDeploymentFileConfig(
                keyslotId,
                contentProps,
                importHandleResourceData.Value().Data.data(),
                importHandleResourceData.Value().Data.size(),
                updateCounter);
        }

        LOG_ERROR << "Unsupported Data Format for update :  "
                  << static_cast<unsigned int>(contentProps.ContainerProps.Format);
    }
    else
    {
        importKeyReturn.EmplaceError(importHandleResourceData.Error());
    }
    return importKeyReturn;
}

ara::core::Result<bool>
FileSystemKeyStoreManager::IsKeySlotEmpty(ksp::KeySlotId keyslotId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto isEmpty = mConfigFileManager->IsPayloadEmpty(keyslotId);
    return isEmpty;
}

ara::core::Result<void> FileSystemKeyStoreManager::Clear(ksp::KeySlotId keySlotId)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto clearedData = mConfigFileManager->Clear(keySlotId);
    return clearedData;
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
FileSystemKeyStoreManager::GetContentProps(ksp::KeySlotId keyslotId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotPropsReturn =
        ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
            FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto result = mConfigFileManager->GetContentProps(keyslotId);
    if (!result.HasValue())
    {
        keySlotPropsReturn.EmplaceError(result.Error());
    }
    else
    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType keyslotprops{};
        keyslotprops = result.Value();
        // TODO Below is temporary for wolfssl provider to update the Object encoding of content
        // props untill it is set eventually in the bin key file.
        // if (keyslotprops.ContainerProps.Format == ksp::CryptoMaterialEncodingFormat::RAW &&
        //    (keyslotprops.mObjectType == ara::crypto::CryptoObjectType::kPublicKey ||
        //     keyslotprops.mObjectType == ara::crypto::CryptoObjectType::kPrivateKey))
        //{
        //    keyslotprops.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::DER;
        //}
        keySlotPropsReturn.EmplaceValue(keyslotprops);
    }

    return keySlotPropsReturn;
}

ara::core::Result<void>
FileSystemKeyStoreManager::GetCryptoMaterial(ksp::KeySlotId keyslotId,
                                             std::uint8_t* buffer,
                                             std::size_t bufferSize) const
{
    return mConfigFileManager->GetPayloadData(keyslotId, buffer, bufferSize);
}

ara::core::Result<void> FileSystemKeyStoreManager::GetPlainTextKey(
    ksp::KeySlotId keyslotId,
    ksp::IKeyStorageProvider::CryptoObject& plainTextObject) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto plainTextKeyReturn =
        ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // TODO Call should idealy go to Depolyment Config File Manager
    // Temperory call here until fix to Object encoding comes from platform
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto contentPropsRet = GetContentProps(keyslotId);
    if (contentPropsRet.HasValue())
    {
        plainTextObject.Props = contentPropsRet.Value();
        plainTextObject.Data.resize(plainTextObject.Props.PayLoadSize);
        return mConfigFileManager->GetPayloadData(keyslotId,
                                                 plainTextObject.Data.data(),
                                                 plainTextObject.Props.PayLoadSize);
    }

    plainTextKeyReturn.EmplaceError(contentPropsRet.Error());

    return plainTextKeyReturn;
}

ara::core::Result<void> FileSystemKeyStoreManager::ExportKey(
    ksp::KeySlotId keyslotId,
    ksp::IKeyStorageProvider::CryptoObject& exportObject) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto exportKeyReturn = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // TODO Call should idealy go to Depolyment Config File Manager
    // Temperory call here until fix to Object encoding comes from platform
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto contentPropsRet = GetContentProps(keyslotId);
    if (contentPropsRet.HasValue())
    {
        exportObject.Props = contentPropsRet.Value();
        exportObject.Data.resize(exportObject.Props.PayLoadSize);
        return mConfigFileManager->GetPayloadData(keyslotId,
                                                 exportObject.Data.data(),
                                                 exportObject.Props.PayLoadSize);
    }

    exportKeyReturn.EmplaceError(contentPropsRet.Error());

    return exportKeyReturn;
}

ara::core::Result<const std::uint32_t>
FileSystemKeyStoreManager::GetUpdateCounter(const ksp::KeySlotId keyslotId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotUpdateCounter = mConfigFileManager->GetUpdateCounter(keyslotId);
    return keySlotUpdateCounter;
}

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
