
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

#include "config/flatcfg/DeploymentConfigFileManager.hpp"

#include "MockIDeploymentConfigFileManager.hpp"
#include "StubConfigFactoryEcucfg.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
namespace test
{
MockIDeploymentConfigFileManager* MockIDeploymentConfigFileManager::mPtr = nullptr;
}

DeploymentConfigFileManager::DeploymentConfigFileManager(): mKeyMConfig(config::GetInstance())
{
}

ara::core::Result<void> DeploymentConfigFileManager::UpdateDeploymentFileConfig(
    ksp::KeySlotId keyslotId,
    const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
    const std::uint8_t* payloadData,
    std::size_t payloadDataSize,
    std::uint32_t updateCounter)
{
    return test::MockIDeploymentConfigFileManager::mPtr->UpdateDeploymentFileConfig(keyslotId,
                                                                                   contentProps,
                                                                                   payloadData,
                                                                                   payloadDataSize,
                                                                                   updateCounter);
}

ara::core::Result<bool>
DeploymentConfigFileManager::IsPayloadEmpty(ksp::KeySlotId keyslotId) const
{
    return test::MockIDeploymentConfigFileManager::mPtr->IsPayloadEmpty(keyslotId);
}

ara::core::Result<void> DeploymentConfigFileManager::Clear(ksp::KeySlotId keySlotId)
{
    return test::MockIDeploymentConfigFileManager::mPtr->Clear(keySlotId);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
DeploymentConfigFileManager::GetContentProps(ksp::KeySlotId keyslotId) const
{
    return test::MockIDeploymentConfigFileManager::mPtr->GetContentProps(keyslotId);
}

ara::core::Result<void>
DeploymentConfigFileManager::GetPayloadData(ksp::KeySlotId keyslotId,
                                            std::uint8_t* keyBuffer,
                                            std::size_t keyBufferSize) const
{
    return test::MockIDeploymentConfigFileManager::mPtr->GetPayloadData(keyslotId,
                                                                       keyBuffer,
                                                                       keyBufferSize);
}

ara::core::Result<const std::uint32_t>
DeploymentConfigFileManager::GetUpdateCounter(const ksp::KeySlotId keyslotId) const
{
    return test::MockIDeploymentConfigFileManager::mPtr->GetUpdateCounter(keyslotId);
}

} // namespace config
} // namespace crypto
} // namespace svc
