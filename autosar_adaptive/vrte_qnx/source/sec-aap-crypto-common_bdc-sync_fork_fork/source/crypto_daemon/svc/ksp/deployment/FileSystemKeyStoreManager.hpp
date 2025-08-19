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

#ifndef KSP_DEPLOYMENT_FILE_SYSTEM_FILESYSTEMKEYSTORAGEMANAGER_HPP
#define KSP_DEPLOYMENT_FILE_SYSTEM_FILESYSTEMKEYSTORAGEMANAGER_HPP

#include <unordered_map>

#include "config/IDeploymentConfigFileManager.hpp"
#include "ksp/deployment/IPersistantKeyManager.hpp"

#include "ara/core/map.h"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{

class FileSystemKeyStoreManager : public IPersistantKeyManager
{
public:
    FileSystemKeyStoreManager(config::IDeploymentConfigFileManager::Uptr&& deploymentConfigFileManager);
    virtual ~FileSystemKeyStoreManager() = default;

    FileSystemKeyStoreManager(const FileSystemKeyStoreManager&) = delete;
    FileSystemKeyStoreManager& operator=(const FileSystemKeyStoreManager&) = delete;
    FileSystemKeyStoreManager(FileSystemKeyStoreManager&&) = delete;
    FileSystemKeyStoreManager& operator=(FileSystemKeyStoreManager&&) = delete;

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

    ara::core::Result<void> Clear(ksp::KeySlotId keyslotId) override;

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
    config::IDeploymentConfigFileManager::Uptr mConfigFileManager;
};

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif /* KSP_STATIC_DEPLOYMENT_FILE_SYSTEM_FILESYSTEMKEYSTORAGEMANAGER_HPP */
