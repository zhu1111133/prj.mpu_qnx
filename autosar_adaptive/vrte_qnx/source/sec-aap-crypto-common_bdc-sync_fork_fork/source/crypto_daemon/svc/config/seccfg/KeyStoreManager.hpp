/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_KEYSTOREMANAGER_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_KEYSTOREMANAGER_HPP

#include "CryptoProviderConfigParser.hpp"
#include "config/IKeyManagerConfig.hpp"
#include "config/seccfg/Cipher.hpp"
#include "config/seccfg/fs/Dir.hpp"
#include "ksp/deployment/IPersistantKeyManager.hpp"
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
using namespace svc::crypto;

using namespace svc::crypto;

class KeyStoreManager :
    public svc::crypto::config::IKeyManagerConfig,
    public svc::crypto::ksp::deployment::IPersistantKeyManager
{
public:
    KeyStoreManager() = delete;

    ///	Constructor
    KeyStoreManager(const Cipher& cipher,
                    fs::Dir& roDir,
                    fs::Dir& rwDir,
                    fs::Dir& cpDir,
                    core::StringView rootPath = "");

    core::Result<void> parse() override;

    core::Result<const KeySlotIdVecType>
    getAllKeySlotIds(ipc::crypto_providers::CryptoProviderId cryptoProvider) override;

    ara::core::Result<void> UpdateKeySlot(ksp::KeySlotId keyslotId,
                                          ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                          ksp::CryptoObjectHandleType& keyHandle,
                                          bool isExportable,
                                          std::uint32_t updateCounter = 0) override;

    ara::core::Result<void> CopyToKeySlot(ksp::KeySlotId keyslotId,
                                          ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                          ksp::CryptoObjectHandleType& copyHandle,
                                          bool isExportable,
                                          std::uint32_t updateCounter = 0) override;

    ara::core::Result<void> ImportKey(ksp::KeySlotId keyslotId,
                                      ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                      ksp::CryptoObjectHandleType& importHandle,
                                      bool isExportable,
                                      std::uint32_t updateCounter = 0) override;

    ara::core::Result<void>
    GetPlainTextKey(ksp::KeySlotId keyslotId,
                    ksp::IKeyStorageProvider::CryptoObject& plainTextObject) const override;

    ara::core::Result<void>
    ExportKey(ksp::KeySlotId keyslotId,
              ksp::IKeyStorageProvider::CryptoObject& exportObject) const override;

    core::Result<const std::uint32_t> GetUpdateCounter(const ksp::KeySlotId id) const override;

    core::Result<svc::crypto::ksp::KeySlotId>
    getKeySlotId(const core::InstanceSpecifier& instanceSpec, uid_t uid) const override;

    core::Result<ipc::crypto_providers::CryptoProviderId>
    getAssociatedProviderHandle(svc::crypto::ksp::KeySlotId keyslotId) const override;

    core::Result<bool> IsKeySlotEmpty(svc::crypto::ksp::KeySlotId keyslotId) const override;

    core::Result<void> Clear(svc::crypto::ksp::KeySlotId keyslotId) override;

    core::Result<keys::KeySlotPrototypeProps>
    getPrototypeProps(svc::crypto::ksp::KeySlotId keyslotId) const override;

    core::Result<svc::crypto::ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    GetContentProps(svc::crypto::ksp::KeySlotId keyslotId) const override;

    ara::core::Result<void> GetCryptoMaterial(ksp::KeySlotId keyslotId,
                                              std::uint8_t* buffer,
                                              std::size_t bufferSize) const override;

    core::Result<const svc::crypto::ksp::KeyDeploymentProperties>
    getKeyDeployment(const svc::crypto::ksp::KeySlotId keyslotId) const override;

    core::Result<svc::crypto::config::CryptoProviderConfigMapping>
    GetCryptoProviderConfigMapping() const override;

    core::Result<svc::crypto::config::CryptoProviderIdMapping>
    GetCryptoProviderIdMapping() const override;

    core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    GetCryptoProviderId(const ara::core::InstanceSpecifier& instanceSpec, uid_t uid) const override;

    ///	read header1 and decode it
    core::Result<seccfg::Header1T> LoadHeader1() const noexcept;

    ///	read header2, decrypt it and decode it
    ///	@param[in] cp
    ///	@param[in] ksp
    ///	@param[in] h1Key
    ///	@param[in] h1Nonce
    ///	@returns  @c Header2
    core::Result<seccfg::Header2T> LoadHeader2(ipc::crypto_providers::CryptoProviderId cp,
                                               svc::crypto::ksp::IKeyStorageProvider& ksp,
                                               svc::crypto::ksp::ResourceId h1Key,
                                               core::Span<const uint8_t> h1Nonce) const noexcept;

    ///	read read-only keyslot file, decrypt it and decode it
    ///	@param[in] file
    ///	@param[in] cp
    ///	@param[in] ksp
    ///	@param[in] h2Key
    ///	@param[in] h2Nonce
    ///	@returns  keyslot attributes
    core::Result<seccfg::KeySlotReadOnlyDataT>
    LoadReadOnlyKeySlot(const std::string& file,
                        ipc::crypto_providers::CryptoProviderId cp,
                        svc::crypto::ksp::IKeyStorageProvider& ksp,
                        svc::crypto::ksp::ResourceId h2Key,
                        core::Span<const uint8_t> h2Nonce) const noexcept;

    ///	read read-write keyslot file, decrypt it and decode it
    ///	@param[in] file
    ///	@param[in] cp
    ///	@param[in] ksp
    ///	@param[in] h2Key
    ///	@param[in] h2Nonce
    ///	@returns  keyslot attributes
    core::Result<seccfg::KeySlotReadWriteDataT>
    LoadReadWriteKeySlot(const std::string& file,
                         ipc::crypto_providers::CryptoProviderId cp,
                         svc::crypto::ksp::IKeyStorageProvider& ksp,
                         svc::crypto::ksp::ResourceId h2Key,
                         core::Span<const uint8_t> h2Nonce) const noexcept;

private:
    ///	updates values for keyslot such as content properties, key material, counter
    ///	@param[in] id keyslot identifier
    ///	@param[in] contentProps
    ///	@param[in] keyMaterial
    ///	@param[in] keyMaterialSize
    ///	@param[in] updateCounter
    ///	@return  result of the save id operation or some errors propogated by layers below
    core::Result<void>
    update(ksp::KeySlotId id,
           const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
           const std::uint8_t* keyMaterial,
           std::size_t keyMaterialSize,
           std::uint32_t updateCounter = 0U);

    ///	gets the possible errors when key material info is needed
    ///	@param[in] id keyslot identifier
    ///	@param[in] buffer
    ///	@param[in] bufferSize
    ///	@returns @c  kInvalidArgument
    core::Result<void>
    getKeyMaterial(ksp::KeySlotId id, std::uint8_t* buffer, std::size_t bufferSize) const;

    ///	save keyslot
    ///	@param[in] id keyslot identifier
    /// @return no value but some errors propogated by layers below
    core::Result<void> save(svc::crypto::ksp::KeySlotId id);

    ///	Verify if id is in range
    ///	@returns @c true if id is in range
    bool idInRange(svc::crypto::ksp::KeySlotId keyslotId) const;

    /// struct of type Header1T
    Header1T mH1{};

    /// struct of type Header2T
    Header2T mH2{};

    /// keyslots vector(read-only)
    std::vector<KeySlotReadOnlyDataT> mKeyslotsRO{};

    /// keyslots vector(read-write)
    std::vector<KeySlotReadWriteDataT> mKeyslotsRW{};

    /// Cipher reference
    const Cipher& mCipher;

    /// path of read-only dir
    core::String mRoDirPath;

    /// path of read-write dir
    core::String mRwDirPath;

    /// read-only dir
    fs::Dir& mRoDir;

    /// read-write dir
    fs::Dir& mRwDir;

    /// crypto provider configuration parser
    CryptoProviderConfigParser mProviderConfigParser;

    /// map between CryptoProvider InstanceSpecifier and its Name
    svc::crypto::config::CryptoProviderConfigMapping mProviderIspecToNameMapping{};

    /// map between CryptoProvider Name and its ID
    svc::crypto::config::CryptoProviderIdMapping mProviderNameToIdMapping{};
};

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
