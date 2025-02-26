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

#include "ksp/deployment/FileSystemKeyStoreManager.hpp"

#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{

FileSystemKeyStoreManager::FileSystemKeyStoreManager(
    std::unique_ptr<config::IDeploymentConfigFileManager>&& deploymentConfigFileManager):
    mConfigFileManager(std::move(deploymentConfigFileManager))
{
}

ara::core::Result<void>
FileSystemKeyStoreManager::UpdateKeySlot(ksp::KeySlotId keyslotId,
                                         ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                         ksp::CryptoObjectHandleType& keyHandle,
                                         bool isExportable,
                                         std::uint32_t updateCounter)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<void>
FileSystemKeyStoreManager::CopyToKeySlot(ksp::KeySlotId keyslotId,
                                         ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                         ksp::CryptoObjectHandleType& copyHandle,
                                         bool isExportable,
                                         std::uint32_t updateCounter)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<void>
FileSystemKeyStoreManager::ImportKey(ksp::KeySlotId keyslotId,
                                     ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                     ksp::CryptoObjectHandleType& importHandle,
                                     bool isExportable,
                                     std::uint32_t updateCounter)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<bool>
FileSystemKeyStoreManager::IsKeySlotEmpty(ksp::KeySlotId keyslotId) const
{
    return false;
}

ara::core::Result<void> FileSystemKeyStoreManager::Clear(ksp::KeySlotId keySlotId)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
FileSystemKeyStoreManager::GetContentProps(ksp::KeySlotId keyslotId) const
{
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
        FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<void>
FileSystemKeyStoreManager::GetCryptoMaterial(ksp::KeySlotId keyslotId,
                                             std::uint8_t* buffer,
                                             std::size_t bufferSize) const
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
}

ara::core::Result<void> FileSystemKeyStoreManager::GetPlainTextKey(
    ksp::KeySlotId keyslotId,
    ksp::IKeyStorageProvider::CryptoObject& plainTextObject) const
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<void> FileSystemKeyStoreManager::ExportKey(
    ksp::KeySlotId keyslotId,
    ksp::IKeyStorageProvider::CryptoObject& exportObject) const
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<const std::uint32_t>
FileSystemKeyStoreManager::GetUpdateCounter(const ksp::KeySlotId keyslotId) const
{
    return ara::core::Result<const std::uint32_t>::FromError(
        ara::crypto::CryptoErrc::kRuntimeFault);
}

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
