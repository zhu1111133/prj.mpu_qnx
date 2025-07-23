//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef KSP_DEPLOYMENT_HARDWARE_HARDWAREKEYSTORAGEMANAGER_HPP
#define KSP_DEPLOYMENT_HARDWARE_HARDWAREKEYSTORAGEMANAGER_HPP

#include "ara/core/map.h"
#include <unordered_map>

#include "config/IDeploymentConfigFileManager.hpp"
#include "ksp/deployment/IPersistantKeyManager.hpp"
#include "providers/PersistentKeyStorage.hpp"

#include "config/ConfigFactory.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{

class HardwareKeyStoreManager : public IPersistantKeyManager
{
public:
    HardwareKeyStoreManager(config::IDeploymentConfigFileManager::Uptr&& deploymentConfigFileManager);
    virtual ~HardwareKeyStoreManager() = default;

    HardwareKeyStoreManager(const HardwareKeyStoreManager&) = delete;
    HardwareKeyStoreManager& operator=(const HardwareKeyStoreManager&) = delete;
    HardwareKeyStoreManager(HardwareKeyStoreManager&&) = delete;
    HardwareKeyStoreManager& operator=(HardwareKeyStoreManager&&) = delete;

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

    ara::core::Result<bool> IsKeySlotEmpty(ksp::KeySlotId keyslotId) const override;

    ara::core::Result<void> Clear(ksp::KeySlotId keySlotId) override;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    GetContentProps(ksp::KeySlotId keyslotId) const override;

    ara::core::Result<void> GetCryptoMaterial(ksp::KeySlotId keyslotId,
                                              std::uint8_t* buffer,
                                              std::size_t bufferSize) const override;

    ara::core::Result<void>
    GetPlainTextKey(ksp::KeySlotId keyslotId,
                    ksp::IKeyStorageProvider::CryptoObject& plainTextObject) const override;

    ara::core::Result<void>
    ExportKey(ksp::KeySlotId keyslotId,
              ksp::IKeyStorageProvider::CryptoObject& exportObject) const override;

    ara::core::Result<const std::uint32_t>
    GetUpdateCounter(const ksp::KeySlotId keyslotId) const override;

private:
    providers::PersistentKeyStorage::Uptr
    getKeyManagerProvider(ara::crypto::ipc::crypto_providers::CryptoProviderId provider) const;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    getSlotInfo(ksp::KeySlotId keyslotId) const;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    createSlotInfo(ksp::KeySlotId keyslotId);

    template<typename T>
    ara::core::Result<void>
    doPersistantKeyModification(ksp::KeySlotId keyslotId,
                                ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                ksp::CryptoObjectHandleType& sourceHandle,
                                ksp::IKeyStorageProvider::CryptoObject sourceInfo,
                                bool isExportable,
                                std::uint32_t updateCounter,
                                bool doContainerUpdate,
                                T func);

    config::IDeploymentConfigFileManager::Uptr mConfigFileManager;
    config::IKeyManagerConfig& mKeyMConfig;
};

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif /* KSP_STATIC_DEPLOYMENT_HARDWARE_HARDWAREKEYSTORAGEMANAGER_HPP */
