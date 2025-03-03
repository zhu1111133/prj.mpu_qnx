#include "IpcCommonTypes.hpp"
#include "ara/core/result.h"
#include "config/flatcfg/EcuCfgKeyManagerConfig.hpp"
#include "key_slot_content_props.h"
#include "key_slot_prototype_props.h"
#include "ksp/IKeyStorageProvider.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
// EcuCfgKeyManagerConfig::EcuCfgKeyManagerConfig(){};
ara::core::Result<void> EcuCfgKeyManagerConfig::parse()
{
    return {};
}

ara::core::Result<void> EcuCfgKeyManagerConfig::update(
    keystore::KeySlotIdType keyslotId,
    const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
    const std::uint8_t* keyMaterial,
    std::size_t keyMaterialSize,
    std::uint32_t updateCounter)
{
    return {};
}

ara::core::Result<keystore::KeySlotIdType>
EcuCfgKeyManagerConfig::getKeySlotId(const ara::core::InstanceSpecifier& instanceSpec, uid_t) const
{
    return {keystore::KeySlotIdType{}};
}

ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
EcuCfgKeyManagerConfig::getAssociatedProviderHandle(keystore::KeySlotIdType keyslotId) const
{
    return {ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER};
}

ara::core::Result<bool>
EcuCfgKeyManagerConfig::isKeySlotEmpty(keystore::KeySlotIdType keyslotId) const
{
    return {true};
}

ara::core::Result<void> EcuCfgKeyManagerConfig::Clear(keystore::KeySlotIdType keySlotId)
{
    return {};
}

ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
EcuCfgKeyManagerConfig::getPrototypeProps(keystore::KeySlotIdType keyslotId) const
{
    ara::crypto::keys::KeySlotPrototypeProps p;
    return p;
}

ara::core::Result<keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
EcuCfgKeyManagerConfig::getContentProps(keystore::KeySlotIdType keyslotId) const
{
    return {keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType{}};
}

ara::core::Result<void> EcuCfgKeyManagerConfig::getKeyMaterial(keystore::KeySlotIdType keyslotId,
                                                               std::uint8_t* Keybuffer,
                                                               std::size_t bufSize) const
{
    return {};
}

ara::core::Result<const std::uint32_t>
EcuCfgKeyManagerConfig::getUpdateCounter(const keystore::KeySlotIdType keyslotId) const
{
    return {0};
}

size_t EcuCfgKeyManagerConfig::getFileSize(const std::string& filePath)
{
    return 0;
}
size_t EcuCfgKeyManagerConfig::getRequiredFileSize(size_t payloadSize)
{
    return 0;
}
bool EcuCfgKeyManagerConfig::doesFileExist(const std::string& filePath)
{
    return true;
}
ara::core::Result<bool> EcuCfgKeyManagerConfig::isFileEmpty(const std::string& filePath)
{
    return {true};
}
ara::core::Result<const FlatCfgParser::DeploymentType*>
EcuCfgKeyManagerConfig::getDeployment(keystore::KeySlotIdType keyslotId) const
{
    return {nullptr};
}
ara::core::Result<void>
EcuCfgKeyManagerConfig::ProcessKeyFileData(EnumKeyContentProp keyPropValue,
                                           keystore::KeySlotIdType keyslotId,
                                           void* KeyPropBuffer,
                                           std::size_t bufSize) const
{
    return {};
}
ara::core::Result<void> EcuCfgKeyManagerConfig::saveToFile(
    const std::string& filePath,
    const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
    const std::uint8_t* keyMaterial,
    std::size_t keyMaterialSize,
    std::uint32_t updateCounter)
{
    return {};
}

ara::core::Result<const IKeyManagerConfig::KeySlotIdVecType>
EcuCfgKeyManagerConfig::getAllKeySlotIds(ara::crypto::ipc::crypto_providers::CryptoProviderId HandleType)
{
    return {{}};
}

ara::core::Result<CryptoProviderConfigMapping>
EcuCfgKeyManagerConfig::GetCryptoProviderConfigMapping() const
{
    return {{}};
}

} // namespace config
} // namespace crypto
} // namespace svc
