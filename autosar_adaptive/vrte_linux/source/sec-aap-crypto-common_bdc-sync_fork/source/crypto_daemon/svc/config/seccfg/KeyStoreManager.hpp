#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_KEYSTOREMANAGER_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_KEYSTOREMANAGER_HPP

#include "CryptoProviderConfigParser.hpp"
#include "config/IKeyManagerConfig.hpp"
#include "config/seccfg/Cipher.hpp"
#include "config/seccfg/FsUtil.hpp"
#include "seccfg_config_schema_generated.h"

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

class KeyStoreManager : public svc::crypto::config::IKeyManagerConfig
{
public:
    KeyStoreManager(const Cipher& cipher, const FsUtil& fs, const std::string& rootPath = std::string(""));

    core::Result<void> parse() override;

    core::Result<const KeySlotIdVecType>
    getAllKeySlotIds(ipc::crypto_providers::CryptoProviderId cryptoProvider) override;

    core::Result<void>
    update(svc::crypto::keystore::KeySlotIdType keyslotId,
           const svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&
               contentProps,
           const std::uint8_t* keyMaterial,
           std::size_t keyMaterialSize,
           std::uint32_t updateCounter = 0U) override;

    core::Result<svc::crypto::keystore::KeySlotIdType>
    getKeySlotId(const core::InstanceSpecifier& instanceSpec, uid_t uid) const override;

    core::Result<ipc::crypto_providers::CryptoProviderId>
    getAssociatedProviderHandle(svc::crypto::keystore::KeySlotIdType keyslotId) const override;

    core::Result<bool>
    isKeySlotEmpty(svc::crypto::keystore::KeySlotIdType keyslotId) const override;

    core::Result<void> Clear(svc::crypto::keystore::KeySlotIdType keyslotId) override;

    core::Result<keys::KeySlotPrototypeProps>
    getPrototypeProps(svc::crypto::keystore::KeySlotIdType keyslotId) const override;

    core::Result<svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    getContentProps(svc::crypto::keystore::KeySlotIdType keyslotId) const override;

    core::Result<void> getKeyMaterial(svc::crypto::keystore::KeySlotIdType keyslotId,
                                      std::uint8_t* buf,
                                      std::size_t bufSize) const override;

    core::Result<const std::uint32_t>
    getUpdateCounter(const svc::crypto::keystore::KeySlotIdType keyslotId) const override;

    core::Result<svc::crypto::config::CryptoProviderConfigMapping>
    GetCryptoProviderConfigMapping() const override;

private:
    core::Result<seccfg::Header1T>
    loadHeader1(const std::string& file, ipc::crypto_providers::CryptoProviderId cp) const noexcept;

    core::Result<seccfg::Header2T> loadHeader2(const std::string& file,
                                               ipc::crypto_providers::CryptoProviderId cp,
                                               svc::crypto::keystore::IKeyStorageProvider& ksp,
                                               svc::crypto::keystore::ResourceId h1Key,
                                               core::Span<const uint8_t> h1Nonce) const noexcept;

    core::Result<seccfg::KeySlotT> loadKeySlot(const std::string& file,
                                               ipc::crypto_providers::CryptoProviderId cp,
                                               svc::crypto::keystore::IKeyStorageProvider& ksp,
                                               svc::crypto::keystore::ResourceId h2Key,
                                               core::Span<const uint8_t> h2Nonce) const noexcept;

    core::Result<void> save(svc::crypto::keystore::KeySlotIdType id);
    bool idInRange(svc::crypto::keystore::KeySlotIdType keyslotId) const;

    Header1T mH1{};
    Header2T mH2{};
    std::vector<KeySlotT> mKeyslots{};

    std::string mRootPath;
    const Cipher& mCipher;
    const FsUtil& mFs;

    CryptoProviderConfigParser mCPConfigParser;
    svc::crypto::config::CryptoProviderConfigMapping mCPMapping{};
};

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
