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

ara::core::Result<ksp::KeySlotId>
EcuCfgKeyManagerConfig::getKeySlotId(const ara::core::InstanceSpecifier& instanceSpec, uid_t subject_uid) const
{
    return {ksp::KeySlotId{}};
}

ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
EcuCfgKeyManagerConfig::getAssociatedProviderHandle(ksp::KeySlotId keyslotId) const
{
    return {ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER};
}

ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
EcuCfgKeyManagerConfig::getPrototypeProps(ksp::KeySlotId keyslotId) const
{
    ara::crypto::keys::KeySlotPrototypeProps p;
    return p;
}

ara::core::Result<const svc::crypto::ksp::KeyDeploymentProperties>
EcuCfgKeyManagerConfig::getKeyDeployment(const svc::crypto::ksp::KeySlotId keyslotId) const
{
    return ara::core::Result<const svc::crypto::ksp::KeyDeploymentProperties>::FromError(
        ara::crypto::CryptoErrc::kInvalidArgument);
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
ara::core::Result<CryptoProviderIdMapping>
EcuCfgKeyManagerConfig::GetCryptoProviderIdMapping() const
{
    return {{}};
}

ara::core::Result<std::uint16_t>
EcuCfgKeyManagerConfig::GetCryptoProviderId(
    const ara::core::InstanceSpecifier& instanceSpec, uid_t) const
{
    return {{}};
}

} // namespace config
} // namespace crypto
} // namespace svc
