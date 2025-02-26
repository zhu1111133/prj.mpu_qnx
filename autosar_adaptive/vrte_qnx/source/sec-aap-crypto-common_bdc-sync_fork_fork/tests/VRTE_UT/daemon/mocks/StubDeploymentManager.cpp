//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 Robert Bosch GmbH/ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ksp/DeploymentManager.hpp"

#include <cstring>
#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace ksp
{

using ara::crypto::CryptoErrc;

DeploymentManager::DeploymentManager() : 
    m_keyMConfig(config::GetInstance()), m_deploymentConfig(providers::DeploymentConfig())
{
 
}


ara::core::Result<deployment::IPersistantKeyManager::Sptr>
DeploymentManager::GetPersistentKeyDeploymentManager(ksp::KeySlotId keyslotId) const
{
    return ara::core::Result<deployment::IPersistantKeyManager::Sptr>::FromError(CryptoErrc::kUnreservedResource);
}

ara::core::Result<deployment::IRuntimeObject::Sptr>
DeploymentManager::GetRuntimeKeyDeploymentManager(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& materialProps) const
{
    return ara::core::Result<deployment::IRuntimeObject::Sptr>::FromError(CryptoErrc::kUnreservedResource);
}

ara::core::Result<bool> DeploymentManager::CheckCryptoDeploymentCompatibility(
    ksp::KeySlotId fromKeyslotId,
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toProps) const
{
    return ara::core::Result<bool>::FromError(CryptoErrc::kUnreservedResource);
}

ara::core::Result<bool> DeploymentManager::CheckCryptoDeploymentCompatibility(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromProps,
    ksp::KeySlotId toKeyslotId) const
{
    return ara::core::Result<bool>::FromError(CryptoErrc::kUnreservedResource);
}

ara::core::Result<bool> DeploymentManager::CheckCryptoDeploymentCompatibility(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromProps,
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toProps) const
{
    return ara::core::Result<bool>::FromError(CryptoErrc::kUnreservedResource);
}


} // namespace ksp
} // namespace crypto
} // namespace svc
