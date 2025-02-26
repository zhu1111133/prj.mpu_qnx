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

#include "DeploymentConfig.hpp"
#include "ksp/deployment/DeploymentUtil.hpp"
#include "config/ConfigFactory.hpp"
#include "config/flatcfg/DeploymentConfigFileManager.hpp"
#include "config/seccfg/Factory.hpp"
#include "ksp/deployment/FileSystemKeyStoreManager.hpp"
#include "ksp/deployment/HardwareEphemeralObject.hpp"
#include "ksp/deployment/HardwareKeyStoreManager.hpp"
#include "ksp/deployment/HardwareRuntimeObject.hpp"
#include "ksp/deployment/HeapRuntimeObject.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
ksp::deployment::IPersistantKeyManager::Sptr
DeploymentConfig::GetPersistantKeyStorageHandler(ksp::KeyDeploymentType deploymentType) const
{
    switch (deploymentType)
    {
    case ksp::KeyDeploymentType::DEFAULT:
    case ksp::KeyDeploymentType::FILESYSTEM:
    {
        if (!config::IsEcuCfgConfigSelected())
        {
            return ara::crypto::daemon::config::seccfg::GetPersistantKeyManagerInstance();
        }
        ksp::deployment::IPersistantKeyManager::Sptr deploymentHandler{
            std::make_shared<ksp::deployment::FileSystemKeyStoreManager>(std::make_unique<svc::crypto::config::DeploymentConfigFileManager>())};
        return deploymentHandler;
    }
    case ksp::KeyDeploymentType::HARDWARE:
    {
        ksp::deployment::IPersistantKeyManager::Sptr deploymentHandler{
            std::make_shared<ksp::deployment::HardwareKeyStoreManager>(std::make_unique<svc::crypto::config::DeploymentConfigFileManager>())};
        return deploymentHandler;
    }
    default:
    {
        return nullptr;
    }
    }
}

ksp::deployment::IRuntimeObject::Sptr
DeploymentConfig::GetRuntimeKeyStorageHandler(ksp::KeyDeploymentType deploymentType) const
{
    switch (deploymentType)
    {
    case ksp::KeyDeploymentType::DEFAULT:
    case ksp::KeyDeploymentType::MEMORY:
    case ksp::KeyDeploymentType::FILESYSTEM:
    {
        ksp::deployment::IRuntimeObject::Sptr deploymentHandler{
            std::make_shared<ksp::deployment::HeapRuntimeObject>()};
        return deploymentHandler;
    }
    case ksp::KeyDeploymentType::HARDWARE:
    {
        ksp::deployment::IRuntimeObject::Sptr deploymentHandler{
            std::make_shared<ksp::deployment::HardwareRuntimeObject>()};
        return deploymentHandler;
    }
    case ksp::KeyDeploymentType::RT_HARDWARE:
    {
        ksp::deployment::IRuntimeObject::Sptr deploymentHandler{
            std::make_shared<ksp::deployment::HardwareEphemeralObject>()};
        return deploymentHandler;
    }
    default:
    {
        return nullptr;
    }
    }
}

bool DeploymentConfig::GetDeploymentCompatibility(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromItem,
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toItem) const
{
    switch (toItem.DeploymentType)
    {
    case ksp::KeyDeploymentType::DEFAULT:
    {
        if (ksp::deployment::isPlainTextEncodingFormats(fromItem) ||
            isAllowedFilesystemDeployment(fromItem, toItem) ||
            isAllowedDefaultDeployment(fromItem, toItem))
        {
            return true;
        }
        else if (fromItem.Format == ksp::CryptoMaterialEncodingFormat::CUSTOM &&
                fromItem.DeploymentType == ksp::KeyDeploymentType::FILESYSTEM &&
                fromItem.TargetProvider == toItem.TargetProvider)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    case ksp::KeyDeploymentType::FILESYSTEM:
    {
        return (ksp::deployment::isPlainTextEncodingFormats(fromItem) ||
                isCompatibleCustomDeployment(fromItem, toItem) ||
                isAllowedFilesystemDeployment(fromItem, toItem) ||
                isEqualDeployment(fromItem, toItem));
    }
    case ksp::KeyDeploymentType::HARDWARE:
    {
        return (ksp::deployment::isPlainTextEncodingFormats(fromItem) ||
                isCompatibleCustomDeployment(fromItem, toItem) ||
                isEqualDeployment(fromItem, toItem));
    }
    case ksp::KeyDeploymentType::RT_HARDWARE:
    {
        return (ksp::deployment::isPlainTextEncodingFormats(fromItem) ||
                isCompatibleCustomDeployment(fromItem, toItem) ||
                isEqualDeployment(fromItem, toItem));
    }
    default:
    {
        return false;
    }
    }
}

/**
 * @brief check for a supported CUSTOM format configuration
 * 
 * For CUSTOM encoded input items the deployment type and the provider must be
 * identical, otherwise the deployment config is not compatible
 * 
 * @param fromItem 
 * @param toItem 
 * @return true 
 * @return false 
 */
bool DeploymentConfig::isCompatibleCustomDeployment(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromItem,
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toItem) const
{
    return (fromItem.Format == ksp::CryptoMaterialEncodingFormat::CUSTOM &&
            fromItem.DeploymentType == toItem.DeploymentType &&
            fromItem.TargetProvider == toItem.TargetProvider);
}

/**
 * @brief check for compatible filesystem deployment when an UNDEFINED encoding is used
 * 
 * If the encoding is UNDEFINED and the target expects an UNDEFINED encoding the
 * deployment is considered compatible if the provider is identical.
 * This is mostly used in combination with the DEFAULT deployment type in historic
 * configurations, where no defined format was set in the configuration.
 * 
 * @param fromItem 
 * @param toItem 
 * @return true 
 * @return false 
 */
bool DeploymentConfig::isAllowedFilesystemDeployment(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromItem,
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toItem) const
{
    if (fromItem.Format == ksp::CryptoMaterialEncodingFormat::UNDEFINED &&
        fromItem.Format == toItem.Format &&
        fromItem.TargetProvider == toItem.TargetProvider &&
        fromItem.DeploymentType == ksp::KeyDeploymentType::DEFAULT)
    {
        return true;
    }
    return false;
}

/**
 * @brief check for compatible filesystem deployment when an UNDEFINED encoding is used
 * 
 * If the encoding is UNDEFINED and the target expects an UNDEFINED encoding the
 * deployment is considered compatible if the provider is identical. 
 * 
 * @param fromItem 
 * @param toItem 
 * @return true 
 * @return false 
 */
bool DeploymentConfig::isAllowedDefaultDeployment(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromItem,
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toItem) const
{
    if (fromItem.Format == ksp::CryptoMaterialEncodingFormat::UNDEFINED &&
        fromItem.Format == toItem.Format &&
        fromItem.TargetProvider == toItem.TargetProvider &&
        fromItem.DeploymentType == ksp::KeyDeploymentType::FILESYSTEM)
    {
        return true;
    }
    return false;
}

/**
 * @brief check for equality in deployment parameters
 * 
 * There is an == operator defined somewhere, but its namespace cannot be integrated here 
 * 
 * @param fromItem 
 * @param toItem 
 * @return true 
 * @return false 
 */
bool DeploymentConfig::isEqualDeployment(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromItem,
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toItem) const
{
    if (fromItem.Format == toItem.Format &&
        fromItem.TargetProvider == toItem.TargetProvider &&
        fromItem.DeploymentType == toItem.DeploymentType)
    {
        return true;
    }
    return false;
}
} // namespace providers
} // namespace crypto
} // namespace svc
