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

#include "ksp/deployment/HardwareKeyStoreManager.hpp"

#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{

using namespace ara::crypto;

HardwareKeyStoreManager::HardwareKeyStoreManager(
    std::unique_ptr<config::IDeploymentConfigFileManager>&& deploymentConfigFileManager):
    mConfigFileManager(std::move(deploymentConfigFileManager)),
    mKeyMConfig(config::GetInstance())
{
}

ara::core::Result<void>
HardwareKeyStoreManager::UpdateKeySlot(ksp::KeySlotId keyslotId,
                                       ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                       ksp::CryptoObjectHandleType& keyHandle,
                                       bool isExportable,
                                       std::uint32_t updateCounter)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<void>
HardwareKeyStoreManager::CopyToKeySlot(ksp::KeySlotId keyslotId,
                                       ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                       ksp::CryptoObjectHandleType& copyHandle,
                                       bool isExportable,
                                       std::uint32_t updateCounter)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<void>
HardwareKeyStoreManager::ImportKey(ksp::KeySlotId keyslotId,
                                   ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                   ksp::CryptoObjectHandleType& importHandle,
                                   bool isExportable,
                                   std::uint32_t updateCounter)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

template<typename T>
ara::core::Result<void> HardwareKeyStoreManager::doPersistantKeyModification(
    ksp::KeySlotId keyslotId,
    ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
    ksp::CryptoObjectHandleType& sourceHandle,
    ksp::IKeyStorageProvider::CryptoObject sourceInfo,
    bool isExportable,
    std::uint32_t updateCounter,
    bool doContainerUpdate,
    T func)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<bool>
HardwareKeyStoreManager::IsKeySlotEmpty(ksp::KeySlotId keyslotId) const
{
    return ara::core::Result<bool>::FromValue(false);
}

ara::core::Result<void> HardwareKeyStoreManager::Clear(ksp::KeySlotId keySlotId)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
HardwareKeyStoreManager::GetContentProps(ksp::KeySlotId keyslotId) const
{
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
        FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<void>
HardwareKeyStoreManager::GetCryptoMaterial(ksp::KeySlotId keyslotId,
                                           std::uint8_t* buffer,
                                           std::size_t bufferSize) const
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<void> HardwareKeyStoreManager::GetPlainTextKey(
    ksp::KeySlotId keyslotId,
    ksp::IKeyStorageProvider::CryptoObject& plainTextObject) const
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<void>
HardwareKeyStoreManager::ExportKey(ksp::KeySlotId keyslotId,
                                   ksp::IKeyStorageProvider::CryptoObject& exportObject) const
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<const std::uint32_t>
HardwareKeyStoreManager::GetUpdateCounter(const ksp::KeySlotId keyslotId) const
{
    return ara::core::Result<const std::uint32_t>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
HardwareKeyStoreManager::getSlotInfo(ksp::KeySlotId keyslotId) const
{
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(
        ara::crypto::CryptoErrc::kLogicFault);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
HardwareKeyStoreManager::createSlotInfo(ksp::KeySlotId keyslotId)
{
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(
        ara::crypto::CryptoErrc::kLogicFault);
}

providers::PersistentKeyStorage::Uptr HardwareKeyStoreManager::getKeyManagerProvider(
    ara::crypto::ipc::crypto_providers::CryptoProviderId provider) const
{
    return nullptr;
}

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
