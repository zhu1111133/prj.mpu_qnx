//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "providers/DeploymentConfig.hpp"
#include "MockDeploymentConfig.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace test
{
MockDeploymentConfig* MockDeploymentConfig::s_pMockDeploymentConfig = nullptr;
}

ksp::deployment::IPersistantKeyManager::Sptr
DeploymentConfig::GetPersistantKeyStorageHandler(ksp::KeyDeploymentType deploymentType) const
{
    return svc::crypto::providers::test::MockDeploymentConfig::s_pMockDeploymentConfig
        ->GetPersistantKeyStorageHandler(deploymentType);
    ;
}

bool DeploymentConfig::GetDeploymentCompatibility(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromItem,
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toItem) const
{
    return svc::crypto::providers::test::MockDeploymentConfig::s_pMockDeploymentConfig->GetDeploymentCompatibility(fromItem, toItem);
}

ksp::deployment::IRuntimeObject::Sptr
DeploymentConfig::GetRuntimeKeyStorageHandler(ksp::KeyDeploymentType deploymentType) const
{
    return svc::crypto::providers::test::MockDeploymentConfig::s_pMockDeploymentConfig->GetRuntimeKeyStorageHandler(deploymentType);
}

} // namespace providers
} // namespace crypto
} // namespace svc
