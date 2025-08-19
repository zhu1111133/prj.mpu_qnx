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

#ifndef KSP_DEPLOYMENT_IPERSISTANTKEYMANAGER_DEPLOYMENTCONFIGFILEMANAGER_HPP
#define KSP_DEPLOYMENT_IPERSISTANTKEYMANAGER_DEPLOYMENTCONFIGFILEMANAGER_HPP

#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"

#include "ara/crypto/keys/key_slot_content_props.h"
#include "ara/crypto/keys/key_slot_prototype_props.h"

#include "config/IDeploymentConfigFileManager.hpp"
#include "IpcCommonTypes.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "ksp/KeyStorageProviderHandles.hpp"

#include "config/ConfigFactory.hpp"

namespace svc
{
namespace crypto
{
namespace config
{

// Helper class for handling the bin file for the keyslot in RB uses case
class DeploymentConfigFileManager : public IDeploymentConfigFileManager
{
public:
    DeploymentConfigFileManager();
    ~DeploymentConfigFileManager() = default;

    DeploymentConfigFileManager(const DeploymentConfigFileManager&) = delete;
    DeploymentConfigFileManager& operator=(const DeploymentConfigFileManager&) = delete;
    DeploymentConfigFileManager(DeploymentConfigFileManager&&) = delete;
    DeploymentConfigFileManager& operator=(DeploymentConfigFileManager&&) = delete;

    /**
     * @brief This is the helper function which helps in updating
     * the bin file in the RB consept of key storage. The call will
     * check for the contetn properties which is written to the
     * keyslot file for the target provider and deployment
     *
     * @param keyslotId
     * @param contentProps
     * @param payloadData
     * @param payloadDataSize
     * @param updateCounter
     * @return ara::core::Result<void>
     */
    ara::core::Result<void> UpdateDeploymentFileConfig(
        ksp::KeySlotId keyslotId,
        const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
        const std::uint8_t* payloadData,
        std::size_t payloadDataSize,
        std::uint32_t updateCounter = 0);

    ara::core::Result<bool> IsPayloadEmpty(ksp::KeySlotId keyslotId) const;

    ara::core::Result<void> Clear(ksp::KeySlotId keySlotId);

    ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    GetContentProps(ksp::KeySlotId keyslotId) const;

    ara::core::Result<void> GetPayloadData(ksp::KeySlotId keyslotId,
                                           std::uint8_t* keyBuffer,
                                           std::size_t keyBufferSize) const;

    ara::core::Result<const std::uint32_t>
    GetUpdateCounter(const ksp::KeySlotId keyslotId) const;

private:
    /// @brief Enumeration for key properties and key material
    enum class EnumKeyContentProp : std::uint32_t
    {
        /// Get Storage header
        kGetKeyUpdatecount = 0,
        /// Get Key Content Properties
        kGetKeyProp = 1,
        /// Get Key Material
        kGetKey = 2

    };

    // enum class ObjectEncoding : std::uint32_t
    //{
    //     undefined = 0,
    //     raw,
    //     der,
    //     pem
    // };

    struct PersistentStorageHeaderType
    {
        uint32_t mMetadataVersionNumber;
        ksp::CryptoMaterialEncodingFormat mObjectEncoding;
        uint32_t mExportAllowed;
        uint32_t mUpdateCounter;
        uint32_t mSkekEnabled;
        ara::crypto::CryptoObjectUid mSkekReference;
        std::array<std::uint8_t, 16> mSkekIv;
    };

    using PersistentStoragePayloadPropertiesType = struct
    {
        std::size_t mObjectSize;
        std::size_t mPayloadSize;
        ara::crypto::CryptoAlgId mAlgId;
        ara::crypto::AllowedUsageFlags mContentAllowedUsage;
        ara::crypto::CryptoObjectType mObjectType;
        ara::crypto::CryptoObjectUid mObjectUid;
    };

    using PersistentStoragePayloadData = void*;
    using PersistentStorageFooterType = struct
    {
        std::array<std::uint8_t, 16> mCmac;
    };

    static const decltype(PersistentStorageHeaderType::mMetadataVersionNumber)
        kMetaDataVersionNumber{static_cast<std::uint32_t>(0)};

    static size_t getFileSize(const std::string& filePath);
    static size_t getRequiredFileSize(size_t payloadSize);
    static bool doesFileExist(const std::string& filePath);

    static ara::core::Result<bool> isFileEmpty(const std::string& filePath);

    ara::core::Result<void> processKeyFileData(EnumKeyContentProp keyPropValue,
                                               ksp::KeySlotId keyslotId,
                                               void* keyPropBuffer,
                                               std::size_t bufferSize) const;

    static ara::core::Result<void> saveToFile(
        const std::string& filePath,
        const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
        const std::uint8_t* payloadData,
        std::size_t payloadDataSize,
        std::uint32_t updateCounter);

    config::IKeyManagerConfig& mKeyMConfig;
};

} // namespace config
} // namespace crypto
} // namespace svc

#endif
