//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      EcuCfgKeyManagerConfig.hpp
/// @brief     Key manager config realization for flatcfg
/// @copyright Robert Bosch GmbH  2018
/// @author

#ifndef ECUCFGKEYMANAGERCONFIG_HPP
#define ECUCFGKEYMANAGERCONFIG_HPP

#include <unordered_map>

#include "../IKeyManagerConfig.hpp" // FIXME: do NOT use relative path
#include "ara/core/map.h"

#include "FlatCfgParser.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
///	@brief Concrete class for key manager config , realization for flatcfg
/// @details provides methods to handle key management configuration
/// @implements IKeyManagerConfig
/// as described TPS manifest specification  in AUTOSASR AP manifest  and vrte specific config
class EcuCfgKeyManagerConfig : public IKeyManagerConfig
{
public:
/* RULECHECKER_comment(5, 1, check_min_instructions,
"check_min_instructions is not a required rule in PWI. Empty constructor and destructor should not be  \
considered as a rule violation anyway", false) */
    EcuCfgKeyManagerConfig() = default;
    ~EcuCfgKeyManagerConfig() override {};

    EcuCfgKeyManagerConfig(const EcuCfgKeyManagerConfig&) = delete;
    EcuCfgKeyManagerConfig& operator=(const EcuCfgKeyManagerConfig&) = delete;
    EcuCfgKeyManagerConfig(EcuCfgKeyManagerConfig&&) = delete;
    EcuCfgKeyManagerConfig& operator=(EcuCfgKeyManagerConfig&&) = delete;

    ara::core::Result<void> parse() override;

    ara::core::Result<void>
    update(keystore::KeySlotIdType keyslotId,
           const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
           const std::uint8_t* keyMaterial,
           std::size_t keyMaterialSize,
           std::uint32_t updateCounter = static_cast<std::uint32_t>(0)) override;

    ara::core::Result<keystore::KeySlotIdType>
    getKeySlotId(const ara::core::InstanceSpecifier& instanceSpec, uid_t) const override;

    ara::core::Result<const IKeyManagerConfig::KeySlotIdVecType>
    getAllKeySlotIds(ara::crypto::ipc::crypto_providers::CryptoProviderId HandleType) override;

    ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    getAssociatedProviderHandle(keystore::KeySlotIdType keyslotId) const override;

    ara::core::Result<bool> isKeySlotEmpty(keystore::KeySlotIdType keyslotId) const override;

    ara::core::Result<void> Clear(keystore::KeySlotIdType keySlotId) override;

    ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
    getPrototypeProps(keystore::KeySlotIdType keyslotId) const override;

    ara::core::Result<keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    getContentProps(keystore::KeySlotIdType keyslotId) const override;

    ara::core::Result<void> getKeyMaterial(keystore::KeySlotIdType keyslotId,
                                           std::uint8_t* Keybuffer,
                                           std::size_t bufSize) const override;

    ara::core::Result<const std::uint32_t>
    getUpdateCounter(const keystore::KeySlotIdType keyslotId) const override;

    ara::core::Result<CryptoProviderConfigMapping> GetCryptoProviderConfigMapping() const override;

private:
    /// @brief Enumeration for key properties and key material
    enum class EnumKeyContentProp : std::uint32_t
    {
        /// Get Storage header
        get_key_updatecount = 0,
        /// Get Key Content Properties
        get_key_prop = 1,
        /// Get Key Material
        get_key = 2

    };

    using KeySlotMapType =
        ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>;

    enum class ObjectEncoding : std::uint32_t
    {
        undefined = 0,
        raw,
        der,
        pem
    };

    struct PersistentStorageHeaderType
    {
        uint32_t mMetadataVersionNumber;
        ObjectEncoding mObjectEncoding;
        uint32_t mExportAllowed;
        uint32_t mUpdateCounter;
        uint32_t mSkekEnabled;
        ara::crypto::CryptoObjectUid mSkekReference;
        std::array<std::uint8_t, 16> mSkekIv;
    };

    using PersistentStoragePayloadPropertiesType = struct
    {
        std::size_t mObjectSize;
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

    static const decltype(PersistentStorageHeaderType::mMetadataVersionNumber) m_META_DATA_VERSION = static_cast<std::uint32_t> (0);

    ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration = {
            {1, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot1")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
					 static_cast<std::size_t> (4096), // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
					 static_cast<std::int32_t> (100),   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
                 std::make_pair("SWKeyFile", "/opt/vrte/crypto_daemon/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},

            {2, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
					 static_cast<std::size_t> (4096), // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
					 static_cast<std::int32_t> (100),   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
                 // todo : remove once config ecucfg issues are resolved
				 std::make_pair("SWKeyFile", "/opt/vrte/crypto_daemon/per/type2/customkeyslot2.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {3, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot3")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
					 static_cast<std::size_t> (4096), // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
					 static_cast<std::int32_t> (100),   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/crypto_daemon/per/type2/customkeyslot3.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {4, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot4")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
					 static_cast<std::size_t> (4096), // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
					 static_cast<std::int32_t> (100),   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },

				 std::make_pair("SWKeyFile", "/opt/vrte/crypto_daemon/per/type2/customkeyslot4.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {5, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/customkeyslot5")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
					 static_cast<std::size_t> (4096), // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
					 static_cast<std::int32_t> (100),   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/crypto_daemon/per/type2/customkeyslot5.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {6, // KeySlotHandle
             {
                //Hardcoded Keyslot is used by UCM and QT app. Need to be removed when arxml config is used for the same.
                 {ara::core::InstanceSpecifier("ucm_aap_pkgmanager/ucm_aap_pkgmanager_Executable/"
                                               "RSCP_UCM/ucm_VerifierPublicKey")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
					 static_cast<std::size_t> (100), // mSlotCapacity
                     ara::crypto::CryptoObjectType::kPublicKey,
                     false, // mAllocateSpareSlot
                     false, // mAllowContentTypeChange
					 static_cast<std::int32_t> (100),   // Max update allowed
                     true,  // mExportAllowed
                     ara::crypto::kAllowVerification,
                 },
				 std::make_pair("SWKeyFile", "/opt/vrte/crypto_daemon/per/type2/ucm_verifier_Pub.bin"),
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }}

        };

    static size_t getFileSize(const std::string& filePath);
    static size_t getRequiredFileSize(size_t payloadSize);
    static bool doesFileExist(const std::string& filePath);
    static ara::core::Result<bool> isFileEmpty(const std::string& filePath);
    ara::core::Result<const FlatCfgParser::DeploymentType*>
    getDeployment(keystore::KeySlotIdType keyslotId) const;
    ara::core::Result<void> ProcessKeyFileData(EnumKeyContentProp keyPropValue,
                                               keystore::KeySlotIdType keyslotId,
                                               void* KeyPropBuffer,
                                               std::size_t bufSize) const;
    static ara::core::Result<void> saveToFile(
        const std::string& filePath,
        const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
        const std::uint8_t* keyMaterial,
        std::size_t keyMaterialSize,
        std::uint32_t updateCounter);
};

} // namespace config
} // namespace crypto
} // namespace svc

#endif /* ECUCFGKEYMANAGERCONFIG_HPP */
