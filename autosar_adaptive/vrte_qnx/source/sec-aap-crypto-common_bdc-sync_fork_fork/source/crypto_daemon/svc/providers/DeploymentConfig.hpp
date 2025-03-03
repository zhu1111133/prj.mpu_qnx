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

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_DEPLOYMENTCONFIG_HPP
#define CRYPTO_SERVICE_SVC_PROVIDERS_DEPLOYMENTCONFIG_HPP

#include "ksp/IKeyStorageProvider.hpp"
#include "ksp/deployment/IPersistantKeyManager.hpp"
#include "ksp/deployment/IRuntimeObject.hpp"
#include "ksp/KeyStorageProviderHandles.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{

class DeploymentConfig
{
public:

    ksp::deployment::IPersistantKeyManager::Sptr
    GetPersistantKeyStorageHandler(ksp::KeyDeploymentType deploymentType) const;

    bool GetDeploymentCompatibility(
        const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromItem,
        const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toItem) const;

    ksp::deployment::IRuntimeObject::Sptr
    GetRuntimeKeyStorageHandler(ksp::KeyDeploymentType deploymentType) const;

private:
    bool isCompatibleCustomDeployment(
        const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromItem,
        const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toItem) const;
    bool isAllowedFilesystemDeployment(
        const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromItem,
        const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toItem) const;
    bool isAllowedDefaultDeployment(
        const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromItem,
        const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toItem) const;
    bool isEqualDeployment(
        const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromItem,
        const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toItem) const;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
