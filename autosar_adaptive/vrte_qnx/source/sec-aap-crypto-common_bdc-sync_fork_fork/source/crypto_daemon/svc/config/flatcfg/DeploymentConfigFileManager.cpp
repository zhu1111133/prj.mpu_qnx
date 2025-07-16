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

#include "DeploymentConfigFileManager.hpp"

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "util/InputStream.hpp"
#include "util/OutputStream.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
DeploymentConfigFileManager::DeploymentConfigFileManager(): mKeyMConfig(config::GetInstance())
{
}

// clang-format off
// RULECHECKER_comment(1, 6, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::core::Result<void> DeploymentConfigFileManager::UpdateDeploymentFileConfig(
    ksp::KeySlotId keyslotId,
    const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
    const std::uint8_t* payloadData,
    std::size_t payloadDataSize,
    std::uint32_t updateCounter)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto updateDeploymentFileConfigReturn =
        ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    const auto& deployment = mKeyMConfig.getKeyDeployment(keyslotId);
    if (!deployment.HasValue())
    {
        LOG_ERROR << "No deployment found for keyslot with keyslotId : " << keyslotId << "to save";
        updateDeploymentFileConfigReturn.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
        return updateDeploymentFileConfigReturn;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto associatedProvider = mKeyMConfig.getAssociatedProviderHandle(keyslotId);

    if (!((deployment.Value().first == contentProps.ContainerProps.DeploymentType) &&
          (associatedProvider.Value() == contentProps.ContainerProps.TargetProvider) &&
          (contentProps.ContainerProps.Format <= ksp::CryptoMaterialEncodingFormat::CUSTOM)))
    {
        LOG_ERROR << "Non Matching content and keyslot with keyslotId : " << keyslotId
                  << " (deployment) : "
                  << static_cast<unsigned int>(contentProps.ContainerProps.DeploymentType)
                  << " ,(provider) : "
                  << static_cast<unsigned int>(contentProps.ContainerProps.TargetProvider)
                  << "(Format)" << static_cast<unsigned int>(contentProps.ContainerProps.Format);
        updateDeploymentFileConfigReturn.EmplaceError(ara::crypto::CryptoErrc::kUnsupported);
        return updateDeploymentFileConfigReturn;
    }

    const std::string filePath{deployment.Value().second};
    if (doesFileExist(filePath))
    {
        return saveToFile(filePath, contentProps, payloadData, payloadDataSize, updateCounter);
    }

    LOG_ERROR << "Invalid deployment details found for keyslot with keyslotId : " << keyslotId;
    updateDeploymentFileConfigReturn.EmplaceError(ara::crypto::CryptoErrc::kUnsupported);

    return updateDeploymentFileConfigReturn;
}

ara::core::Result<bool>
DeploymentConfigFileManager::IsPayloadEmpty(ksp::KeySlotId keyslotId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto isEmpty = ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    const auto& deployment = mKeyMConfig.getKeyDeployment(keyslotId);
    if (deployment.HasValue())
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
        // using {} as per A8-5-3
        auto fileEmpty = isFileEmpty(deployment.Value().second);
        if (fileEmpty.HasValue() && !(fileEmpty.Value()))
        {
            isEmpty.EmplaceValue(false);
        }
        else
        {
            isEmpty.EmplaceValue(true);
        }
    }
    else
    {
        isEmpty.EmplaceError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    return isEmpty;
}

ara::core::Result<void> DeploymentConfigFileManager::Clear(ksp::KeySlotId keySlotId)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto clearedData = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    const auto& deployment = mKeyMConfig.getKeyDeployment(keySlotId);
    if (!deployment.HasValue())
    {
        LOG_ERROR << "No deployment found for keyslot with keyslotId : " << keySlotId << "to save";
        clearedData.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
        return clearedData;
    }

    const std::string filePath{deployment.Value().second};
    if (!doesFileExist(filePath))
    {
        LOG_ERROR << "FileConfig not found for keyslot with keyslotId :  " << keySlotId;
        clearedData.EmplaceError(ara::crypto::CryptoErrc::kUnsupported);
        return clearedData;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto fileEmpty = isFileEmpty(filePath);
    if (!fileEmpty.HasValue())
    {
        LOG_INFO << "KeyConfigFile is empty or corrupt: " << filePath.c_str();
        clearedData.EmplaceError(ara::crypto::CryptoErrc::kResourceFault);
        return clearedData;
    }

    if (fileEmpty.Value())
    {
        LOG_INFO << "KeyConfigFile already clear: " << filePath.c_str();
        clearedData.EmplaceValue();
        return clearedData;
    }

    std::size_t bufferSize{sizeof(PersistentStorageHeaderType)};

    // coverity[autosar_cpp14_a8_5_2_violation] Initialize a Vector by Specifying the Size
    std::vector<char> buffer(bufferSize, 0x00);
    static_cast<void>(
        memset(static_cast<void*>(buffer.data()), 0, static_cast<std::size_t>(bufferSize)));
    {
        svc::crypto::util::InputStream inFile{filePath,
                                              svc::crypto::util::InputStream::binary |
                                                  svc::crypto::util::InputStream::trunc};

        static_cast<void>(inFile.read(buffer.data(), static_cast<std::streamsize>(bufferSize)));
        LOG_INFO << "buffersize is :" << bufferSize;
        // Commenting the below lines to avoid unused parameter warning
        // auto persistentStorageHeader =
        // reinterpret_cast<PersistentStorageHeaderType*>(buffer);
    }

    svc::crypto::util::OutputStream outFile{filePath, svc::crypto::util::OutputStream::binary};
    if (!outFile)
    {
        LOG_ERROR << "Error creating or opening keyConfigfile:  " << filePath.c_str();
        // as per API description: CryptoErrorDomain::kUnreservedResource if the
        // target slot is not opened writeable.
        clearedData.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
        return clearedData;
    }

    static_cast<void>(outFile.write(buffer.data(), static_cast<std::streamsize>(bufferSize)));
    clearedData.EmplaceValue();

    return clearedData;
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
DeploymentConfigFileManager::GetContentProps(ksp::KeySlotId keyslotId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto keyslotPropsReturn =
        ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
            FromError(ara::crypto::CryptoErrc::kLogicFault);
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType keyslotprops{};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto result = processKeyFileData(EnumKeyContentProp::kGetKeyProp,
                                     keyslotId,
                                     static_cast<void*>(&keyslotprops),
                                     sizeof(keyslotprops));

    if (!result.HasValue())
    {
        keyslotPropsReturn.EmplaceError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    else
    {
        keyslotPropsReturn.EmplaceValue(keyslotprops);
    }

    return keyslotPropsReturn;
}

ara::core::Result<void>
DeploymentConfigFileManager::GetPayloadData(ksp::KeySlotId keyslotId,
                                            std::uint8_t* keyBuffer,
                                            std::size_t keyBufferSize) const
{
    return processKeyFileData(EnumKeyContentProp::kGetKey, keyslotId, keyBuffer, keyBufferSize);
}

size_t DeploymentConfigFileManager::getFileSize(const std::string& filePath)
{
    size_t fileSize{static_cast<std::size_t>(0)};
    svc::crypto::util::InputStream inFile{filePath,
                                          svc::crypto::util::InputStream::binary |
                                              svc::crypto::util::InputStream::ate};
    if (!inFile.bad())
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto endPos = inFile.tellg();
        if ((static_cast<std::streampos>(endPos)) >= (static_cast<std::uint8_t>(0)))
        {
            fileSize = static_cast<size_t>(endPos);
        }
    }

    return fileSize;
}

size_t DeploymentConfigFileManager::getRequiredFileSize(size_t payloadSize)
{
    // coverity[autosar_cpp14_a4_7_1_violation] Cannot wrap since payloadsize has less than 1 MB
    return payloadSize + sizeof(PersistentStorageHeaderType) + sizeof(PersistentStorageFooterType);
}

bool DeploymentConfigFileManager::doesFileExist(const std::string& filePath)
{
    svc::crypto::util::InputStream inFile{filePath, svc::crypto::util::InputStream::binary};
    return inFile.good();
}

ara::core::Result<bool> DeploymentConfigFileManager::isFileEmpty(const std::string& filePath)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto isEmpty = ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    if (!doesFileExist(filePath))
    {
        isEmpty.EmplaceValue(true);
        LOG_ERROR << "KeyFile does not exist: " << filePath.c_str();
        return isEmpty;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto fileSize = getFileSize(filePath);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto emptyFileSize = getRequiredFileSize(static_cast<std::size_t>(0));
    if (fileSize <= emptyFileSize)
    {
        isEmpty.EmplaceValue(true);
    }
    else
    {
        isEmpty.EmplaceValue(false);
    }

    return isEmpty;
}

// clang-format off
// RULECHECKER_comment(3, 5, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::core::Result<void>
DeploymentConfigFileManager::processKeyFileData(EnumKeyContentProp keyPropValue,
                                                ksp::KeySlotId keyslotId,
                                                void* keyPropBuffer,
                                                std::size_t keyBufferSize) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto keyPropReturn = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    if ((keyPropBuffer == nullptr) || (keyBufferSize == static_cast<std::size_t>(0)))
    {
        LOG_ERROR << "No Resource  allocated for key material (Keybuffer) with keyslotId   : "
                  << keyslotId;
        keyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kInvalidArgument);
        return keyPropReturn;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    const auto& deployment = mKeyMConfig.getKeyDeployment(keyslotId);

    if (!deployment.HasValue())
    {
        LOG_ERROR << "No deployment found for keyslot with keyslotId :  " << keyslotId;
        keyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
        return keyPropReturn;
    }

    const std::string filePath{deployment.Value().second};
    if (!doesFileExist(filePath))
    {
        LOG_ERROR << "KeyFile does not exist: " << filePath.c_str();
        keyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kResourceFault);
        return keyPropReturn;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto fileEmpty = isFileEmpty(filePath);
    if ((!fileEmpty.HasValue()) || (fileEmpty.Value()))
    {
        LOG_ERROR << "KeyFile is empty or corrupt: " << filePath.c_str();
        keyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kEmptyContainer);
        return keyPropReturn;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto fileSize = getFileSize(filePath);
    std::size_t bufferSize{sizeof(PersistentStorageHeaderType) +
                           sizeof(PersistentStoragePayloadPropertiesType)};

    // coverity[autosar_cpp14_a8_5_2_violation] Initialize a Vector by Specifying the Size
    std::vector<char> buffer(bufferSize, 0x00);

    svc::crypto::util::InputStream inFile{filePath, svc::crypto::util::InputStream::binary};
    if (!((inFile.bad() == false) && (bufferSize < fileSize)))
    {
        LOG_ERROR << "KeyFile I/O or r/w operation failed or corrupt or bufferSize is too big for "
                     "the fileSize: "
                  << filePath.c_str();
        keyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kResourceFault);
        inFile.close();
        return keyPropReturn;
    }

    static_cast<void>(inFile.read(buffer.data(), static_cast<std::streamsize>(bufferSize)));

    if (static_cast<bool>(inFile.bad()) == true)
    {
        LOG_ERROR << "KeyFile I/O or r/w operation failed or corrupt:  " << filePath.c_str();
        keyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kResourceFault);
        // close the file
        inFile.close();
        return keyPropReturn;
    }

    // TODO: CMAC check
    PersistentStorageHeaderType* persistentStorageHeader{
        reinterpret_cast<PersistentStorageHeaderType*>(buffer.data())};

    if (!((persistentStorageHeader->mMetadataVersionNumber == kMetaDataVersionNumber) &&
          (persistentStorageHeader->mObjectEncoding <=
           ksp::CryptoMaterialEncodingFormat::CUSTOM) &&
          (persistentStorageHeader->mSkekEnabled == static_cast<std::size_t>(0))))
    {
        LOG_ERROR << " persistentStorageHeader information are incorrect " << filePath.c_str();
        keyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kRuntimeFault);
        // close the file
        inFile.close();
        return keyPropReturn;
    }

    void* payloadProperties{
        reinterpret_cast<uint8_t*>(&buffer[sizeof(PersistentStorageHeaderType)])};
    PersistentStoragePayloadPropertiesType* persistentStoragePayloadProperties{
        static_cast<PersistentStoragePayloadPropertiesType*>(payloadProperties)};

    // Some Key Files have CMAC value as there footer type , so
    // filesize is
    //  filesize > = sizeof(PersistentStorageHeaderType) +
    //  sizeof(PersistentStoragePayloadPropertiesType)+persistentStoragePayloadProperties->mObjectSize
    if (!(fileSize >=
          // coverity[autosar_cpp14_a4_7_1_violation] value range is too small to wrap
          (sizeof(PersistentStorageHeaderType) + sizeof(PersistentStoragePayloadPropertiesType) +
           persistentStoragePayloadProperties->mPayloadSize)))
    {
        LOG_ERROR << " Invalid  key file size " << filePath.c_str();
        keyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kInsufficientCapacity);

        // close the file
        inFile.close();
        return keyPropReturn;
    }

    std::size_t payloadSize{persistentStoragePayloadProperties->mPayloadSize};

    if ((keyPropValue == EnumKeyContentProp::kGetKeyUpdatecount) &&
        (keyBufferSize >= sizeof(std::uint32_t)))
    {
        std::uint32_t* updatecounter{static_cast<std::uint32_t*>(keyPropBuffer)};
        *updatecounter = persistentStorageHeader->mUpdateCounter;

        keyPropReturn.EmplaceValue();
    }

    else if ((keyPropValue == EnumKeyContentProp::kGetKey) && (payloadSize <= keyBufferSize))
    {
        static_cast<void>(inFile.read(static_cast<char*>(keyPropBuffer),
                                      static_cast<std::streamsize>(payloadSize)));

        if (static_cast<bool>(inFile.bad()) == false)
        {
            keyPropReturn.EmplaceValue();
        }
        else
        {
            LOG_ERROR << "KeyFile I/O or r/w operation into Keybuffer failed or corrupt: "
                      << filePath.c_str();
            keyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kRuntimeFault);
        }
    }
    else if ((keyPropValue == EnumKeyContentProp::kGetKeyProp) &&
             (keyBufferSize >=
              sizeof(ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType)))
    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType* keyslotprops{
            static_cast<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType*>(
                keyPropBuffer)};
        keyslotprops->mAlgId = persistentStoragePayloadProperties->mAlgId;
        keyslotprops->mContentAllowedUsage =
            persistentStoragePayloadProperties->mContentAllowedUsage;
        keyslotprops->mIsExportable = (persistentStorageHeader->mExportAllowed != 0U);
        keyslotprops->mIsSession = false;
        keyslotprops->mObjectSize = persistentStoragePayloadProperties->mObjectSize;
        keyslotprops->PayLoadSize =
            persistentStoragePayloadProperties->mPayloadSize; // TODO Must be updated when the
                                                              // data is available
        keyslotprops->mObjectType = persistentStoragePayloadProperties->mObjectType;
        keyslotprops->mObjectUid = persistentStoragePayloadProperties->mObjectUid;
        keyslotprops->ContainerProps.DeploymentType = deployment.Value().first;
        // ksp::KeyDeploymentType::DEFAULT; TODO If it should be coming from persistent storage or default
        keyslotprops->ContainerProps.Format = persistentStorageHeader->mObjectEncoding;
        // ksp::CryptoMaterialEncodingFormat::UNDEFINED;

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
        // using {} as per A8-5-3
        auto associatedProvider = mKeyMConfig.getAssociatedProviderHandle(keyslotId);
        if (associatedProvider.HasValue())
        {
            keyslotprops->ContainerProps.TargetProvider = associatedProvider.Value();
        }
        else
        {
            keyslotprops->ContainerProps.TargetProvider =
                ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
        }

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
        // using {} as per A8-5-3
        const auto& protoProps = mKeyMConfig.getPrototypeProps(keyslotId);

        if (protoProps.HasValue())
        {
            keyslotprops->mIsExportable =
                ((keyslotprops->mIsExportable) && (protoProps.Value().mExportAllowed));
        }
        else
        {
            keyslotprops->mIsExportable = false;
        }

        keyPropReturn.EmplaceValue();
    }
    else
    {
        LOG_ERROR << " Invalid  keyPropValue  or invalid bufSize  " << filePath.c_str();
        keyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    // close the file
    inFile.close();

    return keyPropReturn;
}

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::core::Result<void> DeploymentConfigFileManager::saveToFile(
    const std::string& filePath,
    const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
    const std::uint8_t* payloadData,
    std::size_t payloadDataSize,
    std::uint32_t updateCounter)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto savingResult = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    if ((payloadData != nullptr) && (payloadDataSize > static_cast<std::size_t>(0)))
    {
        svc::crypto::util::OutputStream outFile{filePath, svc::crypto::util::OutputStream::binary};
        if (static_cast<bool>(outFile))
        {
            PersistentStorageHeaderType storageHeader{};
            storageHeader.mMetadataVersionNumber = kMetaDataVersionNumber;
            storageHeader.mObjectEncoding = contentProps.ContainerProps.Format;
            storageHeader.mExportAllowed = static_cast<uint32_t>(contentProps.mIsExportable);
            storageHeader.mUpdateCounter = updateCounter;
            storageHeader.mSkekEnabled = static_cast<std::uint32_t>(0);
            storageHeader.mSkekReference = ara::crypto::CryptoObjectUid();
            storageHeader.mSkekIv.fill(0U);
            static_cast<void>(outFile.write((&storageHeader),
                                            static_cast<std::streamsize>(sizeof(storageHeader))));

            PersistentStoragePayloadPropertiesType storagePayload{};
            // TODO Payload Size need to be added to the Storage Properties Type structure
            // Current meaning of mObjectSize in the structure corresponds to the payload
            // size in content properties
            storagePayload.mObjectSize = contentProps.mObjectSize;
            storagePayload.mPayloadSize = contentProps.PayLoadSize;
            storagePayload.mAlgId = contentProps.mAlgId;
            storagePayload.mContentAllowedUsage = contentProps.mContentAllowedUsage;
            storagePayload.mObjectType = contentProps.mObjectType;
            storagePayload.mObjectUid = contentProps.mObjectUid;
            static_cast<void>(outFile.write((&storagePayload),
                                            static_cast<std::streamsize>(sizeof(storagePayload))));

            static_cast<void>(outFile.write((static_cast<const uint8_t*>(payloadData)),
                                            static_cast<std::streamsize>(payloadDataSize)));

            PersistentStorageFooterType storageFooter;
            storageFooter.mCmac.fill(0U);
            static_cast<void>(outFile.write((&storageFooter),
                                            static_cast<std::streamsize>(sizeof(storageFooter))));

            savingResult.EmplaceValue();
        }
        else
        {
            LOG_ERROR << "Error creating or opening keyfile:  " << filePath.c_str();
            savingResult.EmplaceError(ara::crypto::CryptoErrc::kUnsupported);
        }
    }
    else
    {
        LOG_ERROR << "InValid arguments keyMaterial or keyMaterialSize";
        savingResult.EmplaceError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    return savingResult;
}

ara::core::Result<const std::uint32_t>
DeploymentConfigFileManager::GetUpdateCounter(const ksp::KeySlotId keyslotId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto keySlotUpdateCounter =
        ara::core::Result<const std::uint32_t>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    std::uint32_t updateCounter{static_cast<std::uint32_t>(0)};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized
    // using {} as per A8-5-3
    auto result = processKeyFileData(EnumKeyContentProp::kGetKeyUpdatecount,
                                     keyslotId,
                                     static_cast<void*>(&updateCounter),
                                     sizeof(updateCounter));

    if (!result.HasValue())
    {
        keySlotUpdateCounter.EmplaceError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    else
    {
        keySlotUpdateCounter.EmplaceValue(updateCounter);
    }

    return keySlotUpdateCounter;
}

} // namespace config
} // namespace crypto
} // namespace svc
