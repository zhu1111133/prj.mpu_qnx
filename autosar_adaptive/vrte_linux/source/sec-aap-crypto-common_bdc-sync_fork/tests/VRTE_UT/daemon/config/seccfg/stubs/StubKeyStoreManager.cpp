#include "ara/crypto/common/crypto_error_domain.h"
#include "config/seccfg/KeyStoreManager.hpp"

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
                                 const FsUtil& fs,
                                 const std::string& rootPath):
    mRootPath{rootPath},
    mCipher{cipher},
    mFs{fs},
    mCPConfigParser{fs}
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

core::Result<void> KeyStoreManager::update(
    svc::crypto::keystore::KeySlotIdType id,
    const svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&
        contentProps,
    const std::uint8_t* keyMaterial,
    std::size_t keyMaterialSize,
    std::uint32_t updateCounter)
{
    return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
}

core::Result<svc::crypto::keystore::KeySlotIdType>
KeyStoreManager::getKeySlotId(const core::InstanceSpecifier& iSpec, uid_t peerUid) const
{
    return core::Result<svc::crypto::keystore::KeySlotIdType>::FromError(
        CryptoErrc::kUnreservedResource);
}

core::Result<ipc::crypto_providers::CryptoProviderId>
KeyStoreManager::getAssociatedProviderHandle(svc::crypto::keystore::KeySlotIdType id) const
{
    return core::Result<ipc::crypto_providers::CryptoProviderId>::FromError(
        CryptoErrc::kInvalidArgument);
}

core::Result<bool> KeyStoreManager::isKeySlotEmpty(svc::crypto::keystore::KeySlotIdType id) const
{
    return core::Result<bool>::FromError(CryptoErrc::kInvalidArgument);
}

core::Result<void> KeyStoreManager::Clear(svc::crypto::keystore::KeySlotIdType id)
{
    return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
}

core::Result<keys::KeySlotPrototypeProps>
KeyStoreManager::getPrototypeProps(svc::crypto::keystore::KeySlotIdType id) const
{
    return core::Result<keys::KeySlotPrototypeProps>::FromError(CryptoErrc::kInvalidArgument);
}

core::Result<svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
KeyStoreManager::getContentProps(svc::crypto::keystore::KeySlotIdType id) const
{
    return core::Result<
        svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
        FromError(CryptoErrc::kInvalidArgument);
}

core::Result<void> KeyStoreManager::getKeyMaterial(svc::crypto::keystore::KeySlotIdType id,
                                                   std::uint8_t* buffer,
                                                   std::size_t bufferSize) const
{
    return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
}

core::Result<const std::uint32_t>
KeyStoreManager::getUpdateCounter(const svc::crypto::keystore::KeySlotIdType id) const
{
    return core::Result<const std::uint32_t>::FromError(CryptoErrc::kInvalidArgument);
}

core::Result<CryptoProviderConfigMapping> KeyStoreManager::GetCryptoProviderConfigMapping() const
{
    return {{}};
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
