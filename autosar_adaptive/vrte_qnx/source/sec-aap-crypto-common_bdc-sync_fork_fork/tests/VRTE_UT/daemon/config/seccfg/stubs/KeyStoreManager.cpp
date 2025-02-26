#include "config/seccfg/KeyStoreManager.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace config
{
namespace seccfg
{
using namespace svc::crypto::config;

KeyStoreManager::KeyStoreManager(const Cipher& cipher,
                                 fs::Dir& roDir,
                                 fs::Dir& rwDir,
                                 fs::Dir& cpDir,
                                 core::StringView rootPath):
    mCipher{cipher},
    mRoDir{roDir},
    mRwDir{rwDir},
    mProviderConfigParser{cpDir, rootPath}
{
}

core::Result<void> KeyStoreManager::parse()
{
    return core::Result<void>::FromError(CryptoErrc::kUnexpectedValue);
}

core::Result<const IKeyManagerConfig::KeySlotIdVecType>
KeyStoreManager::getAllKeySlotIds(ipc::crypto_providers::CryptoProviderId cryptoProvider)
{
    return core::Result<const IKeyManagerConfig::KeySlotIdVecType>::FromError(
        CryptoErrc::kInvalidArgument);
}

ara::core::Result<void>
KeyStoreManager::UpdateKeySlot(ksp::KeySlotId keyslotId,
                               ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                               ksp::CryptoObjectHandleType& keyHandle,
                               bool isExportable,
                               std::uint32_t updateCounter)
{
    return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
}

ara::core::Result<void>
KeyStoreManager::CopyToKeySlot(ksp::KeySlotId keyslotId,
                               ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                               ksp::CryptoObjectHandleType& copyHandle,
                               bool isExportable,
                               std::uint32_t updateCounter)
{
    return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
}

ara::core::Result<void>
KeyStoreManager::ImportKey(ksp::KeySlotId keyslotId,
                           ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                           ksp::CryptoObjectHandleType& importHandle,
                           bool isExportable,
                           std::uint32_t updateCounter)
{
    return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
}

ara::core::Result<void>
KeyStoreManager::GetPlainTextKey(ksp::KeySlotId keyslotId,
                                 ksp::IKeyStorageProvider::CryptoObject& plainTextObject) const
{
    return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
}

ara::core::Result<void>
KeyStoreManager::ExportKey(ksp::KeySlotId keyslotId,
                           ksp::IKeyStorageProvider::CryptoObject& exportObject) const
{
    return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
}

core::Result<svc::crypto::ksp::KeySlotId>
KeyStoreManager::getKeySlotId(const core::InstanceSpecifier& iSpec, uid_t peerUid) const
{
    return core::Result<svc::crypto::ksp::KeySlotId>::FromError(CryptoErrc::kUnreservedResource);
}

core::Result<ipc::crypto_providers::CryptoProviderId>
KeyStoreManager::getAssociatedProviderHandle(svc::crypto::ksp::KeySlotId id) const
{
    return core::Result<ipc::crypto_providers::CryptoProviderId>::FromError(
        CryptoErrc::kInvalidArgument);
}

core::Result<bool> KeyStoreManager::IsKeySlotEmpty(svc::crypto::ksp::KeySlotId id) const
{
    return core::Result<bool>::FromError(CryptoErrc::kInvalidArgument);
}

core::Result<void> KeyStoreManager::Clear(svc::crypto::ksp::KeySlotId id)
{
    return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
}

core::Result<keys::KeySlotPrototypeProps>
KeyStoreManager::getPrototypeProps(svc::crypto::ksp::KeySlotId id) const
{
    return core::Result<keys::KeySlotPrototypeProps>::FromError(CryptoErrc::kInvalidArgument);
}

core::Result<svc::crypto::ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
KeyStoreManager::GetContentProps(svc::crypto::ksp::KeySlotId id) const
{
    return core::Result<
        svc::crypto::ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
        FromError(CryptoErrc::kInvalidArgument);
}

core::Result<void> KeyStoreManager::getKeyMaterial(svc::crypto::ksp::KeySlotId id,
                                                   std::uint8_t* buffer,
                                                   std::size_t bufferSize) const
{
    return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
}

core::Result<const std::uint32_t>
KeyStoreManager::GetUpdateCounter(const svc::crypto::ksp::KeySlotId id) const
{
    return core::Result<const std::uint32_t>::FromError(CryptoErrc::kInvalidArgument);
}

ara::core::Result<void> KeyStoreManager::GetCryptoMaterial(ksp::KeySlotId keyslotId,
                                                           std::uint8_t* buffer,
                                                           std::size_t bufferSize) const
{
    return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
}

core::Result<const svc::crypto::ksp::KeyDeploymentProperties>
KeyStoreManager::getKeyDeployment(const svc::crypto::ksp::KeySlotId id) const
{
    return core::Result<const svc::crypto::ksp::KeyDeploymentProperties>::FromError(
        CryptoErrc::kInvalidArgument);
}

core::Result<CryptoProviderConfigMapping> KeyStoreManager::GetCryptoProviderConfigMapping() const
{
    return {{}};
}

ara::core::Result<CryptoProviderIdMapping> KeyStoreManager::GetCryptoProviderIdMapping() const
{
    return {{}};
}

ara::core::Result<std::uint16_t>
KeyStoreManager::GetCryptoProviderId(const ara::core::InstanceSpecifier& instanceSpec,
                                     uid_t peerUid) const
{
    return {{}};
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
