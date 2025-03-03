#include "EcuCfgKeyManagerConfig.hpp"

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

ara::core::Result<void> EcuCfgKeyManagerConfig::parse()
{
    FlatCfgParser parser;
    return static_cast<ara::core::Result<void>>(parser.Parse("/opt/vrte/crypto_daemon/etc", keySlotConfiguration));
}

ara::core::Result<void> EcuCfgKeyManagerConfig::update(
    keystore::KeySlotIdType keyslotId,
    const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
    const std::uint8_t* keyMaterial,
    std::size_t keyMaterialSize,
    std::uint32_t updateCounter)
{
    auto SaveKeySlotReturn =
        ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
    const auto& deployment = getDeployment(keyslotId);
    if(deployment.HasValue())
    {
        const std::string filePath = deployment.Value()->DeploymentType.second;
        if ((deployment.Value()->DeploymentType.first == "SWKeyFile") && (doesFileExist(filePath)))
        {
            return saveToFile(filePath, contentProps, keyMaterial, keyMaterialSize, updateCounter);
        }
        else
        {
            CLOG_ERROR("Unsupported deployment found for keyslot with keyslotId : %u  : %s",
                       keyslotId,
                       deployment.Value()->DeploymentType.first.c_str());
            SaveKeySlotReturn.EmplaceError(ara::crypto::CryptoErrc::kUnsupported);
        }
    }
    else
    {
        CLOG_ERROR("No deployment found for keyslot with keyslotId : %u to save ", keyslotId);
        SaveKeySlotReturn.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    return SaveKeySlotReturn;
}

ara::core::Result<keystore::KeySlotIdType>
EcuCfgKeyManagerConfig::getKeySlotId(const ara::core::InstanceSpecifier& instanceSpec,
                                     uid_t) const
{
    auto foundKeySlot = find_if(keySlotConfiguration.cbegin(),
                                keySlotConfiguration.cend(),
                                [&instanceSpec](const KeySlotMapType::value_type& element) -> bool {
                                    return element.second.KeySlotInstanceSpecifier == instanceSpec;
                                });

    if (foundKeySlot != keySlotConfiguration.end())
    {
        return ara::core::Result<keystore::KeySlotIdType>::FromValue(foundKeySlot->first);
    }
    else
    {
        return ara::core::Result<keystore::KeySlotIdType>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
}

ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
EcuCfgKeyManagerConfig::getAssociatedProviderHandle(keystore::KeySlotIdType keyslotId) const
{
    auto foundKeySlotConfig = keySlotConfiguration.find(keyslotId);
    if (foundKeySlotConfig != keySlotConfiguration.end())
    {
        return ara::core::Result<FlatCfgParser::CryptoProviderHandleType>::FromValue(
            foundKeySlotConfig->second.AssociatedCryptoProvider);
    }
    else
    {
        CLOG_ERROR("Error: Could not find  keyslot for providerhandle : %u ",
                   static_cast<int>(keyslotId));
        return ara::core::Result<FlatCfgParser::CryptoProviderHandleType>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
}

ara::core::Result<bool>
EcuCfgKeyManagerConfig::isKeySlotEmpty(keystore::KeySlotIdType keyslotId) const
{
    auto isEmpty = ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);
    auto foundKeySlotConfig = keySlotConfiguration.find(keyslotId);
    if (foundKeySlotConfig != keySlotConfiguration.end())
    {
        const auto& deployment = getDeployment(keyslotId);
        if (deployment.HasValue())
        {
            if (deployment.Value()->DeploymentType.first == "SWKeyFile")
            {
                auto fileEmpty = isFileEmpty(deployment.Value()->DeploymentType.second);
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
                // Logic For Hardware Keys
            }
        }
        else
        {
            isEmpty.EmplaceError(ara::crypto::CryptoErrc::kRuntimeFault);
        }
    }
    else
    {
        isEmpty.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    return isEmpty;
}

ara::core::Result<void> EcuCfgKeyManagerConfig::Clear(keystore::KeySlotIdType keySlotId)
{
    auto clearedData = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    const auto& deployment = getDeployment(keySlotId);
    if (deployment.HasValue())
    {
        const std::string filePath = deployment.Value()->DeploymentType.second;
        if ((deployment.Value()->DeploymentType.first == "SWKeyFile") && (doesFileExist(filePath)))
        {
            auto fileEmpty = isFileEmpty(filePath);
            if (fileEmpty.HasValue())
            {
                if (!fileEmpty.Value())
                {
                    auto bufferSize = sizeof(PersistentStorageHeaderType);

                    std::vector<char> buffer(bufferSize, 0x00);
                    static_cast<void>(memset(static_cast<void*>(buffer.data()), 0, static_cast<std::size_t>(bufferSize)));

                    svc::crypto::util::InputStream inFile(filePath, svc::crypto::util::InputStream::binary | svc::crypto::util::InputStream::trunc);

                    static_cast<void>(inFile.read(buffer.data(), static_cast<std::streamsize>(bufferSize)));
                    CLOG_INFO("buffersize is %zu" ,bufferSize);
                    //Commenting the below lines to avoid unused parameter warning
                    //auto persistentStorageHeader =
                    //reinterpret_cast<PersistentStorageHeaderType*>(buffer);

                    svc::crypto::util::OutputStream outFile(filePath, svc::crypto::util::OutputStream::binary);
                    if (outFile)
                    {
                    	static_cast<void>(outFile.write(buffer.data(), static_cast<std::streamsize>(bufferSize)));
                        clearedData.EmplaceValue();
                        CLOG_INFO("written content");
                    }
                    else
                    {
                        CLOG_ERROR("Error creating or opening keyfile: %s ", filePath.c_str());
                        // as per API description: CryptoErrorDomain::kUnreservedResource if the
                        // target slot is not opened writeable.
                        clearedData.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
                    }
                }
                else
                {
                    CLOG_INFO("KeyFile already clear: %s", filePath.c_str());
                    clearedData.EmplaceValue();
                }
            }
            else
            {
                CLOG_INFO("KeyFile is empty or corrupt: %s", filePath.c_str());
                clearedData.EmplaceError(ara::crypto::CryptoErrc::kResourceFault);
            }
        }
        else
        {
            CLOG_ERROR(
                "File not found or unsupported deployment for keyslot with keyslotId : %u  : "
                "%s",
                keySlotId,
                deployment.Value()->DeploymentType.first.c_str());
            clearedData.EmplaceError(ara::crypto::CryptoErrc::kUnsupported);
        }
    }
    else
    {
        CLOG_ERROR("No deployment found for keyslot with keyslotId : %u to save ", keySlotId);
        clearedData.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    return clearedData;
}

ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
EcuCfgKeyManagerConfig::getPrototypeProps(keystore::KeySlotIdType keyslotId) const
{
    auto foundKeySlotConfig = keySlotConfiguration.find(keyslotId);

    if (foundKeySlotConfig != keySlotConfiguration.end())
    {
        return ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromValue(
            foundKeySlotConfig->second.PrototypeProps);
    }
    else
    {
        CLOG_ERROR("Error: Could not find prototypeProps of keyslotId: %u ",
                   static_cast<int>(keyslotId));
        return ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
}

ara::core::Result<const FlatCfgParser::DeploymentType*>
EcuCfgKeyManagerConfig::getDeployment(keystore::KeySlotIdType keyslotId) const
{
    auto foundKeySlotConfig = keySlotConfiguration.find(keyslotId);

    if (foundKeySlotConfig != keySlotConfiguration.end())
    {
        return ara::core::Result<const FlatCfgParser::DeploymentType*>::FromValue(
            &foundKeySlotConfig->second.Deployment);
    }
    else
    {
        return ara::core::Result<const FlatCfgParser::DeploymentType*>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
}

ara::core::Result<keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
EcuCfgKeyManagerConfig::getContentProps(keystore::KeySlotIdType keyslotId) const
{
    auto keyslotpropsRet =
        ara::core::Result<keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
            FromError(ara::crypto::CryptoErrc::kLogicFault);
    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType keyslotprops;

    auto result = ProcessKeyFileData(EnumKeyContentProp::get_key_prop,
                                     keyslotId,
                                     static_cast<void*>(&keyslotprops),
                                     sizeof(keyslotprops));
    if (!result.HasValue())
    {
        keyslotpropsRet.EmplaceError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    else
    {
        auto provider = getAssociatedProviderHandle(keyslotId);
        if (!provider)
        {
            keyslotpropsRet.EmplaceError(provider.Error());
        }
        else
        {
            keyslotprops.mProvider = *provider;
            keyslotpropsRet.EmplaceValue(keyslotprops);
        }
    }

    return keyslotpropsRet;
}

ara::core::Result<void> EcuCfgKeyManagerConfig::getKeyMaterial(keystore::KeySlotIdType keyslotId,
                                                               std::uint8_t* Keybuffer,
                                                               std::size_t bufSize) const
{
    return ProcessKeyFileData(EnumKeyContentProp::get_key, keyslotId, Keybuffer, bufSize);
}

size_t EcuCfgKeyManagerConfig::getFileSize(const std::string& filePath)
{
    size_t fileSize = static_cast<std::size_t>(0);
    svc::crypto::util::InputStream inFile(filePath, svc::crypto::util::InputStream::binary | svc::crypto::util::InputStream::ate);
    if (!inFile.bad())
    {
        auto endPos = inFile.tellg();
        if((static_cast<std::streampos>(endPos)) >= (static_cast<std::uint8_t>(0)))
        {
            fileSize = static_cast<size_t>(endPos);
        }
    }

    return fileSize;
}

size_t EcuCfgKeyManagerConfig::getRequiredFileSize(size_t payloadSize)
{
    return payloadSize + sizeof(PersistentStorageHeaderType) + sizeof(PersistentStorageFooterType);
}

bool EcuCfgKeyManagerConfig::doesFileExist(const std::string& filePath)
{
	svc::crypto::util::InputStream inFile(filePath, svc::crypto::util::InputStream::binary);
    return inFile.good();
}

ara::core::Result<bool> EcuCfgKeyManagerConfig::isFileEmpty(const std::string& filePath)
{
    auto isEmpty = ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    if (doesFileExist(filePath))
    {
        auto fileSize = getFileSize(filePath);
        auto emptyFileSize = getRequiredFileSize(static_cast<std::size_t>(0));
        if (fileSize <= emptyFileSize)
        {
            isEmpty.EmplaceValue(true);
        }
        else
        {
            isEmpty.EmplaceValue(false);
        }
    }
    else
    {
        isEmpty.EmplaceValue(true);
        CLOG_ERROR("KeyFile does not exist: %s ", filePath.c_str());
    }

    return isEmpty;
}

ara::core::Result<void>
EcuCfgKeyManagerConfig::ProcessKeyFileData(EnumKeyContentProp keyPropValue,
                                           keystore::KeySlotIdType keyslotId,
                                           void* KeyPropBuffer,
                                           std::size_t bufSize) const
{
    auto KeyPropReturn = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    if ((KeyPropBuffer != nullptr) && (bufSize != static_cast<std::size_t>(0)))
    {
        const auto& deployment = getDeployment(keyslotId);

        if (deployment.HasValue())
        {
            if (deployment.Value()->DeploymentType.first == "SWKeyFile")
            {
                const std::string filePath = deployment.Value()->DeploymentType.second;

                CLOG_INFO("Load from getKeyMaterial: %s ", filePath.c_str());

                if (doesFileExist(filePath))
                {
                    auto fileEmpty = isFileEmpty(filePath);
                    if ((fileEmpty.HasValue()) && !(fileEmpty.Value()))
                    {
                        auto fileSize = getFileSize(filePath);
                        auto bufferSize = sizeof(PersistentStorageHeaderType) +
                                          sizeof(PersistentStoragePayloadPropertiesType);

//                        auto buffer = std::make_unique<char[]>( bufferSize );
                        std::vector<char> buffer(bufferSize, 0x00);

                        svc::crypto::util::InputStream inFile(filePath, svc::crypto::util::InputStream::binary);

                        if ((inFile.bad() == false) && (bufferSize < fileSize))
                        {
                        	static_cast<void>(inFile.read(buffer.data(), static_cast<std::streamsize>(bufferSize)));

                            if (static_cast<bool>(inFile.bad()) == false)
                            {
                                // TODO: CMAC check
                                auto persistentStorageHeader =
                                	reinterpret_cast<PersistentStorageHeaderType*>(buffer.data());
                                if ((persistentStorageHeader->mMetadataVersionNumber ==
                                        m_META_DATA_VERSION) &&
                                    (persistentStorageHeader->mObjectEncoding ==
                                        ObjectEncoding::raw) &&
                                    (persistentStorageHeader->mSkekEnabled == static_cast<std::size_t>(0)))
                                {
                                    void* payloadProperties = (reinterpret_cast<uint8_t*>(buffer.data()) +
                                                              sizeof(PersistentStorageHeaderType));
                                    auto persistentStoragePayloadProperties =
                                        static_cast<PersistentStoragePayloadPropertiesType*>(
                                            payloadProperties);

                                    // Some Key Files have CMAC value as there footer type , so
                                    // filesize is
                                    //  filesize > = sizeof(PersistentStorageHeaderType) +
                                    //  sizeof(PersistentStoragePayloadPropertiesType)+persistentStoragePayloadProperties->mObjectSize
                                    if (fileSize >=
                                        (sizeof(PersistentStorageHeaderType) +
                                            sizeof(PersistentStoragePayloadPropertiesType) +
                                            persistentStoragePayloadProperties->mObjectSize))
                                    {
                                        auto payloadSize =
                                            persistentStoragePayloadProperties->mObjectSize;

                                        if ((keyPropValue ==
                                                EnumKeyContentProp::get_key_updatecount) &&
                                            (bufSize >= sizeof(std::uint32_t)))
                                        {
                                            std::uint32_t* updatecounter =
                                                static_cast<std::uint32_t*>(KeyPropBuffer);
                                            *updatecounter =
                                                persistentStorageHeader->mUpdateCounter;

                                            KeyPropReturn.EmplaceValue();
                                        }

                                        else if ((keyPropValue == EnumKeyContentProp::get_key) &&
                                                 (payloadSize <= bufSize))
                                        {
                                        	static_cast<void>(inFile.read(static_cast<char*>(KeyPropBuffer),
                                            		static_cast<std::streamsize>(payloadSize)));

                                            if (static_cast<bool>(inFile.bad()) == false)
                                            {
                                                KeyPropReturn.EmplaceValue();
                                            }
                                            else
                                            {
                                                CLOG_ERROR(
                                                    "KeyFile I/O or r/w operation into Keybuffer "
                                                    "failed or corrupt: %s ",
                                                    filePath.c_str());
                                                KeyPropReturn.EmplaceError(
                                                    ara::crypto::CryptoErrc::kRuntimeFault);
                                            }
                                        }
                                        else if ((keyPropValue == EnumKeyContentProp::get_key_prop) &&
                                                 (bufSize >=
                                                     sizeof(
                                                         keystore::IKeyStorageProvider::
                                                             CryptoMaterialContentPropertiesType)))
                                        {
                                            keystore::IKeyStorageProvider::
                                                CryptoMaterialContentPropertiesType* keyslotprops =
                                                    static_cast<
                                                        keystore::IKeyStorageProvider::
                                                            CryptoMaterialContentPropertiesType*>(
                                                        KeyPropBuffer);
                                            keyslotprops->mAlgId =
                                                persistentStoragePayloadProperties->mAlgId;
                                            keyslotprops->mContentAllowedUsage =
                                                persistentStoragePayloadProperties
                                                    ->mContentAllowedUsage;
                                            keyslotprops->mIsExportable =
                                                persistentStorageHeader->mExportAllowed;
                                            keyslotprops->mIsSession = false;
                                            keyslotprops->mObjectSize =
                                                persistentStoragePayloadProperties->mObjectSize;
                                            keyslotprops->mObjectType =
                                                persistentStoragePayloadProperties->mObjectType;
                                            keyslotprops->mObjectUid =
                                                persistentStoragePayloadProperties->mObjectUid;

                                            const auto& protoProps = getPrototypeProps(keyslotId);

                                            if (protoProps.HasValue())
                                            {
                                            	keyslotprops->mIsExportable = ((keyslotprops->mIsExportable) &&
                                            										(protoProps.Value().mExportAllowed));
                                            }
                                            else
                                            {
                                                keyslotprops->mIsExportable = false;
                                            }

                                            KeyPropReturn.EmplaceValue();
                                        }

                                        else
                                        {
                                            CLOG_ERROR(
                                                " Invalid  keyPropValue  or invalid bufSize %s ",
                                                filePath.c_str());
                                            KeyPropReturn.EmplaceError(
                                                ara::crypto::CryptoErrc::kInvalidArgument);
                                        }
                                    }
                                    else
                                    {
                                        CLOG_ERROR(" Invalid  key file size  %s   ",
                                                   filePath.c_str());
                                        KeyPropReturn.EmplaceError(
                                            ara::crypto::CryptoErrc::kInsufficientCapacity);
                                    }
                                }
                                else
                                {
                                    CLOG_ERROR(
                                        " persistentStorageHeader information are incorrect %s   ",
                                        filePath.c_str());
                                    KeyPropReturn.EmplaceError(
                                        ara::crypto::CryptoErrc::kRuntimeFault);
                                }
                            }
                            else
                            {
                                CLOG_ERROR("KeyFile I/O or r/w operation failed or corrupt: %s ",
                                           filePath.c_str());
                                KeyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kResourceFault);
                            }
                        }
                        else
                        {
                            CLOG_ERROR(
                                "KeyFile I/O or r/w operation failed or corrupt or (bufferSize < "
                                "fileSize ): %s",
                                filePath.c_str());
                            KeyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kResourceFault);
                        }

                        // close the file
                        inFile.close();
                    }
                    else
                    {
                        CLOG_ERROR("KeyFile is empty or corrupt: %s", filePath.c_str());
                        KeyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kEmptyContainer);
                    }
                }
                else
                {
                    CLOG_ERROR("KeyFile does not exist: %s", filePath.c_str());
                    KeyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kResourceFault);
                }
            }
            else
            {
                CLOG_ERROR("Unsupported deployment found for keyslot with keyslotId : %u  : %s",
                           keyslotId,
                           deployment.Value()->DeploymentType.first.c_str());
                KeyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kUnsupported);
            }
        }
        else
        {
            CLOG_ERROR("No deployment found for keyslot with keyslotId : %u ", keyslotId);
            KeyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
        }
    }
    else
    {
        CLOG_ERROR("No Resource  allocated for key material (Keybuffer) with keyslotId  %u : ",
                   keyslotId);
        KeyPropReturn.EmplaceError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    return KeyPropReturn;
}

ara::core::Result<const IKeyManagerConfig::KeySlotIdVecType>
EcuCfgKeyManagerConfig::getAllKeySlotIds(FlatCfgParser::CryptoProviderHandleType HandleType)
{
    auto KeySlotReturn = ara::core::Result<const IKeyManagerConfig::KeySlotIdVecType>::FromError(
        ara::crypto::CryptoErrc::kLogicFault);

    IKeyManagerConfig::KeySlotIdVecType KeySlotVector;

    if (keySlotConfiguration.size() > static_cast<std::size_t>(0))
    {
        for (auto& iter: keySlotConfiguration)
        {
            if (iter.second.AssociatedCryptoProvider == HandleType)
            {
                KeySlotVector.push_back(iter.first);
            }
        }
        KeySlotReturn.EmplaceValue(KeySlotVector);
    }
    else
    {
        // non reachable loop
        KeySlotReturn.EmplaceError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    return KeySlotReturn;
}

ara::core::Result<void> EcuCfgKeyManagerConfig::saveToFile(
    const std::string& filePath,
    const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
    const std::uint8_t* keyMaterial,
    std::size_t keyMaterialSize,
    std::uint32_t updateCounter)
{
    auto savingResult = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    if ((keyMaterial != nullptr) && (keyMaterialSize > static_cast<std::size_t>(0)))
    {
    	svc::crypto::util::OutputStream outFile(filePath.c_str(), svc::crypto::util::OutputStream::binary);
        if (static_cast<bool>(outFile))
        {
            PersistentStorageHeaderType storageHeader;
            storageHeader.mMetadataVersionNumber = m_META_DATA_VERSION;
            storageHeader.mObjectEncoding = ObjectEncoding::raw;
            storageHeader.mExportAllowed = contentProps.mIsExportable;
            storageHeader.mUpdateCounter = updateCounter;
            storageHeader.mSkekEnabled = static_cast<std::uint32_t>(0);
            storageHeader.mSkekReference = ara::crypto::CryptoObjectUid();
            storageHeader.mSkekIv.fill(0U);
            static_cast<void>(outFile.write((&storageHeader), static_cast<std::streamsize>(sizeof(storageHeader))));

            PersistentStoragePayloadPropertiesType storagePayload;
            storagePayload.mObjectSize = contentProps.mObjectSize;
            storagePayload.mAlgId = contentProps.mAlgId;
            storagePayload.mContentAllowedUsage = contentProps.mContentAllowedUsage;
            storagePayload.mObjectType = contentProps.mObjectType;
            storagePayload.mObjectUid = contentProps.mObjectUid;
            static_cast<void>(outFile.write((&storagePayload), static_cast<std::streamsize>(sizeof(storagePayload))));

            static_cast<void>(outFile.write((static_cast<const uint8_t*>(keyMaterial)),
            		static_cast<std::streamsize>(keyMaterialSize)));

            PersistentStorageFooterType storageFooter;
            storageFooter.mCmac.fill(0U);
            static_cast<void>(outFile.write((&storageFooter), static_cast<std::streamsize>(sizeof(storageFooter))));

            savingResult.EmplaceValue();
        }
        else
        {
            CLOG_ERROR("Error creating or opening keyfile: %s ", filePath.c_str());
            savingResult.EmplaceError(ara::crypto::CryptoErrc::kUnsupported);
        }
    }
    else
    {
        CLOG_ERROR("InValid arguments keyMaterial or keyMaterialSize");
        savingResult.EmplaceError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    return savingResult;
}

ara::core::Result<const std::uint32_t>
EcuCfgKeyManagerConfig::getUpdateCounter(const keystore::KeySlotIdType keyslotId) const
{
    auto keySlotUpdateCounter =
        ara::core::Result<const std::uint32_t>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    std::uint32_t UpdateCounter = static_cast<std::uint32_t>(0);

    auto result = ProcessKeyFileData(EnumKeyContentProp::get_key_updatecount,
                                     keyslotId,
                                     static_cast<void*>(&UpdateCounter),
                                     sizeof(UpdateCounter));

    if (!result.HasValue())
    {
        keySlotUpdateCounter.EmplaceError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    else
    {
        keySlotUpdateCounter.EmplaceValue(UpdateCounter);
    }

    return keySlotUpdateCounter;
}

ara::core::Result<CryptoProviderConfigMapping>
EcuCfgKeyManagerConfig::GetCryptoProviderConfigMapping() const
{
    CryptoProviderConfigMapping result;
    result.emplace("wolfssl", "WOLFCRYPT_PROVIDER");
    result.emplace("dummyCP", "DUMMY_CP");
    return result;
}

} // namespace config
} // namespace crypto
} // namespace svc
